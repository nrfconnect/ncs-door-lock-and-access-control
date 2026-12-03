/*
 * Copyright (c) 2026 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#include <aliro/interface.h>

#ifdef CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CI_CERT_VALIDATION

#include <crypto_utils/crypto_utils.h>
#include <doorlock/utils/utils.h>
#include <interface_impl/ci_cert.h>

extern "C" {
#include <mbedtls/psa_util.h>
}

#include <mbedtls/oid.h>
#include <mbedtls/x509_crt.h>
#include <zephyr/logging/log.h>

#include <cstring>

LOG_MODULE_REGISTER(interface_ci_cert, CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CI_CERT_LOG_LEVEL);

#endif // CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CI_CERT_VALIDATION

namespace Aliro::Interface::CredentialIssuerCertificate {

#ifdef CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CI_CERT_VALIDATION

namespace {

AliroError VerifyKeyType(const mbedtls_pk_context *pk)
{
	constexpr size_t kEccP256KeyBits{ CryptoTypes::kEccP256KeyPrivateKeyLength * BITS_PER_BYTE };
	psa_key_attributes_t attributes{};
	const auto result = mbedtls_pk_get_psa_attributes(pk, PSA_KEY_USAGE_VERIFY_HASH, &attributes);
	VerifyOrReturnValue(result == 0, ALIRO_INVALID_DATA_CONTENT, LOG_ERR("Failed to get PSA attributes"));

	psa_key_type_t type = psa_get_key_type(&attributes);
	VerifyOrReturnValue(type == PSA_KEY_TYPE_ECC_PUBLIC_KEY(PSA_ECC_FAMILY_SECP_R1), ALIRO_INVALID_DATA_CONTENT,
			    LOG_ERR("Invalid public key type"));
	VerifyOrReturnValue(psa_get_key_bits(&attributes) == kEccP256KeyBits, ALIRO_INVALID_DATA_CONTENT,
			    LOG_ERR("Invalid public key bit length"));

	return ALIRO_NO_ERROR;
}

AliroError VerifyCertificateSignature(const mbedtls_x509_crt &crt)
{
	constexpr size_t kCoordinateBits{ CryptoTypes::kEccP256KeySingleCoordinateLength * BITS_PER_BYTE };
	CryptoTypes::Signature signatureArray{};
	size_t rawLength{};

	auto result =
		mbedtls_ecdsa_der_to_raw(kCoordinateBits, crt.MBEDTLS_PRIVATE(sig).p, crt.MBEDTLS_PRIVATE(sig).len,
					 signatureArray.data(), signatureArray.size(), &rawLength);
	VerifyOrReturnValue(result == 0, ALIRO_ERROR_INTERNAL, LOG_ERR("Failed to convert signature from DER to raw"));
	VerifyOrReturnValue(rawLength == signatureArray.size(), ALIRO_INVALID_DATA_FORMAT,
			    LOG_ERR("Invalid signature length"));

	return DoorLock::CryptoUtils::VerifySignature(
		DoorLock::InterfaceImpl::CiCert::GetCredentialIssuerCAPublicKeyId(), crt.tbs.p, crt.tbs.len,
		signatureArray);
}

AliroError VerifyCertificate(const mbedtls_x509_crt &crt)
{
	VerifyOrReturnValue(crt.version == 3, ALIRO_INVALID_DATA_FORMAT, LOG_ERR("Invalid certificate version"));

	auto result = mbedtls_x509_crt_has_ext_type(&crt, MBEDTLS_X509_EXT_KEY_USAGE);
	VerifyOrReturnValue(result != 0, ALIRO_INVALID_DATA_CONTENT, LOG_ERR("Key usage extension is not present"));
	result = mbedtls_x509_crt_check_key_usage(&crt, MBEDTLS_X509_KU_DIGITAL_SIGNATURE);
	VerifyOrReturnValue(result == 0, ALIRO_INVALID_DATA_CONTENT, LOG_ERR("Digital Signature bit not set"));

	auto error = VerifyKeyType(&crt.pk);
	VerifyOrReturnValue(error == ALIRO_NO_ERROR, error, LOG_ERR("Failed to verify key type"));

	constexpr char kEcdsaSha256Oid[] = MBEDTLS_OID_ECDSA_SHA256;
	VerifyOrReturnValue(crt.sig_oid.p != nullptr, ALIRO_INVALID_DATA_CONTENT,
			    LOG_ERR("Signature algorithm is not present"));
	VerifyOrReturnValue(crt.sig_oid.len == sizeof(kEcdsaSha256Oid) - 1, ALIRO_INVALID_DATA_CONTENT,
			    LOG_ERR("Invalid signature algorithm length"));
	VerifyOrReturnValue(std::memcmp(crt.sig_oid.p, kEcdsaSha256Oid, crt.sig_oid.len) == 0,
			    ALIRO_INVALID_DATA_CONTENT, LOG_ERR("Invalid signature algorithm"));

	error = VerifyCertificateSignature(crt);
	VerifyOrReturnValue(error == ALIRO_NO_ERROR, error, LOG_ERR("Failed to verify certificate signature"));

	return ALIRO_NO_ERROR;
}

AliroError VerifyCertificateValidityPeriod(const CertificateTimestamps &timestamps)
{
	const auto validFromOpt = Time::FromTimestamp(timestamps.mValidFrom);
	VerifyOrReturnValue(validFromOpt.has_value(), ALIRO_INVALID_DATA_CONTENT,
			    LOG_ERR("Invalid certificate validFrom timestamp"));

	const auto validUntilOpt = Time::FromTimestamp(timestamps.mValidUntil);
	VerifyOrReturnValue(validUntilOpt.has_value(), ALIRO_INVALID_DATA_CONTENT,
			    LOG_ERR("Invalid certificate validUntil timestamp"));

	const auto &validFrom = validFromOpt.value();
	const auto &validUntil = validUntilOpt.value();

	LOG_DBG("validFrom   : %04d-%02d-%02d %02d:%02d:%02d", validFrom.mYear, validFrom.mMonth, validFrom.mDay,
		validFrom.mHour, validFrom.mMinute, validFrom.mSecond);
	LOG_DBG("validUntil  : %04d-%02d-%02d %02d:%02d:%02d", validUntil.mYear, validUntil.mMonth, validUntil.mDay,
		validUntil.mHour, validUntil.mMinute, validUntil.mSecond);

	VerifyOrReturnValue(validFrom <= validUntil, ALIRO_INVALID_ARGUMENT, LOG_ERR("Invalid validity period"));

	switch (DoorLock::InterfaceImpl::CiCert::VerifyCertificateValidityPeriod(validFrom, validUntil)) {
	case DoorLock::InterfaceImpl::CiCert::ValidityPeriodVerificationResult::NotSupported:
		LOG_WRN("Certificate validity period verification is not supported");
		return ALIRO_NO_ERROR;
	case DoorLock::InterfaceImpl::CiCert::ValidityPeriodVerificationResult::TimeUnavailable:
		LOG_ERR("Current time not available");
		return ALIRO_ERROR_INTERNAL;
	case DoorLock::InterfaceImpl::CiCert::ValidityPeriodVerificationResult::OutsidePeriod:
		return ALIRO_PUBLIC_KEY_EXPIRED;
	case DoorLock::InterfaceImpl::CiCert::ValidityPeriodVerificationResult::WithinPeriod:
		return ALIRO_NO_ERROR;
	}

	return ALIRO_ERROR_INTERNAL;
}

} // namespace

AliroError Validate(const ConstData &certificate, CryptoTypes::PublicKey &publicKey,
		    CertificateTimestamps &timestamps)
{
	VerifyOrReturnValue(certificate.mData != nullptr, ALIRO_INVALID_ARGUMENT, LOG_ERR("Certificate data is null"));
	VerifyOrReturnValue(certificate.mLength != 0, ALIRO_INVALID_ARGUMENT, LOG_ERR("Certificate length is zero"));

	mbedtls_x509_crt crt;
	mbedtls_x509_crt_init(&crt);

	auto result = mbedtls_x509_crt_parse_der_nocopy(&crt, certificate.mData, certificate.mLength);
	AliroError error = (result == 0) ? ALIRO_NO_ERROR : ALIRO_INVALID_DATA_FORMAT;
	VerifyOrExit(result == 0, LOG_ERR("Failed to parse certificate"));

	error = VerifyCertificate(crt);
	VerifyOrExit(error == ALIRO_NO_ERROR, LOG_ERR("Failed to verify certificate"));

	{
		size_t publicKeyLength{};

		result = mbedtls_pk_write_pubkey_psa(&crt.pk, publicKey.data(), publicKey.size(), &publicKeyLength);
		VerifyOrExit(result == 0, error = ALIRO_INVALID_DATA_FORMAT; LOG_ERR("Failed to extract public key"));
		VerifyOrExit(publicKeyLength == CryptoTypes::kEccP256PublicKeyLength, error = ALIRO_INVALID_DATA_FORMAT;
			     LOG_ERR("Invalid public key length"));
	}

	{
		const auto validFrom = Time(crt.valid_from.year, crt.valid_from.mon, crt.valid_from.day,
					    crt.valid_from.hour, crt.valid_from.min, crt.valid_from.sec)
					       .ToTimestamp();
		VerifyOrExit(validFrom.has_value(), error = ALIRO_INVALID_DATA_CONTENT;
			     LOG_ERR("Failed to encode certificate validFrom timestamp"));

		const auto validUntil = Time(crt.valid_to.year, crt.valid_to.mon, crt.valid_to.day, crt.valid_to.hour,
					     crt.valid_to.min, crt.valid_to.sec)
						.ToTimestamp();
		VerifyOrExit(validUntil.has_value(), error = ALIRO_INVALID_DATA_CONTENT;
			     LOG_ERR("Failed to encode certificate validUntil timestamp"));

		timestamps = CertificateTimestamps{
			.mValidFrom = validFrom.value(),
			.mValidUntil = validUntil.value(),
		};
	}

	error = VerifyCertificateValidityPeriod(timestamps);
	VerifyOrExit(error == ALIRO_NO_ERROR, LOG_ERR("Failed to verify certificate validity period"));

exit:
	mbedtls_x509_crt_free(&crt);
	return error;
}

#else

AliroError Validate(const ConstData &, CryptoTypes::PublicKey &, CertificateTimestamps &)
{
	return ALIRO_ERROR_NOT_IMPLEMENTED;
}

#endif // CONFIG_DOOR_LOCK_ALIRO_INTERFACE_IMPL_CI_CERT_VALIDATION

} // namespace Aliro::Interface::CredentialIssuerCertificate
