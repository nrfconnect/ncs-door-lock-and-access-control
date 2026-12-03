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

Aliro Certification Tool
************************

If you are developing a door lock with Aliro support, and you want to execute the Aliro certification tests, you must have the official :ref:`Aliro Certification Tool <hw_requirements_test_harness>`.

Matter development tools
*************************

If you are developing a door lock with Matter support, you need the :doc:`Matter tools <nrf:protocols/matter/getting_started/tools>`.
