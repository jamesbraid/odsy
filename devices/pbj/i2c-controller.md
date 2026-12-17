# PB&J two-wire (I2C) master controller

Two identical bus masters sit in the PB&J display address space: port 0 ("main", 0x2780 control, 0x2781 status) and port 1 ("option", 0x2740 control, 0x2741 status). The clock parts, the monitor channel, the compositor and the dual-channel option board all hang off them; the driver routines are the same for both ports. Register definitions: `registers.toml` (`i2c_opt_ctl`, `i2c_opt_data`, `i2c_main_ctl`, `i2c_main_data`).

Sources: the IP30 6.5.30m `odyssey.a` members `odsy_i2c.o` (every routine of the object), `odsy_ddc.o` (`odsy_i2cPLLRegWrite`, `odsy_i2cPLLRegRead`) and `odsy_brdmgr.o` (`odsy_LoadDCD2Regs`, `odsy_initDCD2DAC`, `odsyLoadTimingTable`). The IP35 `odsy_i2c.o` differs in 228 instruction lines, all of them `lw` displacements into the board record (for example the start-up word at record -19352 on IP30, -19328 on IP35), so the controller sequence is the same. `odyssey.so` never touches the controller: it sends the kernel the two-wire request ioctl (number 33) and `gfP_OdsyBRDMGRi2ccmd` runs it through `odsy_i2c_cmd`. The published diagnostic reference (108-0314-003) only confirms that a test drives the clock part's two-wire bus ("I2C Bus Test", error 003007 "Timed out waiting for i2c idle or wait").

## Access

- **Write.** The driver keeps one 32-bit shadow word per port (board record +0x8614 port 0, +0x860c port 1) and pushes the whole word as a 64-bit display-FIFO store at board +0x400000: high word 0x30000001 | (display address << 14), low word the shadow. **Established** (`odsy_i2c_start`, `odsy_i2c_sendbyte` and the rest, same store sequence in all).
- **Read.** A word load at board +0x220000 + 8 x address, the first word of the slot, not the second. Every read is preceded by a display-FIFO fill wait (level 13, 14 or 15, the routine's own constant) so queued writes land first. **Established**. Whether the second word of the slot also carries data: **unknown**. All 17 loads of an I2C register in `odsy_i2c.o` (IP30 and IP35 alike) take the first word and none the second, and the standalone library's register-by-address read macro indexes the window at 8 bytes an address from its start, the same first word; every other register the kernels read from the window (0x2482, 0x2483, 0x26c0, 0x2701, the genlock words) is read at the second word. So each class works on a real board at one half, and no code reads one address at both. A read of one I2C status register at +4, or of 0x2701 at +0, would settle it.
- A control read-back refreshes the shadow before a transfer; the driver never reads the control register to learn anything but its own last write.

## Control register (write)

| Bits | Name | Meaning | Rating |
|---|---|---|---|
| 7:0 | data | address byte (7-bit address << 1, bit 0 set for a read) or data byte to send | established |
| 8 | start | send a start condition with the byte; the driver clears it in the shadow straight after the push so it is not repeated | established |
| 9 | xfer | a byte phase is in progress; set with the byte, cleared in the stop phase | established |
| 10 | nack | the acknowledge bit the master puts on the bus after a received byte (0 acknowledges, 1 refuses); set while the last byte of a read is being received. The IRIX 6.5.7 standalone library calls it the send-acknowledge field | established (that source) |
| 11 | stop | send a stop condition | established |
| 12 | send | the byte in bits 7:0 is sent as master (cleared for a receive) | established |
| 13 | force_stop | forces the stop state; set by the slave-receive entry, cleared before ordinary pushes. The standalone library names it the force-stop bit | established (that source) for the name, inferred for the effect |
| 14 | force_idle | forces the controller idle; pulsed at the start of a transfer and by the reset routine. The standalone library names it the force-idle bit | established (that source) for the name, inferred for the effect |
| 17 | slave_en | slave-receive mode (`odsy_i2c_becomeSlaveRecv`); the standalone library names it the slave-mode enable | established (that source) |
| 24:18 | slave_addr | the controller's own 7-bit address in slave mode | inferred |

## Status register (read)

| Bits | Name | Meaning | Rating |
|---|---|---|---|
| 7:0 | rx_data | last received byte (stored by every receive routine) | established |
| 8 | nack | acknowledge bit of the last byte sent; set means not acknowledged (`odsy_i2c_recv_ack` waits for it to equal the wanted value, the Denali write treats it set as a failure) | established |
| 9 | done | byte transfer finished | established |
| 13:10 | state | the controller's current state; reads 0 or 10 when idle (`odsy_i2cReset` loops until it does). Only those two values are ever tested; the encoding of the others is **unknown** (see Unknown) | established that the field is the current state (standalone library), inferred that 0 and 10 are the idle states |
| 17:14 | next_state | the controller's next state, same encoding; no shipped code reads it | established for the field (standalone library's diagnostic print), unknown for the values |
| 18 | sda_in | level of the data line | established (that print) |
| 19 | scl_in | level of the clock line | established (that print) |
| 20 | err_20 | clock error; the slave-receive routines and the single-byte receive return an error when it or bit 21 is set | established (standalone library's field name and print) |
| 21 | err_21 | data error | established (same) |
| 22 | busy | bus busy; set after a start, clear after a stop | established |
| 23 | abnormal_stop | abnormal stop; no kernel routine tests it | established for the field (that print), unknown for its trigger |
| 27:24, 31:28 | cur_slave, next_slave | current and next slave state; no kernel routine reads them | established for the fields (that print), unknown for the values |

## Clock divider

There is no divider field in the two registers. The timing load (`odsyLoadTimingTable`) reads the 0x2700 word through the window, puts `bits 2:0` of timing word 216 (`ODY_I2CClockSpeed`) in bits 17:15 and `bits 2:0` of word 212 (`ODY_DDCClockSpeed`) in bits 14:12, and writes it back (`odsy_brdmgr.o`, `odsyLoadTimingTable`, IP30 .text 0x3c4c; `hif_ctl`). **Established.** Display register 0x2b00 holds the display-bus clock code `ODY_DCBClockSpeed` n, giving a clock of 266 MHz / (8 x 2^n) (the format compiler's rule).

The format compiler (`VPro_Board.def`, postprocess block, shipped in the install) picks the codes so that DCB clock / divisor stays below 0.400 MHz (I2C speed) and 0.100 MHz (DDC speed):

| Code | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| I2C divisor | 20 | 24 | 48 | 96 | 192 | 384 | 768 |
| DDC divisor | 20 | 24 | 28 | 96 | 192 | 384 | 768 |

**Established** as the compiler's arithmetic; that the hardware divides the DCB clock by these numbers is **inferred** (a software expectation). The tables differ at code 2 (48 against 28): one is a slip, and the software does not say which. Which of the two fields clocks which port is **unknown**: the port is chosen per request by the caller (`odsy_i2c_cmd`) and the monitor channel can be on either.

## One register write (clock part)

`odsy_i2cPLLRegWrite(port, reg, value)` with the 7-bit device address `A` held in the port record byte +32. The clock-part path uses port 1 (board +0xb408, the option port); `odsyLoadTimingTable` stores 0x26 or 0x58 there first. Waits are written as "pass limit x delay"; a timeout or a not-acknowledge ends in the reset sequence below and the routine returns 1.

1. **Start** (`odsy_i2c_start`, address byte `A << 1`, acknowledge expected). Wait for FIFO level 14; set bit 14; push. 20 microseconds. Wait level 15; clear bits 14 and 13; push. 20 microseconds. Wait level 13; read the control and status registers back into the shadows. Put the address byte in bits 7:0; set bits 8, 9 and 12; clear bits 11 and 13; push; clear bit 8 in the shadow. Then poll status bit 9 (done), 800 passes x 100 microseconds (80 ms, timeout code 2), then poll status bit 8 for 0 (acknowledged), 400 passes x 100 microseconds.
2. **Register number** (`odsy_i2c_sendbyte`, stop flag 0). Poll status bit 22 (busy) for 1, 400 x 100 microseconds. Wait level 15; clear bits 13, 14, 8 and 11; set bits 12 and 9; put the register number in bits 7:0; push. Poll bit 9 (800 x 100 microseconds). Wait level 15; read the status; fail if bit 8 is set.
3. **Value** (`odsy_i2c_sendbyte`, stop flag 1). Same as step 2 with the value, then: wait level 15; clear bits 13, 14, 8 and 9; set bit 11; push; poll bit 9 again (800 x 100 microseconds).
4. **Failure** (`odsy_i2cReset`). Run the stop routine (set bit 13; clear 14, 9, 8 and 11; push; poll bit 9; read the status and control back), zero the shadow, set bit 14 and push, then loop with no pass limit: wait 10 microseconds, wait level 15, read the status, until bits 13:10 read 0 or 10. Clear bit 14; push.

A register read (`odsy_i2cPLLRegRead`) is the same start, register number, then a second start with `(A << 1) | 1` and `odsy_i2c_long_recvbyte` with acknowledge flag 0 and stop flag 1: clear bits 12 and 8, set bit 10 (refuse acknowledge; the flag 1 form clears it), push, wait for done, take the byte from status bits 7:0 (only if the busy bit is still set), then set bit 11 (stop) and push again. Other callers (compositor, Denali, Rainier) shorten the poll limit to 133 x 100 or 200 microseconds and skip the start routine's idle pulse; their sequences are in `software/kernel/driver-functions.md`.

All of the above is **established** for what the driver writes, reads and waits for; the hardware effect of each bit is **inferred** from I2C protocol and the driver's use, because no register in this block has a published description.

## The DCD2 clock-part writes

`odsy_LoadDCD2Regs` (IP30 `odsy_brdmgr.o`; IP35 same sequence) runs when the board record's option halfword (+298) is 3. All writes are `odsy_i2cPLLRegWrite` on port 1. **Established**, read in full:

1. `odsy_initDCD2DAC`: device 0x1f register 3 = 0, then a run of DAC register writes (`setDACreg`) and a 256-entry ramp; the complete sequence is in [dcd2-dac-init.md](../../software/kernel/dcd2-dac-init.md).
2. Device 0x5c, registers 0 to 7 in order: the low byte of timing words 284, 288, 292, 296, 300, 304, 308, 312. Register 2 comes from word 292 and register 5 from word 304.
3. `odsy_usdelay(600000)`: 0.6 second.
4. Device 0x1f: register 5 from word 256, register 6 from word 260.
5. `odsy_reconfigDCD2FPLD`.
6. Device 0x17: registers 0 to 4 from words 264, 268, 272, 276, 280 (low byte), register 5 from the second byte of word 280.
7. When bit 4 of word 200 is clear: device 0x17 register 0x32 = 7.

Any failure logs the register number and aborts with 1. What these registers do in the parts is not read from software (see `display/README.md`).

## Unknown

- Reset values of both registers (no software reads them before writing).
- The code-to-divisor table in hardware, and which clock field serves which port (see above).
- State-field values other than 0 and 10, and the encodings of the next-state and slave-state fields. The idle values are all any shipped code tests. Routes tried: every state-field use in the two kernels' `odsy_i2c.o` (a single shift-and-mask in `odsy_i2cReset`, compared with 0 and 10), the IRIX 6.5.7 standalone library's I2C code (it prints the fields by name and number and never compares them), and the published diagnostic reference (it names only a timed-out wait for idle). A state read taken while a transfer is in flight would settle them.
- Whether any bit above 24 of the control word is used.
- Routes tried: every `odsy_i2c.o` routine (both builds), `odsy_ddc.o`, `odsy_denali.o`, `odsy_rainier.o`, `odsy_compositor.o` callers, the whole of `odyssey.so`'s two-wire calls (ioctl only), the shipped format rules and the published diagnostic reference. No shipped document names the controller or its register bits.
