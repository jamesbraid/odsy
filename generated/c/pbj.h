/* generated from devices/pbj/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 07475fa6f6cbfa15836beb214bd9cb71903205a2ea81911e0f0feb3ffec18db0 */
/* VPro (Odyssey) PB&J display back end (publish-safe subset) */
#ifndef PBJ_GEN_H
#define PBJ_GEN_H

#include <stdint.h>


/*
 * Host-interface control of the display chip. The timing load puts the
 * first clock-select field of the timing load in bits 14:12 and the second
 * in bits 17:15 of the word read back from this register, then writes it
 * twice: with bit 18 clear before the clock is programmed and with bit 18
 * set after a 100 ms wait. Start-up first writes 0x0006d3e0 (both selects
 * 5, bit 18 set, low bits 0x3e0); that is a driver-written start value,
 * not a reset value. The format compiler names the two fields the DDC
 * speed (bits 14:12) and the I2C speed (bits 17:15); the code-to-divider
 * table is in [i2c-controller.md](i2c-controller.md).
 */
/* hif_ctl: rw32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_HIF_CTL_OFFSET                           0x2700u /* established */
#define PBJ_HIF_CTL_CLOCK_RUN_SHIFT                  18 /* established */
#define PBJ_HIF_CTL_CLOCK_RUN_MASK                   0x1u
#define PBJ_HIF_CTL_CLOCK_RUN_INPLACE (PBJ_HIF_CTL_CLOCK_RUN_MASK << PBJ_HIF_CTL_CLOCK_RUN_SHIFT)
#define PBJ_HIF_CTL_CLOCK_SEL_B_SHIFT                15 /* established */
#define PBJ_HIF_CTL_CLOCK_SEL_B_MASK                 0x7u
#define PBJ_HIF_CTL_CLOCK_SEL_B_INPLACE (PBJ_HIF_CTL_CLOCK_SEL_B_MASK << PBJ_HIF_CTL_CLOCK_SEL_B_SHIFT)
#define PBJ_HIF_CTL_CLOCK_SEL_A_SHIFT                12 /* established */
#define PBJ_HIF_CTL_CLOCK_SEL_A_MASK                 0x7u
#define PBJ_HIF_CTL_CLOCK_SEL_A_INPLACE (PBJ_HIF_CTL_CLOCK_SEL_A_MASK << PBJ_HIF_CTL_CLOCK_SEL_A_SHIFT)
#define PBJ_HIF_CTL_LOW_BITS_SHIFT                   0 /* unknown */
#define PBJ_HIF_CTL_LOW_BITS_MASK                    0xfffu
#define PBJ_HIF_CTL_LOW_BITS_INPLACE (PBJ_HIF_CTL_LOW_BITS_MASK << PBJ_HIF_CTL_LOW_BITS_SHIFT)

/*
 * Identification word. Bits 2:0 are the chip version the board information
 * block reports. Bit 10 is tested at start-up: when it is clear, the
 * driver probes the option port on the second I2C controller for a dual-
 * channel display option, so a set bit 10 is read as "no option card"
 * (inferred).
 */
/* id: r32, space pbj_regs, reset unknown; odsy binary analysis of the shipped
 * display driver */
#define PBJ_ID_OFFSET                                0x2701u /* established */
#define PBJ_ID_NO_OPTION_SHIFT                       10 /* inferred */
#define PBJ_ID_NO_OPTION_MASK                        0x1u
#define PBJ_ID_NO_OPTION_INPLACE (PBJ_ID_NO_OPTION_MASK << PBJ_ID_NO_OPTION_SHIFT)
#define PBJ_ID_VERSION_SHIFT                         0 /* established */
#define PBJ_ID_VERSION_MASK                          0x7u
#define PBJ_ID_VERSION_INPLACE (PBJ_ID_VERSION_MASK << PBJ_ID_VERSION_SHIFT)

/*
 * Two-wire master control, option port (port 1; the first of the port's two
 * registers, the second is the status word). The driver keeps a shadow
 * word, changes bits in it and writes the whole word to the display FIFO
 * as a type-3 header for this register plus the shadow; it reads the register
 * back through the read window (first word of the slot, not the second) only
 * to refresh the shadow before a transfer. A transfer is a write of
 * this word with bit 9 set, plus the data byte in bits 7:0, bit 12 for
 * a byte sent as master, bit 8 for a start condition, bit 11 for a stop
 * condition. The clock rate is not here: the timing load puts a three-bit
 * divider code in each of two clock-select fields of `hif_ctl`; which
 * field clocks which port is not shown by the driver. Sequence:
 * [i2c-controller.md](i2c-controller.md).
 */
/* i2c_opt_ctl: rw32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_I2C_OPT_CTL_OFFSET                       0x2740u /* established */
#define PBJ_I2C_OPT_CTL_SLAVE_ADDR_SHIFT             18 /* inferred */
#define PBJ_I2C_OPT_CTL_SLAVE_ADDR_MASK              0x7fu
#define PBJ_I2C_OPT_CTL_SLAVE_ADDR_INPLACE (PBJ_I2C_OPT_CTL_SLAVE_ADDR_MASK << PBJ_I2C_OPT_CTL_SLAVE_ADDR_SHIFT)
#define PBJ_I2C_OPT_CTL_SLAVE_EN_SHIFT               17 /* established */
#define PBJ_I2C_OPT_CTL_SLAVE_EN_MASK                0x1u
#define PBJ_I2C_OPT_CTL_SLAVE_EN_INPLACE (PBJ_I2C_OPT_CTL_SLAVE_EN_MASK << PBJ_I2C_OPT_CTL_SLAVE_EN_SHIFT)
#define PBJ_I2C_OPT_CTL_FORCE_IDLE_SHIFT             14 /* established */
#define PBJ_I2C_OPT_CTL_FORCE_IDLE_MASK              0x1u
#define PBJ_I2C_OPT_CTL_FORCE_IDLE_INPLACE (PBJ_I2C_OPT_CTL_FORCE_IDLE_MASK << PBJ_I2C_OPT_CTL_FORCE_IDLE_SHIFT)
#define PBJ_I2C_OPT_CTL_FORCE_STOP_SHIFT             13 /* established */
#define PBJ_I2C_OPT_CTL_FORCE_STOP_MASK              0x1u
#define PBJ_I2C_OPT_CTL_FORCE_STOP_INPLACE (PBJ_I2C_OPT_CTL_FORCE_STOP_MASK << PBJ_I2C_OPT_CTL_FORCE_STOP_SHIFT)
#define PBJ_I2C_OPT_CTL_SEND_SHIFT                   12 /* established */
#define PBJ_I2C_OPT_CTL_SEND_MASK                    0x1u
#define PBJ_I2C_OPT_CTL_SEND_INPLACE (PBJ_I2C_OPT_CTL_SEND_MASK << PBJ_I2C_OPT_CTL_SEND_SHIFT)
#define PBJ_I2C_OPT_CTL_STOP_SHIFT                   11 /* established */
#define PBJ_I2C_OPT_CTL_STOP_MASK                    0x1u
#define PBJ_I2C_OPT_CTL_STOP_INPLACE (PBJ_I2C_OPT_CTL_STOP_MASK << PBJ_I2C_OPT_CTL_STOP_SHIFT)
#define PBJ_I2C_OPT_CTL_NACK_SHIFT                   10 /* established */
#define PBJ_I2C_OPT_CTL_NACK_MASK                    0x1u
#define PBJ_I2C_OPT_CTL_NACK_INPLACE (PBJ_I2C_OPT_CTL_NACK_MASK << PBJ_I2C_OPT_CTL_NACK_SHIFT)
#define PBJ_I2C_OPT_CTL_XFER_SHIFT                   9 /* established */
#define PBJ_I2C_OPT_CTL_XFER_MASK                    0x1u
#define PBJ_I2C_OPT_CTL_XFER_INPLACE (PBJ_I2C_OPT_CTL_XFER_MASK << PBJ_I2C_OPT_CTL_XFER_SHIFT)
#define PBJ_I2C_OPT_CTL_START_SHIFT                  8 /* established */
#define PBJ_I2C_OPT_CTL_START_MASK                   0x1u
#define PBJ_I2C_OPT_CTL_START_INPLACE (PBJ_I2C_OPT_CTL_START_MASK << PBJ_I2C_OPT_CTL_START_SHIFT)
#define PBJ_I2C_OPT_CTL_DATA_SHIFT                   0 /* established */
#define PBJ_I2C_OPT_CTL_DATA_MASK                    0xffu
#define PBJ_I2C_OPT_CTL_DATA_INPLACE (PBJ_I2C_OPT_CTL_DATA_MASK << PBJ_I2C_OPT_CTL_DATA_SHIFT)

/*
 * Two-wire master status, option port. Read only through the window; the
 * driver copies it into a shadow word and tests bits of the shadow. Bit 9
 * (transfer done) is polled after every byte, bit 8 holds the acknowledge
 * bit of the last byte sent (set: not acknowledged), bit 22 is the bus
 * busy flag and bits 13:10 are a state field that reads 0 or 10 when the
 * controller is idle. Low byte: the byte last received. Sequence:
 * [i2c-controller.md](i2c-controller.md).
 */
/* i2c_opt_data: r32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_I2C_OPT_DATA_OFFSET                      0x2741u /* established */
#define PBJ_I2C_OPT_DATA_NEXT_SLAVE_SHIFT            28 /* established */
#define PBJ_I2C_OPT_DATA_NEXT_SLAVE_MASK             0xfu
#define PBJ_I2C_OPT_DATA_NEXT_SLAVE_INPLACE (PBJ_I2C_OPT_DATA_NEXT_SLAVE_MASK << PBJ_I2C_OPT_DATA_NEXT_SLAVE_SHIFT)
#define PBJ_I2C_OPT_DATA_CUR_SLAVE_SHIFT             24 /* established */
#define PBJ_I2C_OPT_DATA_CUR_SLAVE_MASK              0xfu
#define PBJ_I2C_OPT_DATA_CUR_SLAVE_INPLACE (PBJ_I2C_OPT_DATA_CUR_SLAVE_MASK << PBJ_I2C_OPT_DATA_CUR_SLAVE_SHIFT)
#define PBJ_I2C_OPT_DATA_ABNORMAL_STOP_SHIFT         23 /* established */
#define PBJ_I2C_OPT_DATA_ABNORMAL_STOP_MASK          0x1u
#define PBJ_I2C_OPT_DATA_ABNORMAL_STOP_INPLACE (PBJ_I2C_OPT_DATA_ABNORMAL_STOP_MASK << PBJ_I2C_OPT_DATA_ABNORMAL_STOP_SHIFT)
#define PBJ_I2C_OPT_DATA_BUSY_SHIFT                  22 /* established */
#define PBJ_I2C_OPT_DATA_BUSY_MASK                   0x1u
#define PBJ_I2C_OPT_DATA_BUSY_INPLACE (PBJ_I2C_OPT_DATA_BUSY_MASK << PBJ_I2C_OPT_DATA_BUSY_SHIFT)
#define PBJ_I2C_OPT_DATA_ERR_21_SHIFT                21 /* established */
#define PBJ_I2C_OPT_DATA_ERR_21_MASK                 0x1u
#define PBJ_I2C_OPT_DATA_ERR_21_INPLACE (PBJ_I2C_OPT_DATA_ERR_21_MASK << PBJ_I2C_OPT_DATA_ERR_21_SHIFT)
#define PBJ_I2C_OPT_DATA_ERR_20_SHIFT                20 /* established */
#define PBJ_I2C_OPT_DATA_ERR_20_MASK                 0x1u
#define PBJ_I2C_OPT_DATA_ERR_20_INPLACE (PBJ_I2C_OPT_DATA_ERR_20_MASK << PBJ_I2C_OPT_DATA_ERR_20_SHIFT)
#define PBJ_I2C_OPT_DATA_SCL_IN_SHIFT                19 /* established */
#define PBJ_I2C_OPT_DATA_SCL_IN_MASK                 0x1u
#define PBJ_I2C_OPT_DATA_SCL_IN_INPLACE (PBJ_I2C_OPT_DATA_SCL_IN_MASK << PBJ_I2C_OPT_DATA_SCL_IN_SHIFT)
#define PBJ_I2C_OPT_DATA_SDA_IN_SHIFT                18 /* established */
#define PBJ_I2C_OPT_DATA_SDA_IN_MASK                 0x1u
#define PBJ_I2C_OPT_DATA_SDA_IN_INPLACE (PBJ_I2C_OPT_DATA_SDA_IN_MASK << PBJ_I2C_OPT_DATA_SDA_IN_SHIFT)
#define PBJ_I2C_OPT_DATA_NEXT_STATE_SHIFT            14 /* established */
#define PBJ_I2C_OPT_DATA_NEXT_STATE_MASK             0xfu
#define PBJ_I2C_OPT_DATA_NEXT_STATE_INPLACE (PBJ_I2C_OPT_DATA_NEXT_STATE_MASK << PBJ_I2C_OPT_DATA_NEXT_STATE_SHIFT)
#define PBJ_I2C_OPT_DATA_STATE_SHIFT                 10 /* established */
#define PBJ_I2C_OPT_DATA_STATE_MASK                  0xfu
#define PBJ_I2C_OPT_DATA_STATE_INPLACE (PBJ_I2C_OPT_DATA_STATE_MASK << PBJ_I2C_OPT_DATA_STATE_SHIFT)
#define PBJ_I2C_OPT_DATA_DONE_SHIFT                  9 /* established */
#define PBJ_I2C_OPT_DATA_DONE_MASK                   0x1u
#define PBJ_I2C_OPT_DATA_DONE_INPLACE (PBJ_I2C_OPT_DATA_DONE_MASK << PBJ_I2C_OPT_DATA_DONE_SHIFT)
#define PBJ_I2C_OPT_DATA_NACK_SHIFT                  8 /* established */
#define PBJ_I2C_OPT_DATA_NACK_MASK                   0x1u
#define PBJ_I2C_OPT_DATA_NACK_INPLACE (PBJ_I2C_OPT_DATA_NACK_MASK << PBJ_I2C_OPT_DATA_NACK_SHIFT)
#define PBJ_I2C_OPT_DATA_RX_DATA_SHIFT               0 /* established */
#define PBJ_I2C_OPT_DATA_RX_DATA_MASK                0xffu
#define PBJ_I2C_OPT_DATA_RX_DATA_INPLACE (PBJ_I2C_OPT_DATA_RX_DATA_MASK << PBJ_I2C_OPT_DATA_RX_DATA_SHIFT)

/*
 * Two-wire master control, main port (port 0; the first of the port's two
 * registers, the second is the status word). The driver keeps a shadow
 * word, changes bits in it and writes the whole word to the display FIFO
 * as a type-3 header for this register plus the shadow; it reads the register
 * back through the read window (first word of the slot, not the second) only
 * to refresh the shadow before a transfer. A transfer is a write of
 * this word with bit 9 set, plus the data byte in bits 7:0, bit 12 for
 * a byte sent as master, bit 8 for a start condition, bit 11 for a stop
 * condition. The clock rate is not here: the timing load puts a three-bit
 * divider code in each of two clock-select fields of `hif_ctl`; which
 * field clocks which port is not shown by the driver. Sequence:
 * [i2c-controller.md](i2c-controller.md).
 */
/* i2c_main_ctl: rw32, space pbj_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define PBJ_I2C_MAIN_CTL_OFFSET                      0x2780u /* established */
#define PBJ_I2C_MAIN_CTL_SLAVE_ADDR_SHIFT            18 /* inferred */
#define PBJ_I2C_MAIN_CTL_SLAVE_ADDR_MASK             0x7fu
#define PBJ_I2C_MAIN_CTL_SLAVE_ADDR_INPLACE (PBJ_I2C_MAIN_CTL_SLAVE_ADDR_MASK << PBJ_I2C_MAIN_CTL_SLAVE_ADDR_SHIFT)
#define PBJ_I2C_MAIN_CTL_SLAVE_EN_SHIFT              17 /* established */
#define PBJ_I2C_MAIN_CTL_SLAVE_EN_MASK               0x1u
#define PBJ_I2C_MAIN_CTL_SLAVE_EN_INPLACE (PBJ_I2C_MAIN_CTL_SLAVE_EN_MASK << PBJ_I2C_MAIN_CTL_SLAVE_EN_SHIFT)
#define PBJ_I2C_MAIN_CTL_FORCE_IDLE_SHIFT            14 /* established */
#define PBJ_I2C_MAIN_CTL_FORCE_IDLE_MASK             0x1u
#define PBJ_I2C_MAIN_CTL_FORCE_IDLE_INPLACE (PBJ_I2C_MAIN_CTL_FORCE_IDLE_MASK << PBJ_I2C_MAIN_CTL_FORCE_IDLE_SHIFT)
#define PBJ_I2C_MAIN_CTL_FORCE_STOP_SHIFT            13 /* established */
#define PBJ_I2C_MAIN_CTL_FORCE_STOP_MASK             0x1u
#define PBJ_I2C_MAIN_CTL_FORCE_STOP_INPLACE (PBJ_I2C_MAIN_CTL_FORCE_STOP_MASK << PBJ_I2C_MAIN_CTL_FORCE_STOP_SHIFT)
#define PBJ_I2C_MAIN_CTL_SEND_SHIFT                  12 /* established */
#define PBJ_I2C_MAIN_CTL_SEND_MASK                   0x1u
#define PBJ_I2C_MAIN_CTL_SEND_INPLACE (PBJ_I2C_MAIN_CTL_SEND_MASK << PBJ_I2C_MAIN_CTL_SEND_SHIFT)
#define PBJ_I2C_MAIN_CTL_STOP_SHIFT                  11 /* established */
#define PBJ_I2C_MAIN_CTL_STOP_MASK                   0x1u
#define PBJ_I2C_MAIN_CTL_STOP_INPLACE (PBJ_I2C_MAIN_CTL_STOP_MASK << PBJ_I2C_MAIN_CTL_STOP_SHIFT)
#define PBJ_I2C_MAIN_CTL_NACK_SHIFT                  10 /* established */
#define PBJ_I2C_MAIN_CTL_NACK_MASK                   0x1u
#define PBJ_I2C_MAIN_CTL_NACK_INPLACE (PBJ_I2C_MAIN_CTL_NACK_MASK << PBJ_I2C_MAIN_CTL_NACK_SHIFT)
#define PBJ_I2C_MAIN_CTL_XFER_SHIFT                  9 /* established */
#define PBJ_I2C_MAIN_CTL_XFER_MASK                   0x1u
#define PBJ_I2C_MAIN_CTL_XFER_INPLACE (PBJ_I2C_MAIN_CTL_XFER_MASK << PBJ_I2C_MAIN_CTL_XFER_SHIFT)
#define PBJ_I2C_MAIN_CTL_START_SHIFT                 8 /* established */
#define PBJ_I2C_MAIN_CTL_START_MASK                  0x1u
#define PBJ_I2C_MAIN_CTL_START_INPLACE (PBJ_I2C_MAIN_CTL_START_MASK << PBJ_I2C_MAIN_CTL_START_SHIFT)
#define PBJ_I2C_MAIN_CTL_DATA_SHIFT                  0 /* established */
#define PBJ_I2C_MAIN_CTL_DATA_MASK                   0xffu
#define PBJ_I2C_MAIN_CTL_DATA_INPLACE (PBJ_I2C_MAIN_CTL_DATA_MASK << PBJ_I2C_MAIN_CTL_DATA_SHIFT)

/*
 * Two-wire master status, main port. Read only through the window; the
 * driver copies it into a shadow word and tests bits of the shadow. Bit 9
 * (transfer done) is polled after every byte, bit 8 holds the acknowledge
 * bit of the last byte sent (set: not acknowledged), bit 22 is the bus
 * busy flag and bits 13:10 are a state field that reads 0 or 10 when the
 * controller is idle. Low byte: the byte last received. Sequence:
 * [i2c-controller.md](i2c-controller.md).
 */
/* i2c_main_data: r32, space pbj_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define PBJ_I2C_MAIN_DATA_OFFSET                     0x2781u /* established */
#define PBJ_I2C_MAIN_DATA_NEXT_SLAVE_SHIFT           28 /* established */
#define PBJ_I2C_MAIN_DATA_NEXT_SLAVE_MASK            0xfu
#define PBJ_I2C_MAIN_DATA_NEXT_SLAVE_INPLACE (PBJ_I2C_MAIN_DATA_NEXT_SLAVE_MASK << PBJ_I2C_MAIN_DATA_NEXT_SLAVE_SHIFT)
#define PBJ_I2C_MAIN_DATA_CUR_SLAVE_SHIFT            24 /* established */
#define PBJ_I2C_MAIN_DATA_CUR_SLAVE_MASK             0xfu
#define PBJ_I2C_MAIN_DATA_CUR_SLAVE_INPLACE (PBJ_I2C_MAIN_DATA_CUR_SLAVE_MASK << PBJ_I2C_MAIN_DATA_CUR_SLAVE_SHIFT)
#define PBJ_I2C_MAIN_DATA_ABNORMAL_STOP_SHIFT        23 /* established */
#define PBJ_I2C_MAIN_DATA_ABNORMAL_STOP_MASK         0x1u
#define PBJ_I2C_MAIN_DATA_ABNORMAL_STOP_INPLACE (PBJ_I2C_MAIN_DATA_ABNORMAL_STOP_MASK << PBJ_I2C_MAIN_DATA_ABNORMAL_STOP_SHIFT)
#define PBJ_I2C_MAIN_DATA_BUSY_SHIFT                 22 /* established */
#define PBJ_I2C_MAIN_DATA_BUSY_MASK                  0x1u
#define PBJ_I2C_MAIN_DATA_BUSY_INPLACE (PBJ_I2C_MAIN_DATA_BUSY_MASK << PBJ_I2C_MAIN_DATA_BUSY_SHIFT)
#define PBJ_I2C_MAIN_DATA_ERR_21_SHIFT               21 /* established */
#define PBJ_I2C_MAIN_DATA_ERR_21_MASK                0x1u
#define PBJ_I2C_MAIN_DATA_ERR_21_INPLACE (PBJ_I2C_MAIN_DATA_ERR_21_MASK << PBJ_I2C_MAIN_DATA_ERR_21_SHIFT)
#define PBJ_I2C_MAIN_DATA_ERR_20_SHIFT               20 /* established */
#define PBJ_I2C_MAIN_DATA_ERR_20_MASK                0x1u
#define PBJ_I2C_MAIN_DATA_ERR_20_INPLACE (PBJ_I2C_MAIN_DATA_ERR_20_MASK << PBJ_I2C_MAIN_DATA_ERR_20_SHIFT)
#define PBJ_I2C_MAIN_DATA_SCL_IN_SHIFT               19 /* established */
#define PBJ_I2C_MAIN_DATA_SCL_IN_MASK                0x1u
#define PBJ_I2C_MAIN_DATA_SCL_IN_INPLACE (PBJ_I2C_MAIN_DATA_SCL_IN_MASK << PBJ_I2C_MAIN_DATA_SCL_IN_SHIFT)
#define PBJ_I2C_MAIN_DATA_SDA_IN_SHIFT               18 /* established */
#define PBJ_I2C_MAIN_DATA_SDA_IN_MASK                0x1u
#define PBJ_I2C_MAIN_DATA_SDA_IN_INPLACE (PBJ_I2C_MAIN_DATA_SDA_IN_MASK << PBJ_I2C_MAIN_DATA_SDA_IN_SHIFT)
#define PBJ_I2C_MAIN_DATA_NEXT_STATE_SHIFT           14 /* established */
#define PBJ_I2C_MAIN_DATA_NEXT_STATE_MASK            0xfu
#define PBJ_I2C_MAIN_DATA_NEXT_STATE_INPLACE (PBJ_I2C_MAIN_DATA_NEXT_STATE_MASK << PBJ_I2C_MAIN_DATA_NEXT_STATE_SHIFT)
#define PBJ_I2C_MAIN_DATA_STATE_SHIFT                10 /* established */
#define PBJ_I2C_MAIN_DATA_STATE_MASK                 0xfu
#define PBJ_I2C_MAIN_DATA_STATE_INPLACE (PBJ_I2C_MAIN_DATA_STATE_MASK << PBJ_I2C_MAIN_DATA_STATE_SHIFT)
#define PBJ_I2C_MAIN_DATA_DONE_SHIFT                 9 /* established */
#define PBJ_I2C_MAIN_DATA_DONE_MASK                  0x1u
#define PBJ_I2C_MAIN_DATA_DONE_INPLACE (PBJ_I2C_MAIN_DATA_DONE_MASK << PBJ_I2C_MAIN_DATA_DONE_SHIFT)
#define PBJ_I2C_MAIN_DATA_NACK_SHIFT                 8 /* established */
#define PBJ_I2C_MAIN_DATA_NACK_MASK                  0x1u
#define PBJ_I2C_MAIN_DATA_NACK_INPLACE (PBJ_I2C_MAIN_DATA_NACK_MASK << PBJ_I2C_MAIN_DATA_NACK_SHIFT)
#define PBJ_I2C_MAIN_DATA_RX_DATA_SHIFT              0 /* established */
#define PBJ_I2C_MAIN_DATA_RX_DATA_MASK               0xffu
#define PBJ_I2C_MAIN_DATA_RX_DATA_INPLACE (PBJ_I2C_MAIN_DATA_RX_DATA_MASK << PBJ_I2C_MAIN_DATA_RX_DATA_SHIFT)

/*
 * Scanout base of the second buffer region, written by the frame-buffer
 * set-up as a tile count shifted left 9, after rounding the region start
 * up to a multiple of four. A tile is 16 by 16 pixels. Reading as a
 * scanout base address is inferred.
 */
/* fb_base_b: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_FB_BASE_B_OFFSET                         0x2800u /* established */

/*
 * Scanout base of the first buffer region, same encoding as the second.
 */
/* fb_base_a: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_FB_BASE_A_OFFSET                         0x2801u /* established */

/*
 * Written 0 by the frame-buffer set-up, 0 or 1280 by start-up, and the
 * timing load's active-width value (1280 in the built-in timings, twice
 * that on one path) by the timing load. Active width in pixels is one
 * reading; a pan offset fits the same writes (inferred).
 */
/* scan_width: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_SCAN_WIDTH_OFFSET                        0x2802u /* inferred */

/*
 * Companion of the width register: 0, 1024 in the full-size form, or the
 * timing load's active-height value. Active height in lines (inferred,
 * same caveat).
 */
/* scan_height: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_SCAN_HEIGHT_OFFSET                       0x2803u /* inferred */

/*
 * Written from bits 1:0 of timing word 200 by the timing load. The display
 * page reads it as the interlace mode (inferred from the order of the
 * standalone library's writes); what the board does with it is unknown.
 */
/* scan_cfg_a: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_SCAN_CFG_A_OFFSET                        0x2804u /* established */

/*
 * Written by the timing load with the board record's second-channel flag
 * (1 when bit 4 of timing word 200 is set and the dual-channel option is
 * fitted, else 0; display README, step 8 of the order of one mode set).
 * Established as the source; the display page reads it as dual-head mode
 * (inferred); what the board does with it is unknown.
 */
/* scan_cfg_b: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_SCAN_CFG_B_OFFSET                        0x2805u /* inferred */

/*
 * Written from bit 5 of timing word 200 by the timing load (the same flag
 * the colour-map unit configuration takes). The display page reads it as
 * field-sequential mode
 * (inferred); what the board does with it is unknown.
 */
/* scan_cfg_c: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_SCAN_CFG_C_OFFSET                        0x2806u /* established */

/*
 * Scanout pitch: the frame-buffer width in 16-pixel tiles, rounded up to
 * an even count. Reading as pitch is inferred from the arithmetic.
 */
/* fb_pitch: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_FB_PITCH_OFFSET                          0x2807u /* inferred */

/*
 * Scanout pixel size code. The codes the set-up writes are 2 for 8 bits a
 * pixel, 3 for 16 and 4 for 32 (established as values). The field width is
 * not known; three bits is the least that holds them, so the field range
 * is inferred.
 */
/* fb_depth: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_FB_DEPTH_OFFSET                          0x2809u /* inferred */
#define PBJ_FB_DEPTH_CODE_SHIFT                      0 /* inferred */
#define PBJ_FB_DEPTH_CODE_MASK                       0x7u
#define PBJ_FB_DEPTH_CODE_INPLACE (PBJ_FB_DEPTH_CODE_MASK << PBJ_FB_DEPTH_CODE_SHIFT)
#define PBJ_FB_DEPTH_CODE_BPP8                       2 /* established */
#define PBJ_FB_DEPTH_CODE_BPP16                      3 /* established */
#define PBJ_FB_DEPTH_CODE_BPP32                      4 /* established */

/*
 * Back-end interface configuration. The timing load stores bits 2:0 of
 * timing word 208 (the format file's display-bus clock speed) here; read as
 * a clock divider code (inferred), 8 x 2^n by the format compiler's rule
 * (i2c-controller.md). The field name is a placeholder.
 * Start-up first writes 0 five times, which may
 * be a reset or a flush of this register's function (unknown). Nothing
 * reads it back.
 */
/* dcb_ctl: w32, space pbj_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define PBJ_DCB_CTL_OFFSET                           0x2b00u /* inferred */
#define PBJ_DCB_CTL_DCB_CLOCK_SHIFT                  0 /* inferred */
#define PBJ_DCB_CTL_DCB_CLOCK_MASK                   0x7u
#define PBJ_DCB_CTL_DCB_CLOCK_INPLACE (PBJ_DCB_CTL_DCB_CLOCK_MASK << PBJ_DCB_CTL_DCB_CLOCK_SHIFT)

/*
 * A write is a header word followed by COUNT data words that go to
 * consecutive register addresses. The kernel normally sends the header and
 * one data word together as one 64-bit store, header in the high half, and
 * it pairs any two consecutive words into one doubleword wherever a header
 * falls, so a decoder must treat the stream as a run of 32-bit words and
 * not as aligned pairs. established.
 *
 * The driver waits until the level is at or below 24 minus the entries it
 * needs, which reads as a 24-doubleword FIFO (inferred; no binary names the
 * depth). The level is a 7-bit field of a graphics-ASIC register.
 * established. How deep the hardware really is: unknown (the board page's
 * display-FIFO fill-wait entry says what would settle it).
 *
 * Type. Only 3 and 7 are ever sent. Type 7 is used for the display-mode
 * words, the cursor control word, X server colour-map loads and the cursor
 * position when cursor control bit 2 is set; type 3 for everything the
 * kernel loads at start-up or mode set and for the textport colour map.
 * established as uses. So type 3
 * is read as apply at once and type 7 as apply at the next vertical blank,
 * inferred from the pairing of uses. Bits 29:28 are set in both types and
 * are probably a per-chip target select, one bit each for the two ASICs of
 * a two-ASIC board (inferred from the name "all" in that driver). Bit 31
 * is never set. What the part does with a type nibble no software sends:
 * unknown.
 *
 * Read-back. Each register address has an eight-byte slot in the window;
 * the value is in the second 32-bit word of the slot (the I2C routines
 * read the first word; whether the board returns the value in both halves
 * is unknown). The window returns what the FIFO last wrote at that
 * address. A read does not wait for earlier FIFO writes (inferred); the
 * driver reads only after the FIFO has drained.
 */
/* word FIFO_HDR: 32 bits; odsy binary analysis of the shipped display driver */
#define PBJ_FIFO_HDR_WIDTH                           32 /* established */
#define PBJ_FIFO_HDR_TYPE_SHIFT                      28 /* established */
#define PBJ_FIFO_HDR_TYPE_MASK                       0xfu
#define PBJ_FIFO_HDR_TYPE_INPLACE (PBJ_FIFO_HDR_TYPE_MASK << PBJ_FIFO_HDR_TYPE_SHIFT)
#define PBJ_FIFO_HDR_TYPE_NOW                        3 /* inferred */
#define PBJ_FIFO_HDR_TYPE_SYNCED                     7 /* inferred */
#define PBJ_FIFO_HDR_ADDRESS_SHIFT                   14 /* established */
#define PBJ_FIFO_HDR_ADDRESS_MASK                    0x3fffu
#define PBJ_FIFO_HDR_ADDRESS_INPLACE (PBJ_FIFO_HDR_ADDRESS_MASK << PBJ_FIFO_HDR_ADDRESS_SHIFT)
#define PBJ_FIFO_HDR_COUNT_SHIFT                     0 /* established */
#define PBJ_FIFO_HDR_COUNT_MASK                      0x3fffu
#define PBJ_FIFO_HDR_COUNT_INPLACE (PBJ_FIFO_HDR_COUNT_MASK << PBJ_FIFO_HDR_COUNT_SHIFT)

#define PBJ_ADDR_BITS                                0xeu /* established */
#define PBJ_CLOCK_A_REG_DPA_CONTROL                  0x5u /* established */
#define PBJ_CLOCK_A_REG_DPA_OFFSET                   0x4u /* established */
#define PBJ_CLOCK_A_REG_FEEDBACK_DIV0                0x2u /* established */
#define PBJ_CLOCK_A_REG_FEEDBACK_DIV1                0x3u /* established */
#define PBJ_CLOCK_A_REG_INPUT_CONTROL                0x0u /* established */
#define PBJ_CLOCK_A_REG_LOOP_CONTROL                 0x1u /* established */
#define PBJ_CLOCK_A_REG_OSC_DIV                      0x7u /* established */
#define PBJ_CLOCK_A_REG_OUTPUT_ENABLE                0x6u /* established */
#define PBJ_CLOCK_I2C_ADDR_A                         0x26u /* established */
#define PBJ_CLOCK_I2C_ADDR_B                         0x58u /* established */
#define PBJ_CLOCK_WRITE_COUNT                        0x8u /* established */
#define PBJ_FIFO_DEPTH_DWORDS                        0x18u /* inferred */
#define PBJ_READ_SLOT_BYTES                          0x8u /* established */

/* hand-written helper macros */
#include "../../devices/pbj/helpers.h"

#endif /* PBJ_GEN_H */
