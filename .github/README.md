# U-Boot for the congatec conga-SMX95

[![conga-SMX95](https://github.com/embedded26/uboot-imx/actions/workflows/conga-smx95.yml/badge.svg?branch=conga-smx95-v2026.04)](https://github.com/embedded26/uboot-imx/actions/workflows/conga-smx95.yml)

NXP's U-Boot (`lf-6.18.54-2.2.0`, based on U-Boot 2026.04) with one added board: the congatec conga-SMX95, a SMARC 2.1 module with the NXP i.MX 95.

> [!WARNING]
> The board configuration builds and is checked on every push. It has **never run on a module**. It needs DDR and power management firmware for this module, which only congatec has.

## What this branch adds

| File | Purpose |
|---|---|
| [`arch/arm/dts/imx95-conga-smx95.dts`](../arch/arm/dts/imx95-conga-smx95.dts) | Device tree, written from congatec's user's guide |
| [`arch/arm/dts/imx95-conga-smx95-u-boot.dtsi`](../arch/arm/dts/imx95-conga-smx95-u-boot.dtsi) | Parts that only U-Boot needs |
| [`board/congatec/conga-smx95/`](../board/congatec/conga-smx95) | Board code for SPL and U-Boot |
| [`configs/conga_smx95_defconfig`](../configs/conga_smx95_defconfig) | Configuration |
| [`doc/board/congatec/conga-smx95.rst`](../doc/board/congatec/conga-smx95.rst) | Status per part, build and first run |
| [`.github/`](.) | This page, the build check and the script it uses |

Everything else is NXP's code, unchanged. The other branches are copies of NXP's branches.

## Build

```
sudo apt install gcc-aarch64-linux-gnu bison flex libssl-dev libgnutls28-dev bc
export CROSS_COMPILE=aarch64-linux-gnu-
make conga_smx95_defconfig
make u-boot.bin spl/u-boot-spl.bin
```

To build the Trusted Firmware and pack a complete image, use [BSP_Conga_SMX-95](https://github.com/embedded26/BSP_Conga_SMX-95).

## Security

Report problems in the conga-SMX95 files privately through the contact on [my profile](https://github.com/embedded26). Problems in U-Boot itself belong with the [U-Boot project](https://docs.u-boot.org/en/latest/), problems in NXP's changes with [NXP](https://github.com/nxp-imx/uboot-imx).

## Licence

Same as U-Boot, GPL-2.0+. See [`Licenses/`](../Licenses).
