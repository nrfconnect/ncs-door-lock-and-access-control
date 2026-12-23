#
# Copyright (c) 2025 Nordic Semiconductor ASA
#
# SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
#

add_subdirectory(PAL)
add_subdirectory(nfc_configs)

set(ST_RFAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/RFAL)
set(ST_RFAL_SRC_DIR ${ST_RFAL_DIR}/source)
set(ST_RFAL_INC_DIR ${ST_RFAL_DIR}/include)

set(INCLUDE_DIR include)

if(CONFIG_ST25R200_DRV)
  zephyr_library_compile_definitions(-DST25R200)
  set(ST_DRIVER_INC ${ST_RFAL_SRC_DIR}/st25r200)
  set(ST_RFAL_PACKAGE STSW-ST25RFAL004)
elseif(CONFIG_ST25R500_DRV)
  zephyr_library_compile_definitions(-DST25R500)
  set(ST_DRIVER_INC ${ST_RFAL_SRC_DIR}/st25r500)
  set(ST_RFAL_PACKAGE STSW-ST25RFAL005)
else()
  message(FATAL_ERROR "NFC driver not defined")
endif()

# RFAL is not distributed with this repository and must be downloaded by the user
if(NOT EXISTS ${ST_RFAL_INC_DIR}/rfal_rf.h OR NOT IS_DIRECTORY ${ST_DRIVER_INC})
  message(FATAL_ERROR
    "STMicroelectronics RFAL library not found.\n"
    "Expected ${ST_RFAL_INC_DIR}/rfal_rf.h and ${ST_DRIVER_INC}.\n"
    "Download the ${ST_RFAL_PACKAGE} package for the selected NFC reader from st.com and run:\n"
    "  ${ST_RFAL_DIR}/extract.sh <path>/${ST_RFAL_PACKAGE}.zip\n"
    "See https://nrfconnectdocs.nordicsemi.com/addons/door_lock_and_access_control/latest/"
    "software_requirements.html#sw-requirements-rfal")
endif()

file(GLOB ST_RFAL_SOURCES CONFIGURE_DEPENDS ${ST_RFAL_SRC_DIR}/*.c)
file(GLOB_RECURSE ST_DRIVER_SOURCES CONFIGURE_DEPENDS ${ST_DRIVER_INC}/*.c)

zephyr_include_directories(
  ${ST_DRIVER_INC}
  ${ST_RFAL_INC_DIR}
  ${ST_RFAL_SRC_DIR}
  ${INCLUDE_DIR}
)

zephyr_library_sources(
  ${ST_DRIVER_SOURCES}
  ${ST_RFAL_SOURCES}
)
