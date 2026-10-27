/*
 * Copyright (c) 2026 Nordic Semiconductor ASA
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/sys/sys_io.h>
#include <zephyr/sys/util.h>

#if defined(CONFIG_SOC_SERIES_NRF55)
#define NORDIC_PD_SREGS_BASE  0x5010F000UL
#define NORDIC_PD_PDSELECT_OFF 0x780UL
#elif defined(CONFIG_SOC_NRF54L15)
#define NORDIC_PD_SREGS_BASE  0x5010F000UL
#define NORDIC_PD_PDSELECT_OFF 0x780UL
#else
# error "NORDIC_PD_GPIO_MONITOR: define SREGS base/offset for this SoC"
#endif

#define NORDIC_PD_PDSELECT_ADDR (NORDIC_PD_SREGS_BASE + NORDIC_PD_PDSELECT_OFF)
#define PDSELECT_PIN0_MSK  GENMASK(3, 0)
#define PDSELECT_PIN1_MSK  GENMASK(7, 4)
#define PDSELECT_SEL_MAX   0xBUL

static inline uint32_t nordic_pdselect_encode(uint32_t sel1, uint32_t sel2)
{
	__ASSERT_NO_MSG(sel1 <= PDSELECT_SEL_MAX);
	__ASSERT_NO_MSG(sel2 <= PDSELECT_SEL_MAX);
	return FIELD_PREP(PDSELECT_PIN0_MSK, sel1) |
	       FIELD_PREP(PDSELECT_PIN1_MSK, sel2);
}

static inline void nrf_set_pdselect(uint32_t sel1, uint32_t sel2)
{
	sys_write32(nordic_pdselect_encode(sel1, sel2),
		    NORDIC_PD_PDSELECT_ADDR);
}

static int init_debug_pins(void)
{
	nrf_set_pdselect(CONFIG_NORDIC_PD_GPIO_MONITOR_PD_SELECT1,
			 CONFIG_NORDIC_PD_GPIO_MONITOR_PD_SELECT2);

	return 0;
}

/*
 * Function that can be called during run-time to change the power domains
 * routed to the PDSELECT0 (pd_sel1) and PDSELECT1 (pd_sel2) pins.
 * A value of 0 releases the pin to regular GPIO use.
 */
void nordic_set_pd_select(uint8_t pd_sel1, uint8_t pd_sel2)
{
	nrf_set_pdselect(pd_sel1, pd_sel2);
}

SYS_INIT(init_debug_pins, POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEVICE);
