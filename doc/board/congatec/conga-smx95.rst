.. SPDX-License-Identifier: GPL-2.0+

congatec conga-SMX95
====================

The conga-SMX95 is a SMARC 2.1 module with the NXP i.MX 95, 4 or 8 GB LPDDR5,
eMMC and a serial NOR boot flash.

.. warning::

   This port builds, but it has never run on a module. It was written from the
   public user's guide, without the schematic. Do not write it to the only boot
   source of a module.

This is an independent port, not a congatec product. The vendor's own sources
are at https://git.congatec.com and need an account from congatec.

What is configured
------------------

============================= ===================== ===========================
Part                          State                 Source
============================= ===================== ===========================
Console, LPUART1, 115200 8N1  configured            user's guide
eMMC on USDHC1, HS400         configured            user's guide
SD card on USDHC2, 3.3 V      configured            user's guide
SD power and card detect pins configured            assumed, as on the NXP board
SPI NOR on FlexSPI1           one data line, 50 MHz user's guide
EEPROM on LPI2C2              configured            user's guide
USB serial download           both controllers      port to be confirmed
Ethernet, two DP83867 PHYs    off                   PHY addresses not public
PCIe, display, camera, audio  off                   not started
============================= ===================== ===========================

The DDR training data and the PMIC settings are not part of U-Boot on i.MX 95.
The OEI firmware trains the memory and the System Manager owns the PMICs. A
bootable image therefore needs an OEI and a System Manager built for this module.
The versions for NXP's evaluation board must not be used in their place, because
they set other memory timings and other supply voltages.

SPL compares BL31 and U-Boot with the hashes in their container and stops when
one of them is damaged. This is no signature check.

U-Boot asks the System Manager for the memory size, so one build covers the 4 GB
and the 8 GB module.

Build
-----

.. code-block:: bash

   $ export CROSS_COMPILE=aarch64-linux-gnu-
   $ make conga_smx95_defconfig
   $ make u-boot.bin spl/u-boot-spl.bin

A plain ``make`` also packs ``flash.bin`` and stops when the firmware files are
missing. The scripts at https://github.com/embedded26/BSP_Conga_SMX-95 build the
Trusted Firmware as well and pack the complete image once those files are there.

First run on a module
---------------------

1. Connect the console of LPUART1 (115200 8N1).
2. Pull FORCE_RECOV# low, connect USB0 and switch the module on.
3. Load the image into memory only, with ``uuu -b spl flash.bin``.
4. Compare the reported memory size with the module.
5. Check ``mmc dev 0``, ``mmc dev 1`` and ``sf probe``.
6. Write to flash only after all steps pass and the original content of the SPI
   flash is saved.
