.. _sw_requirements:

Software requirements
#####################

.. contents::
   :local:
   :depth: 2

This page summarizes the requirements for setting up and working with the |app_name|.

.. _sdk_set_up:

|NCS|
*****

Before you start working with the application, you must install the |NCS| development environment and |NCS| toolchain.

Prepare the environment:

1. From the :doc:`Installing the nRF Connect SDK <nrf:installation/install_ncs>` page, complete the following steps:

   a. Updating operating system
   #. Installing prerequisites
   #. Installing the |NCS| toolchain

#. Once completed, open the repository and locate the :file:`ncs` directory.
   By default, this is one level up from the location where you installed the toolchain.
   This directory holds all |NCS| repositories.

#. Start the toolchain environment for your operating system by using the following command:

   .. code-block:: console
      :substitutions:

      nrfutil sdk-manager toolchain launch --ncs-version v|ncs_version| --shell

#. Initialize west:

   .. code-block:: console

      west init -m https://github.com/nrfconnect/ncs-door-lock-and-access-control --mr main project-workspace
      cd project-workspace

   This command clones the `ncs-door-lock-and-access-control`_ manifest repository into :file:`project-workspace`.
   The manifest imports the ``ncs-matter`` add-on, which provides the compatible |NCS| and Matter SDK revisions.

#. Use the following command to clone the project repository and all of its submodules:

   .. code-block:: console

      west update

   This might take some time, depending on your connection.

#. Apply the patches to the workspace:

   .. code-block:: console

      west patch apply

#. Export a :doc:`Zephyr CMake package <zephyr:build/zephyr_cmake_package>`.
   This enables CMake to automatically load the boilerplate code required for building |NCS| applications:

   .. code-block:: console

      west zephyr-export

   With the default location to install the toolchain, your directory structure will look similar to the following:

   .. code-block:: none

      ncs
      ├─── toolchains
      │  └─── <toolchain-installation>
      └─── project-workspace
         ├─── .west
         ├─── bootloader
         ├─── modules
         ├─── ncs-door-lock-and-access-control
         ├─── ncs-matter
         ├─── nrf
         ├─── nrfxlib
         ├─── zephyr
         └─── ...

   In this simplified structure preview, *<toolchain-installation>* corresponds to the toolchain version.

#. Complete :ref:`setting up the command-line build environment <nrf:build_environment_cli>`.

   Once you have completed all the steps, the development environment will be correctly configured.

.. note::
   Aliro over Bluetooth LE and UWB requires a UWB implementation.
   The core repository builds the in-tree stub by default; a real UWB backend is provided by an external UWB provider module.
   For details, see :ref:`uwb_custom_integration`.

.. _sw_requirements_rfal:

STMicroelectronics RFAL library
*******************************

The reference NFC reader driver uses the STMicroelectronics RF Abstraction Layer (RFAL) library, which is not included in the |REPO_NAME|.
You need it to build the :ref:`doc_aliro_access_control_application` and the :ref:`doc_aliro_matter_door_lock_application`.

The supported RFAL version is v\ |rfal_version|.
RFAL is distributed in separate packages for each family of NFC reader ICs.
Download the package for your NFC reader IC from its product page, following the instructions on the STMicroelectronics website:

.. list-table::
   :header-rows: 1

   * - Package
     - NFC reader ICs
     - Kconfig option
   * - `STSW-ST25RFAL005`_
     - ST25R300, ST25R500
     - ``CONFIG_ST25R500_DRV`` (default)
   * - `STSW-ST25RFAL004`_
     - ST25R100, ST25R200
     - ``CONFIG_ST25R200_DRV``

Installing RFAL
===============

In the :file:`ncs-door-lock-and-access-control` directory, run the :file:`extract.sh` script with one or more downloaded packages:

.. code-block:: console

   drivers/nfc/stm/RFAL/extract.sh <path>/STSW-ST25RFAL005.zip [<path>/STSW-ST25RFAL004.zip]

The script replaces any previously installed RFAL files, so pass all the packages you need in a single call.
It prints a warning if the RFAL version is not the supported one, or if the packages contain different RFAL versions.
In the latter case, it uses the common RFAL code from the newest package, which might not be compatible with chip drivers from older packages.

Installing RFAL manually
------------------------

If you cannot run the script, extract the packages into the :file:`drivers/nfc/stm/RFAL` directory manually, with the newest package last.
The directory must have the following structure:

.. code-block:: none

   drivers/nfc/stm/RFAL
   ├── README.md
   ├── extract.sh
   ├── doc                     (optional)
   ├── include                 (common RFAL headers)
   └── source                  (common RFAL sources)
       ├── st25r200            (from STSW-ST25RFAL004)
       └── st25r500            (from STSW-ST25RFAL005)

The installed version is shown next to the ``RFAL_VERSION`` definition in the :file:`include/rfal_rf.h` file.

Aliro Certification Tool
************************

If you are developing a door lock with Aliro support, and you want to execute the Aliro certification tests, you must have the official :ref:`Aliro Certification Tool <hw_requirements_test_harness>`.

Matter development tools
*************************

If you are developing a door lock with Matter support, you need the :doc:`Matter tools <nrf:protocols/matter/getting_started/tools>`.
