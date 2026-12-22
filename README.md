# odsy

Reverse engineering of SGI VPro graphics (codename Odyssey). SGI introduced VPro in 2000 as the successor to
IMPACT and sold it on four boards: V6, V8, V10 and V12. It debuted in the Octane2 (and Octane upgrade kits), then
came the Fuel (2002) with the V10 and V12, and the Tezro (2003), the Onyx 350 and the Onyx 3000 with the V12, where
SGI branded it InfinitePerformance. VPro was SGI's last in-house graphics, and almost none of it was documented
outside SGI. This repository documents the chips, the board, the IRIX kernel driver and the
OpenGL, X and IRIS GL code that drives them.

| Board | Class | Board memory | BUZZ revision | Machines |
|---|---|---|---|---|
| V6 | entry | 32 MB | A | Octane2, Octane |
| V8 | high end | 128 MB | A | Octane2, Octane |
| V10 | mid range | 32 MB | B | Octane2, Octane, Fuel |
| V12 | top | 128 MB | B | Octane2, Octane, Fuel, Tezro, Onyx 350, Onyx 3000 |

The Octane gets VPro only as an upgrade. The Octane and Octane2 are IP30; the Fuel, Tezro and Onyx 350 are IP35 systems; the Onyx 3000 carries the V12 in a
separate graphics brick (V-brick). The V10 and V12 are listed at twice the geometry rate of the V6 and V8
([Wikipedia](https://en.wikipedia.org/wiki/SGI_VPro)); the shipped software tells the two apart only by the BUZZ
revision and the memory size. Wikipedia also lists a V10 for the Tezro; the Tezro guides describe only the V12, and
the one Tezro capture showing a V10 is a spare Fuel board fitted as a test ([board page](devices/board/README.md)). SGI also sold V3, VR3, V7 and VR7 cards built on Nvidia GPUs
under the VPro name; they share nothing with this hardware.

## The chips

Two SGI ASICs plus SDRAM make up a board. Names are the public ones: Wikipedia's [SGI VPro](https://en.wikipedia.org/wiki/SGI_VPro)
article, and SGI's VPro Odyssey Graphics Diagnostic Reference (108-0314-001 and -003), VPro Porting Guide
(007-4271-001) and 12-bit architecture white paper, which this repository holds under
[references/documents/](references/documents/published-sources.md).

| Part | Public name | What it does | Pages |
|---|---|---|---|
| BUZZ | "buzz" ASIC | The graphics pipeline on one chip: host link (16-bit, 400 MHz XIO), command FIFO, front end, transform and lighting engine (runs the `buzz_xform.bin` microcode), rasterizer, texture unit, shader and SDRAM controller. 0.25 micron CMOS, 266 MHz core in SGI's diagnostic reference (Wikipedia says 251 MHz), 1.5 Mbit of on-chip SRAM. Revision A on V6 and V8, revision B on V10 and V12. | [devices/buzz/](devices/buzz/README.md), [texture](devices/texture/README.md), [dma](devices/dma/README.md) |
| PB&J | "pixel blaster and jammer" ASIC | The display back end, a second chip linked to BUZZ: display timing, colour maps, cursor, genlock and two I2C masters for the clock parts and monitor. In multi-raster systems it merges the pixel streams of several BUZZ chips and drives the DAC or the next board. | [devices/pbj/](devices/pbj/README.md), [display](devices/display/README.md) |
| Board SDRAM | SDRAM, 32 or 128 MB, 133 MHz | One pool for the command FIFO, frame buffer, textures and accumulation buffer, behind BUZZ. | [devices/board/](devices/board/README.md) |
| Pixel clock | ICS1523 and an AMI (ON Semiconductor) FS-series synthesizer | Video clock parts on the PB&J I2C buses. Identified from the register maps and bus addresses, **inferred**; no shipped software names them. | [devices/display/](devices/display/README.md) |
| DAC | 10-bit DAC (Fuel datasheet) | Analog output behind PB&J. Part unknown. | [devices/display/](devices/display/README.md) |
| Compositor | Scalable Graphics Compositor (InfinitePerformance) | A separate enclosure that merges the video of two to four InfinitePerformance pipes (Onyx 350, Onyx 3000) into one output. Its logic is the CCX and CTX programmable parts and the CHIC flash controller, the names the shipped diagnostic uses. | [devices/compositor/](devices/compositor/README.md) |

On the Octane2 the host link runs through the Xbow ("Crossbow") crossbar ASIC; the V-brick holds an Xbridge between
its two external ports and the V12 slots.

It's read from IRIX 6.5.30 on a V12 Octane2, with IP35 objects where they've been looked at, plus SGI manuals,
patents and public drivers (OpenBSD has a small text-console VPro driver; Linux has none). Every fact notes where it
came from and whether it's established, inferred or unknown.

## What's covered

- **BUZZ:** command words, state blocks, vertex words and the microcode format. Most of its internal registers
  are still unknown.
- **PB&J:** the display back end: display address registers, timing, colour maps, cursor, genlock values and the
  I2C controllers.
- **The board:** straps, revision and memory words, display timing, cursor and swap, DMA, the compositor and
  texture.
- **Kernel driver:** `odyssey.a`, read function by function, including its ioctls and the textport.
- **OpenGL, X and IRIS GL:** the GL entry points and the command words they send, and the 2D paths in the X
  module.
- **Microcode:** instruction format, loading and the routine map.

Chip pages are under [devices/](devices/README.md), the IRIX side under [software/](software/README.md).

## How the software reaches the board

<!-- Question: when software draws or swaps buffers, which IRIX component reaches which board interface?
Evidence: devices/buzz/BUZZ.h section 1 and software/opengl/opengl.md (libGLcore and odyssey.so both write
command words); devices/display/README.md "Scanout path" (X module uses only ioctls 0x6f640000+n, display
writes go through BUZZ PIO +0x400000, libGLcore sends ioctl 1005 to swap); software/ucode/buzz_ucode.md
(odsyInitCfifo loads microcode); software/opengl/libraries.md (libGL needs libGLcore); devices/pbj/README.md. -->
```mermaid
flowchart LR
  subgraph host["IRIX user space"]
    GL["libGL.so<br/>(OpenGL client library)"] --> CORE["libGLcore.so"]
    XS["Xsgi"] --> DDX["odyssey.so (X module)"]
  end
  subgraph kern["IRIX kernel"]
    DRV["odyssey.a driver"]
  end
  subgraph board["VPro board"]
    CF["command FIFO"] --> BUZZ["BUZZ + transform microcode"]
    DF["display FIFO<br/>(BUZZ programmed I/O at +0x400000)"] -.-> PBJ["PB&J<br/>(display back end)"]
    BUZZ --> DF
  end
  CORE -- "command words" --> CF
  DDX -- "command words (2D)" --> CF
  CORE -- "ioctl, e.g. 1005 swap" --> DRV
  DDX -- "private ioctls 0x6f640000+n" --> DRV
  DRV -- "microcode at init" --> CF
  DRV -- "display writes" --> DF
  PBJ --> OUT["scanout"]
```

## Using it

The headers and the crate live in [generated/](generated/). Don't edit them; they're built from the
`registers.toml` next to each device page.

To run the checks yourself:

```sh
git clone https://github.com/jamesbraid/odsy && cd odsy
tools/setup-clone.sh --root /path/to/your/irix/files
retools/tools/re-run retools/tools/defs/ci-check
```

You'll need Podman, git, python3 and your own IRIX files. [references/irix-files.md](references/irix-files.md) lists
which ones.

## How far along

The microcode, ioctls and most of the tokens are done. The functions have a long way to go. The open questions are in [questions/](questions/README.md).
If you spot a mistake or have a manual we don't, [open an issue](https://github.com/jamesbraid/odsy/issues).

<!-- re-status:begin -->
<!-- Generated by `retools/tools/inventory.py status`. Do not edit. -->
## Reverse-engineering status

Done is a role written, graded and cited; Partial is located but not yet explained; To do is named or not yet mentioned. Rows the binaries have, matched against this repository's pages ([definitions](generated/inventory/README.md)). Functions count distinct routines: copies with the same name and identical code count once and are Done when any copy is; Copies counts every function row, with the Done ones in brackets.

| Table | Rows | To do | Partial | Done | % Done | Copies |
|---|---:|---:|---:|---:|---:|---:|
| binaries | 276 | 2 | 6 | 268 | 97.1 | - |
| functions | 49751 | 12742 | 30243 | 6766 | 13.6 | 106592 (19937) |
| mmio | 67 | 2 | 8 | 57 | 85.1 | - |
| tokens | 270 | 1 | 1 | 268 | 99.3 | - |
| ioctls | 92 | 0 | 0 | 92 | 100.0 | - |
| ucode | 247 | 0 | 0 | 247 | 100.0 | - |
| spec-registers | 0 | 0 | 0 | 0 | 0.0 | - |

Checklist key `4ebbef67cb15` (276 files in scope); cross-workspace check: crime c7dde701b41d, kona 4f7b988ce39e.
<!-- re-status:end -->

## License

[BSD 3-Clause](LICENSE). The `retools/` scripts started life as gr4's and keep its notice. No SGI binaries in
here; bring your own.

## Credits

James Braid, plus a lot of Claude and Codex reading MIPS disassembly so I didn't have to.

Thanks to -

* Dominik Behr ([@techomancer](https://github.com/techomancer)) for [gr2](https://github.com/techomancer/gr2)
  and [gr4](https://github.com/techomancer/gr4), where the layout and working style come from
* The OpenBSD developers, for their VPro driver
* Everyone keeping SGI manuals, `hinv` dumps and IRIX media online
