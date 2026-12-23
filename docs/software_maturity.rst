.. _door_lock_software_maturity:

Software maturity levels
########################

.. contents::
   :local:
   :depth: 2

The |REPO_NAME| supports its applications and features at different levels of software maturity.
The tables on this page list the maturity level for each supported SoC.
For the definitions of the *Supported*, *Experimental*, and *Not supported* (--) levels, see :ref:`Software maturity levels <nrf:software_maturity>` in the |NCS| documentation.

For the development kits and build targets that correspond to each SoC, see :ref:`hw_requirements_development_kit`.
For limitations that affect specific releases, see :ref:`known_issues_and_limitations`.

.. _door_lock_software_maturity_applications:

Application support
*******************

The following table indicates the software maturity levels of the support for each application:

.. list-table:: Application support
   :widths: auto
   :header-rows: 1

   * - Application
     - nRF5340
     - nRF54L15
     - nRF54LM20A
     - nRF54LM20B
     - nRF7120
   * - :ref:`doc_aliro_access_control_application`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`doc_matter_door_lock_application`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`doc_aliro_matter_door_lock_application`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental

.. _door_lock_software_maturity_aliro:

Aliro feature support
*********************

The following table indicates the software maturity levels of the support for each Aliro feature in the |ALIRO_APP_NAME| and the |MATTER_ALIRO_APP_NAME|:

.. list-table:: Aliro feature support
   :widths: auto
   :header-rows: 1

   * - Feature
     - nRF5340
     - nRF54L15
     - nRF54LM20A
     - nRF54LM20B
     - nRF7120
   * - :ref:`Aliro over NFC <nfc_integration>`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`Aliro over Bluetooth LE and UWB <aliro_ble_transport>` [1]_
     - Supported
     - --
     - Supported
     - Supported
     - --
   * - :ref:`Expedited-fast phase <aliro_advanced_features>`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`Step-up phase <aliro_advanced_features>` [2]_
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`Reader certificate <aliro_testing_reader_certificate>`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`Reader Descriptor <aliro_reader_descriptor>`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental

.. [1] Requires an external UWB module and a UWB implementation that you provide.
       The implementation included in the |REPO_NAME| is a stub that does not perform ranging.
       See :ref:`uwb_custom_integration`.
.. [2] The |ALIRO_APP_NAME| does not verify the current time, so it does not enforce the validity period of Access Documents.
       See :ref:`aliro_step_up_time_verification`.

.. _door_lock_software_maturity_matter:

Matter door lock feature support
********************************

The following table indicates the software maturity levels of the support for each Matter door lock feature in the |matter_full_name| and the |MATTER_ALIRO_APP_NAME|.
For the maturity levels of generic Matter features, see :ref:`Matter feature support <ncs-matter:software_maturity_protocol_matter>` in the ncs-matter Add-on documentation.

.. list-table:: Matter door lock feature support
   :widths: auto
   :header-rows: 1

   * - Feature
     - nRF5340
     - nRF54L15
     - nRF54LM20A
     - nRF54LM20B
     - nRF7120
   * - Matter over Thread
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - Matter over Wi-Fi [3]_
     - --
     - --
     - --
     - --
     - Experimental
   * - Matter onboarding with NFC [4]_
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`PIN code credentials and user management <matter_door_lock_application_features>`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`Scheduled timed access <matter_lock_scheduled_timed_access>` [5]_
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`Aliro credential provisioning through Matter <testing_door_lock_provisioning_with_matter>` [6]_
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental

.. [3] Applies to the applications in the |REPO_NAME|.
       The ncs-matter Add-on supports Matter over Wi-Fi on additional SoCs.
.. [4] Available only in the |matter_full_name|.
       The |MATTER_ALIRO_APP_NAME| does not support Matter onboarding with NFC.
.. [5] The applications store the configured schedules, but do not enforce them when the lock is accessed.
.. [6] Available only in the |MATTER_ALIRO_APP_NAME|.

.. _door_lock_software_maturity_dfu_connectivity:

Firmware update and connectivity support
****************************************

The following table indicates the software maturity levels of the support for each firmware update and connectivity feature:

.. list-table:: Firmware update and connectivity support
   :widths: auto
   :header-rows: 1

   * - Feature
     - nRF5340
     - nRF54L15
     - nRF54LM20A
     - nRF54LM20B
     - nRF7120
   * - :ref:`Matter OTA <matter_ota>` [7]_
     - Supported
     - Supported
     - Supported
     - Supported
     - --
   * - :ref:`DFU over Bluetooth LE SMP <door_lock_dfu_smp_service>`
     - Supported
     - Supported
     - Supported
     - Supported
     - --
   * - :ref:`Nordic UART Service <door_lock_nus_service>`
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - :ref:`Wi-Fi station <aliro_wifi>` [8]_
     - --
     - --
     - --
     - --
     - Experimental
   * - :ref:`Door Lock CoAP service <door_lock_coap_service>` [8]_ [9]_
     - --
     - --
     - --
     - --
     - Experimental

.. [7] Available only in the |matter_full_name| and the |MATTER_ALIRO_APP_NAME|.
.. [8] Available only in the |ALIRO_APP_NAME|.
.. [9] Uses plain UDP without authentication or encryption.
       Use it only on a trusted test network.

.. _door_lock_software_maturity_nfc_readers:

NFC reader support
******************

The following table indicates the software maturity levels of the support for each :ref:`NFC reader <hw_requirements_nfc_reader>` used for Aliro over NFC:

.. list-table:: NFC reader support
   :widths: auto
   :header-rows: 1

   * - NFC reader
     - nRF5340
     - nRF54L15
     - nRF54LM20A
     - nRF54LM20B
     - nRF7120
   * - `ST25R300`_ (`X-NUCLEO-NFC12A1`_)
     - Supported
     - Supported
     - Supported
     - Supported
     - Experimental
   * - `ST25R100`_ (`X-NUCLEO-NFC09A1`_) [10]_
     - Supported
     - Supported
     - Supported
     - Supported
     - --

.. [10] Not recommended for new products.
