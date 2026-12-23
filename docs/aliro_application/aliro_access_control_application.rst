.. _aliro_access_control_application:
.. _aliro_building_and_running:

Application guide
#################

.. contents::
   :local:
   :depth: 2

This page describes hardware requirements, configuration, building, and verification for the |ALIRO_APP_NAME|.
For firmware update procedures, see :ref:`aliro_firmware_update`.
For Test Harness setup and provisioning, see :ref:`aliro_testing`.
For common issues, see :ref:`aliro_troubleshooting`.

Requirements
************

The application supports the following development kits:

.. list-table:: Supported hardware platforms
   :widths: auto
   :header-rows: 1

   * - Hardware platforms
     - PCA
     - Board name
     - Build target
   * - :doc:`nRF54LM20 DK <zephyr:boards/nordic/nrf54lm20dk/doc/index>`
     - PCA10184
     - :doc:`nrf54lm20dk <nrf:app_dev/device_guides/nrf54l/index>`
     - | ``nrf54lm20dk/nrf54lm20b/cpuapp``
       | ``nrf54lm20dk/nrf54lm20a/cpuapp``
   * - :doc:`nRF54L15 DK <zephyr:boards/nordic/nrf54l15dk/doc/index>`
     - PCA10156
     - :doc:`nrf54l15dk <nrf:app_dev/device_guides/nrf54l/index>`
     - ``nrf54l15dk/nrf54l15/cpuapp``
   * - :doc:`nRF5340 DK <zephyr:boards/nordic/nrf5340dk/doc/index>`
     - PCA10095
     - :doc:`nrf5340dk <nrf:app_dev/device_guides/nrf53/index>`
     - ``nrf5340dk/nrf5340/cpuapp``
   * - :doc:`nRF7120 DK <zephyr:boards/nordic/nrf7120dk/doc/index>`
     - PCA10217
     - :doc:`nrf7120dk <nrf:app_dev/device_guides/nrf71/index>`
     - ``nrf7120dk/nrf7120/cpuapp``

.. note::

   The nRF7120 DK support is experimental and provided for evaluation purposes only.
   It is not intended for production use.

You also need an :ref:`NFC reader expansion board <hw_requirements_nfc_reader>` connected to the DK.
For Aliro over Bluetooth LE and UWB, add an :ref:`external UWB module <hw_requirements_uwb_module>` on the :doc:`nRF5340 DK <zephyr:boards/nordic/nrf5340dk/doc/index>` or :doc:`nRF54LM20 DK <zephyr:boards/nordic/nrf54lm20dk/doc/index>`.

See :ref:`hw_requirements` for wiring diagrams, VDDIO configuration on nRF54L-series DKs, and the full hardware setup.

Overview
********

The |ALIRO_APP_NAME| implements an Aliro reader that authenticates User Devices and drives a simulated bolt lock through the Access Manager.

You can exercise the application in the following ways:

* On a single DK using the serial shell and :ref:`aliro_testing_provisioning_cli`.
* With the Aliro Test Harness acting as the User Device (see :ref:`aliro_testing`).

.. _aliro_access_control_application_features:

Application features
====================

The |ALIRO_APP_NAME| supports the following capabilities:

* Aliro over NFC — Default tap-to-unlock transport.
  See :ref:`nfc_integration`.
* Aliro over Bluetooth LE and UWB — Optional hands-free unlock.
  See :ref:`aliro_ble_transport` and :ref:`uwb_integration`.
* CLI provisioning — Provision reader credentials through shell.
  See :ref:`aliro_testing_provisioning_cli`.
* Device Firmware Update over SMP — Field updates over Bluetooth LE (enabled by default).
  Not supported on the nRF7120 DK.
  See :ref:`aliro_firmware_update` and :ref:`door_lock_dfu_smp_service`.
* Nordic UART Service — Optional Bluetooth LE command channel.
  See :ref:`door_lock_nus_service`.
* Advanced Aliro phases — Optional expedited-fast and step-up authentication.
  See :ref:`aliro_advanced_features`.
* Wi-Fi station — Connects to a Wi-Fi network on the nRF7120 DK.
  See :ref:`aliro_wifi`.

This application does not integrate with Matter.
For a Matter-enabled variant, see :ref:`doc_aliro_matter_door_lock_application`.

.. _aliro_building_and_running_config_options:

Configuration
*************

The following Kconfig options are useful when customizing :file:`prj.conf` or build arguments.
They are not required for the default NFC-only build.

.. list-table::
   :header-rows: 1
   :widths: 40 60

   * - Configuration option
     - Description
   * - ``CONFIG_DOOR_LOCK_BLE_UWB``
     - Enables Aliro over Bluetooth LE and UWB.
       When disabled, the application uses NFC-only Aliro transport.
       By default, the in-tree ``stub_impl`` is built as the backend for the UWB facade. 
       Provide a functional UWB implementation as described in :ref:`uwb_custom_integration` to make the Aliro UWB transport operational.
   * - ``CONFIG_DOOR_LOCK_BLE_UWB_MAX_SESSIONS``
     - Available when ``CONFIG_DOOR_LOCK_BLE_UWB`` is enabled.
       Sets the maximum number of concurrent Aliro Bluetooth LE and UWB sessions.
       When changing the session count, set ``CONFIG_BT_MAX_CONN`` to at least that value plus any connections used on the default identity by other services.
   * - ``CONFIG_DOOR_LOCK_DFU_SMP_SERVICE``
     - Enables Device Firmware Update over Bluetooth LE SMP.
       Enabled by default.
   * - ``CONFIG_DOOR_LOCK_WIFI``
     - Enables Wi-Fi station mode with credentials stored using the :ref:`Wi-Fi credentials <zephyr:lib_wifi_credentials>` library.
       Available on boards with a ``zephyr,wifi`` chosen node, and enabled by default on the nRF7120 DK.
       See :ref:`aliro_wifi`.

For Bluetooth LE transport and session-limit details, see :ref:`aliro_ble_transport`.

Debug and release builds
========================

Debug is the default configuration.

In release configuration, the application is built with the following characteristics:

* All logs are disabled.
* Power-management options are enabled.
* Unused peripherals are disabled using the board-specific ``*_release.overlay``.
* The device resets automatically on a fatal error.

The application keeps the UART shell enabled in release builds so you can provision keys through the CLI (see :ref:`Provisioning with CLI <aliro_testing_provisioning_cli>`).

.. list-table:: Aliro Access Control Application build configurations
   :widths: auto
   :header-rows: 1

   * - Configuration
     - File name
     - :makevar:`FILE_SUFFIX`
     - Supported board
     - Description
   * - Debug (default)
     - :file:`prj.conf`
     - No suffix
     - All from `Requirements`_
     - Debug version of the application.

       Enables additional features for verifying the application behavior, such as logs.
   * - Release
     - :file:`prj_release.conf`
     - ``release``
     - All from `Requirements`_
     - Release version of the application.

       Enables only the necessary application functionality to optimize its performance.

To build in release mode:

.. code-block:: bash

   west build -p -b <build_target> applications/aliro-access-control-app -- -DFILE_SUFFIX=release

User interface
**************

The reference application exposes a minimal development kit interface.
Lock actions are driven by Aliro authentication through the Access Manager, not by lock/unlock buttons as in the Matter door lock sample.

Development kit interface
=========================

Button 1:
   Toggles Bluetooth LE advertising for DFU over SMP.
   You can also use the ``dfu_smp on`` and ``dfu_smp off`` shell commands.

LED 2:
   When ``CONFIG_DOOR_LOCK_ALIRO_LOCK_SIM_INDICATOR`` is enabled (default), shows the simulated lock state through the ``lock-sim-indicator`` devicetree alias:

   * On — Bolt is retracted (unlocked).
   * Off — Bolt is extended (locked).

   The LED stays on for the simulated movement time and any configured auto-relock period.
   See :ref:`aliro_lock_sim` for lock simulator timing options.

SEGGER J-Link USB port:
   Used for logs and the UART shell (provisioning commands).

Building and running
********************

.. |sample path| replace:: :file:`ncs-door-lock-and-access-control/applications/aliro-access-control-app`

.. include:: ../include/build_and_run.txt

#. Connect the DK to your computer using the DEBUGGER port and set the **POWER** switch to **ON**.

#. In the :file:`project-workspace` directory, navigate to the :file:`ncs-door-lock-and-access-control` folder.

#. Build the application for your DK and :ref:`NFC reader expansion board <hw_requirements_nfc_reader>`.
   Find ``<build_target>`` for your DK in the table in `Requirements`_ or in :ref:`hw_requirements_development_kit`.

   .. list-table::
      :header-rows: 1

      * - NFC reader expansion board
        - Extra CMake argument
        - Notes
      * - `X-NUCLEO-NFC12A1`_
        - —
        - Recommended for new designs.
      * - `X-NUCLEO-NFC09A1`_
        - ``-DCONFIG_ST25R200_DRV=y``
        - Supported, but not recommended for new products.

   Example for the nRF5340 DK with `X-NUCLEO-NFC12A1`_:

   .. code-block:: bash

      west build -p -b nrf5340dk/nrf5340/cpuapp applications/aliro-access-control-app

   Example for the nRF54L15 DK with `X-NUCLEO-NFC09A1`_:

   .. code-block:: bash

      west build -p -b nrf54l15dk/nrf54l15/cpuapp applications/aliro-access-control-app -- -DCONFIG_ST25R200_DRV=y

#. Flash the firmware:

   .. code-block:: bash

      west flash

#. Verify that the application runs (see :ref:`aliro_building_and_running_verify`).

Build variants
==============

The default quick-start build is Aliro over NFC only with SMP DFU enabled.
Use the following variants when you need Bluetooth LE with UWB, optional Bluetooth LE services, or release optimizations.

Replace ``<build_target>`` with your DK target from :ref:`hw_requirements_development_kit`.
For UWB hardware setup, see :ref:`hw_requirements_uwb_module` and :ref:`uwb_integration`.

.. list-table::
   :header-rows: 1
   :widths: 28 72

   * - Variant
     - Example build command
   * - Aliro standalone (NFC only)
     - ``west build -p -b <build_target> applications/aliro-access-control-app``
   * - Aliro over Bluetooth LE and UWB
     - ``west build -p -b <build_target> applications/aliro-access-control-app -- -DCONFIG_DOOR_LOCK_BLE_UWB=y``
       Builds the in-tree UWB stub by default.
       Provide a UWB backend as described in :ref:`uwb_custom_integration`.
   * - Nordic UART Service (NUS)
     - ``west build -p -b <build_target> applications/aliro-access-control-app -- -Daliro-access-control-app_SNIPPET=bt_nus``
       See :ref:`door_lock_nus_service`.
   * - Combined snippets
     - Separate snippet names with semicolons, for example, ``-Daliro-access-control-app_SNIPPET='bt_nus'``.
   * - Disable SMP DFU
     - ``west build -p -b <build_target> applications/aliro-access-control-app -- -DCONFIG_DOOR_LOCK_DFU_SMP_SERVICE=n``
   * - Release build
     - ``west build -p -b <build_target> applications/aliro-access-control-app -- -DFILE_SUFFIX=release``
       Combine with snippets when needed.

The ``CONFIG_DOOR_LOCK_BLE_UWB`` Kconfig option enables the Bluetooth LE and Aliro UWB transport.
By default, ``DOOR_LOCK_ALIRO_UWB_IMPL`` selects the in-tree ``stub_impl`` implementation, in which all methods return ``-ENOSYS``.
This lets the application build and run without ranging support.
To get working ranging, plug in a UWB implementation as described in :ref:`uwb_custom_integration`.

.. _aliro_building_and_running_verify:

Flash and verify
================

After building, flash the firmware:

.. code-block:: bash

   west flash

Verify that the application runs correctly:

.. tabs::

   .. tab:: Debug configuration

      Connect to the DK with a terminal emulator that supports VT100/ANSI escape characters.
      The `Serial Terminal app`_ is recommended.
      See :doc:`Testing and optimization <nrf:test_and_optimize>` in the |NCS| documentation for serial settings.

      .. note::
         |app_hwfc_enabled|

      Press **RESET** on the DK.
      You should see the Zephyr boot banner and a line similar to:

      .. code-block:: console

         Starting nRF Door Lock and Access Control Application

      With the default in-tree stub, UWB reports as not implemented and the application continues without ranging.

   .. tab:: Release configuration

      Boot logs are reduced compared with debug builds.
      Connect to the serial console and verify that the ``dl`` shell command is available (see :ref:`Provisioning with CLI <aliro_testing_provisioning_cli>`).

.. _aliro_wifi:

Wi-Fi station
*************

On the nRF7120 DK, the application runs as a Wi-Fi station.
The ``CONFIG_DOOR_LOCK_WIFI`` Kconfig option is enabled by default for the ``nrf7120dk/nrf7120/cpuapp`` build target, so no extra build arguments are needed:

.. code-block:: bash

   west build -p -b nrf7120dk/nrf7120/cpuapp applications/aliro-access-control-app

The application stores network credentials using the :ref:`Wi-Fi credentials <zephyr:lib_wifi_credentials>` library, and the connection manager connects to a stored network when the Wi-Fi interface comes up.
The credentials persist across reboots, so you need to provision them only once.

Provisioning Wi-Fi credentials
==============================

Provision the credentials through the UART shell using the ``wifi cred`` commands:

#. Add the network credentials:

   .. code-block:: console

      uart:~$ wifi cred add -s "<SSID>" -k 1 -p "<passphrase>"

   The ``-k`` argument selects the key management type, for example, ``0`` for an open network, ``1`` for WPA2-PSK, or ``5`` for WPA3 SAE.
   For an open network, omit the ``-p`` argument.
   Run ``wifi cred add -h`` to list all options.

#. Connect to the stored network:

   .. code-block:: console

      uart:~$ wifi cred auto_connect

   .. note::
      After a reboot, the device connects to the stored network automatically.
      To disable this behavior, set the ``CONFIG_L2_WIFI_CONNECTIVITY_AUTO_CONNECT`` Kconfig option to ``n``, for example, by adding ``-DCONFIG_L2_WIFI_CONNECTIVITY_AUTO_CONNECT=n`` to the build command.
      You can then connect manually using the ``wifi cred auto_connect`` command.

#. Verify the connection:

   .. code-block:: console

      uart:~$ wifi status

   In debug builds, the logs also show the connection state and the IPv4 address obtained from DHCP.

To manage the stored credentials, use the following commands:

* ``wifi cred list`` — Lists the stored networks.
* ``wifi cred delete "<SSID>"`` — Removes the network from storage.

For more Wi-Fi shell commands, see :ref:`zephyr:wifi_mgmt`.

Dependencies
************

This application uses the following |REPO_NAME| and |NCS| components:

* Aliro stack (binary library in :file:`lib/aliro`)
* :ref:`aliro_access_manager`
* :ref:`aliro_lock_sim`
* :ref:`nfc_integration` — NFC transport and RFAL driver
* PSA Crypto

The application uses :doc:`MCUboot <mcuboot:wrapper>` for image management.

The application depends on the following Zephyr facilities:

* :doc:`Logging <zephyr:services/logging/index>`
* :doc:`Kernel Services <zephyr:kernel/services/index>`
* Bluetooth host stack (when Bluetooth LE features or UWB transport are enabled)
* Networking stack and Wi-Fi management (when ``CONFIG_DOOR_LOCK_WIFI`` is enabled)
