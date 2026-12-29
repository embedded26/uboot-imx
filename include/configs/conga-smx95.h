/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * congatec conga-SMX95
 */

#ifndef __CONGA_SMX95_H
#define __CONGA_SMX95_H

#include <linux/sizes.h>
#include <asm/arch/imx-regs.h>

#define CFG_SYS_INIT_RAM_ADDR		0x90000000
#define CFG_SYS_INIT_RAM_SIZE		SZ_2M

/*
 * The first 256 MB of DDR belong to firmware. The real size is read from the
 * System Manager. The values here describe the 4 GB module, the smallest one,
 * and are used only when that call fails.
 */
#define CFG_SYS_SDRAM_BASE		0x90000000
#define PHYS_SDRAM			0x90000000
#define PHYS_SDRAM_SIZE			(SZ_2G - SZ_256M)
#define PHYS_SDRAM_2_SIZE		SZ_2G

#define CFG_SYS_SECURE_SDRAM_BASE	0x8A000000
#define CFG_SYS_SECURE_SDRAM_SIZE	SZ_64M

#define WDOG_BASE_ADDR			WDG3_BASE_ADDR

#endif
