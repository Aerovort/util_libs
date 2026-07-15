/*
 * Character device table — Pixel 6 Pro (Tensor G1 / gs101)
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Single debug UART (serial_0 @ 0x10870000). Mirrors the qemu-arm-virt
 * chardev table structure; init_fn is the Samsung uart_init in serial.c.
 */

#include "../../chardev.h"
#include "../../common.h"
#include <utils/util.h>

static const int uart0_irqs[] = {UART0_IRQ, -1};

#define UART_DEFN(devid) {          \
    .id      = PL001_UART##devid,   \
    .paddr   = UART##devid##_PADDR, \
    .size    = BIT(12),             \
    .irqs    = uart##devid##_irqs,  \
    .init_fn = &uart_init           \
}

static const struct dev_defn dev_defn[] = {
    UART_DEFN(0),
};

struct ps_chardevice *ps_cdev_init(enum chardev_id id, const ps_io_ops_t *o, struct ps_chardevice *d)
{
    unsigned int i;
    for (i = 0; i < ARRAY_SIZE(dev_defn); i++) {
        if (dev_defn[i].id == id) {
            return (dev_defn[i].init_fn(dev_defn + i, o, d)) ? NULL : d;
        }
    }
    return NULL;
}
