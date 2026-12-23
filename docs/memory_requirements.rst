.. _hw_requirements_memory:

Memory requirements
###################

.. contents::
   :local:
   :depth: 2

This page details the memory requirements for the |REPO_NAME| :ref:`applications <doc_applications>`.

RAM and ROM memory requirements
*******************************

RAM and ROM memory consumption differs depending on the DK and the programmed application.

The following tables list memory requirement values for the |APPS_NAME| built in their default configuration, for both the ``debug`` and ``release`` build types.
Values are provided in kilobytes (KB).
The MCUboot ROM, Factory data, and Settings values correspond to the fixed partition sizes defined for each SoC, while the Application ROM, Total ROM, and Total RAM values are derived from the compiled images.
On the nRF7120 DK, the applications do not use MCUboot, and the Wi-Fi patch ROM value corresponds to the Wi-Fi ROM patches merged into the application image.

.. note::
    The provided values might differ between the |REPO_NAME| releases.
    The Application ROM, Total ROM, and Total RAM depend on the build configuration in use and are different if non-default options are enabled.

.. include:: /include/memory_values_commit.txt

.. tabs::

   .. group-tab:: nRF5340 DK

      The following table lists memory requirements for the applications running on the nRF5340 DK.

      .. list-table:: |mem_values_caption|
         :header-rows: 1

         * - Application
           - MCUboot ROM
           - Application ROM
           - Factory data
           - Settings
           - Total ROM
           - Total RAM (incl. static heap)

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Debug)
           - 32
           - 710
           - 4
           - 32
           - 778
           - 173

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Release)
           - 32
           - 617
           - 4
           - 32
           - 685
           - 167

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Debug)
           - 32
           - 836
           - 4
           - 32
           - 904
           - 224

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Release)
           - 32
           - 765
           - 4
           - 32
           - 833
           - 204

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Debug)
           - 32
           - 376
           - 4
           - 32
           - 444
           - 91

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Release)
           - 32
           - 272
           - 4
           - 32
           - 340
           - 77

   .. group-tab:: nRF54L15 DK

      The following table lists memory requirements for the applications running on the nRF54L15 DK.

      .. list-table:: |mem_values_caption|
         :header-rows: 1

         * - Application
           - MCUboot ROM
           - Application ROM
           - Factory data
           - Settings
           - Total ROM
           - Total RAM (incl. static heap)

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Debug)
           - 52
           - 782
           - 4
           - 40
           - 878
           - 167

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Release)
           - 52
           - 686
           - 4
           - 40
           - 782
           - 162

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Debug)
           - 52
           - 905
           - 4
           - 40
           - 1001
           - 216

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Release)
           - 52
           - 834
           - 4
           - 40
           - 930
           - 197

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Debug)
           - 52
           - 419
           - 4
           - 40
           - 515
           - 94

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Release)
           - 52
           - 314
           - 4
           - 40
           - 410
           - 80

   .. group-tab:: nRF54LM20 DK

      The following table lists memory requirements for the applications running on the nRF54LM20 DK.

      .. list-table:: |mem_values_caption|
         :header-rows: 1

         * - Application
           - MCUboot ROM
           - Application ROM
           - Factory data
           - Settings
           - Total ROM
           - Total RAM (incl. static heap)

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Debug)
           - 52
           - 785
           - 4
           - 48
           - 889
           - 168

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Release)
           - 52
           - 687
           - 4
           - 48
           - 791
           - 162

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Debug)
           - 52
           - 906
           - 4
           - 48
           - 1010
           - 217

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Release)
           - 52
           - 835
           - 4
           - 48
           - 939
           - 197

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Debug)
           - 52
           - 419
           - 4
           - 48
           - 523
           - 95

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Release)
           - 52
           - 315
           - 4
           - 48
           - 419
           - 81

   .. group-tab:: nRF7120 DK

      The following table lists memory requirements for the applications running on the nRF7120 DK.
      For the Matter applications, the Wi-Fi and Thread rows correspond to the Matter over Wi-Fi and Matter over Thread configurations.

      .. list-table:: |mem_values_caption|
         :header-rows: 1

         * - Application
           - Application ROM
           - Factory data
           - Settings
           - Total ROM
           - Total RAM (incl. static heap)

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Wi-Fi, Debug)
           - 940
           - 4
           - 48
           - 992
           - 348

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Wi-Fi, Release)
           - 840
           - 4
           - 48
           - 892
           - 341

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Thread, Debug)
           - 767
           - 4
           - 48
           - 819
           - 164

         * - :ref:`Matter Door Lock <doc_matter_door_lock_application>` (Thread, Release)
           - 674
           - 4
           - 48
           - 726
           - 159

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Wi-Fi, Debug)
           - 981
           - 4
           - 48
           - 1033
           - 392

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Wi-Fi, Release)
           - 916
           - 4
           - 48
           - 968
           - 372

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Thread, Debug)
           - 812
           - 4
           - 48
           - 864
           - 215

         * - :ref:`Matter and Aliro Door Lock <doc_aliro_matter_door_lock_application>` (Thread, Release)
           - 749
           - 4
           - 48
           - 801
           - 196

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Debug)
           - 800
           - 4
           - 48
           - 852
           - 330

         * - :ref:`Aliro Access Control <doc_aliro_access_control_application>` (Release)
           - 741
           - 4
           - 48
           - 793
           - 318
