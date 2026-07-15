/*
 * libplatsupport serial driver — Samsung/Exynos UART, Tensor G1 ("gs101")
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Polled TX/RX against the classic S3C/Exynos register map (same layout as
 * the seL4 kernel's exynos4210-uart.c and platform/pixel6pro/uart/samsung_uart.h).
 * The console UART (0x10870000) is a standalone debug channel, already set to
 * 115200 8N1 by the bootloader, so uart_init does not reprogram baud/mode.
 */

#include <string.h>
#include <stdlib.h>
#include <platsupport/serial.h>
#include "../../chardev.h"

/* Register offsets */
#define ULCON       0x00
#define UCON        0x04
#define UFCON       0x08
#define UTRSTAT     0x10
#define UFSTAT      0x18
#define UTXH        0x20
#define URXH        0x24
#define UINTP       0x30
#define UINTM       0x38

/* UTRSTAT bits — valid regardless of FIFO configuration */
#define UTRSTAT_RXBUF_READY   BIT(0)
#define UTRSTAT_TXBUF_EMPTY   BIT(1)

#define REG_PTR(base, off)    ((volatile uint32_t *)((base) + (off)))

int uart_getchar(ps_chardevice_t *d)
{
    int ch = EOF;

    if (*REG_PTR(d->vaddr, UTRSTAT) & UTRSTAT_RXBUF_READY) {
        ch = *REG_PTR(d->vaddr, URXH) & 0xFF;
    }
    return ch;
}

int uart_putchar(ps_chardevice_t *d, int c)
{
    while ((*REG_PTR(d->vaddr, UTRSTAT) & UTRSTAT_TXBUF_EMPTY) == 0);

    *REG_PTR(d->vaddr, UTXH) = c & 0xFF;
    if (c == '\n' && (d->flags & SERIAL_AUTO_CR)) {
        uart_putchar(d, '\r');
    }

    return c;
}

static void uart_handle_irq(ps_chardevice_t *dev)
{
    /* Acknowledge RX/TX interrupt sources (write-1-to-clear on UINTP). */
    *REG_PTR(dev->vaddr, UINTP) = 0xF;
}

int uart_init(const struct dev_defn *defn,
              const ps_io_ops_t *ops,
              ps_chardevice_t *dev)
{
    memset(dev, 0, sizeof(*dev));
    void *vaddr = chardev_map(defn, ops);
    if (vaddr == NULL) {
        return -1;
    }

    dev->id         = defn->id;
    dev->vaddr      = (void *)vaddr;
    dev->read       = &uart_read;
    dev->write      = &uart_write;
    dev->handle_irq = &uart_handle_irq;
    dev->irqs       = defn->irqs;
    dev->ioops      = *ops;
    dev->flags      = SERIAL_AUTO_CR;

    /* Bootloader already configured 115200 8N1; leave ULCON/UCON/UBRDIV as-is.
     * Do NOT touch the USI-v2 wrapper here — that is the bootloader's job. */
    return 0;
}
