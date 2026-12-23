.. _release_notes_v1299_preview2_nrf7120:

Release notes for |REPO_NAME| v1.2.99-preview2-nrf7120
######################################################

This preview release is based on the |NCS| v3.5.0-preview6 and the `ncs-matter Add-on`_ v1.0.99-preview2-nrf7120.
It extends the experimental nRF7120 platform support introduced in :ref:`v1.2.99-preview-nrf7120 <release_notes_v1299_preview_nrf7120>` with Matter over Thread.

.. note::

   The nRF7120 DK support is experimental and provided for evaluation purposes only.
   It is not intended for production use.

The following updates were introduced since the v1.2.99-preview-nrf7120 release.

* Added:

  * Experimental support for Matter over Thread on the nRF7120 platform in the :ref:`doc_matter_door_lock_application` and :ref:`doc_aliro_matter_door_lock_application`, enabled with the ``matter-nrf7120-thread`` snippet.
    Matter over Wi-Fi remains the default.

* Updated:

  * Integrated |NCS| v3.5.0-preview6, the `ncs-matter Add-on`_ v1.0.99-preview2-nrf7120, and updated the Aliro stack libraries.
  * Enabled Wi-Fi and Bluetooth LE radio coexistence (``CONFIG_MPSL_CX``) in the Matter over Wi-Fi builds on the nRF7120 platform.

Limitations
***********

The nRF7120 platform support in this preview release has the following limitations:

* nRF7120 platform is not supported for production use.
* MCUboot, Device Firmware Update (DFU), and Matter OTA are not supported.
* The :ref:`door_lock_coap_service` is based on an experimental CoAP library and uses plain UDP without authentication or encryption.

For more information about the Matter-specific limitations, see the `ncs-matter Add-on v1.0.99-preview2-nrf7120 release notes`_.
