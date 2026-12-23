# STMicroelectronics NFC reader driver

This directory contains the Zephyr integration of the STMicroelectronics RF Abstraction Layer (RFAL) library, used by the reference NFC reader implementation of the nRF Door Lock and Access Control Add-on.
For more information about the RFAL, see the [ST RFAL user manual](https://www.st.com/resource/en/user_manual/um2890-rfnfc-abstraction-layer-rfal-stmicroelectronics.pdf).

## Contents

- `PAL/` - Platform Abstraction Layer that implements the RFAL platform services (SPI, GPIO, IRQ, timers, critical sections) using Zephyr primitives.
- `include/` - Glue headers. `rfal_platform.h` maps RFAL platform macros to the PAL, and `rfal_platform_config.h` maps Kconfig options to RFAL features.
- `nfc_configs/` - Wake-up mode configuration for each supported transceiver.
- `RFAL/` - Install location of the STMicroelectronics RFAL library, which is not included in this repository. See [STMicroelectronics RFAL library](https://nrfconnectdocs.nordicsemi.com/addons/door_lock_and_access_control/latest/software_requirements.html#sw-requirements-rfal) in the documentation.

## Supported transceivers

| Kconfig option | RFAL chip driver | NFC reader | Expansion board |
|---|---|---|---|
| `CONFIG_ST25R500_DRV` (default) | `RFAL/source/st25r500` | ST25R300 | [X-NUCLEO-NFC12A1](https://www.st.com/en/ecosystems/x-nucleo-nfc12a1.html) |
| `CONFIG_ST25R200_DRV` | `RFAL/source/st25r200` | ST25R100 | [X-NUCLEO-NFC09A1](https://www.st.com/en/ecosystems/x-nucleo-nfc09a1.html) |

## Adding another ST transceiver

RFAL supports more ST25R transceivers than the ones listed above. To add one:

1. Install the RFAL package for the new transceiver together with the existing ones using `RFAL/extract.sh`. If the script warns about different RFAL versions, check that the chip driver builds and works with the common code.
2. Add a `ST25RXXXX_DRV` option to the driver choice in `Kconfig`.
3. Add a matching branch in `CMakeLists.txt` that defines `ST25RXXXX` and sets `ST_DRIVER_INC` to the new folder.
4. Add a wake-up mode configuration for the transceiver in `nfc_configs/` and include it in `nfc_configs/CMakeLists.txt`.
5. Test the driver with the `drivers/samples/nfc_reader` sample:

        west build -b <board_target> -p drivers/samples/nfc_reader -- -DCONFIG_ST25RXXXX_DRV=y
