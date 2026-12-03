/*
 * Copyright (c) 2026 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#include <aliro/errors.h>
#include <aliro/interface.h>

#include <crypto_utils/crypto_utils.h>
#include <doorlock/utils/utils.h>
#include <reader_storage/reader.h>

#include <mbedtls/platform_util.h>
#include <psa/crypto.h>
#include <zephyr/logging/log.h>

#include <algorithm>
#include <array>
#include <cstdio>

LOG_MODULE_REGISTER(crypto_psa, CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CRYPTO_LOG_LEVEL);

namespace Aliro::Interface::Crypto {

namespace {

psa_key_attributes_t GetDerivationKeyAttributes()
{
	psa_key_attributes_t attributes = PSA_KEY_ATTRIBUTES_INIT;

	psa_set_key_type(&attributes, PSA_KEY_TYPE_DERIVE);
	psa_set_key_algorithm(&attributes, PSA_ALG_HKDF(PSA_ALG_SHA_256));
	psa_set_key_bits(&attributes, PSA_BYTES_TO_BITS(CryptoTypes::kEccP256KeyPrivateKeyLength));
	psa_set_key_usage_flags(&attributes, PSA_KEY_USAGE_DERIVE | PSA_KEY_USAGE_COPY);

	return attributes;
}

psa_key_attributes_t GetEncryptionKeyAttributes()
{
	psa_key_attributes_t attributes = PSA_KEY_ATTRIBUTES_INIT;

	psa_set_key_type(&attributes, PSA_KEY_TYPE_AES);
	psa_set_key_algorithm(&attributes, PSA_ALG_GCM);
	psa_set_key_bits(&attributes, PSA_BYTES_TO_BITS(CryptoTypes::kSymmetricKeyLength));
	psa_set_key_usage_flags(&attributes, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);

	return attributes;
}

psa_key_attributes_t GetEphemeralKeyAttributes()
{
	psa_key_attributes_t attributes = PSA_KEY_ATTRIBUTES_INIT;

	psa_set_key_type(&attributes, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1));
	psa_set_key_algorithm(&attributes, PSA_ALG_ECDH);
	psa_set_key_bits(&attributes, PSA_BYTES_TO_BITS(CryptoTypes::kEccP256KeyPrivateKeyLength));
	psa_set_key_usage_flags(&attributes, PSA_KEY_USAGE_DERIVE);

	return attributes;
}

bool IsValidDerivedKeyOutput(const DerivedKeyOutput &output)
{
	switch (output.mType) {
	case DerivedKeyType::Skip:
		return output.mLength > 0;
	case DerivedKeyType::Encryption:
	case DerivedKeyType::Derivation:
		return output.mKeyId != nullptr && output.mLength == CryptoTypes::kSymmetricKeyLength;
	case DerivedKeyType::Raw:
		return output.mBuffer != nullptr && output.mLength > 0;
	default:
		return false;
	}
}

psa_status_t SetupKeyDerivation(psa_key_derivation_operation_t &operation, CryptoTypes::KeyId inputKeyId,
				const uint8_t *info, size_t infoLength, const uint8_t *salt, size_t saltLength)
{
	// Set derivation algorithm.
	psa_status_t status = psa_key_derivation_setup(&operation, PSA_ALG_HKDF(PSA_ALG_SHA_256));
	VerifyOrReturnValue(status == PSA_SUCCESS, status, LOG_WRN("Cannot setup key derivation [Error: %d]", status));

	// Set salt for the operation.
	status = psa_key_derivation_input_bytes(&operation, PSA_KEY_DERIVATION_INPUT_SALT, salt, saltLength);
	VerifyOrReturnValue(status == PSA_SUCCESS, status, LOG_WRN("Cannot import salt [Error: %d]", status));

	// Set a key for the operation.
	status = psa_key_derivation_input_key(&operation, PSA_KEY_DERIVATION_INPUT_SECRET, inputKeyId);
	VerifyOrReturnValue(status == PSA_SUCCESS, status, LOG_WRN("Cannot set input key id [Error: %d]", status));

	// Set an additional info for the operation.
	status = psa_key_derivation_input_bytes(&operation, PSA_KEY_DERIVATION_INPUT_INFO, info, infoLength);
	VerifyOrReturnValue(status == PSA_SUCCESS, status, LOG_WRN("Cannot import info [Error: %d]", status));

	return PSA_SUCCESS;
}

psa_status_t SkipDerivedBytes(psa_key_derivation_operation_t &operation, size_t length)
{
	std::array<uint8_t, CryptoTypes::kSymmetricKeyLength> discarded;
	psa_status_t status{ PSA_SUCCESS };

	while (length > 0 && status == PSA_SUCCESS) {
		const size_t chunkLength = std::min(length, discarded.size());
		status = psa_key_derivation_output_bytes(&operation, discarded.data(), chunkLength);
		length -= chunkLength;
	}

	mbedtls_platform_zeroize(discarded.data(), discarded.size());

	return status;
}

psa_status_t OutputDerivedKey(psa_key_derivation_operation_t &operation, DerivedKeyOutput &output)
{
	switch (output.mType) {
	case DerivedKeyType::Skip:
		return SkipDerivedBytes(operation, output.mLength);
	case DerivedKeyType::Encryption: {
		const auto attributes = GetEncryptionKeyAttributes();
		return psa_key_derivation_output_key(&attributes, &operation, output.mKeyId);
	}
	case DerivedKeyType::Derivation: {
		const auto attributes = GetDerivationKeyAttributes();
		return psa_key_derivation_output_key(&attributes, &operation, output.mKeyId);
	}
	case DerivedKeyType::Raw:
		return psa_key_derivation_output_bytes(&operation, output.mBuffer, output.mLength);
	default:
		return PSA_ERROR_INVALID_ARGUMENT;
	}
}

void ClearDerivedKeyOutputs(DerivedKeyOutput *outputs, size_t outputsCount, size_t createdKeysCount)
{
	for (size_t i = 0; i < outputsCount; i++) {
		auto &output = outputs[i];

		switch (output.mType) {
		case DerivedKeyType::Encryption:
		case DerivedKeyType::Derivation:
			if (i < createdKeysCount) {
				DoorLock::CryptoUtils::DestroyKey(*output.mKeyId);
			}
			break;
		case DerivedKeyType::Raw:
			mbedtls_platform_zeroize(output.mBuffer, output.mLength);
			break;
		default:
			break;
		}
	}
}

} // namespace

AliroError GenerateRandom(uint8_t *buffer, size_t bufferLength)
{
	VerifyOrReturnValue(buffer && bufferLength > 0, ALIRO_INVALID_ARGUMENT);

	return psa_generate_random(buffer, bufferLength) == PSA_SUCCESS ? ALIRO_NO_ERROR : ALIRO_ERROR_INTERNAL;
}

AliroError GenerateEphemeralKeyPair(CryptoTypes::KeyId &keyId, CryptoTypes::PublicKey &ephemeralPubKey)
{
	const auto attributes = GetEphemeralKeyAttributes();

	const auto status = psa_generate_key(&attributes, &keyId);
	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Cannot generate ephemeral keys [error: %d]", status));

	const auto exportStatus = DoorLock::CryptoUtils::ExportPublicKey(keyId, ephemeralPubKey);

	if (exportStatus != ALIRO_NO_ERROR) {
		DoorLock::CryptoUtils::DestroyKey(keyId);
		return exportStatus;
	}

	return ALIRO_NO_ERROR;
}

AliroError ImportDerivationKey(const uint8_t *key, size_t keyLength, CryptoTypes::KeyId &keyId)
{
	VerifyOrReturnValue(key && keyLength > 0, ALIRO_INVALID_ARGUMENT);

	const auto attributes = GetDerivationKeyAttributes();

	psa_status_t status = psa_import_key(&attributes, key, keyLength, &keyId);
	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Could not import key [Error: %d]", status));

	return ALIRO_NO_ERROR;
}

AliroError ImportEncryptionKey(const uint8_t *key, size_t keyLength, CryptoTypes::KeyId &keyId)
{
	VerifyOrReturnValue(key && keyLength > 0, ALIRO_INVALID_ARGUMENT);

	const auto attributes = GetEncryptionKeyAttributes();

	psa_status_t status = psa_import_key(&attributes, key, keyLength, &keyId);
	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Could not import key [Error: %d]", status));

	return ALIRO_NO_ERROR;
}

AliroError DestroyKey(CryptoTypes::KeyId &keyId)
{
	return DoorLock::CryptoUtils::DestroyKey(keyId);
}

AliroError GenerateSignature(const uint8_t *msg, const size_t msgLength, CryptoTypes::Signature &signature)
{
	VerifyOrReturnValue(msg && msgLength > 0, ALIRO_INVALID_ARGUMENT);

	psa_status_t status = PSA_SUCCESS;
	size_t outputLen{};

	status = psa_sign_message(DoorLock::ReaderStorage::GetPrivateKeyId(), PSA_ALG_ECDSA(PSA_ALG_SHA_256), msg,
				  msgLength, signature.data(), signature.size(), &outputLen);

	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Cannot sign message [Error: %d]", status));
	VerifyOrReturnValue(outputLen == CryptoTypes::kEccP256SignatureLength, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Invalid signature length"));

	return ALIRO_NO_ERROR;
}

AliroError VerifySignature(const CryptoTypes::PublicKey &publicKey, const uint8_t *msg, const size_t msgLength,
			   const CryptoTypes::Signature &signature)
{
	CryptoTypes::KeyId pubKeyId{ 0 };

	auto status = DoorLock::CryptoUtils::ImportPublicKey(publicKey, false, pubKeyId);
	VerifyOrReturnValue(status == ALIRO_NO_ERROR, status);

	status = DoorLock::CryptoUtils::VerifySignature(pubKeyId, msg, msgLength, signature);

	DoorLock::CryptoUtils::DestroyKey(pubKeyId);

	return status;
}

AliroError RawKeyAgreement(CryptoTypes::KeyId keyId, const CryptoTypes::PublicKey &peerPublicKey,
			   CryptoTypes::SharedSecret &sharedSecret)
{
	size_t outputLength{};

	psa_status_t status = psa_raw_key_agreement(PSA_ALG_ECDH, // ECKA-DH with P-256
						    keyId, peerPublicKey.data(), peerPublicKey.size(),
						    sharedSecret.data(), sharedSecret.size(), &outputLength);
	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Cannot perform raw key agreement [Error: %d]", status));
	VerifyOrReturnValue(outputLength == sharedSecret.size(), ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Invalid raw key agreement output length"));

	return ALIRO_NO_ERROR;
}

AliroError DeriveKeys(CryptoTypes::KeyId keyId, const uint8_t *info, size_t infoLength, const uint8_t *salt,
		      size_t saltLength, DerivedKeyOutput *outputs, size_t outputsCount)
{
	VerifyOrReturnValue(outputs && outputsCount > 0, ALIRO_INVALID_ARGUMENT, LOG_WRN("Invalid derived outputs"));
	VerifyOrReturnValue(std::all_of(outputs, outputs + outputsCount, IsValidDerivedKeyOutput),
			    ALIRO_INVALID_ARGUMENT, LOG_WRN("Invalid derived output"));

	psa_key_derivation_operation_t operation = PSA_KEY_DERIVATION_OPERATION_INIT;
	size_t outputIndex{ 0 };

	psa_status_t status = SetupKeyDerivation(operation, keyId, info, infoLength, salt, saltLength);
	VerifyOrExit(status == PSA_SUCCESS);

	// Each output takes the next bytes of the derivation output stream.
	for (; outputIndex < outputsCount; outputIndex++) {
		status = OutputDerivedKey(operation, outputs[outputIndex]);
		VerifyOrExit(status == PSA_SUCCESS,
			     LOG_WRN("Cannot output derived key %zu [Error: %d]", outputIndex, status));
	}

exit:
	/* From PSA API spec: Key derivation does not finish in the same way as other multi-part
	 * operations. Call psa_key_derivation_abort() to release the key derivation operation
	 * memory when the object is no longer required. */
	const psa_status_t abortStatus = psa_key_derivation_abort(&operation);

	if (status == PSA_SUCCESS && abortStatus != PSA_SUCCESS) {
		LOG_WRN("Key derivation abort failed [Error: %d]", abortStatus);
		status = abortStatus;
	}

	if (status != PSA_SUCCESS) {
		// Keys were created by all outputs preceding outputIndex.
		ClearDerivedKeyOutputs(outputs, outputsCount, outputIndex);
		return ALIRO_ERROR_INTERNAL;
	}

	return ALIRO_NO_ERROR;
}

AliroError AeadEncrypt(CryptoTypes::KeyId keyId, const uint8_t *plainTxt, size_t plainTxtLength,
		       const uint8_t *additionalData, size_t additionalDataLength, const CryptoTypes::Nonce &nonce,
		       uint8_t *cipherText, CryptoTypes::AuthenticationTag &authTag)
{
	VerifyOrReturnValue(nonce.size() == CryptoTypes::kNonceLength, ALIRO_INVALID_ARGUMENT);
	VerifyOrReturnValue(((plainTxt != nullptr) == (plainTxtLength != 0)), ALIRO_ERROR_INTERNAL);
	VerifyOrReturnValue(additionalData || additionalDataLength == 0, ALIRO_ERROR_INTERNAL);
	VerifyOrReturnValue(cipherText, ALIRO_ERROR_INTERNAL);

	const psa_algorithm_t algorithm = PSA_ALG_GCM;

#ifndef CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CRYPTO_PSA_AEAD_SINGLE_PART
	psa_aead_operation_t operation = PSA_AEAD_OPERATION_INIT;
	size_t outLength{};
	size_t authTagLengthOutput{};

	psa_status_t status = psa_aead_encrypt_setup(&operation, keyId, algorithm);
	VerifyOrExit(status == PSA_SUCCESS, LOG_WRN("Cannot setup encryption [Error: %d]", status));

	status = psa_aead_set_lengths(&operation, additionalDataLength, plainTxtLength);
	VerifyOrExit(status == PSA_SUCCESS, LOG_WRN("Cannot set lengths [Error: %d]", status));

	status = psa_aead_set_nonce(&operation, nonce.data(), nonce.size());
	VerifyOrExit(status == PSA_SUCCESS, LOG_WRN("Cannot set nonce [Error: %d]", status));

	if (additionalDataLength != 0) {
		status = psa_aead_update_ad(&operation, additionalData, additionalDataLength);
		VerifyOrExit(status == PSA_SUCCESS, LOG_WRN("AEAD additional update failed [Error: %d]", status));
	}

	if (plainTxt) {
		// For now assume the plainTxt is encrypted all at once
		status = psa_aead_update(&operation, plainTxt, plainTxtLength, cipherText,
					 PSA_AEAD_UPDATE_OUTPUT_SIZE(PSA_KEY_TYPE_AES, algorithm, plainTxtLength),
					 &outLength);

		VerifyOrExit(status == PSA_SUCCESS, LOG_WRN("AEAD update failed [Error: %d]", status));

		cipherText += outLength;
	}

	status = psa_aead_finish(&operation, cipherText, PSA_AEAD_FINISH_OUTPUT_SIZE(PSA_KEY_TYPE_AES, algorithm),
				 &outLength, authTag.data(), authTag.size(), &authTagLengthOutput);

	VerifyOrExit(status == PSA_SUCCESS && authTag.size() == authTagLengthOutput,
		     LOG_WRN("Unexpected output authentication tag size or AEAD finish "
			     "failed [Error: %d]",
			     status));

	return ALIRO_NO_ERROR;

exit:
	status = psa_aead_abort(&operation);
	if (status != PSA_SUCCESS) {
		LOG_WRN("Cannot abort AEAD operation [Error: %d]", status);
	}
	return ALIRO_ERROR_INTERNAL;

#else // CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CRYPTO_PSA_AEAD_SINGLE_PART

	constexpr size_t kPlainTextSize{ CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CRYPTO_PSA_AEAD_SINGLE_PART_BUFFER_SIZE };
	constexpr size_t kBufferSize{ kPlainTextSize + CryptoTypes::kAuthenticationTagLength };
	const size_t expOutLen{ plainTxtLength + CryptoTypes::kAuthenticationTagLength };

	VerifyOrReturnValue(expOutLen <= kBufferSize, ALIRO_NO_MEMORY);

	std::array<uint8_t, kBufferSize> buffer{};
	size_t outLen{};

	psa_status_t status =
		psa_aead_encrypt(keyId, algorithm, nonce.data(), nonce.size(), additionalData, additionalDataLength,
				 plainTxt, plainTxtLength, buffer.data(), buffer.size(), &outLen);
	VerifyOrReturnValue(status == PSA_SUCCESS && outLen == expOutLen, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("AEAD encryption failed [Error: %d]", status));

	if (plainTxtLength) {
		std::copy_n(buffer.data(), plainTxtLength, cipherText);
	}

	std::copy_n(buffer.data() + plainTxtLength, CryptoTypes::kAuthenticationTagLength, authTag.data());

	return ALIRO_NO_ERROR;

#endif // CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CRYPTO_PSA_AEAD_SINGLE_PART
}

AliroError AeadDecrypt(CryptoTypes::KeyId keyId, const uint8_t *cipherTextWithTag, size_t cipherTextWithTagLength,
		       const uint8_t *additionalData, size_t additionalDataLength, const CryptoTypes::Nonce &nonce,
		       uint8_t *plainText, size_t &plainTextLength)
{
	size_t outLength{};

	VerifyOrReturnValue(cipherTextWithTagLength != 0 && cipherTextWithTag, ALIRO_INVALID_ARGUMENT,
			    LOG_WRN("Cipher text with tag is not valid"));
	VerifyOrReturnValue(plainTextLength == 0 || plainText, ALIRO_INVALID_ARGUMENT,
			    LOG_WRN("Plain text buffer is not valid"));

	psa_status_t status =
		psa_aead_decrypt(keyId, PSA_ALG_GCM, nonce.data(), nonce.size(), additionalData, additionalDataLength,
				 cipherTextWithTag, cipherTextWithTagLength, plainText, plainTextLength, &outLength);

	// The ciphertext is not authentic, authentication tag is not valid.
	if (status == PSA_ERROR_INVALID_SIGNATURE) {
		return ALIRO_INVALID_AUTHENTICATION_TAG;
	}

	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("AEAD decryption failed [Error: %d]", status));

	plainTextLength = outLength;
	return ALIRO_NO_ERROR;
}

#ifdef CONFIG_NCS_ALIRO_BLE_UWB

AliroError Encrypt(const uint8_t *plainText, size_t plainTextLength, uint8_t *cipherText)
{
	constexpr static psa_algorithm_t algorithm = PSA_ALG_ECB_NO_PADDING;
	constexpr static size_t blockSize = PSA_BLOCK_CIPHER_BLOCK_LENGTH(PSA_KEY_TYPE_AES);

	VerifyOrReturnValue((cipherText && plainText && plainTextLength == blockSize), ALIRO_INVALID_ARGUMENT);

	size_t outLength{};

	psa_status_t status = psa_cipher_encrypt(DoorLock::ReaderStorage::GetGroupResolvingKeyId(), algorithm,
						 plainText, blockSize, cipherText, blockSize, &outLength);
	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Cannot encrypt payload [Error: %d]", status));
	VerifyOrReturnValue(outLength == blockSize, ALIRO_ERROR_INTERNAL, LOG_WRN("Invalid output length"));

	return ALIRO_NO_ERROR;
}

#endif // CONFIG_NCS_ALIRO_BLE_UWB

AliroError Sha256(const uint8_t *data, size_t dataLength, CryptoTypes::Sha256Hash &hash)
{
	VerifyOrReturnValue(data && dataLength > 0, ALIRO_INVALID_ARGUMENT);

	size_t hashLength;
	psa_status_t status =
		psa_hash_compute(PSA_ALG_SHA_256, data, dataLength, hash.data(), hash.size(), &hashLength);
	VerifyOrReturnValue(status == PSA_SUCCESS, ALIRO_ERROR_INTERNAL,
			    LOG_WRN("Cannot compute SHA-256 hash [Error: %d]", status));
	VerifyOrReturnValue(hashLength == hash.size(), ALIRO_ERROR_INTERNAL, LOG_WRN("Invalid SHA-256 hash length"));

	return ALIRO_NO_ERROR;
}

} // namespace Aliro::Interface::Crypto
