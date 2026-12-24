# compositor

The compositor of VPro (Odyssey) InfinitePerformance systems: register numbers. SGI sells it as the Scalable Graphics Compositor (user's guides 007-4489-001 and 007-4602-001 to -003), an enclosure that merges the video of two to four pipes (Onyx 350, Onyx 3000) into one output. The register tables are those of its programmable logic parts CCX and CTX and its flash controller CHIC, the names the shipped diagnostic uses.

Source: odsy analysis of the compositor diagnostic table in the shipped tools.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Notes on this unit: [compositor-registers.md](compositor-registers.md), [compositor-behaviour.md](compositor-behaviour.md).

Also searched as: compositor, CCX, CTX, CHIC, Stingray, STINGRAY, USB compositor, dual-head compositor, sting, cmp_flash, ccx.mcs, ctx1.mcs, /hw/compositor, gfxinfo compositor line, "Compositor port 0 attached to channel 0", CMP: NIC, register 0x57, 0x636d7004.

## Used by

- [Compositor install files](../../software/firmware/compositor-files.md)
- [The compositor probe and the gfxinfo compositor lines](../../software/kernel/compositor-probe.md)
- [Diagnostic and kernel-driver messages](../../software/kernel/diag-messages.md)
- [Kernel driver functions, one entry each](../../software/kernel/driver-functions.md)
- [Ioctl entries, one per request](../../software/kernel/ioctls.md)
- [Kernel driver functions by object and role](../../software/kernel/kernel-functions.md)
- [The VPro driver archive, object by object](../../software/kernel/kernel-objects.md)
- [Kernel driver notes](../../software/kernel/kernel.md)
- [Diagnostics, libGL and leftover libGLcore functions by role](../../software/opengl/diagnostics-and-libgl-functions.md)
- [VPro tool functions, one entry each](../../software/userland/vpro-tool-functions.md)
- [Display-table files of the VPro install](../../software/video/display-files.md)
- [X module (`odyssey.so`) functions by role](../../software/xsgi/odyssey-so-functions.md)
- [X module (`odyssey.so`) functions read in full, one entry each](../../software/xsgi/odyssey-so-reads.md)

## Behaviour checklist

| Item | Answer |
| --- | --- |
| register map | [CCX, CTX and CHIC register tables](compositor-registers.md#ccx-register-table-chip-address-bytes-0xaa--0xab) |
| reset values | [compositor-registers.md](compositor-registers.md) (each register's default as the compositor test program expects it, established; write-only master and CCX reset registers `CHIC_MASTER_RESET` and `CHIC_CCX_RESET`); the chips' own reset values are unknown, and a read of the register set on a fitted board straight after power-on would settle them |
| bring-up sequence | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) and [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) |
| interrupts | None found, **inferred** (not established): the four held user's guides (007-4489-001, 007-4602-001, -002 and -003) name no interrupt and the driver reads none, since every transfer polls the I2C port status; that the chip has no interrupt line at all would be settled by a register description of the chip ([what stays unknown](compositor-behaviour.md#what-stays-unknown)) |
| DMA and descriptor formats | None found, **inferred** (not established): the four held user's guides describe no DMA or bus master (full text searched) and the driver reaches the compositor only by I2C register reads and writes, including the flash updater, which moves one word at a time through the CHIC registers; that the chip has no bus-master path would be settled by a register description of the chip ([what stays unknown](compositor-behaviour.md#what-stays-unknown)) |
| byte order | Unknown: the byte order of the four register bytes on the wire (the driver stores the first byte received as the least significant, [what stays unknown](compositor-behaviour.md#what-stays-unknown)); would be settled by a bus trace of a fitted board returning a register of known value |
| error behaviour | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) (refused address byte, failed identification read) and [what real boards report](compositor-behaviour.md#what-real-boards-report) |
| timing and ordering | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) (400 polls 100 microseconds apart), the tile-window register order in [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) and the swap-ready and genlock lines in [what the published user's guides say](compositor-behaviour.md#what-the-published-users-guides-say) |
| revision differences | Unknown: no shipped software or published source states a register or behaviour difference between the two hardware editions the guides name (the 2003 rev. B adds per-pipe swap-ready connectors, USB and a stereo mode) or between the image versions 1.2.2 and 1.0.0 ([revisions](compositor-behaviour.md#revisions)); would be settled by a published register description of either edition. The only version logic is `cmp_flash`'s replace-on-any-difference test ([compositor install files](../../software/firmware/compositor-files.md)) |
| software expectations | [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) and [what gfxinfo prints](compositor-behaviour.md#what-gfxinfo-prints) |
| pixel formats and arithmetic | [what the published user's guides say](compositor-behaviour.md#what-the-published-users-guides-say) (DVI inputs, averaging, tiling, stereo, analog output); the bit-level arithmetic is unknown and a trace of a fitted board would settle it |
| algorithms | [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) (the pixel-clock divider search) |
| errata and driver workarounds | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) (the unreported failed data phase of the final four-byte read); no board erratum is known |
| board wiring | [where it sits and how it is reached](compositor-behaviour.md#where-it-sits-and-how-it-is-reached) and [what the published user's guides say](compositor-behaviour.md#what-the-published-users-guides-say) (DVI, USB, swap-ready and genlock connectors) |

Checklist: complete

## Cold read

Last read at 8d172eb6eb07 on 2026-12-24: 7 gaps fixed, 7 hardware-only, 3 model approximations listed below.

- The model has no compositor, so a refused address byte (status bit 8 set on `0xaa` and `0xab` only) stands in for the unknown wire behaviour of an absent board. Partial: whether a real board refuses the address byte, floats high or stalls the engine.
- Every other I2C transfer acknowledges and reads zero, so the identity store (`0x52`), the option card (`0x1f`) and the flash controller (`0xd4`) answer zero.
- No compositor register file, so reset values, wire byte order and register `0x57` above bits 31:28 and 1:0 are not modelled. Partial: reset values, the wire byte order and the upper bits of `0x57`.
