/*
 * libplatsupport clock defs — Pixel 6 Pro (Tensor G1 / gs101)
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Minimal stub: the bootloader has already configured clocks (incl. the
 * 115200 UART and the 24.576 MHz arch timer). No user-level clock control
 * is ported yet — the CMU/USI clock tree is a separate effort.
 */
#pragma once

enum clk_id {
    CLK_MASTER,
    /* ----- */
    NCLOCKS,
    /* Custom clock */
    CLK_CUSTOM,
};

enum clock_gate {
    NCLKGATES
};
