// SPDX-License-Identifier: GPL-2.0+
/*
 * congatec conga-SMX95, first stage loader
 */

#include <hang.h>
#include <init.h>
#include <log.h>
#include <spl.h>
#include <asm/global_data.h>
#include <asm/sections.h>
#include <asm/arch/clock.h>
#include <asm/arch/mu.h>
#include <asm/arch/sys_proto.h>
#include <asm/mach-imx/boot_mode.h>
#include <asm/mach-imx/ele_api.h>

DECLARE_GLOBAL_DATA_PTR;

int spl_board_boot_device(enum boot_device boot_dev_spl)
{
	switch (boot_dev_spl) {
	case SD1_BOOT:
	case MMC1_BOOT:
		return BOOT_DEVICE_MMC1;
	case SD2_BOOT:
	case MMC2_BOOT:
		return BOOT_DEVICE_MMC2;
	case USB_BOOT:
	case USB2_BOOT:
		return BOOT_DEVICE_BOARD;
	case QSPI_BOOT:
		return BOOT_DEVICE_SPI;
	default:
		return BOOT_DEVICE_NONE;
	}
}

void spl_board_init(void)
{
	int ret;

	ret = ele_start_rng();
	if (ret)
		printf("Cannot start the random number generator: %d\n", ret);

	if (spl_boot_device() == BOOT_DEVICE_BOARD) {
		ret = power_on_hsio();
		if (ret)
			printf("Cannot power up USB: %d\n", ret);
	}
}

void board_init_f(ulong dummy)
{
	int ret;

	memset(__bss_start, 0, __bss_end - __bss_start);

	if (IS_ENABLED(CONFIG_SPL_RECOVER_DATA_SECTION))
		spl_save_restore_data();

	timer_init();
	arch_cpu_init();

	/* The device model must be up before the first SCMI call. */
	spl_early_init();

	/* Clocks and pins come from the System Manager, reached through the MU. */
	ret = imx9_probe_mu();
	if (ret)
		hang();

	preloader_console_init();

	debug("SOC: 0x%x\n", gd->arch.soc_rev);
	debug("LC: 0x%x\n", gd->arch.lifecycle);

	get_reset_reason(true, false);
	disable_smmuv3();

	board_init_r(NULL, 0);
}
