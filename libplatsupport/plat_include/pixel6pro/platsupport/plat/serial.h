/*
 * libplatsupport serial defs — Google Pixel 6 Pro (Tensor G1 / gs101)
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Samsung/Exynos debug UART (serial_0 / ttySAC0). Base verified from AOSP
 * gs101.dtsi uart@10870000.
 */
#pragma once

#define UART0_PADDR  0x10A00000

/*
 * UART RX interrupt: the gs101 DT uses the symbolic macro IRQ_USI0_UART_PERIC0,
 * whose numeric SPI is not in the public DTS. UNVERIFIED placeholder below —
 * needed only for interrupt-driven RX (interactive console), not for the
 * polled TX/RX used at bring-up. Resolve before enabling the IRQ path.
 */
#define UART0_IRQ    463  /* TODO: UNVERIFIED — resolve IRQ_USI0_UART_PERIC0 */

enum chardev_id {
    PL001_UART0,          /* name kept for chardev.c UART_DEFN macro reuse */
    /* Aliases */
    PS_SERIAL0 = PL001_UART0,
    /* defaults */
    PS_SERIAL_DEFAULT = PL001_UART0
};

#define DEFAULT_SERIAL_PADDR        UART0_PADDR
#define DEFAULT_SERIAL_INTERRUPT    UART0_IRQ
