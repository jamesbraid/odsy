# compositor

VPro (Odyssey) compositor chip: register numbers.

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
| reset values | Unknown: the chips' reset values (the table defaults are what the diagnostic expects, see [what stays unknown](compositor-behaviour.md#what-stays-unknown)); would be settled by a read of the register set on a fitted board straight after power-on |
| bring-up sequence | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) and [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) |
| interrupts | Not applicable: every transfer polls the I2C port status and no shipped code handles an interrupt from the compositor (inferred, [what stays unknown](compositor-behaviour.md#what-stays-unknown)) |
| DMA and descriptor formats | Not applicable: the compositor is reached by I2C register reads and writes, including the flash updater, which moves one word at a time through the CHIC registers |
| byte order | Unknown: the byte order of the four register bytes the probe reads; would be settled by a bus trace of a fitted board returning a register of known value |
| error behaviour | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) (refused address byte, failed identification read) and [what real boards report](compositor-behaviour.md#what-real-boards-report) |
| timing and ordering | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) (400 polls 100 microseconds apart) and the tile-window register order in [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) |
| revision differences | [revisions](compositor-behaviour.md#revisions) and the image versions in [compositor install files](../../software/firmware/compositor-files.md) |
| software expectations | [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) and [what gfxinfo prints](compositor-behaviour.md#what-gfxinfo-prints) |
| pixel formats and arithmetic | Unknown: how the compositor combines the pixel streams and what pixel formats it carries; would be settled by documentation of the CCX and CTX logic or a trace of a fitted board |
| algorithms | [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) (the pixel-clock divider search) |
| errata and driver workarounds | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) (the unreported failed data phase of the final four-byte read); no board erratum is known |
| board wiring | [where it sits and how it is reached](compositor-behaviour.md#where-it-sits-and-how-it-is-reached) |

Checklist: complete
