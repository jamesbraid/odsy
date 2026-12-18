# DCD2 DAC initialisation: the full register sequence

What `odsy_initDCD2DAC` writes to the dual-channel option card (DCD2), and where in a mode load it runs. Release IRIX 6.5.30m, `odyssey.a` member `odsy_brdmgr.o` of the IP30 and IP35 kernel builds. A driver that supports the dual-channel ("2@") video modes replays this sequence before it loads the card's clock and logic registers.

The driver's behaviour below is **established**: both functions were read in full, with relocations, in both builds. The two builds' instruction streams are identical apart from branch targets and one delay-slot move. What each DAC register means is **inferred** ([meaning](#what-the-registers-mean)); no data sheet for the DAC part is held.

## The two routines

`odsy_initDCD2DAC(board, port)` runs on the option-port record (board +0xb408). `setDACreg(port, flag, v, val)` is the helper, with the port record as its first argument; the argument other notes call "command" is `v`. Every `setDACreg` call stores the device byte 31 (0x1f) at port record +32, then, using `odsy_i2cPLLRegWrite` (one complete start, register byte, value byte, stop transaction, see [the two-wire controller](../../devices/pbj/i2c-controller.md#one-register-write-clock-part)):

1. when `flag` is nonzero, writes register 5 with `(v & 3) | 0x18`;
2. writes register 4 with `val & 0xff`.

A failed register 5 write logs "failed to program DCD2 DAC command" at severity 1 and skips the register 4 write; a failed register 4 write logs "failed to program DCD2 DAC value". `odsy_initDCD2DAC` never looks at the result.

## The sequence

All writes go to device 0x1f. Nothing else happens between the calls: no other two-wire or display write, no delay, no branch except the ramp loop.

| Step | Call | Register writes (register = value) | IP30 call | IP35 call |
|---|---|---|---|---|
| 0 | `odsy_i2cPLLRegWrite(port, 3, 0)` | 3 = 0x00 | 0x357c | 0x35fc |
| 1 | `setDACreg(port, 1, 0, 0)` | 5 = 0x18, 4 = 0x00 | 0x3598 | 0x3618 |
| 2 | `setDACreg(port, 1, 3, 9)` | 5 = 0x1b, 4 = 0x09 | 0x35ac | 0x362c |
| 3 | `setDACreg(port, 0, 3, 8)` | 4 = 0x08 | 0x35c0 | 0x3640 |
| 4 | `setDACreg(port, 0, 3, 9)` | 4 = 0x09 | 0x35d4 | 0x3654 |
| 5 | `setDACreg(port, 0, 3, 41)` | 4 = 0x29 | 0x35e8 | 0x3668 |
| 6 | `setDACreg(port, 0, 3, 9)` | 4 = 0x09 | 0x35fc | 0x367c |
| 7 | `setDACreg(port, 1, 0, 4)` | 5 = 0x18, 4 = 0x04 | 0x3610 | 0x3690 |
| 8 | `setDACreg(port, 1, 2, 255)` | 5 = 0x1a, 4 = 0xff | 0x3624 | 0x36a4 |
| 9 | `setDACreg(port, 1, 0, 5)` | 5 = 0x18, 4 = 0x05 | 0x3638 | 0x36b8 |
| 10 | `setDACreg(port, 1, 2, 0)` | 5 = 0x1a, 4 = 0x00 | 0x364c | 0x36cc |
| 11 | `setDACreg(port, 1, 0, 6)` | 5 = 0x18, 4 = 0x06 | 0x3660 | 0x36e0 |
| 12 | `setDACreg(port, 1, 2, 236)` | 5 = 0x1a, 4 = 0xec | 0x3674 | 0x36f4 |
| 13 | `setDACreg(port, 1, 0, 7)` | 5 = 0x18, 4 = 0x07 | 0x3688 | 0x3708 |
| 14 | `setDACreg(port, 1, 2, 65)` | 5 = 0x1a, 4 = 0x41 | 0x369c | 0x371c |
| 15 | `setDACreg(port, 1, 0, 0)` | 5 = 0x18, 4 = 0x00 | 0x36b0 | 0x3730 |
| 16 | ramp, 256 iterations | see below | 0x36c8, 0x36dc, 0x36f0 | 0x3748, 0x375c, 0x3770 |

The routine then returns 0. A failed step 0 logs "odsy_initDCD2DAC(): failed to disable flash" at severity 1 with the board number (the halfword at +790 of the board behind port record +16) and returns 1, before any `setDACreg` call.

Calls 3 to 6 pass `flag` 0, so they rely on register 5 still holding 0x1b from call 2; the ramp's second and third calls rely on 0x19 from its first.

### The ramp

The loop index `i` runs 0 to 255 (counter tested with "less than 256": IP30 branch at 0x3700 back to 0x36bc, IP35 branch at 0x3780 back to 0x3740). Each iteration makes three calls:

| Call in iteration | Arguments | Register writes |
|---|---|---|
| 1 | `setDACreg(port, 1, 1, i)` | 5 = 0x19, 4 = i |
| 2 | `setDACreg(port, 0, 1, i)` | 4 = i |
| 3 | `setDACreg(port, 0, 1, i)` | 4 = i |

It is one pass of 256 entries with the same byte written three times per entry, not three passes. All 256 iterations are identical in form; only `i` changes. The ramp is 1024 register writes (768 data bytes plus 256 selector writes).

Total per call of the routine: 1 + 26 + 1024 = 1051 two-wire register writes. Of the 15 fixed `setDACreg` calls, 11 pass a nonzero `flag` (two writes each) and 4 pass zero (one write each).

## What the registers mean

**Inferred** from the sequence's shape and the driver's message texts; no source states it.

- Device 0x1f is the option card's register file; the card's identity is read from its register 0, and `odsy_reconfigDCD2FPLD` writes its registers 1 to 3. Registers 4 and 5 act as a byte and a select that the card forwards to the DAC: the low two bits of register 5 pick one of four DAC ports, and bits 4:3 are 1 in every write (their purpose is unknown).
- Select 0 receives an index (0 at the start, 4, 5, 6, 7, then 0 again) and select 2 receives a value straight after each index 4 to 7 (255, 0, 236, 65): an indexed internal register file of the DAC.
- After index 0 is written at step 15, select 1 receives 768 bytes with the entry number repeated three times. That is a palette load with an auto-incrementing address and one byte per colour channel, so the result is an identity colour table (the value, the same in all three channels, for entries 0 to 255).
- Select 3 receives 9, 8, 9, 41, 9: role unknown.
- The text "failed to disable flash" suggests register 3 = 0 turns the card's flash-programming mode off; that is unverified.

The DAC part's name and its register map are **unknown**: no shipped software or published document held here names them. A driver that replays the table does not need them.

## Where it runs

`odsy_initDCD2DAC` has one caller, `odsy_LoadDCD2Regs` (IP30 call 0x3844, IP35 0x38c8). `odsy_LoadDCD2Regs` has one caller, `odsyLoadTimingTable` (IP30 call 0x5174, IP35 0x4e30). No other object in `odyssey.a` of either build refers to either symbol, and both are file-local. So the DAC series runs on every timing load on a board whose option halfword (board +298) is 3, and nowhere else. **Established.**

### Order inside `odsyLoadTimingTable`

`odsy_LoadDCD2Regs` runs after the main clock-part writes, not instead of them. The clock-part writes are unconditional on the option card; the card adds the semaphore and one record copy. The order is the same in both builds (addresses are IP30, then IP35):

1. Entry. When +298 is 3 the routine first takes the option-port semaphore at board +0xb470 (IP35 +0xb488; test 0x3c84, 0x3c9c, `psema` call 0x4fc0; IP35 0x3d08, 0x3d20, 0x50e8), then continues as for any board. It later copies timing words 264 to 280 to the record (test 0x3e1c, 0x3e28, copy at 0x4e4c; IP35 test 0x3ea0).
2. Main clock part on the option port, chosen by the record variant at +292. Above 0 the device byte 0x58 is stored at port +32 (0x3db0; IP35 0x3e34) and registers 0 to 7 receive the low bytes of timing words 128, 132, 136, 140, 144, 148, 152 and 156. At 0 or below, 0x26 is stored (0x4b8c; IP35 0x4c90) and registers 5, 4, 2, 3, 0, 1, 7 and 6 receive words 96, 100, 104, 108, 112, 116, 120 and 124. Both cases share one block of eight `odsy_i2cPLLRegWrite` calls (0x3e7c to 0x3f38; IP35 0x3f00 to 0x3fc0); the 0x26 case then writes register 8 = 90 (0x50a0; IP35 0x51cc).
3. `odsy_usdelay(100000)` (0x3f5c; IP35 0x3fe4).
4. The timing-generator, frame-table, line-table and scan-out programming described in `driver-functions.md`.
5. When timing word +220 is -2 (the genlock case, test 0x48e0), a second set of clock-part writes on the same device: variant above 0, registers 1, 2, 5 and 6 from the bytes at +239, +243, +247 and +251 (0x4cc8 to 0x4d10; IP35 0x4dcc to 0x4e14); otherwise register 0 from the byte at +231 and register 7 from word 120 & 0x7f (0x52f0, 0x530c; IP35 0x53fc, 0x5418).
6. Final display-FIFO level wait, then the test of +298 (halfword load 0x49ac, branch 0x49b0 to the call; IP35 0x4a48, 0x4a4c): **when +298 is 3, `odsy_LoadDCD2Regs(timing structure, option-port record)` is called at 0x5174** (IP35 0x4e30). A nonzero result is the error exit (0x5cc0). Inside it, `odsy_initDCD2DAC` is the first thing it does (0x3844; IP35 0x38c8), so the DAC series runs, then device 0x5c registers 0 to 7, a 600000 microsecond delay, device 0x1f registers 5 and 6, `odsy_reconfigDCD2FPLD`, and device 0x17 registers 0 to 5 and 0x32 (see [the clock-part writes](../../devices/pbj/i2c-controller.md#the-dcd2-clock-part-writes)).
7. The routine releases the lock at +0x8520 and, when +298 is 3, the option-port semaphore (`vsema`, IP30 0x5198), and returns 0.

### When `odsyLoadTimingTable` runs

- At reset: `odsyReset` calls `odsyInitDBE(board, default_timing, 1)` (IP30 call 0x1d6c in `odsy_init.o`). Its third argument selects the full start; at 0 the branch at 0x2e2c goes to 0x3234, which polls the display FIFO level and still reaches the timing load through 0x3538 and the call at 0x3580 (control flow read in the IP30 disassembly), so the load runs for both values. What the non-zero path adds before the load was not traced. The only call to `odsyLoadTimingTable` in `odsyInitDBE` is at 0x3580 (IP35 0x3f30 in its own copy). `odsyInitDBE` identifies the option card first (device 0x1f register 0, low nibble 3 stores 3 at +298), so the flag is already set when the load runs.
- `odsyReset` itself is called from `odsy_earlyinit` (0x2f4), `odsy_attach` (0x668), `gf_OdsyInitialize` (0x146c), the text-port start-up `odsy_tpinit` (`odsy_tport.o` 0x16d0) and `gfP_OdsyDIAGreset` (0x9dc and 0x9f0). The two `odsyInitDBE` calls in `odsy_tpinit` (0x1730, 0x1740) and the one in `gfP_OdsyDIAGreset` (0xa00) pass 0 and still load a timing (see the branch above).
- At every mode change: the private request `gfP_OdsyBRDMGRloadTimingTable` (ioctl 0x6f64001f) calls it (IP30 call 0x5dac, IP35 0x5ec4).

Patch builds 4103 and 4104 were not re-read for this page. The existing 4103 entry in `driver-functions.md` lists the same fifteen calls and ramp.
