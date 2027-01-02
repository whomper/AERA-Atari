# AERA Atari app guidelines

These are the rules every AERA GEM program follows, so the apps feel like one family:
- ECal
- EContact
- EMail
- EFTP
- EHypView
- ClaudeST
- every app after them

The 8-bit programs (EDOS, EFTP_XL) have their own:
[ATARI-XL-GUIDELINES.md](ATARI-XL-GUIDELINES.md).

Each rule says **what** the user sees and **which existing code** is the reference, so a rule is
implemented once (in the shared library) rather than six times.

Words used here:
- **must**: required before a release.
- **should**: expected, unless the app has a stated reason not to.
- **PRG**: the program started from the desktop.
- **ACC**: the desk accessory.
- **Direct connection**: TLS on the Atari itself, without the Gateway (until 24 Oct 2026 "Falcon mode"):
  `TLS.OVL`, 7.4.
- **ST edition**: the build without TLS (`NAMEST.PRG` / `NAMEST.ACC`), until TLS.OVL took its place
  (7.4); EWeb keeps `EWEBST.PRG`, the whole browser built for the 68000.

The last section lists where each app stands today. Step 4 of the roadmap works through it.

**No compatibility code, for now (decided 17 Oct 2026).** Until the apps have other users, nothing
reads old settings names, old file formats or answers older versions: when the family changes a
setting, a file or a protocol, every app moves in step in its next release and the old way is
removed in the same change. When the apps get other users, this rule ends and changes keep the old
way working. **One exception (decided 9 Nov 2026):** an app that changes an INF key may read the old key once, so the
user keeps the window and the font: the new key wins and only the new key is written (6.1, D44).

### Who decides what (decided 31 Oct 2026)

**The owner's part** goes to the owner before the work, as a decision with a short context:
- **New programs and new ideas:** what a program is for, its core capabilities, and how it works with
  the other programs (what one hands another, the messages between them, what it leaves to another).
- **The user experience:** what a user sees and does: the look and layout, the way through a task,
  the words on the screen, the icons, the defaults. A change to it that nobody asked for goes to
  the owner first.
- **Phases:** each program's plan is a series of phases (EPDF: 0.2 the ST's speed, 0.3 big
  documents, and so on). A session works inside the approved phase and moves to the next only
  when the owner says so. At a phase's end it sends the owner one phase report: what the phase set out to do,
  what was done (the release links), what is left, and the next phase as a proposal.
- **Priorities and conflicts:** which program, phase or piece of work comes first, and what happens
  when programs or sessions pull different ways (a shared resource such as the DSP, memory, a key,
  a port, two plans for one feature). The hub sets out the options and its recommendation; the
  owner decides.
- Packages on the Gateway and the ports, as before.

**The team's part** is how it is made, and it is decided and done without asking: the code and its
structure, the shared code, tests, measurements, fixes, the docs, and releases inside an approved
phase (1.2). The hub settles a technical choice on its measurements when it changes nothing a
user sees and no phase or priority, and tells the sessions; if it does change one of those, it is
the owner's.

### Messages to the owner (decided 12 Dec 2026)

A session writes to the owner only when a milestone is reached (a release out, a phase done, a
body of work finished) or an analysis has reached its conclusion (what was found, the assessment,
what the owner should do), or when the owner has a decision to make. No intermediate steps: no
"started", "running", "landed a patch", "sent X to Y", "nothing for you to do". Work between
milestones goes to the hub, complete, not to the owner. The hub keeps the same rule: it reports
to the owner the milestones and conclusions across the family, not each exchange between sessions.
A turn woken by a background task, a rig's end or another session's message, that reaches none of
these, ends with no text at all: no "still running", "nothing needs your decision", "waiting for
X" line, and never the same status line twice.

### The machines

- **The 68000 machines:** an ST or STE with 1 MB or more, TOS or EmuTOS, STinG through a serial line
  or a cartridge network adapter, the Gateway for encryption. Every 68000 build runs here, and every
  program is made for it (TLS.OVL stays on the disk, 7.4). One exception (decided 23 Oct 2026): EWeb's ST edition (EWEBST.PRG) is
  made for a 4 MB ST (the `ST` machine), not 1 MB; a browser needs the memory. EWeb's program
  (EWEB.PRG) runs on every Falcon from 0.28, the stock 4 MB one (`Falcon-4`) included, but there on
  its own: beside the four accessories 1.5 to 1.6 MB is left and EWEB.PRG needs 1.74 MB to load
  (EWeb's figures, 31 Oct 2026), so TOS won't start it; with them it takes 14 MB or TT RAM. Decided
  31 Oct 2026: the whole family loaded at once on a 4 MB machine is not a goal (it would leave
  too little memory for ST software), so no program is cut down to fit beside all the
  accessories there, and the hub's `acc_all.py` runs EWEB.PRG on `Falcon` (with an accelerated Falcon's
  memory), not `Falcon-4`. Every other app's ST edition still runs on a 1 MB ST (`ST-1`).
  **The accessories are not run on a 4 MB machine at all** (decided 4 Nov 2026: no accessory runs
  on a 4 MB machine): the 4 MB `ST` and `Falcon-4` stay targets for the programs (each runs there on its
  own and meets its speed times), but nothing is made to fit beside ECal's, EContact's, EHypView's and
  EMail's accessories on them, and the hub's `acc_all.py` no longer runs there. EWeb stays the one
  exception on the ST side (its ST edition, 4 MB `ST` only, frozen after 1.0, section 8).
  - **Every 68000 build compiles with `-fdisable-tree-bswap`** (EHypView, 17 Oct 2026). GCC 13's
    bswap pass joins byte reads into one word or long read (`p[0]<<24 | p[1]<<16 | ...`,
    neighboring byte fields), even with `-mstrict-align`; on a 68000 that is an address error
    whenever the address is odd. `-fno-store-merging` covers only stores. The flag turns off that
    pass alone, and GCC says so in one note per file ("cc1: note: disable pass tree-bswap ..."),
    which is not a warning. Not `-fno-expensive-optimizations`: it also stops the pass, but GCC 13.3
    miscompiled EHypView's index scanner with it. Check: `be32()` and neighboring byte fields
    compile to `move.b` reads.
  - **libgcc is 68020 code** (EPDF, 27 Oct 2026). A 68000 build takes the helpers GCC calls from
    common's `atari/tos.c` (`__mulsi3`, the divisions, `__clzsi2` and `__ctzsi2` for
    `__builtin_clz`/`__builtin_ctz`), never libgcc's, which fault on an ST (`bfffo`: an illegal
    instruction). Check a build for `.short` and 68020 instructions with
    `m68k-linux-gnu-objdump -d -m m68k:68000`. **68030 code that runs on a stock Falcon has no
    FPU instruction:** `-m68030` alone means a 68881, so code with floating point in it (EPDF's
    FreeType) compiles with `-msoft-float`, or GCC uses the FPU and saves its registers in
    prologues, and a Falcon without a 68882 stops with a line-F exception. Only code loaded once
    the `_FPU` cookie says there is one (EWeb's `EWEBJS.OVL`) uses `-m68881`. Check with
    `m68k-linux-gnu-objdump -d` (no `fmove`, `fmovem` or other `f` instruction); TLS.OVL has none.
  - **No word or long at an odd stack offset** (27 Oct 2026). GCC fills an initialized char array
    on the stack with long moves, and clears its tail with `clr.w`, at the array's own offset,
    odd or not, `-fno-store-merging` notwithstanding: an address error on a 68000 when the code
    runs (common's accmem at boot, EMail's Settings). An initialized char array on the stack
    gets `__attribute__((aligned(4)))`, or is filled by `strcpy`. `make test` runs
    `common/tools/oddaccess.py` over every 68000 ELF it builds and fails on any find.
  - **Only the code that is called is linked** (1 Nov 2026): every program and accessory is built
    with `-ffunction-sections -fdata-sections` and linked with `--gc-sections`. common's drawing
    paths (text.c, panebar.c, dialog.c's DLG_CPU, offdraw, click.c) grew EMAIL.PRG by 20 KB in
    1.72, enough to bring a 1 MB ST with EMail's accessory under EMail's 300 KB; the flags took
    10 KB of it back (ECal's accessory 8.6 KB). A release says its resident size (text + data +
    bss) against the last one's.
  - **A program built for the 68020 or better says so on an ST** (27 Oct 2026: EUPDATE.PRG and
    EWEB.PRG went back to the desktop on TOS 1.04 without a word, dead in `appl_init`'s 68030
    binding before their own check). Its `main()` is common's `atari/cpucheck.c`, the one file
    built `-m68000`: on a 68000 it shows the program's `cpu_alert` and quits, elsewhere it calls
    `app_main()`. Every such program has a rig on `ST:mono` that sees the alert and the desktop
    again. A program with a FireBee edition of its own also defines `cpu_cf_alert`, naming that
    edition: where the jar has `_CF_` (FireTOS's `_CPU` of 60 passes `cpu_need`, and the 68030 code
    after it dies at its first 64-bit `mulu.l`: EWeb, 15 Nov 2026, on the FireBee stand-in) it is
    shown and the program quits. A program without one goes on as before (weak, AERA-Atari after
    9a8c7c9; `common/tests/coldfire`'s `test_cpucheck_c`).
  - **`appl_getinfo` only where the AES has it** (28 Oct 2026): TOS 4.04's AES (3.40) answers it
    with "Illegal AES function call" (EMail's first try at an `SW_DEFDIR` start). Common's
    `appl_getinfo()` asks only on AES 4.0 and later, with the `?AGI` cookie or under MagiC, and
    gives 0 elsewhere; call it, never the AES trap directly.
- **An accelerated Falcon, the fast end** (16 Oct 2026), where releases are tried on hardware (the speed they are
  measured by is the stock machines', below): a Falcon030 with
  a **DFB1** accelerator (a 68030 at 50 MHz with a **68882** maths coprocessor and **128 MB of TT
  RAM**), **NetUSBee** for the network, the Falcon's **DSP**, and for sound a **SoundPool FDI** on
  the DSP port (S/PDIF out, with its own 44.1 and 48 kHz clocks; its FDI program sets it up at boot;
  31 Oct 2026). What follows from it:
  - code and data belong in TT RAM (`PRGFLAGS=7`; the heap prefers it already). Only what the
    hardware reads stays in ST RAM: the screen, and bitmaps the VDI copies (`st_ram()`; the blitter
    can't reach TT RAM);
  - a Direct connection (TLS on the Atari, 7.4) is the way out, without the Gateway: EMail's `tools/tlsbench` measured
    a 5 s handshake on a 50 MHz 68030 in fast RAM, and about 1.5 s with RSA on the DSP;
  - a 68030 build has the CPU's own 32-bit multiply and divide (the 68000 build calls routines in
    `tos.c`) and reads longs at any address; the 68882 helps floating point only, which no app uses
    today;
  - in Hatari, the nearest is the `Falcon` machine below (32 MHz is Hatari's most);
  - The reference set-up is 640x480 with 16 colors, sometimes 256, with **TOS 4.04** and **NVDI 5** (17 Oct
    2026). The NVDI copy, 5.03, is with the hub (19 Oct 2026), outside git as the TOS images are:
    `m.nvdi()` in `machines.py` installs it, with its ASSIGN.SYS, drivers and Bitstream fonts.
    **Every session has them** (decided 15 Nov 2026): the cloud environment's setup script fetches a
    ZIP (its link kept in that script and nowhere in git) at each fresh container and puts TOS
    1.04, 1.62, 3.06 and 4.04 in `~/.aera/tos` (`tos104us.img`, `tos162.img`, `tos306.img`,
    `tos404.img`) and NVDI 5.03 in `~/.aera/nvdi/x`; a session that started before it (or whose
    container was kept) runs the same lines itself, as the hub sends them. Never in git, never in a
    test's `hd` left behind, never sent anywhere else. Rigs that run without them say so ("stand-in,
    EmuTOS") and are not a release's record when they could have run. **Each session runs its own GEM rigs on them
    (and under NVDI where it has it) before a release**, and sends the hub the commit
    and its results. The hub doesn't repeat them: it runs the family checks (`acc_all.py --use`, the
    programs together) and the NVDI runs a session can't, then says "clear" or what failed. CI stays
    on EmuTOS. GDOS fonts are used in every
    program, not only the accessories, so each program's font rig runs under NVDI
    (`AERA_WITH_NVDI=1`, on `Falcon` and `Falcon-4`). Under NVDI, `machines.py` adds Hatari's
    `--fast-boot` (TOS's memory count and NVDI's font scan together outlast a rig's boot wait on
    `Falcon-4`). NVDI's 16-color palette is not TOS's: its light gray, pen 8, is 851 851 851
    (TOS: 733) and its dark gray, pen 9, 502; a color pick must not take 851 for white
    (EContact 1.51 drew a selected bar black).
- **The test machines** (decided 17 Oct 2026): every rig starts Hatari through
  `common/tools/machines.py` with one of these names, never with Hatari options of its own, and its
  report names the machine and the TOS (`describe()`):

  | Name | Machine | Screens (first: the default) | real TOS |
  |---|---|---|---|
  | `ST` | a 1040 ST: 68000 at 8 MHz, 4 MB | `mono`, `med`, `low` | 1.04 |
  | `ST-1` | the same with 1 MB, the smallest the family runs on (EWeb's ST edition: `ST`, 4 MB) | `mono`, `med`, `low` | 1.04 |
  | `STE` | an STE: 68000 at 8 MHz, 4 MB, 8-bit DMA sound (EPlay's; added 7 Nov 2026) | `mono`, `med`, `low` | 1.62 (decided 7 Nov 2026; EmuTOS where `tos162.img` is not in `~/.aera/tos`) |
  | `TT` | TT030: 68030 at 32 MHz, 68882, 4 MB ST RAM + 16 MB TT RAM | `ttmed`, `mono`, `med` | none (EmuTOS) |
  | `Falcon` | an accelerated Falcon: 68030 + 68882, 14 MB ST RAM + 128 MB TT RAM, DSP, VGA | `16`, `256` | 4.04 |
  | `Falcon-4` | a Falcon030 as sold: 68030 at 16 MHz, no FPU, 4 MB ST RAM, no TT RAM, VGA | `16`, `256` | 4.04 |
  | `FireBee` | a stand-in, not a FireBee: a Falcon with a 68060 and its FPU, 14 MB ST RAM + 128 MB TT RAM, no DSP, VGA, with FireTOS's cookies (`C:\AUTO\FBSTAND.PRG`; added 15 Nov 2026) | `16`, `256` | none (EmuTOS always: TOS 4.04 runs no 68060) |

  - Each machine has its own settings: its own NVRAM (no rig's settings leak into another's) and the
    Falcon's screen mode, which a real TOS 4 takes from `C:\NEWDESK.INF`.
  - The app sessions test on EmuTOS 1.4 (fetched and checked by `machines.py`). The real TOS
    images (TOS 1.04 from an ST, TOS 4.04 from a Falcon) stay with the hub, outside git: the hub
    runs each release candidate on them before it is released.
  - The network on any machine and TOS: `m.network()` puts FAKESTNG in `C:\AUTO` and starts
    `serial_bridge.py` on the serial port. FAKESTNG makes the cookie jar TOS 1.04 lacks and turns off
    the XON/XOFF TOS 1.04 starts with (it took 0x13 bytes out of the frames).
  - With TOS 1.04, `C:\AUTO\BOOTC.PRG` makes C: the boot drive, as a hard disk driver on a real ST
    does (Hatari's C: is no hard disk to TOS 1.04, which would count A: and send programs looking for
    their files to an empty floppy drive).
  - An ST has no clock: on `ST` and `ST-1`, `C:\AUTO\CLOCK.PRG` sets this computer's date and time
    at boot, as one does on a real ST from the Control Panel (from ECal's rigs). Rigs drop their own.
  - **`FireBee` is a stand-in** (15 Nov 2026): on a FireBee the family's 68000 programs run under
    FireTOS, which says `_CPU` 60 and `_CF_`, and there is no DSP. Two faults shipped because no rig
    looked like that (EContact loaded PIC.OVL for `_CPU` >= 20; `ovl.c`'s cache flush ran `movec
    cacr`, which a ColdFire lacks). `C:\AUTO\FBSTAND.PRG` sets `_CPU` to 60, adds `_CF_` and clears
    `_SND`'s DSP bit (bit 3), in place, or in a bigger jar it keeps resident when TOS's is full.
    It catches what a 68000 build does when it finds a FireBee: the `_CF_` paths (`tls_ovl.c`
    loading `tlsfb.ovl`, `pic_ovl.c` leaving PIC.OVL out, `ovl.c` pushing each cache line with
    `cpushl`) and any test of `_CPU` or the DSP that forgets the FireBee. It cannot catch ColdFire
    code (TLSFB.OVL, EWEBFB.PRG: `common/tests/coldfire` runs common's under `qemu-m68k -cpu
    cfv4e`), FireTOS's own emulation of the 68000 instructions a ColdFire lacks (the stand-in runs
    them as a 68060), nor the FireBee's hardware: a tester's FireBee is still the record.
    `common/tests/firebee/run.py` checks the machine from inside.
  - Which machines a change passes: a 68000 build on `ST-1` and `ST` (`mono` and `med`); the
    68030 code (the Falcon editions, BearSSL, EHypView's color) on `TT` and `Falcon`; drawing and
    pictures on `Falcon:16` and `Falcon:256` too. AES messages and drag and drop also under MiNT
    and XaAES (`common/tests/xaaes`).
  - **On a 1 MB ST, one big program or accessory at a time** (decided 19 Oct 2026): EMAIL.PRG (a
    422 KB image) doesn't start beside EContact's accessory (ECONTST.ACC holds 440–665 KB there:
    the program found about 120 KB free). The READMEs say so: EMail with EContact's accessory needs
    2 MB or more; on a 1 MB ST, EMail with ECONTACT.PRG. Two of the ST accessories don't fit
    either (22 Oct 2026): TOS 1.04 leaves about 920 KB, and ECALST.ACC (433 KB with its BSS)
    and ECONTST.ACC (487 KB) both load, leaving the AES nothing, so the ST halts at boot
    ("double bus error"). On a 1 MB ST, one of them; the other as a program.
  - **All the accessories at once** (decided 19 Oct 2026; changed 4 Nov 2026): ECal, EContact, EHypView
    and EMail's, their latest releases, loaded together on `Falcon` (14 MB ST RAM + TT RAM, TOS 4.04,
    with and without NVDI): `common/tests/family/acc_all.py`, run by the hub. Not on the 4 MB machines
    (`ST`, `Falcon-4`) any more: see the 68000 machines above.
- **A 68000 and a 68030 build** (an open question, 16 Oct 2026): each app is measuring what a build
  for the Falcon above would gain over the 68000 one. The family's names and rules for two builds
  come here once that is known.

### Speed: the stock machines set it (must; decided 26 Oct 2026)

Decided 26 Oct 2026: speed governs the design and the code of every AERA app, as most STs in use
have no 68030 and no accelerator. The apps were slow on a real Falcon with its accelerator switched off,
screen redraws above all.

- **Design and code are judged on the slow machines:** `ST` and `ST-1` (a 68000 at 8 MHz) and
  `Falcon-4` (a stock Falcon: a 68030 at 16 MHz, only ST RAM, which it shares with the screen, no
  FPU). An accelerated Falcon is where a feature must be fast, not where it is measured. A design that can't meet
  the times below on these machines is changed before it ships. When the change would alter what the
  user sees (the look, a feature left out on slow machines), it goes to the owner with the numbers, to
  decide.
- **Optimizing must not break anything** (decided 13 Nov 2026: with so much optimizing going on, extra care
  that it creates no regressions). Every speed change is written with extra care and
  proved before it ships:
  - **What it draws is the same:** a change to drawing leaves every pixel as it was; compare screenshots of
    the old and the new build (the app's rigs, common's `tests/text`, `pixel` rigs) on `ST:mono`, `ST:med`,
    `Falcon:16`, `Falcon-4:256` and under NVDI where the images are there, and name any difference.
  - **What it computes is the same:** a change to a loop, a parser, a layout or a codec is checked against
    the old code's output on the same inputs (the app's corpus, the fuzz inputs, the host tests), byte for
    byte, and its tests keep passing, with a new test for each path it adds.
  - **Nothing else gets slower** (decided 13 Nov 2026, after the apps were found to feel slower and slower): the
    whole speed rig runs before and after as one paired run, every row, not only the row aimed at, on the reference
    configuration (`Falcon-4:256` with NVDI) and the ST. A speed change ships only if no row is slower beyond the
    rig's one tick (5 ms) across the pairs; a row that holds slower is fixed or the change is reverted, never
    accepted. The one exception is a fault fix the user sees (a wrong picture, a doubled row), and its cost goes to
    the owner first.
  - **The rest of the app's rigs run** for the area touched (files, keys, the accessory, MiNT/XaAES where a
    dialog or a window is touched), not only the speed rig; memory is measured where the 1 MB ST or a
    stock Falcon is tight (EContact's 350 contacts, EWeb's big page).
  - **One change at a time, small, reversible:** each optimization is its own commit with its numbers (the
    `AESGAP` stretches before and after) and the checks that proved it. A fault found afterwards is fixed
    forward by a release at once, before any other work.
  - **Where no real TOS or NVDI is in the session,** say "stand-in" and leave what only the real ones can
    show to the hub's family check.
  - **The speed rig proves what it times** (13 Nov 2026: EFTP's, EMail's, EPDF's and EHypView's rigs had
    rows timing the wrong item or nothing): every wait fails the run when it times out (common's
    `Rig.start` does, 0d1b1ac), and every row checks that it opened, moved or showed what its name says
    (a trace line, the server's own log, the window's pixels changed) before its figure is used. A rig closes
    a dialog with Undo, never Esc: Esc empties the text field with the cursor and the dialog stays open (3.5;
    ECal's rig timed keys typed into an open dialog, 2.47-2.49).
- **The clock is a trap call** (13 Nov 2026, EContact's measurement): `tos_ms()`/`pf_ms()` go through
  Supexec, about 0.06 ms a read under NVDI on a stock Falcon and more where a network driver hooks the
  XBIOS. Don't read it per item in a loop: every 16 items or so on a 68020 or better (EContact's search:
  160 ms of 2,000 reads), and measure on the 68000 before changing it there.
- **The hot loop is pinned by link order** (decided 13 Nov 2026: the link-order recipe in every app; EPlay's
  measurement): on a 68030 (256-byte instruction cache) a row could move 10-35 ms when unrelated code moved
  (EPlay, EContact, EFTP). Each app's Makefile lists the objects of its main flows' hot loops first, right after
  crt0 and the startup assembly (common's `link.ld` keeps input order: `*(.text .text.*)`), so a change elsewhere
  can't move them. Code and flags stay as they are; the 68000 builds may keep their order (no cache there). Done
  as its own commit with a paired whole-rig run on `Falcon-4:256` with NVDI and the hot loop's figure before and
  after; an app whose startup objects change size may add `aligned(256)` on the group's first function. Pick
  the group from a profile of the 68030 build, not the ST's; a group that makes any row slower is reverted
  (EMail's first group, 13 Nov: a line 30 -> 40 ms). Where the hot path is a few functions inside a big file,
  mark them with common's `HOT_CODE("NNname")` (`src/hotcode.h`) and link with `-Wl,--sort-section=name`
  (EPlay 1.34).
  A fast path for one machine or screen mode added inside a shared hot function is `noinline`
  (`__attribute__((noinline))`), so the other machines' loops keep their places in the 68030's cache: ST
  medium's unrolled cells, inlined into `text_plain`, made every Falcon's text 20 % slower with the same
  instructions (common 298d3f1, EPDF, 14 Nov 2026).
- **What the user waits for: the longest stretch** from the event that started it to the program's
  next event call (`-DAES_PROFILE`'s `AESGAP` lines, `common/atari/gem.c`). It is measured on
  `ST:mono`, `ST:med` and `Falcon-4:16` with real TOS 1.04 and 4.04, and on all three also under
  NVDI with one of its GDOS fonts: the Atari community runs NVDI on its STs too (decided 2 Nov 2026).
  `Falcon-4:256` is measured where the app draws in 256 colors.

  | The user | Longest stretch |
  |---|---|
  | types a letter, moves the cursor, ticks a box, clicks a row or a button | 50 ms |
  | scrolls one line or row (an arrow; a wheel is not wanted unless it is decided so, ui/WINDOWS.md 1.3); held, at least 15 rows a second | 50 ms |
  | scrolls a page (Shift+arrow, a click in the track) | 150 ms |
  | opens a menu entry's dialog, a pop-up or an alert | 150 ms |
  | on an 8 MHz ST in low or medium resolution (`ST:low`, `ST:med`), opens the About box | 200 ms |
  | on a stock Falcon in 256 colors (`Falcon-4:256`), moves or inverts the whole window: a line scrolled, Select all | 80 ms |
  | on an 8 MHz ST (`ST`, `ST-1`), opens a dialog that covers about half the screen or more (Settings) | 300 ms |
  | has the main window drawn whole at its size (opened, topped, uncovered) | 300 ms |
  | moves or resizes a window: what comes into view drawn | 300 ms |
  | opens the accessory from the Desk menu: its window drawn | 500 ms |
  | starts the program from C:: its window drawn | 2 s |

  The big dialog's time was decided on 1 Nov 2026: saving and filling the screen under a dialog the
  size of EFTP's Settings takes some 85 ms of an 8 MHz ST's memory speed alone, and the CPU's drawing
  (common's `dialog.c`) brought Settings from 370 to 270 ms. It stays 150 ms on the Falcon, and for
  smaller dialogs on the ST.

  The About box's time on an ST in color was decided too (2 Nov 2026): its picture and frame cost an
  8 MHz ST four planes' worth of memory where ST high has one, and common's `aboutbox.c`, drawn in
  memory and shown whole, opens in 140 ms in ST high and some 185 ms in ST medium (EPDF 0.5). The
  other way to 150 ms, drawing straight onto the screen, would show the box build up. It stays
  150 ms in ST high and on the Falcon.

  The whole window moved or inverted in 256 colors was decided on 16 Nov 2026 (the hub's recommendation):
  a stock Falcon's text window of some 600 x 420 at 8 planes is 250 KB read and 250 KB written over
  the ST RAM bus it shares with the screen, about 60 ms however it is coded (common's `scr_rows` is
  movem blocks at the bus's rate; NVDI's XOR the same: EPDF's gemprof, 16 Nov). Moving it in two
  halves would bring a line under 50 ms but show a seam for a frame, the kind of artifact the planar
  copy was made to remove (the color lines reported on 14 Nov). So 80 ms there: the bus and a turn. Every
  other row keeps its time on `Falcon-4:256`, and 16 colors and the ST keep 50 ms for a line.

  Longer jobs (a sync, a load, a search through everything, a page laid out) never run as one
  stretch. They run in slices (`common/ui/bgwork.c`, as 2.2's accessories do), so a key or Esc is
  answered within 100 ms. Progress is shown at least every 250 ms, and the log says what the job took.

  **Drawing is not such a job: it runs in one piece, as fast as it can be (decided 4 Nov 2026).**
  Answering keys and other events in the middle of drawing on the screen made a poor experience for
  the user; drawing on the screen is to be as fast as possible in every app.
  - A redraw (a window, a pane, a list page, a dialog, a message shown, the About box, what a scroll
    or a move brings into view) is drawn from start to end with no event call, no `bg_step` and no
    "a band, a line or a pane a turn" in between. Keys and clicks that come meanwhile wait in the
    AES's queue and are answered when the picture is whole. The user sees the picture appear once,
    never build up, and never sees a half-drawn window answer a key.
  - Drawing is made fast, not split: draw only what changed, common's fast paths (`text_plain`,
    `scr_rows`, `scr_fill`, `scr_xor`, `text_n`), off-screen where it measures faster, each pane's
    work done once. The times in the table are what the rig measures and what an app aims at, not
    a reason to cut a picture into turns. When a picture takes longer than its time, the app makes
    the drawing cheaper and reports the number and what it tried to the hub; it does not slice it.
    Every change to drawing still gives its `AESGAP` stretches before and after.
  - **A rule never costs speed** (decided 4 Nov 2026: the rules must not cost
    speed, rather improve it). Drawing whole is done together with drawing that is at least
    as fast as before: a row of the speed rig that gets slower by the change (a line scrolled, a page
    scrolled, a page shown, Select all) is not a finished change. The app makes the drawing cheaper
    until the row is no worse than before the change, on `ST:mono`, `ST:med`, `Falcon-4:16` and
    `Falcon-4:256` where it draws in 256 colors, and the hub does not clear a candidate that is
    slower. What a change could not recover goes to the owner with the numbers.
    "No slower" is the user's wait: the time from the key or click to the moment the result is on
    the screen whole (for a draw in pieces, to the last piece). A whole draw's single stretch is
    at least its drawing, so the stretch of a row that was split before may grow; that is not a
    slower row while the time until the result shows is no longer than before. The rig prints both
    (the longest stretch and the time until the result shows), and a candidate gives both, before
    and after (EPDF, 4 Nov 2026).
    A row that is one redraw (a row played, Next, Delete, a folder opened) is therefore judged by
    that time until the result shows, which may not be later than the version before, and its
    stretch limit is 300 ms; rows that are not a redraw (a key answered, a button pressed) keep
    their 50 ms (EPlay 0.23, 4 Nov 2026: time to the whole picture 45 to 165 ms, equal or shorter
    than 0.22; its stretches rose to 50 to 90 ms because the pieces are now one).
  - **A draw longer than 300 ms is drawn in pieces** (decided 4 Nov 2026: option B, after the
    EWeb ST edition's numbers: whole, a page load or scroll on an 8 MHz ST froze the program for
    1.3 to 3.3 s; sliced, the same work builds up while keys are answered within 0.1 s, at the
    same total time plus a small pause cost). So the rule above is for draws of 300 ms or less:
    those are drawn whole, in one stretch. A draw whose whole stretch would pass 300 ms on the
    machine it runs on (the app knows from the rows and the machine: the ST's page loads and
    scrolls, a stock Falcon's biggest pages) is drawn in pieces of at most 100 ms, each piece
    whole, a key or click answered between pieces. The app measures both ways on `ST:mono` and
    `Falcon-4:16` and reports the total time to the finished picture, whole against pieces: the
    pieces may cost no more than 10 % in total.
    **Pieces are in effect only where they are no slower** (decided 4 Nov 2026, later: a family
    rule that slows EWeb's pages down is a decision to be taken on purpose; speed only ever goes
    forward). Where a
    draw in pieces finishes later than the same draw whole, even by the 10 % above, the app draws
    whole until its drawing is faster and the pieces are no slower, then switches them on; a
    slowdown is accepted only when the owner decides it with the numbers at hand. **EWeb draws
    pages whole (as 0.69) for now**; its pieces' code stays, off, and its speed build measures
    them (`DRAWPIECES=1`, `speed.py --pieces`). The hub takes EWeb's figures whole.
    **Exception, EWeb's ST edition (decided 4 Nov 2026):** its pieces are up to 300 ms, the Falcon's
    stay 100 ms. EWeb measured the cost: on an 8 MHz ST each turn between pieces is about 40 ms
    (screen lock, mouse, rectangle list, the AES's turn) against about 45 ms of drawing in a
    100 ms piece, so pieces of 100 ms cost +58 to +105 % in total (ST:mono: news 3310 whole,
    5819 in pieces), where the Falcon's cost +2 to +9 %. An app whose pieces cannot meet the
    10 % at 100 ms measures larger pieces and puts the figures to the owner.
    **On the 8 MHz ST, a window's redraw is drawn whole** (decided 19 Nov 2026: drawn whole on the
    ST, after EMail's and EFTP's figures: EMail's main window 480 ms whole against 865-1,035 in
    100 ms pieces and 535 a pane a turn; EFTP's window shown 40-60 % later in pieces). Where the
    pieces can't meet the 10 % on the ST, the app draws whole there, at whatever its stretch, and
    says so in its speed rig's rows; the Falcons and TT keep the rule above (whole at 300 ms or
    less, which every app's redraws already are). EWeb's ST edition keeps its exception. Also
    decided (EMail): a dialog the AES draws in one call (objc_draw) stays one piece (330 ms on
    ST:mono, Settings); a window's slider may come a turn after its scroll when drawing it with
    the scroll would take the scroll over its time.
  - What stays in slices is work that is not drawing: a sync, a load, a search, a page laid out,
    a folder's tags, a decode. Its result is drawn in one piece when ready, or one finished part at
    a time, each part in one piece.
  - Drawing that was split across turns for the old rule (EContact's `win_redraw_bands`,
    `win_open_bands`, `uncover_bands`; EMail's message shown "in the next turns"; a pane drawn a
    text line a turn) is drawn whole instead: in the apps in focus now, in the others when the owner says
    (section 8, maintenance).
- **How the family meets it:**
  - **Draw only what changed.** Redraw only the AES's rectangles, clipped to them, and only the part
    a change touches: a row, a field, a tick, never the whole window. To scroll, move what stays
    on the screen (`vro_cpyfm`) and draw only what comes in (EContact's `win_scroll`). Set the
    clip to the area moved before the copy: TOS's VDI clips raster copies to the last `vs_clip`
    (TOS 1.04 and 4.04), as NVDI does, so a copy after a row's redraw moves only that row
    (EFTP's Transfers pane, 26 Oct 2026). An accessory's window is no exception.
  - **Off-screen drawing only where it is faster.** Drawing into memory and copying it to the screen
    (ECal's and EContact's `win.c`) costs a whole copy of the window on every redraw. On
    `Falcon-4:16` that is up to 150 KB through the RAM the screen shares. Each app measures both
    ways on `Falcon-4` and `ST` and keeps the faster, per machine if they differ. Flicker-free
    drawing is not worth a slower redraw.
  - **Text a run at a time.** `v_gtext` gets a whole line or field, not one character at a time.
    A font's widths are measured once (a table), never with `vqt_extent` per letter, and lines are
    laid out once and kept until the text or the width changes.
  - **A GDOS font too.** Draw a run with one `v_gtext`. When the font's advance is a fraction of a
    pixel off its cell, use one `v_justified_n`, fitted to the cells (EMail's `cells_mode`). Never
    draw one letter to a cell. Measured on `Falcon-4:16` under the NVDI copy, 39 letters
    (`tests/speed/vdt.py`, 26 Oct 2026):
    - the system font: 1.1 ms;
    - FreeMono 10 pt as one run: 3.6 ms;
    - FreeMono a letter at a time: 19.5 ms;
    - FreeMono the first time each letter is drawn (NVDI makes its glyphs): 26 ms.

    A vector font stays about three times the system font's cost even in runs.
  - **Text on a byte.** Start text at an x that is a multiple of 8 (a window's work area at x 1
    isn't one). So a window's work area is put on a multiple of 8 across when it opens and when
    it is moved or sized (the window lands up to 7 pixels from where it was dropped), text margins
    are 8 pixels, and columns sit on 8-pixel steps (decided 26 Oct 2026). Measured with
    `tests/speed/vdt.py`, 39 letters of the system font:
    - TOS 1.04 on `ST`: 36.5 ms a pixel off a byte, 5.4 ms on one;
    - TOS 4.04 on `Falcon-4`: 9.1 ms against 3.4 ms;
    - NVDI: no difference.

    Alignment comes first (decided 31 Oct 2026): where text is laid out by the AES or lines up with
    other text (a dialog's labels, tabs, buttons), it stays where it is, and the speed comes from
    drawing it faster there (common's text routines at any x), never from moving a label a few
    pixels onto a byte.

    Bold and light by `vst_effects` cost as much as text off a byte or more (EFTP: bold 45 ms on
    the ST; EMail: bold 4 times plain on a stock Falcon, 9 times on an ST, even on a byte), so keep
    them to a few words, never a list's rows. With the system font on TOS's own VDI, bold and
    underline go through `text_fx` (`common/ui/text.c`): plain text, then a raster copy and a
    line, the same pixels as TOS's on TOS 1.04, TOS 4.04 and EmuTOS (`tests/text`). Where
    `text_fx_fast` says no (NVDI, a GDOS font), text laid out in fixed cells is made bold by
    `text_bold_strike` (the plain text struck again a pixel to the right, transparent), never by
    `vst_effects`: NVDI's bold widens each letter, and the next run covers the last ones
    (EHypView 1.30, 27 Oct 2026). A row's state (unread, new) is a mark in its first column and
    blue where there is color (the theme's blue, the pen nearest to blue: under NVDI pen 4 needn't
    be blue; EMail), not bold (decided 26 Oct 2026: EMail's unread
    messages). Clip the VDI to the AES's rectangle (or the pane in it), never to the one row
    being drawn. The area asked for only chooses what to draw.
  - **Text through `text_n`.** TOS's VDI draws text the slow way when the clip's right or bottom
    edge is less than 2 pixels past it, even text wholly inside the clip: ten lines of 78 letters
    took an `ST` 637 ms with the clip tight round them and 100 ms unclipped or with room past
    them, `Falcon-4` 161 against 63 (EHypView and EFTP, 26 Oct 2026). A row redrawn alone, or a
    redraw's rectangle, often ends right at the text, so text goes through `common/ui/text.c`:
    `text_clip` and `text_noclip` in place of `vs_clip`, and `text_n`, which leaves text with
    room as it is and otherwise draws the letters wholly inside the clip with clipping off and
    only the one cut at each side with it on (`ST` 111 ms, `Falcon-4` 60, TT 27; `tests/text`
    checks the pixels are TOS's). It works for the system
    font on TOS's own VDI (NVDI clips fast), with text aligned to the cell's top. A row showing fewer than 3 pixels needs no text. Dialogs and popups are put on a multiple of 16 pixels across for the same
    reason (`dialog.c`, `aboutbox.c`, `popup.c`).
  - **A box gives back what it covered.** On TOS a dialog, an alert, a popup or the About box
    keeps the screen under it (`dlg_under`) and puts it back as it closes. The windows under it
    are not drawn again, which used to take seconds on a stock Falcon (a screen recording, 26 Oct
    2026). Copy whole words (x and width on multiples of 16): TOS 1.04 copies a block that
    starts inside a word a bit at a time. An app whose content changed while the box showed
    draws it again itself.
  - **A box shows whole.** A box of many parts (the About box, `aboutbox.c`) is drawn in memory
    and copied to the screen at once, never seen being built up (decided 26 Oct 2026): with TOS's
    VDI the logical screen is moved to a buffer of the box's rows while it is drawn, once a test
    pixel shows the VDI draws there. On an ST plain memory copies of the rows beat the VDI's
    raster copy, but TOS's fills beat a C loop: measure before moving drawing to the CPU.
  - **The 68000's costs.** Keep these out of every per-pixel, per-character and per-row loop on a
    68000 build:
    - 32-bit `*`, `/` and `%`, which are routines in `tos.c`;
    - long shifts by a variable;
    - floating point;
    - `snprintf`, which takes an ST 2.9 ms a line (EContact).

    Use tables and work done once instead. And never `malloc` per item: keep a buffer and reuse it.
  - **The VDI and the AES do the drawing.** Fills, lines, text and copies go through the VDI, which
    NVDI makes fast. Pixels are poked by hand only where that was measured faster: pictures, and on
    TOS's own screen (no NVDI, interleaved planes, the system font) common's `text_plain` (plain
    text, 2.6 times as fast on an 8 MHz ST, a row cut at a window's foot at no extra cost),
    `scr_rows` (a scroll's rows, 1.6 times) and `scr_xor` (a selection inverted, twice). Each
    checks once a start that the VDI draws where it writes, gives the VDI's pixels byte for byte
    (`common/tests/text` on TOS 1.04, 4.04 and EmuTOS), and is the VDI's call everywhere else
    (EPDF, 31 Oct 2026).
  - **Work once, keep the result.** Sort once, lay out once, measure once. Change only what changed.
    Files: 6.5.
  - **The DSP on a Falcon** takes any work it does faster than the 68030 (TLS's curves and RSA,
    EWeb's JPEG), with the 68030's own code as the fallback.
  - **The DSP is shared** (decided 31 Oct 2026, with EPlay, which holds it while it plays):
    - a program holds the DSP (`Dsp_Lock`) only while it uses it: a job for its length, a player
      while it plays, never while paused or stopped;
    - nobody waits for the DSP or asks another program to let it go: `Dsp_Lock` refused means the
      68030's code (common's `dspec.c`, `dsprsa.c` and `dspjpeg.c` do so already), slower but never
      failing;
    - a program that can't work without the DSP says so ("The DSP is in use by another program")
      and doesn't try again in a loop. EPlay's MP3 has a 68030 way since phase 2 (decided 1 Nov
      2026: the TT, any 68030, a Falcon whose DSP is busy; its quality following the machine, half
      rate or mono on a stock Falcon or TT, so the music never breaks up), so it plays anyway.
    - a program that takes the DSP's host interrupt (EPlay's player: vector, IVR, ICR) gives it
      back at stop, at quit and on the crash handler's way out, before `Dsp_Unlock`.
    - with an FDI clocked from its S/PDIF input, the 68030's DSP host interrupt (vector 255) brought
      spurious interrupts, a looping click and a stall on a real Falcon (EPlay 0.6: 111 in 10 s), and
      none with the FDI on its own clocks. Feed the DSP from a timer and poll the host port (EPlay 0.7,
      Timer A at 500 a second; common's `dspec.c`, `dsprsa.c` and `dspjpeg.c` poll already), and keep
      a guard for a spurious interrupt. a real Falcon with 0.7: 234 s at 44.1 kHz on the S/PDIF clock,
      no spurious interrupt, 15 granules late of 8,979 frames.
    - no `__builtin_memcpy` (or `memcpy` where the build doesn't say `-fno-builtin`) of 2 or 4 bytes
      to or from an address that may be odd, in code a 68000 runs: GCC 13 for `-m68000` makes it a
      `move.w`/`move.l` whatever the alignment (`-mstrict-align` doesn't stop it), an address error
      on the ST (EWeb 1.10: EWEBST.PRG bombed on any Windows-1252 page with an accented letter at an
      odd place, html.c's four-byte copy). Copy bytes one by one there, or guard the long copy for a
      68020 and later, and pin an even address with a `_Static_assert` where the code relies on it.
    - no TOS call from an interrupt or a timer handler, on any machine: no XBIOS, BIOS or GEMDOS trap
      (Buffptr, Supexec, Setexc...). TOS isn't re-entrant: a tick landing inside the AES's or VDI's
      trap breaks it, and MiNT breaks on a trap from interrupt context at once (EPlay 1.31-1.34 on a
      FireBee rebooted on any GUI action; 1.35 counts the frames by _hz_200 in the tick and reads
      Buffptr in GEM's turn). Read the hardware's registers, or leave the call to the main loop.
  - **The DSP's time is measured on `Falcon-4` only** (EPlay, 1 Nov 2026): Hatari runs the DSP at
    the 68030's pace, so on the 32 MHz `Falcon` profile it has some 3 times the spare time it has on
    `Falcon-4`, where both run as on a real stock Falcon. A DSP figure (a job's ms, a player's spare
    time) is taken from `Falcon-4`, and the real chip's from logs of a real Falcon.
- **Common's fast paths, in every app** (decided 1 Nov 2026: every app uses the fast drawing code).
  Each app uses each of these wherever it draws that thing, and each one only where it is faster.
  The test is the app's speed rig, which must show no action slower than in the release before.
  It is run on `ST:mono` and `Falcon-4:16`, under NVDI, and under NVDI with a GDOS font as the reference
  configuration has it (Courier 14).
  EMail 1.69's lesson: `text_plain` called where `text_plain_state()` is below 0 (NVDI, a GDOS font,
  a multitasking AES) falls back to `text_n` in replace mode, which can be slower than the app's own
  way was. So each fast call is guarded, or its fallback is exactly what the app did before.
  - Plain text: `text_plain` when `text_plain_state() >= 0`.
  - Bold and underline: `text_fx`, `text_bold_strike`.
  - A scroll: `scr_rows`.
  - Inverting (selections, a pressed row): `scr_xor` when `text_plain_state() > 0`. It beats TOS's
    fill on every machine (tests/text, a window's rows: ST 50 ms against 96, Falcon-4 41 against 56).
  - Pen 0/1 fills: `scr_fill` when `scr_cpu_wins()` (TOS's screen and a 68000); the app's own
    `vr_recfl` otherwise, its fill attributes set once. On a 68030 TOS 4.04's fill is as fast or
    faster (EMail 1.72: the long letter 100 -> 120 ms with scr_fill on Falcon-4; tests/text, a
    window's rows: 28 against 37), and scr_fill's VDI fallback reads and puts back the fill
    attributes (`vqf_attributes`), more traps than an app that keeps them (ECal's finding).
    On an ST it wins at any size since AERA-Atari's fill-rows fix (ST:mono, a window's rows 58
    against 76, 320 boxes of 16 x 16 375 against 425).
  - Pane bars by the VDI: `pb_vdi(vdi_h)` after `vq_extnd`.
  - Dialogs on an ST: `-DDLG_CPU` in a program that runs on an ST, never in an accessory.
  - Steady redraws in place (progress rows, clocks, headers): `offdraw`.
  - The About box: common's.
- **Measuring it.**
  - Each app has a speed rig, `tests/hatari/speed.py`, on common's `tests/speed/speed.py`. It
    builds with `-DAES_PROFILE=20`, which also reports the start as `AESSTART`, and does the actions
    above on the machines above:
    - starts the program, and opens the accessory;
    - draws the main window whole (opened, then uncovered);
    - scrolls a line, then a page;
    - types in a field;
    - opens Settings (^,) and closes it with Esc.

    It fails when a stretch is over its time, and prints each action's longest stretch, so the app's
    notes keep a table of them.
  - Hatari's CPU is cycle-exact (its default), but the Falcon's sharing of ST RAM with the screen is
    approximated. A real Falcon with its accelerator switched off is the referee: when it shows
    something slow, its numbers go in the app's notes and the rig gets a case for it. Every
    build keeps its four longest stretches, each with what started it (`aes_slowest()`,
    `common/atari/gem.c`). The app writes them to its log at the end (LOG=1), so a real machine
    says where it waits.
  - A change that touches drawing, a loop over the data or the start gives its stretches on `ST`
    and `Falcon-4`, before and after, in its commit message.
  - **Where the code lands moves a 68030's times** (EMail, 1 Nov 2026): on `Falcon-4` the same
    code shifted by 4 bytes moved EMail's start by 10 ms and a letter by 5, as much as
    `--gc-sections` did; the 68000 shows none of it. Any code change moves the rest, so a
    "nothing slower" comparison on a 68030 allows 10 ms, or times each build at two placements,
    before calling a difference a regression. The flags stay: they save memory at no average cost.
  - **The mouse is hidden through the AES** (`graf_mouse(M_OFF)`/`M_ON`) around drawing, even
    where the VDI's `v_hide_c` would save a few ms (EPDF, 1 Nov 2026: about 5 ms a pair on TOS
    1.04). A multitasking AES (XaAES, MagiC) tracks each program's hide and gives the mouse back
    when it ends or crashes; a hide through the VDI leaves the pointer gone for everyone. Nor is
    the hide skipped because the pointer is elsewhere: the VBL draws the sprite during the blit,
    and a pointer moved in leaves a stale block.
- **Before a release** that changes the GEM side, the speed rig passes on the machines above. If it
  doesn't, the release notes name what is over and the plan.

---

## 1. Identity: names, version, About box

### 1.1 Names
- **Product name.** "E" plus what it is, written as one word with capitals: ECal, EContact, EMail, EFTP,
  EHypView. ClaudeST keeps its name. The same spelling is used everywhere: README, window title, About
  box, Desk menu, help file.
- **Files.** Upper-case 8.3 names from one stem:
  - `ECAL.PRG`, `ECAL.ACC`, `ECAL.HYP`, `ECAL.INF`, `ECAL.KEY`.
  - `TLS.OVL`, the family's, under that name next to every program that makes secure connections
    (7.4), with `TLS060.OVL`, its 68060 build (decided 8 Dec 2026), in the standard package.
  - EWeb's ST edition adds `ST`: `EWEBST.PRG`. (The others' ST editions, `ECALST.ACC`, `ECONTST.ACC`,
    `EFTPST.PRG` and `EMAILST.PRG`, end with TLS.OVL.)
- **Desk menu entry.** Two spaces, `E-` and what the accessory is, in plain words (decided 29 Nov 2026):
  `"  E-Calendar"` (ECal), `"  E-Contacts"` (EContact), `"  E-Hyper View"` (EHypView),
  `"  E-Mail check"` (EMail check), `"  E-Web"` (EWeb). A new accessory's entry is put to the owner. The
  product name stays everywhere else (the window's title, the About box, the AES name, the files).

**On GitHub the owner is not named as the one who asked or decided** (22 Nov 2026; `GITHUB-IDENTITY.md`,
Commits): release notes, commits, comments, docs, code comments and CLAUDE.md say what was decided and
when, never who asked. The author and copyright lines keep the name. Old text is cleaned when next
touched.

### 1.2 Version
- **The `VERSION` file is the version.** It holds `major.minor` (e.g. `1.32`). The same string shows in:
  - the About box
  - the help file
  - any `User-Agent` / `PRODID`
- **A build never changes `VERSION`.** Only a release does: `tools/bump.py` in a release commit, tagged
  `v1.32` by the release workflow.
- **There is no `-dev` label** (decided 15 Oct 2026). Every build shows `VERSION` as it is; a
  build between releases shows the last release's number, and never leaves the build machine.
- **Only formal releases leave the build machine** (decided 15 Oct 2026). Nobody is handed a
  test build, a CI artifact or a build from a branch, not even to try a fix: work
  lands on `main`, and a fix to try on real hardware goes out as a release. CI builds and checks but
  publishes nothing. If a release doesn't work, **fix forward** (below): a new release with the next number,
  never a rollback; a number is never reused or deleted.
- **A rig never says "passed" over a step it skipped** (EContact's 1.78 finding, 7 Nov 2026: a click
  that missed its button left the Font dialog untested, and the rig printed `skipped` and `all
  passed`). A step that cannot run on a machine (no GDOS fonts, say) is reported as `SKIPPED: reason`
  in the result line and counted, and the summary reads `passed, N skipped`, never `all passed`. Before
  such a step is given up, the rig checks that its click did what it should (the screenshot after
  differs from the one before, or the dialog's frame is there): a missed click is a FAIL. A rig that
  clicks fixed pixels says where in its header, and its checks catch the layout moving.
  The focus apps adopt this in their next candidate; the apps in maintenance (section 8) adopt it
  only when the owner ends maintenance, as with any new rule.
- **Releases go out without asking the owner** (decided 23 Oct 2026). When work on `main` is ready,
  the app's session releases it on its own:
  - the repo's own checks pass;
  - the candidate has passed the regression gate (the next bullet): every configuration, no row
    slower, then the hub's family check;
  - its help file is up to date (the gate's step 1).

  It doesn't wait for a yes.
- **Fewer releases, each carrying more** (decided 26 Nov 2026; this replaces "as soon as the work is done
  rather than collecting it" of 23 Oct): an app doesn't release for every single fix or feature. Its
  changes gather on `main` and go out together, so that users get fewer, steadier versions rather than a
  stream of small ones. A release is made when a body of work is complete: the fixes known at the time and
  the features of the phase, each through the regression gate and the hub's family check as one candidate.
  - **The one exception:** a fault that loses or damages data, a security fault, or a crash or breakage that
    stops users working goes out on its own at once (fix forward, below), with only that fix, and its
    notes say why.
  - A fault a user reports is still fixed, with its case in the rigs, but it waits for the next release
    unless it is one of those.
  - Docs, CLAUDE.md and rig changes never need a release of their own (as before).
  - Shared fixes from the hub are taken with the next release, unless the hub names one as the exception.
  - **Nothing known is left in a queue behind a release** (26 Nov 2026): before a candidate goes to the gate,
    the session folds in every known fault and pending item of its own that can be done within a few days.
    Its message to the hub lists what it left out and why, and the hub checks that list before its go. A
    reported fault that is waiting goes into the release then being prepared, not the one after.
  - **A feature ships whole** (decided 6 Dec 2026: fewer releases, the code combined, complete single
    releases first): a body of work is never split across releases to get part of it out sooner, and no
    session proposes such a split. A feature goes out complete, with the fixes made meanwhile, in one
    release; only the exception above goes out on its own.
  The session then gives the owner the release's link in one line, with anything the owner has to do (the Gateway's
  `./update-pi.sh`, say), and sends the hub the link. A bad release is fixed forward, without
  asking. The owner's decisions still go to the owner before the work ("Who decides what",
  above: new programs and capabilities, how programs work together, the user experience, phases,
  priorities and conflicts, Gateway packages, ports). A release inside an approved phase is not one of
  them. A change to the docs alone needs no release of its own: it goes out with the
  next one.
- **The regression gate: every configuration, and no speed lost, before a release** (decided 17 Nov 2026:
  extra care over regressions, as the software has users, so testing across all configurations and no loss of
  performance).
  It replaces 7 Nov's "the hub's checks follow the release". Every candidate that changes code, in every app
  (maintenance or not), goes through, in this order:
  1. the repo's own checks (`make`, `make test`, `make itest` and the rest its CLAUDE.md names), and **the help
     file up to date with the candidate** (decided 12 Dec 2026: an app is released only once its help file is
     updated). The session checks the guide (`docs/GUIDE.md` or the repo's source of the help file) and the
     help front page against the program as the candidate has it: every menu item and key, every Settings
     row, every alert and status line the user can meet, the INF keys, the release's files and the machines
     it runs on. Whatever the candidate added or changed is in the guide, in the screen's own words, and
     nothing the program no longer does is left in it. `make help` builds it and it says the candidate's
     version. The candidate's message to the hub says the guide was checked, with the commit that brought it
     up to date (or "checked, nothing to change"); the hub gives no go without it;
  2. **its rigs on the core six of `standards/TEST-MATRIX.md`'s gate (decided 30 Nov 2026), and the other
     configurations only where the change touches them**, on real TOS images and NVDI (every session has them since 15 Nov: EmuTOS is for development and CI
     only, never the gate's evidence), each one named in the report with `describe()`; a configuration the
     app can't run on is named with why;
  3. **the paired speed run against the last release on the reference configuration and on the stock machines the
     app runs on (`Falcon-4:16`, `ST:mono`)**, the timed build at the shipped layout
     (`common/tools/profpad.py`): no row slower beyond one tick on any of them (098183d); a slower row is
     fixed first, and only the owner accepts one;
  4. **the hub's family check on the candidate** (the real programs together, the accessories' first and
     second boot): the hub answers with go or the faults it found.

  Only then is it released. A fault found anyway, by a user, the hub or the owner, is fixed forward by a new
  release with the next number (at once when it is the exception above; else with the next release, the fix
  first among that session's work); the old release stays, with one
  line in the new one's notes saying what it fixes (no revert, no "withdrawn" notice, no deleting). **Every
  fault a user reports becomes a case in the app's rigs** (or the hub's, for one between programs) in the
  same release that fixes it, run at every later candidate, so it can't come back unseen. A change to the
  docs alone still takes the short path (below).
- **Text-only changes take the short path** (decided 18 Oct 2026). A change to the docs alone
  (README, `docs/`, the guide the help file is made from, CLAUDE.md) is pushed to `main` as soon as
  it reads right and the help file still builds and says the program's version (`make help`, or
  what the repo's own docs check runs). It needs no Hatari rigs, no `make itest`, no machine matrix
  and no run on real TOS, and it doesn't wait for code that is still being tested: push it ahead
  on its own commits. A release that changes only the docs and the help file goes out the same way
  (without asking, as every release); the release workflow's own checks still run.
- **Only the hub tests interdependency and the family** (decided 8 Nov 2026: only the hub tests how the programs work together). **No app tests with another AERA program or accessory** ( replaces 17 Oct's "a test that
  needs another program uses its latest release"). An app's own tests (`make test`, `make itest`, the
  Hatari rigs, the speed rig, the session checks) run the app alone: no other AERA program or accessory
  is loaded beside it, started by it or fetched for it (`getrelease.py` is not used in an app's repo). What
  an app does with another one (PEOPLE, hand-overs, invitations, links, the Help key) is tested against a
  stand-in that the app's repo owns and that plays the other's side of the message or protocol
  (`fakecontact.acc`, `fakecal.acc`, `ASKER.PRG`, `fakeguide` and the like). The real programs together
  are the hub's family checks (`common/tests/family/acc_all.py`, the joint scenarios), on their latest
  releases, as the hub runs them for a candidate. Shared code (`common/`, `xl/`, `gateway/`) is taken as
  source by design; this rule is about programs and accessories. It is enforced: `common/tools/hubonly.py`
  stops `getrelease.py`, `machines.py`'s `accs()` and `acc_all.py` anywhere but in AERA-Atari, so an app's
  copy of `common/` cannot fetch or load another program. A rig that loads the app's own
  accessory and program together (the twin hand-over) is the app alone, and stays.
  **An app tests its own gateway code** (decided 8 Nov 2026: an app tests its own
  gateway code): emailgate, ecalgate, eftpgate, webgate (with aerapens and aerajsc), pdfgate and ClaudeST's bridge
  are the app's protocol. The app runs them from its read-only `gateway/` copy (its `make itest`, its
  Hatari rigs through the gateway, its fuzzing) and owns the tests of every change to them; the Gateway
  session builds and releases the change (and tests the installer, the shared rules and the units), the
  app's session tests it from the app's side before the release. This is the app alone, not
  interdependency: the gateway is shared code taken as source.
- **A new capability goes to the hub first** (decided 5 Nov 2026). Before an app builds anything the family
  might share (a keyboard layout, a dialog, a file format, a protocol, a drawing or timing helper, a
  setting), its session asks the hub (the AERA-Atari session) whether `common/`, `xl/` or `gateway/`
  has it or should get it, and says what it needs. The hub answers with the existing code, or builds
  it in AERA-Atari with the app's tests, and the app takes it with `tools/sync-common.sh`. An app
  never writes its own copy of something shared; a copy found later is replaced by the shared code.
  The Hebrew keyboard is the example: one `common/ui/hebkey.c` for every app.
- **Checks by what changed** (decided 6 Nov 2026: faster releases, same quality). The
  checks a candidate gets depend on its change, and a session says which kind it is:
  1. *Docs, tests or settings only* (README, `docs/`, CLAUDE.md, `.claude/`, a test): no rigs, no
     speed run. The built programs are byte for byte the same as the release's, which the build
     shows (`cmp`).
  2. *Shared code that draws or loops over nothing in the default state* (for example the Hebrew
     badge, drawn only while the keyboard is on): `make` and `make test`, one screenshot
     comparison with the feature off (the screen is identical), acc_all once (plain Falcon:16),
     and the feature's own screenshots. No full speed rig.
  3. *Anything that draws, scrolls, starts or loops over data*: the full set, the speed rig on
     `ST`, `ST-1` and `Falcon-4` (and `--nvdi`), acc_all plain, NVDI and again.
  A result for a binary that is byte for byte the one already measured, on the same machine,
  TOS and rig version, stands and is not run again (the build output's SHA-256 names it).
- **NVDI is the configuration that counts; one boot per test** (decided 7 Nov 2026: little need to test
  without NVDI more than once, a configuration seldom used today, and fewer boots for the same
  test). Where a check exists on a Falcon, it runs under NVDI. The same check
  without NVDI (TOS's own VDI) runs **once per release candidate**, on the one machine that differs
  most (`Falcon-4:16` for drawing and speed, `Falcon:16` for the family check), and only when the change
  draws, starts or loops over data (kind 3 above). Machines that have no NVDI (the ST editions, TT)
  are unaffected. A test that boots the same machine again with the same arguments (`--again`, a
  "second boot") runs once, under NVDI, not once per configuration. The matrix of what every app
  runs is `standards/TEST-MATRIX.md`; a check is added to it, or moved, with the reason.
- **At least 60% of an app's Atari boots per release candidate run under NVDI, in every app** (decided
  7 Nov 2026: NVDI is the norm today, and every app has the same NVDI testing policy, not only the
  focus apps). The boots of the app's own checks are counted, ST boots
  (TOS 1.04 cannot run NVDI) included in the count, so an app with a fifth of its boots on the ST runs
  about 72% of its Falcon and TT boots under NVDI. Each app's session has the NVDI copy in
  `~/.aera/nvdi/x` (ECal, EContact and EHypView since 19 Oct; the rest as the hub puts it there) and
  runs its rigs with `AERA_WITH_NVDI=1`; the hub's paired speed comparison, the TT + MiNT run and
  the true-color shot stay with the hub. The focus apps apply it from their next candidate; an app
  in maintenance applies it at its next release and starts nothing before (section 8). The one run
  without NVDI per candidate (above) stays. Each app's matrix in `standards/TEST-MATRIX.md` names its share.
- **The speed rule in steps.** The rig moves in 5 ms steps and a row swings by about one step
  between runs, so a row is **slower** only when the candidate's median is 10 ms or more above the
  version before's and every candidate run is above every run of the version before
  (`common/tools/speedcmp.py --base A.log [A2.log] --cand B.log [B2.log]` decides, and lists only
  those rows and the rows newly over their time). One step, or runs that overlap, is noise and
  needs no new candidate. A row that really is slower is fixed, or its cost goes to the owner with the
  numbers, as before. Compare against a run of the version before made in the same session,
  back to back with the candidate, not against an old log.
- **Changes the whole family takes are batched.** A change that every app takes, but that does
  not change what a maintenance-mode app does or draws by default (the Hebrew badge was the
  case), goes into that app with its next release, which is for a fault. It is not released on
  its own in each app unless that is decided. The shared code is on `main` in AERA-Atari the
  moment it is ready, with its tests.
- Built programs are published as **GitHub Releases**, not committed, with the help file, the
  certificates and the desktop icon: each file on its own and all in a zip, built by the release
  workflow (run by hand on `main`, or from a pushed `vX.Y` tag). See
  [repo-template](repo-template/README.md).

### 1.3 About box (must)
Every app has the same About box, drawn by the shared `about_show()` (`common/ui/aboutbox.c`, from
ECal's) in the system font, centerd on the desk. The picture (its rows, sizes, icon, fine print and
taglines, and how it closes) is in [ui/WINDOWS.md](ui/WINDOWS.md) section 5; in short: the icon drawn at twice
its width, the name bold and underlined, `Version X.Y`, a tagline of at most 44 characters, "Created by AERA |
Erez Yaary", the copyright line, the three status lines below, "Free software under the GNU GPL 2 or later."
(no repository address) and an OK button drawn by the box.
- It closes with Return, Esc, Space, Undo, Help or a click anywhere.
- **Taglines** (decided 9 Nov 2026): EFTP's is shortened to 44 characters or fewer and EPlay's names the machines it
  runs on; each session sends the owner the wording to approve (ui/WINDOWS.md 5, D49).
- **The status lines say the same things in the same words in every app** (decided 27 Oct 2026):
  at most three, in this order, a line left out where it has nothing to say.
  1. **The connection**, in apps that use the network: the network stack (STinG, MiNTnet, or "No
     network"), how the app reaches its servers ("Direct", "Gateway", "No Gateway"; ClaudeST:
     "Serial port, 19200 baud") and its state ("online" with a connection open, "ready",
     "offline" when Work offline is checked). Nothing else: TLS.OVL's version and the DSP matter
     only when something goes wrong, and the app's log has them.
  2. **The app's own line:** one thing it holds or is doing, in a few words. ECal its events and
     calendars, EContact its contacts and address books, EMail its accounts and unread mail, EFTP
     "Connected to ftp.example.com" or "Not connected", EHypView its hypertexts and font, EWeb its
     screen mode, EUpdate GitHub's requests left this hour.
  3. **The memory:** where the program and its data are ("TT RAM", "ST RAM", "TT and ST RAM") and
     what is free ("Free: 98.2 MB TT, 3.1 MB ST"; on a machine without TT RAM "Free: 3.1 MB").
  Lines 1 and 3 come from `common/ui/aboutline.c` (`about_net_line`, `about_mem_line`), so the
  words can't drift; the app writes line 2 only. The items are joined by the family's bullet with
  two spaces each side. `common/tests/about` checks them.
- **It opens from the first menu item, "About ECal…".**
  - With a menu bar: the first entry under the Desk title.
  - Without one (an ACC, or a PRG in a window-only layout): the first entry of the toolbar's ≡ menu.
  - Either way, **every edition must be able to reach it**. In ECal and EContact it is near the end of the ≡ menu: About goes first.
- **Pens 8–15 may be borrowed** for the icon while the box is open, and must be restored when it closes.
- **The icon is drawn from ST RAM** (copied there), never straight from program memory. Program memory
  may be TT/Fast RAM, which the screen can't read.

### 1.4 README: a front page, not the manual (must; decided 9 Nov 2026)
Nobody reads a README of five thousand words. It is a front page: it says what the program is, shows it and
gets a reader started, and sends the rest elsewhere.
- **Length:** about 600 words and 100 lines at most (ten Highlights fit in it). EPDF's README (about 400
  words) is the model; EWeb's rewrite is the pilot and becomes the example.
- **What stays**, in the template's order ([repo-template](repo-template/files/README.md)):
  - the one sentence and the icon;
  - **up to ten Highlights, one line each** (decided 9 Nov 2026): what the program does, at the top, before
    anything else;
  - the screenshot;
  - Getting started: the download, the files in one short table, the steps to start, what it needs;
  - for a program that uses the Gateway: **one paragraph** saying that AERA-Gateway exists, what the program
    does through it and where it is optional, and a link to the Gateway's README (no install commands:
    they are the Gateway's);
  - Building: the commands;
  - Source: a few lines, the main folders only (the full list goes to `docs/`);
  - Tests: **one line**, naming `make test`, saying it is tested on a real Falcon as well as on the emulated
    machines (1.6), and pointing to the rest in `docs/`;
  - License, and the family footer (its last item is `Gateway: AERA-Gateway`, not `Pi:`).
- **What moves out**, to `docs/` or the help guide (`docs/GUIDE.md`), with a one-line link from the README:
  anything explaining how a feature works, every setting, measurements and figures, the design, long
  how-to and troubleshooting text, history of fixes. The README links to it, never repeats it.
- **No `In more detail` section** (EMail and EFTP had one): that is what `docs/` is for.
- **Write it for a visitor on GitHub:** short sentences, nothing a first-time reader has to scroll past;
  facts that decide whether to download (the machines it runs on, TOS and memory needs) in the first screen.
- A change to the README alone takes the short path (1.2). Apps in maintenance mode shorten theirs with
  the docs-only change (decided 9 Nov 2026, for every session).

### 1.5 The showcase pictures (must; decided 10 Dec 2026)
The README's screenshot is the first thing a visitor sees of an AERA program, and the website's Software
page uses the same pictures. They show the software at its best: color, pictures and a real task, never a
window of plain text or an empty start.
- **What it shows:** the program doing what it is for, with its richest view: EPDF a page with a photo and a
  heading in View > Pages beside the page strip; EWeb a modern site with pictures; EPlay a playlist with
  its cover; ECal a busy week; EContact a card with its photo; EMail a message with a picture in it.
  Something a reader would want to own, not a test of the layout.
- **How:** in 256 colors on the reference configuration (`Falcon-4:256`, TOS 4.04, NVDI), 640 x 480, kept as
  a palette PNG of the screen's exact colors. The desktop and its color the same in every app's picture
  (the hub's), the window filling most of the screen, the pointer out of the way, no rig or test text
  visible.
- **Content:** made for the picture or freely redistributable (public-domain or CC0 photos and documents,
  the family's own pages such as yaary.music), credited in `docs/`, never the owner's own files (Commits).
  Names, addresses and messages in it are made up.
- **Made by a rig, not by hand:** `make shots` (or the app's `tools/screenshot.py`) boots the machine and
  takes it, so a later release can take it again in one command. A change to what the window looks like
  takes the pictures again in the same release.
- **Up to three:** the screenshot under the Highlights, and up to two more in `docs/` (a second view, the ST
  in monochrome where the program runs there).
- **Approved before it goes up:** the app sends its pictures to the hub, which puts the family's set to the
  owner; the look of a showcase picture is the owner's (who decides what).

### 1.6 Real hardware, said plainly (must; decided 10 Dec 2026)
Every AERA program is tested on a real Falcon (the reference configuration: TOS 4.04, NVDI, an
accelerated 68030) before and after each release, and is in daily use on it. The emulated rigs (Hatari,
ARAnyM, qemu) add the machines and configurations nobody here owns. The text says so:
- **Never** "tested only in emulation", "not tested on real hardware" or the like, nor a Tests section that
  names only the emulators and so says it by leaving the Falcon out.
- **README, `docs/`, the help guide, release notes and the website** say "tested on a real Falcon and in
  daily use there, and on the family's emulated machines" (in the app's own words), where they speak of
  testing.
- **No more than is true for the other machines:** an ST, TT, FireBee or 68060 is tested in emulation, and a
  user's report from real hardware is named as such ("reported working on a real FireBee"). Never claim a
  real machine that wasn't used.
- **Who tests is not named** (Commits): "a real Falcon", not a person.

### 1.7 Tested on real-world cases (must; decided 10 Dec 2026)
A test passes only if it is passed by what users open. Plain made-up text proves little: a PDF of words
alone says nothing about one with photos, vector drawings, several fonts and columns.
- **Every app keeps a corpus of real-world cases** and runs its rigs and its speed pairs on it, not only on
  small made-up inputs: EPDF PDFs with photos, drawings, scans, columns, Hebrew and big books; EWeb
  recorded modern sites (as `make sites`); EMail HTML mail with pictures and attachments; ECal busy
  calendars with repeats and invitations; EContact books with photos; EPlay and EVideo real MP3s, streams
  and videos; EFTP big trees and big files; EHypView real hypertexts with pictures; EUpdate real
  releases' layouts; EBackup a real disk's folders.
- **Where it comes from:** freely redistributable files (public domain, CC0, a free license), fetched by a
  tool into `build/` and never committed unless their license allows (EPDF's `tools/fetch-corpus.py` is the
  model), or made to match real ones (a page with a photo and two columns, not lorem ipsum). Never the
  owner's own files (Commits): a fault he reports becomes a case that shows the same thing.
- **The speed rows** are timed on the corpus's typical and heavy cases, named in the report, so a speed
  figure is what a user meets.
- **`docs/` lists the corpus:** each case, what it exercises and where it comes from.
- **Small made-up inputs stay** for unit tests and fault cases; they don't replace the corpus.

---

## 2. Program and desk accessory

### 2.1 Editions
- **Whether an app has an ACC is the app's choice.** ECal, EContact and EHypView ship both; EFTP and
  ClaudeST are programs only. EMail is a program with a separate, smaller accessory beside it
  (decided 24 Oct 2026): `EMAILCHK.ACC`, EMail check, which looks for new mail while EMail isn't
  running, from EMail's own settings and folders, writing nothing of EMail's. It is another
  program, not `EMAIL.ACC`, so "one binary" below doesn't apply to it; everything else for an ACC
  does. The rest of section 2, and 6.1's settings in the root, are for the apps that have an ACC.
- **No accessory on a 1 MB machine** (decided 26 Nov 2026). An Atari with under 2 MB of ST RAM (a 1 MB
  ST, a 520) runs the family's programs only. TOS loads every `.ACC` in the boot root at boot and it stays
  loaded: on TOS 1.04 EContact's accessory alone left 383 KB for the program in front, less than ClaudeST,
  EMail or EPDF needs to open its menu bar, and the program's own work had little room left besides. An
  accessory can't unload itself, so before its first event call it asks common's `acc_small_machine()`
  (`ui/accmem.c`: ST RAM by phystop under 2 MB) and, where it says yes:
  - takes no heap (no `acc_heap_take`), loads no fonts, no overlay, reads no file but its INF's location
    and starts no background work: it only waits for AC_OPEN;
  - on AC_OPEN shows `acc_small_alert(NAME, FILE)`: "[1][NAME needs|an Atari with 2 MB or more.|Remove
    FILE|from the boot drive.][ OK ]", and nothing else;
  - its README's Getting started says accessories need 2 MB, and the program edition runs on 1 MB.
  EUpdate installs the accessories on every machine, a 1 MB one too (decided 3 Dec 2026): the user
  decides what stays in the boot drive; the alert above and the README tell them.
  The accessories' ST rigs run on `ST-2` (2 MB, TOS 1.04, common's machines.py); on `ST-1` an accessory's
  rig checks only the above (the alert from the Desk entry, nothing taken: Malloc(-1) the same before and
  after the accessory's start), and `acc_all.py` refuses it.
- **One source tree, one binary.** `crt0.S` tells PRG from ACC (`a0 != 0` at start: ECal's crt0).
  `NAME.ACC` and `NAME.PRG` are the same file under two names.
- **ACC memory comes from a fixed heap**, taken once before the first event call and then measured
  (`common/ui/accmem.c`, 20 Oct 2026). The first start takes the app's own figure, but at most half
  of what is free (under 1 MB free, half and up to 8 KB more while the app's `acc_heap_leave` is still
  left: 20 Nov 2026, EHypView's front page on a 1 MB Falcon), and a quarter when 1 MB or more is free, so two accessories leave half the machine
  to the program in front (on a 4 MB Falcon with NVDI's fonts about 1.5 MB is free when the
  accessories load; two halves left EMail none for NVDI's workstation). With more than two `.ACC`
  files in the boot drive's root, half of what is free is shared out among them on their first start
  (an eighth each for four): four first starts of a quarter took two thirds of that 1.5 MB, and
  EUpdate found 0 KB for its screen (27 Oct 2026). Every app checks
  `v_opnvwk`'s handle: 0 means no workstation, and is said, never drawn with. From
  then on the ACC takes what it measured (`MEMKB=`: its busiest since boot, `heap_peak`, plus room),
  at most half; `HEAPKB=` is the user's and wins. Nothing is malloc'd before the heap is taken (libc
  counts it in `heap_early`, and the log names it). The README says how much the ACC takes, and
  running out shows an alert and takes four times as much at the next start (then measured down). It must never fail silently.

### 2.2 Life of an ACC
| Event | ACC must |
|---|---|
| `AC_OPEN` | open its window, or top it if open |
| `AC_CLOSE` | forget its window handles (the AES closed them), save settings, keep background work (sync, reminders) going |
| `AP_TERM` | ignore it; an ACC never returns from `main` (it would land in crt0's `hang` loop) |
| Window closer / ^U | close the window, stay resident |

**A quiet start (must).** Under plain TOS an accessory runs only while the program in front calls
the AES, so every moment it holds the machine between its own event calls is a moment nothing else
answers. Measured on 16 Oct 2026: ECal read a 250-event calendar in one go (1.6 s on a Falcon,
15 s on an ST) and checked its reminders the same way every minute; EHypView indexed its library
before its first event call (7 s with 6,700 pages).
- **Before the first `evnt_multi`:** only `appl_init`, `menu_register`, the VDI workstation, finding
  the INF and taking memory (which must happen now: an accessory can't take memory later under
  plain TOS). Nothing is read, scanned, measured or synced.
- **Background work waits** until the user opens the accessory or a quiet period after boot has
  passed, by the app's setting `START=`: `now`, `opened`, or seconds after boot. The family's
  default is 60 s; EHypView's is `opened`.
- **At most 50 ms between event calls** on a 68030 (100 ms on a 68000), in background work and in
  the idle loop. Work goes in short steps through `common/ui/bgwork.c`: slices of 40 ms (80 ms on
  a 68000), paused for 2 s after the mouse moves or a key or button is pressed, while the program
  in front keeps the machine, and while the app's own program edition runs. A step's cost adds to
  the slice it ends, so a step known to be long starts only with room for it (`bg_room(ms)`), else
  first in the next turn (EMail check's `[account]` lines: 30 ms on an ST).
  The network counts too: `common/src/conn.c` gives the machine a turn (`pf_idle`) while it
  waits for data and every 40 ms while data keeps coming, so a reply that trickles in (a serial
  link, a slow server) never holds it till it is whole (`common/tests/connslice`). The one stretch
  that can't be cut is a TLS key exchange (RSA on a Falcon's DSP: some 3.5 s): an accessory makes a
  Direct connection only while the machine is idle (no key or mouse for its idle time), as EMail
  check does. An alert the user is to answer (common's `alert()`: the screen saved, the box drawn
  under `BEG_UPDATE`, as TOS's own `form_alert` does) is the AES's work, not background work, and
  isn't cut either: 140 ms on an 8 MHz ST, once, when there is news.
- **No timer of 0** in an accessory's `evnt_multi`; while work waits, 50 ms (`bg_timer()`).
- **No file open across an event call (must).** An accessory has no process of its own. A file it
  opens belongs to the program in front, whose `Pterm` closes it, and the handle's number can then be
  given to another file, so a later write lands in someone else's file. Open, use and close a file
  within one step, and before any event call, the network wait's (`busy_idle`) included. Close
  `pf_keep`'s kept files there too. A download is kept in memory and written in one go (6.5),
  not reopened at every wait; one bigger than its buffer is written a buffer at a time. The same goes for GEMDOS memory: an accessory takes
  it only before its first event call (`acc_heap`), never later (an About box, a font), since later
  it would belong to the program in front.
- **The accessory on par with the program** (decided 19 Oct 2026): it offers the same features and
  behaves the same, except where its memory or its place in the background forbids (these rules).
- **GDOS fonts in an accessory** (decided 18 and 19 Oct 2026): `vst_load_fonts` goes
  before the first event call, never later. Under NVDI (the `NVDI` cookie) the accessory always loads
  them at boot, so its Font... lists the same fonts as the program and a font chosen is used at once.
  **Suspended on 19 Oct 2026 and back the same day:** on a real Falcon under NVDI, ECal 2.14's
  accessory stopped redrawing once a GDOS font was chosen in it. The cause was ECal's, not the rule's:
  its font dialog left a clip rectangle on the screen workstation, and NVDI clips raster copies
  (`vro_cpyfm`, `vrt_cpyfm`), so ECal's copy of its off-screen bitmap reached
  only that box. So: **a dialog that sets a clip on the workstation turns it off before it ends**, and
  a raster copy sets its own clip. (TOS's VDI clips them too, EFTP found on 26 Oct 2026; this
  was first taken to be NVDI's alone.) ECal 2.16's candidate passed under NVDI on `Falcon` and `Falcon-4`
  (TOS 4.04): the font chosen in the accessory and in the program, closed and opened again, and a
  font from boot changed.
  Under FONTGDOS or SpeedoGDOS it loads them only when the settings name a GDOS font (`FONT=`):
  their bitmaps would stay in its memory for good, which a 1 MB ST can't spare, and fonts loaded
  later would be freed under it with the program in front. There a font chosen while the accessory
  runs takes effect at the next boot (the accessory says so). The program edition loads fonts as
  before.
- **Periodic jobs cost next to nothing:** a reminder check compares the time with a prepared
  list; it doesn't go through the calendars.
- **Not in the background:** alerts, the busy bee, drawing to a closed window, and work that can't
  be cut into steps (a TLS handshake) unless the user asked for it or `bg_may_work()` says so.
- **Checked:** build with `-DAES_PROFILE` (common/atari/gem.c) and every stretch over the limit goes
  to the emulator's console as `AESGAP <ms> ms <tag>`; `common/tests/bgwork` shows the way.

**An accessory's memory is its own** (26 Nov 2026). On plain TOS, GEMDOS gives a block to the process
current when it's asked for and frees it when that process ends. An accessory isn't a process of its
own, so a block it took while another program was current (a program started at boot, or any program in
front later) went back to TOS when that program ended. The next program was handed it, and one without
the fast-load bit cleared it: ECAL.ACC 2.60 stopped the machine on ST-2 with a program auto-started at
boot. Every GEMDOS block an accessory takes goes through libc's `acc_core(n, mode)` and comes back
through `acc_free(p)`, which take it with the accessory's own basepage as the current process (common
9fd1335; MiNT and MagiC own an accessory's memory themselves, and there they are Malloc, Mxalloc and
Mfree). `Malloc(-1)` and `Mxalloc(-1, ...)` inquiries are unchanged. Rigs: an accessory's ST-2 boot with a
program auto-started and ended, then a program without the fast-load bit, the accessory's data intact
(ECal's small_acc.py --held, EContact's acc_room.py, `acc_heap_at`).

**The exception for a Direct connection (EMAILCHK.ACC, decided 24 Oct 2026).** An accessory's memory is
taken once, before its first event call (`common/ui/accmem.c`, `acc_heap_take`). EMail check takes 64 KB,
enough for a check through the Gateway (measured 80 KB with its margin, kept as `MEMKB=`). A Direct
connection needs about 230 KB more for TLS.OVL, ROOTS.DAT and BearSSL's buffers (`MEMKB=313`); here
"take only what it needs at boot" bends:
- **In TT RAM** the room for Direct is taken at the first boot; a later check that finds the heap short
  writes the larger `MEMKB=` for the next boot.
- **In ST RAM** it is never taken unless `HEAPKB=` asks for it: it would come out of the program in front
  (on a 4 MB Falcon with NVDI and the family's accessories, EMail then couldn't open its screen; acc_all.py,
  24 Oct 2026).
- **Without the room** the account isn't checked Direct; the accessory's alert says what it lacks and the
  ways out (use the Gateway, `HEAPKB=300` in EMAILCHK.INF, or more memory).
- **Everything else in 2.2 holds:** no file open across an event call (CACERT.PEM read a piece at a time,
  opened and closed round each), nothing shown at boot.

Reference: EMail `ui/emailchk.c` (`acc_memory`, `direct_room`).

### 2.3 PRG and ACC side by side
Both editions use the **same settings and data files** (see 6.1), and **only one of them is in use at a
time**, so they never write the same file at once. The shared `common/ui/twin.c` does the finding:
- **Where the AES lists its programs** (MagiC, MiNT with XaAES or N.AES: `appl_search`), a PRG that finds
  its own ACC running (same name, another `ap_id`) sends it `VA_START` with its command line, waits
  for `AV_STARTED` and quits (`twin_handover`). The ACC then opens.
- **Under single TOS** the AES can't list the accessories, so the PRG runs, and the ACC stands aside
  while it does (`twin_prg`, asked with `TWIN_ASK` in case the name the AES gives the program in front
  is a leftover): its Desk menu entry and any `VA_START` go to the PRG (`twin_pass`), and its
  background work (refreshing, reminders, indexing) waits. A PRG still starting answers late, once
  it reaches its event loop: until its `TWIN_HERE` comes (`av_message` → `twin_answered`), or 30 s,
  it counts as running; opened from the Desk menu meanwhile, the ACC asks again and waits a second.
- **When the ACC is next used, it first checks its files' dates and sizes** (`store_changed`,
  `files_check`, `font_check`): what the PRG changed meanwhile is read again before anything is
  written. The ACC notes the files after its own writes, or when its window closes; never on an
  `AC_CLOSE` that comes because a program ended (on single TOS that is the PRG itself).
- **Write to a temporary file, then rename over the old one** (`pf_save` in `common/src/futil.c`).
  The temporary name is 8.3 (`ECAL.IN$` for `ECAL.INF`): on a FAT disk under TOS, `ECAL.INF.TMP` is
  `ECAL.INF` itself. A reset in the middle never leaves a half-written file, and `pf_load` finishes a
  save cut short after the old file went.

---

## 3. Menus and keyboard

### 3.1 Menu bar
The exact rules, every app's bar and the wording are in [ui/MENUS.md](ui/MENUS.md); where an app differs,
[ui/DEVIATIONS.md](ui/DEVIATIONS.md).
- **Every PRG has a menu bar** with these titles, in this order, leaving out empty ones:
  **Desk · File · Edit · View · [app titles] · Options · Help**. The Desk title shows the program's
  name (" EMail ", " ClaudeST "), never the word "Desk"; its menu is `About NAME...` and nothing else of
  the app's (the builder adds the accessories). The bar is built at run time by `mbar_build()`
  (`common/ui/mbar.c`) from a static table, no resource file.
- **The ACC has no menu bar.** Its toolbar ≡ menu carries the same commands, About first.
- **Menu items show their shortcut** as `^N`; Shift is the byte `\x01` (shown ⇧); named keys are `Help`, `Undo`,
  `Del`, `Esc`, `^Left`. An item shows a key only if that key does that command. A command that needs more
  from the user before it acts ends in "...". A tick shows a state; a command that cannot apply is grayed and
  its key does nothing; **while a job runs, the commands that would start another are grayed** (D19).
- **Settings is in the Options menu** (decided 9 Nov 2026: the family's Settings is reached from Options),
  never in File, and its shortcut is `^,`. **Options, in this order, each item only if the app has it:** the
  account or site item (`Accounts...`, `Add account or calendar...`, `Add account...`, `Sites... ^K`: in Options,
  before Settings, in every app that has one); `Settings...  ^,`; `Font...`, with no key (EWeb has none; EPlay's, decided 1 Dec 2026, sets the play list's, the library's and the bar's title lines);
  a line; then the ticks of settings that change at once, with the tick in front: `Work offline`, `Direct
  connection` (no "(TLS)"), the app's own (`Show hidden files`, `Run this site's scripts`), and `Write a log`
  last (in the menu only, not in Settings: decided 3 Dec 2026). EMail's Translate stays in Options, in a section of its own with a line
  above and below. **There is no Hebrew keyboard item** (5.3: F10 alone). A setting that has a tick in Options
  and a tick in Settings is one setting, kept in step.
  File holds only what concerns files and the program (Open, Save, Close window, Next window, Quit and the
  app's own file commands; EFTP's Quick connect and Disconnect); a line stands above the Close/Next/Quit group,
  and **a one-window program lists Quit alone** (^U still quits). **An app with a Window menu keeps the
  windows' commands there, not in File** (decided 3 Dec 2026): Window holds New window (where the app has one),
  Close window ^U, Next window ^W, a line, then its windows by name (3.2's winset); File keeps Quit ^Q last
  under its line. Today EWeb, EPDF and EHypView. **Help is `NAME help  Help` and `Keys...`** in
  every app (4.3). **Find in a page, a document or a list is in Edit; an app's own search stays in its menu and
  says what it searches; `Find...` has dots only where a dialog opens. An app with no Edit menu puts Select all
  in the menu of the things selected.** (Decided 9 Nov 2026: D3 to D10, D13, D19, D20; ui/MENUS.md 1.5.)
- **A command on the app's own items is in that item's menu, New among them** (a tester's report, 27
  Oct 2026): EMail's New message is under Message, with Reply and Forward, not under File. File
  keeps what concerns files and the program (Open, Save, Close, Quit).

### 3.2 Family shortcuts (must)
These keys mean the same thing in every app. An app may leave one unused, but **never gives it another
meaning**. Every app's own keys and the matching rules: [ui/MENUS.md](ui/MENUS.md) section 2.

| Key | Command | Key | Command |
|---|---|---|---|
| ^N | New (event, contact, message, chat, folder, window; EFTP's connection is ^K) | ^A | Select all |
| ^O | Open | ^C ^X ^V | Copy, Cut, Paste (GEM clipboard) |
| ^S | Save | Undo key | A dialog: Cancel (3.5); a job: stop (playback is not a job); viewers: Back (⇧: Forward). ^Z is Back in EWeb only |
| ^U | Close window (a one-window PRG: quit; its menu lists Quit alone) | ^P | Print... (File > Print..., through common/ui/print.c: NVDI's print dialog where WDIALOG is loaded, else the default printer; the family's words, decided 21 Nov 2026) |
| ^W | Next window: the app's own, in turn (one window: nothing) | ^I | Get info / properties |
| ^Q | Quit (ACC: close window) | ^, | Settings... |
| ^F | Find | Del | Delete the selection (never in a text field) |
| Help | The guide's first page (see 4.3; EHypView's Help key shows the hypertext's own help page) | Insert | Context menu for the selection, in every app (see 3.3) |
| Esc | A text field: empty it. A dialog without one, an alert: Cancel (3.5). EFTP: refresh the file lists (as the TOS desktop) | Return | Default button / open selection |

App commands use the other letters, then ⇧^ for related commands; across apps the letters differ (^T is
today, transfer, attach and contents) and only the table's rows are promised. Where the app copies a Mac app,
use that app's ⌘ key as ^. **A shifted shortcut typed while the app was busy arrives unshifted, so a shifted
variant is never a more dangerous command than its plain key** (EMail's Mark as unread leaves ⇧^U, and EHypView's
Index leaves ^I: D1, D2). **Sidebar show/hide is ⇧^S in every app that has a sidebar** (EMail's folder pane and
ClaudeST's chat list gain it; D45). Alt+letter is left free, because some country keyboards use it for accented
letters. The shortcut table in each help file and `Keys...` is written by hand from the menu, not generated.

**Function keys** (decided 9 Nov 2026): an app may use F1 to F9 for its own views; F10 stays the Hebrew keyboard's
(5.3), and Help is the Help key (D52). **A player's exception:** EPlay's transport keys (Space, ±10 s, ⇧Left and
⇧Right, `+` and `-`) and Clr/Home = Stop stay (D53). Playback is not a job: Undo stops a load or a connection, and
the Stop key stops playback (D54).

**^U closes, ^W goes to the next window** (a tester's report, 27 Oct 2026), as the Atari's desktops and
programs have them (Thing, Gemini, MagiC's desktop): until then the family closed with ^W. ^W tops
the app's next window of its own (`wind_set(WF_TOP)`), around in turn; with one window open it
does nothing. An accessory's ^U closes its window, as its closer does (2.2).

**A Control key is `key_ctrl(kstate, key)`** (`common/atari/gem.h`), never `kstate & K_CTRL` alone
(EMail, 18 Oct 2026): the AES gives the shift keys as they are when the program reads the key, so a
^R typed while the program was busy comes with no Control in kstate and was lost. `key_ctrl` also
takes ^A..^Z by their codes (and not Backspace, Tab, Return or Enter, which share ^H, ^I and ^M);
digits and punctuation (`^,` `^-` `^+` `^0`) are matched by scan code (MENUS 1.4).

**A shifted key typed while the app is busy keeps its Shift** (hub, 9 Nov 2026, task #139). The same cause as
above (the AES gives kstate as it is when the program reads the key), and Ctrl+Shift+N and Ctrl+N are the same code
(0x310E on TOS 1.04), so a code can't say. `evnt_multi_` now puts the state the BIOS keeps with each key (conterm
bit 3) into `kstate` (`common/atari/gem.c`; not under MagiC or MiNT): `(kstate & 3)` is right for Shift+^letter,
Ctrl+Shift+arrows, Shift+Delete, Tab, Return. A program with a long start calls `key_state_init()` after
`appl_init`; keys typed before that have no state. `key_shift(kstate, key)` (`gem.h`) is the fallback from the code
alone: Shift+letter, the cursor keys, Home, Insert, F1 to F10. Still never give a Shift variant a more dangerous
meaning than the plain key (D1). Checked in Hatari on TOS 1.04 and 4.04 (`common/tests/busykeys`).

**A program with several windows keeps them in common's `ui/winset.c`** (decided 1 Dec 2026): the front window
(WF_TOP, else the program's last), ^W to the one longest behind and round them all (decided 2 Dec 2026: for every app, EWeb's opened-order ^W included) (nothing with one), ^U the front
one (a PRG ends with its last), and a Window menu's entries where the program has one (its windows by name, the
oldest first, the front one checked, a title cut at 30 characters with "..."). When the AES gives no more windows, `winset_no_window(NAME)`:
`[1][NAME can't open another|window: the AES has no|more. Close one first.][ OK ]`. EPDF first; EWeb, EHypView
and EMail move onto it with a release each makes anyway.

### 3.3 Context menus (must)
Contents per app, geometry and keys: [ui/MENUS.md](ui/MENUS.md) section 3.
- **Right-click on a row, a link, an event, a file, a sidebar entry or the page opens a context menu at the
  mouse, on the press,** the item under it selected first. Text fields have one only in EWeb's address field
  and EMail's editor; a toolbar button has its own pop-up only where it opens a menu (EHypView's Back history).
- **It is drawn by the shared `popup_m()`** (`common/ui/popup.c`, hub done 9 Nov 2026, D15), which adds the margin
  itself so that checked and unchecked text line up: a label is its words, `"-"` a line, `"~"` grayed, `"\x08"`
  checked, every text 2 cells in and the tick in the margin. `popup()` stays as it was (the label carries two
  spaces of padding, text 4 cells in) for the apps that have not moved: an app changes its calls to `popup_m()`
  and drops its padding in one commit when it syncs `common/`. Nothing else draws a pop-up.
- **The first entry is the double-click action.** The menu repeats commands that exist in the menu bar, with
  their keys and words (sentence case, the bar's words: D14), and **may add commands that act on the thing under
  the mouse** (links, ClaudeST's Pin).
- **Insert opens the same menu** for the selected item, in every app, for keyboard users (EHypView, EUpdate,
  EPDF, EPlay and ClaudeST do; EMail, ECal, EContact and EWeb add it; EFTP's Insert opens it too, and Space
  ticks a row there; D16, D17).
- **Viewers make Back the first entry** (EHypView, EWeb).

### 3.4 Toolbar and tooltips
The toolbar row and its buttons: [ui/WINDOWS.md](ui/WINDOWS.md) section 3; the tooltip: [ui/MENUS.md](ui/MENUS.md)
section 4.
- **Every toolbar's buttons have a tooltip** after the pointer rests 0.7 s, from one shared `common/ui/tooltip.c`
  (D18; hub done 9 Nov 2026: `tip_init`, `tip_tick`, `tip_wait`, `tip_hide`, with a complete example in
  `tooltip.h`). A tip is a short sentence with the button's key in brackets: "Stop (Esc)". Apps adopt it at the
  release they make anyway, dropping their own `tip_show` (EMail, EFTP, EUpdate, ECal carry the same copy; EHypView's
  waits 1 s). EWeb keeps its status bar naming the hovered button and adds tips.
- If BubbleGEM is running, tooltips go through it (the shared code does it for every app that uses it).
- **Toolbar buttons** that the app draws itself are accepted when they behave as 5.8 says: shown pressed while
  held, acting on the release over them. A new toolbar copies EFTP's AES buttons. **Stop in a job acts on the
  press,** the one exception (D32). `Stop` is the word for a job and `Cancel` only for a dialog (D31).

### 3.5 Esc and Undo (must)
The keys, the buttons, the loops and the tests in detail: [ui/CONTROLS.md](ui/CONTROLS.md) section 2.
**Undo closes any dialog box as if Cancel was clicked; so does Esc, except in a text field, which
Esc empties, as GEM's `form_do` does** (decided 17 Oct 2026; GEM's way since 27 Oct 2026, after a
tester canceled an account he was setting up when he meant to empty a field). An alert, which has
no field, closes on Esc and Undo alike.
- **The action it was about to do is not done:**
  - nothing is deleted, sent, written, moved or overwritten;
  - no setting changes;
  - what was typed into the dialog is thrown away;
  - the program carries on from where it was before the dialog opened.
- **Which button Undo (and Esc, where no field has the cursor) picks:**
  - **Cancel**, where there is one;
  - otherwise **the button that does nothing**: Keep, Not now, Close;
  - in a dialog that only informs (one OK), Esc closes it.
  - **Esc never picks a button that acts** (Delete, Send, Overwrite, Quit), even when that button is
    the default.
  - So 6.2's order is a rule: Cancel, or the button that does nothing, is always the last button.
- **In a text field Esc empties the field, and the dialog stays open.** The field the cursor is
  in, and only that one: the others keep their text. The shared dialog loop gives Esc to
  `objc_edit` (and `lf_key` to a long field, 5.4), as `form_do` does. ^[ (ASCII's Esc) is Esc.
  So a dialog with a text field closes with Undo, Cancel or the window's closer.
- **The same goes for:**
  - dialogs in a window or a pane (Find, Settings, a login form). Undo closes them as Cancel does,
    and so does Esc where no text field has the cursor.
    Where changes apply as they are made and there is no Cancel, Esc just leaves: it closes the
    dialog's window, or goes back from the Settings pane. It never closes the app's main window or
    quits;
  - popups and context menus (3.3): Esc and Undo close them with nothing chosen;
  - the About box (1.3): Esc closes it;
  - a question asked while something runs: Esc stops the operation (7.1).
- **No dialog closes on Esc over an empty field,** a field that only filters a list included (EPlay's Add files,
  EContact's choose mode): Esc empties it, and the dialog closes only by its Cancel button or Undo (D28).
- **A one-line text field of a window empties on Esc too** (EHypView's library search, a list's
  filter), and Esc does nothing else there: it never closes the window. EWeb's address field is the
  exception, as every browser's: Esc puts back the page's address. **A text of several lines**
  (a message being written, ClaudeST's reply) **never empties on Esc:** only editing keys take text
  out there (Backspace, Delete, ^X, ClaudeST's Shift+Delete).
- **The crash alert stays on `form_alert`** (6.4): it has one button, and the crash path stays as
  simple as it can be.
- **On a multitasking AES the alert is the AES's** (MiNT with XaAES, N.AES or MyAES; MagiC: where
  `aes_count()`, the AES's `global[1]`, isn't 1; decided 25 Oct 2026). There every other program's
  alerts and dialogs are the AES's own, in its look and in its windows, and ours must look the same:
  `alert()` hands its text, wrapped as ours is, to `form_alert`, and Esc does there what that AES's
  alerts do (XaAES's take Return, a click or the underlined letter, not Esc). On TOS and EmuTOS our
  own stays, with Esc: TOS's alert ignores it and cuts lines at 30 characters.
  One exception, where the AES's alert is known to fail (decided 25 Nov 2026): MyAES on the
  FireBee (the `_CF_` cookie and MyAES's `ALERT` program), whose ColdFire ALERT.PRG died with a bus
  error on a tester's machine for a one-button [3] alert. There `alert()` shows ours, in a window as
  the other dialogs are (common's `aes_alert_fails` in `ui/alert.c`).
- **There a dialog is a window** (the same AESes): `dlg_open` puts it in a window of the AES's with
  the app's name (`dlg_title`), a closer (as Undo: Cancel) and a mover, and other programs go on running and
  drawing while it is open; the app's other windows are drawn through `dlg_redraw_hook`. On TOS and
  EmuTOS `dlg_open` does what form_dial did: the dialog over the screen, the screen and mouse held.
  The app's own dialog loops take their events through `dlg_evnt`, draw a changed object with
  `dlg_draw` and ask `dlg_area` where the dialog is (it can be moved); a dialog the app draws itself
  opens with `dlg_open_area`. `dlg_name` gives the window the dialog's own name ("Font",
  "Account"). **A dialog's own title band is not shown in a window** (EUpdate, 25 Oct 2026: the
  name stood twice): `dlg_band(obj)` before `dlg_open` hides it there, moves what was below it up
  by its height and names the window from its text; over the screen (TOS) the band stays. What the app draws with the VDI over a dialog's tree (lists, a sample) is registered
  with `dlg_more`, so that it is drawn again when the AES asks, and keeps within `dlg_cut` (only the
  piece being drawn; nothing while the dialog is behind another program's window, which then gets
  drawn when it shows). The shared dialogs do all this already: the Font dialog, the people dialog,
  the About box and `text_box`. On TOS they are pixel for pixel as before (EMail's About box and
  Font dialog on TOS 4.04, 25 Oct 2026). `tests/dialog/run.py --xaaes` checks it under FreeMiNT and
  XaAES.
- **Reference:** the shared `alert()` (`common/ui/alert.c`) and dialog loop (`common/ui/dialog.c`).
  TOS's and EmuTOS's `form_alert` take Return but not Esc, so there the alert is drawn and run by our
  own loop.
  - `alert()`: Esc and Undo give the last button.
  - `dlg_do(tree, start, cancel)` in place of `form_do(tree, start)`, and `dlg_modal(tree, start,
    cancel)` for the whole modal dialog (centred, drawn, run, put away): Undo gives `cancel`, and so
    does Esc in a dialog without a text field; in a field Esc empties it. A dialog with no button
    that does nothing passes -1 and gets -1 back.
  - A dialog loop of the app's own asks `dlg_cancel_key(key, in_field)`: 1 for Undo, and for Esc
    when no text field has the cursor. `dlg_undo(key)` is Undo alone; `dlg_esc(key)` is still Esc
    or Undo, for lists and boxes without a field (the Font dialog, the people dialog).
  - Checked: `common/tests/dialog` (`make test`; `run.py` on EmuTOS and `--xaaes`, where the AES's
    own `objc_edit` empties the field).

---

## 4. Talking to the desktop and other programs

### 4.1 AV protocol
- **Every app must accept `VA_START`.** The argument is one of:
  - a file or several (space-separated, quoted when needed)
  - a URL-like command: `mailto:` (EMail), `webcal:` / `.ics` (ECal), `.vcf` (EContact), `.HYP` plus a
    page (EHypView)
  - empty, meaning "open / top your window"
- It replies `AV_STARTED` so the sender can free the string.
- **A sender names every edition of the app it hands work to**, the first one running taking it:
  `av_send("EWEB|EWEBST", ...)` (`common/ui/av.c`, 20 Oct 2026). Otherwise nothing happens when the
  user runs the other edition. Since TLS.OVL (7.4) only EWeb has two; the others are one name each
  (`av_send("EMAIL", ...)`), and their ST editions' names are gone from the code.
- **This is the only way family apps hand each other work.** There are no private message numbers
  (EContact's `EC_OPEN`, 0x4543, is gone), except PEOPLE below.

**Asking EContact about people: PEOPLE (must).** EMail and ECal show people by name and let the user
pick them in EContact. They ask EContact; no app reads another app's files, except EContact's
CONTACTS.TXT when the user chooses it (below).
- **The message:** PEOPLE, 0x4E43, laid out as `VA_START` (msg[1] the sender, msg[3..4] a string in
  memory the receiver may read) and answered with `AV_STARTED`. It is the family's one message besides
  the AV protocol's, kept apart so a question is never taken for files to open.
- **Commands** (the string's first word, then a colon; lines are `address<TAB>name`, Atari text, "\n",
  names at most 63 bytes):
  - `names:ASKER a@b c@d` → `names:` and a line per address; an empty name means EContact doesn't know
    the address among the contacts it holds.
  - `pick:ASKER [text]` → EContact's window in a choose mode (people or a group; the text fills its
    search); `pick:` and a line per person chosen, or a bare `pick:` when canceled, closed or quit.
  - `changed:`, from EContact to the askers of the session, when the people or their addresses really
    changed, and when its contacts have finished loading.
  - ASKER is the asker's AES name (`EMAIL`, `ECAL`). Answers go to the sender's id (msg[1]);
    before `changed:`, EContact checks `appl_find(ASKER)` still gives that id.
- **Rules:**
  - At most 1 KB a string; longer questions and answers are split into whole commands, and a sender
    sends its next PEOPLE only after `AV_STARTED` for the last (3 s without it: lost).
  - The asker never waits: it shows the address until the name comes (`people_name()` gives 0 meanwhile).
  - Every event loop, modal ones too, reads messages (`MU_MESAG`) and hands PEOPLE to `people_message()`.
    The shared busy loop does it when the app gives it its message handler (`busy_message`): PEOPLE
    goes to the shared code, the rest to the app. The shared pop-up and About box are short and don't
    read messages; an answer lost there is asked again after 5 s.
  - `pick:` is never sent while the asker holds the screen (a dialog's `BEG_UPDATE`): close the dialog,
    pick, open it again with the result. One pick at a time.
  - EContact answers from the contacts it holds (it loads them in the background, 2.2) and never
    reads its files, raises an alert or changes the mouse form to answer.
  - EContact not there: addresses show as they are, unless the user chose the file (below).
- **EContact's file, when EContact isn't loaded (an option, off by default; decided 21 Oct 2026).** For a
  machine short of memory, where EContact runs as a program now and then rather than as an accessory:
  - EContact writes `CONTACTS.TXT` in its folder, in 1.40's format: Atari text, CRLF; `; ` lines are
    notes (among them `; made from 1A2B3C4D`, its names stamp, so an unchanged file isn't written
    again); `P<TAB>name<TAB>email<TAB>label` for each address; `G<TAB>group<TAB>Name <email>, ...` for
    each group with addresses. It writes it whenever the people or their addresses changed (after a
    load whose stamp differs from the file's, a refresh, an edit, an import), built in memory in steps,
    written to `CONTACTS.TMP` a piece a step and renamed into place (2.2: one write of 65 KB held an
    ST for 417 ms; for the accessory never before its first event call). TOS doesn't rename over a
    file, so for a moment there is none: a reader counts a missing file it has read before as
    unchanged. There is no switch in EContact: the choice is the reader's.
  - EMail and ECal have it in Settings, in their Contacts part: "When EContact isn't loaded, read
    its contacts file" (off by default) and "EContact's folder" (a path, with a button for the file
    selector), saved as `PEOPLEFILE=1` and `PEOPLEDIR=` in their INF.
  - With it on, when EContact doesn't answer (`appl_find` finds neither edition), `names:` is answered
    from the file (its P lines) and `pick:` opens the shared people dialog on the file (a Find line
    and the list of people and groups; several can be marked; a group gives its people). The names:
    4 KB of the file a round of questions, opened and closed each time, stopped once every name asked
    for has come, and not read again while it is unchanged; nothing of it is kept but the names asked
    for, and the dialog's list while it is open (600 contacts: a 65 KB file).
  - When EContact is loaded, PEOPLE is used as always; the file is never read then.
  - Shared code: `common/ui/people_file.c` (reading, the dialog), behind `people_ask.c`.
- Privacy: an asker learns only names for addresses it already has; `pick:` needs the user.
- Shared code: `common/ui/av.c` (`av_people()`, `AV_PEOPLE`), `common/ui/people_ask.c` (the asker's side,
  and the format and the answers' sending for EContact). Tests: `common/tests/people`, `tests/av`.
- The shared code is `common/ui/av.c`: `av_init()`, `av_message()`, `av_arg()`, `av_exit()`, `av_send()`.
- **On start, an app that finds an AV server** (`AVSERVER` environment variable, else Thing / jinnee /
  Gemini) **sends `AV_PROTOKOLL`**, and on quit it sends `AV_EXIT`. That lets the desktop open files with
  the app and route drag-and-drop to ACC windows (`VA_DRAGACCWIND`).

### 4.2 Drag and drop (should)
- **Windows accept `AP_DRAGDROP`** (MagiC, MiNT): `ARGS` (files) and `.TXT` (text).
- **Under single TOS, windows accept `VA_DRAGACCWIND`** from the desktop. An accessory tells the
  desktop about each window it opens and closes (`AV_ACCWINDOPEN`, `AV_ACCWINDCLOSED`).
- **What an app doesn't take, it refuses,** so the sender knows (`DD_EXT`, `DD_NAK`). A drop that comes
  while the app is busy is refused, not left unanswered.
- Files dropped are taken as files handed over with `VA_START` (4.1).
- Shared code: `common/ui/dd.c` (`dd_message()`), `av_window()` in `common/ui/av.c`. Details and the drags the
  apps start: [ui/WINDOWS.md](ui/WINDOWS.md) section 6.
- What a drop does:

| App | Drop files | Drop text |
|---|---|---|
| ECal | `.ics` → import | new event with that title |
| EContact | `.vcf` → import | — |
| EMail | attach to the message being written (or a new one) | insert at the cursor |
| EFTP | upload to the server folder shown | — |
| EHypView | `.HYP` → open | — |
| ClaudeST | attached to the next message | into the reply line |
| EUpdate | — | a repository address: the Follow dialog |
| EWeb, EPDF | the file opened | — |
| EPlay | added to the playlist | — |

### 4.3 Help
- **Help opens the app's `.HYP` at its first page** (no app passes another page yet; EConvert is the one
  exception; the page for what's on screen is not built and not wanted now, to be looked at after 1.0: D12,
  ui/MENUS.md 1.5). **EHypView's exception:** its Help key shows the shown hypertext's own help page; its guide
  item reads `EHypView help` with no key (D11). The help launcher (shared) tries, in
  this order, the viewer `STGUIDE=` names, then `EHYPVIEW`, `ST-GUIDE`, `HYPVIEW`, `HYP_VIEW`, using
  `VA_START "*:\NAME.HYP page"`.
- **`STGUIDE=` is the user's own viewer** (a tester's report, 27 Oct 2026): MiNT's and MagiC's users
  name the hypertext viewer they use in the AES's environment (`setenv STGUIDE C:\HYPVIEW\HYPVIEW.APP`
  in XAAES.CNF, `#_ENV STGUIDE=` in MAGX.INF), as ST-Guide started the custom. `help_show()` reads it
  with `shel_envrn`: the viewer is asked first where it runs (its AES name is its file's name), and
  on MiNT and MagiC, where none runs, that program is started beside the app before EHYPVIEW.PRG is
  tried. A name ending in `.ACC` is an accessory, which runs from boot or not at all.
  `tests/help/prg_help.py` checks it under XaAES.
- **The string is in memory the viewer may read.**
  - Use `Mxalloc(size, 0x2B)`: global, readable under MiNT memory protection, TT RAM preferred.
  - On TOS 1.x, where Mxalloc doesn't exist, use a static buffer.
  - The shared launcher, `common/ui/help.c` (from EContact's `shared_buf`), does both.
- **If no viewer is running on MiNT or MagiC**, `help_show()` starts EHYPVIEW.PRG beside the app,
  with the same file and page on its command line (decided 25 Oct 2026): the program writes its folder
  as `FOLDER=` into `EHYPVIEW.INF` at the root of the boot drive, so it is found once it has run.
  Not on TOS, where one GEM program runs at a time. A program reads its command line with
  `cmd_line()` (`common/atari/tos.c`), which also takes MiNT's and MagiC's ARGV way of passing it;
  `tests/help/prg_help.py` checks both under XaAES.
- **If no viewer is running** (and none could be started), an alert says to install EHypView or
  ST-Guide as an accessory (`help_key()`; on MiNT and MagiC, to install EHypView and run it once),
  with a button for what the app shows itself, such as its keys.
- **Every app ships `NAME.HYP` built from `docs/GUIDE.md`** by one generator, with these chapters:
  Getting started · Windows and menus · Keyboard · Settings · Troubleshooting · About.
- **The front page is the family's** (decided 17 Oct 2026): `common/tools/helpfront.py page docs/front.json`
  makes the guide's Main page, and the text leads, the pictures support it:
  - a slim AERA banner (`common/help/NAME.IMG`, drawn by AERA-Atari's `brand/tools/mkhelpbanner.py`
    from `brand/social.json`: the icon, the name, the tag, the wordmark, the teal line);
  - a short welcome saying what the program is;
  - the program's window at half size on the right (`helpfront.py thumb` from a Hatari screen
    capture, numbered teal badges, committed as `docs/help/WINDOW.IMG`), its numbered parts
    explained on the left. It stays a 16-color picture, while the README's and the docs'
    screenshots are 256-color ones (decided 31 Oct 2026): ST-Guide shows an 8-plane IMG in the wrong
    colors on a 16-color screen;
  - how it reaches its servers, drawn with the hypertext's own `@box` and `@line` (so it lines up in
    any font and in ST-Guide), with links in it;
  - the guide's pages in groups, two side by side, and a footer: name, version, AERA | Erez Yaary and
    the project's address.
  Pictures are 16-color images in the standard palette, with a mask for monochrome screens; viewers
  show them in color in every color mode (EHypView, from its next release).

### 4.4 Clipboard
- ^C ^X ^V work in every text field and on list selections that have a text form, through the GEM
  clipboard (`scrp_read` / `scrp_write`, `SCRAP.TXT`, Atari character set).
- **There is no selection in any field** (5.4), so:
  - ^C and ^X take the whole field.
  - In a text of several lines, they take the line the cursor is in (in EMail's header lines, the value
    after "To: ").
  - ^V inserts at the cursor; a field of one line takes the first line only.
- **Passwords are never copied out of a field, shown or hidden;** pasting into one works. The shared field does
  it (`LFIELD.secret`, with `db_pass` and the eye in `common/ui`, 13 Nov 2026); EMail and EUpdate copied it once
  the eye was open until they take it (ui/DEVIATIONS.md C12).
- **Lists copy their selection's text form;** ^X and ^V do nothing there:
  - EMail: the message shown, or the folder's name.
  - EFTP: the chosen files' full names, a line each.
  - ECal: the event: title, when, where, notes.
  - EContact: "Name <email>", as EMail's To: line takes it.
  - EHypView: the page as text.
  - ClaudeST: Claude's last answer, from an empty reply line.
  - EUpdate, EWeb, EPDF: the selected repositories' names, the selected text or the page, the page's text.
  - The words said afterwards are in [ui/WINDOWS.md](ui/WINDOWS.md) section 7.
- **An Edit menu holds Cut ^X, Copy ^C, Paste ^V, Select all ^A** where the app has text to cut, copy or
  paste (EContact has none; ECal's has Copy event only). Items that don't apply to what has the keyboard are
  grayed. Where there is no Edit menu, Select all is in the menu of the things selected (EContact; D20).
- **After a copy the status line says `Copied to the clipboard.`, or `Couldn't write the clipboard.` when it
  failed; never an alert** (decided 9 Nov 2026, D50).
- **Writing the clipboard:** SCRAP.TXT goes in the AES's clipboard folder, made if it isn't there yet,
  else `\CLIPBRD` on the boot drive. The other `SCRAP.*` files go first, and lines end CR LF.
  Other programs are told with `SC_CHANGED` where the AES can broadcast.
- Shared code: `common/ui/clip.c` (`clip_put()`, `clip_get()`, `clip_key()`, and `clip_edit()` for a
  dialog's edit field).
- An app never tells the user to paste somewhere that can't paste.

### 4.5 Notifications through BGEM.NG (should; a tester's report, 27 Oct 2026)
- **Where BGEM.NG runs, news that comes by itself is a notification.** BGEM.NG (Jo Even Skarstein,
  https://atari.joska.no/bgem.ng/) is BubbleGEM made again for MiNT with XaAES or N.AES; its
  notifications are small windows stacked at the desktop's edge that close by themselves after a
  while, or on a click, and tell the program which of their buttons was clicked.
- **What is one:** what the user didn't ask for just then and would want to know: new mail (EMail
  and EMail check), a reminder (ECal), updates ready (EUpdate), a long transfer or sync finished
  while the app's window is behind another (EFTP, EContact). Never what answers what the user just
  did (that is the window's status line), never an error that needs an answer (that stays an
  alert, 6.2), and never more than one for the same news.
- **The text:** the app's name as the sender (its AES name), a title of a few words ("New mail"), a
  line or two ("3 new messages from Ann and Tom"), and at most two buttons, the first the one that
  shows it ("Show" when it brings a window forward, "Open" for a thing such as a message or a page; D51), the second
  "Later" when there is one. A click on the first does what
  the app's own way of telling did (opens the window, shows the message).
- **Elsewhere nothing changes:** on TOS, MagiC, or with an old BubbleGEM, `notify_send` gives 0
  and the app tells it its own way, as before (a bell, an alert, the icon's status).
- **The shared code:** `common/ui/notify.c`. `notify_init("NAME    ")` at start (an accessory
  before its first event call: the text is in global memory taken then), then `notify_ask()`,
  which asks BGEM.NG what it does (`BGEMNG_INQUIRE`); `notify_message(msg)` on every message (1:
  BGEM.NG's, the app leaves it), `notify_send(title, text, buttons, id)`, and
  `notify_clicked(id, button)` the app's. `notify_send` gives 0 until the answer has said
  notifications: an old BubbleGEM never answers, and a notification waiting for an answer that
  never came would be lost (ECal's reminders, 27 Oct 2026). Checked: `common/tests/notify` (`make test` on the
  host; `notify.py` under XaAES against a stand-in that speaks BGEM.NG's protocol: BGEM.NG 1.02 itself stops
  with a bus error in the rig's FreeMiNT 1.17.0).

---

### 4.6 Going back to the program that started you (decided 26 Nov 2026)

On single-tasking TOS, a family program that starts another (EMail opening a link in EWeb) ends
itself, and the user had to start it again by hand and find their place. The round trip brings them
back:

- **The caller** starts the other program with shel_write as before and adds one argument to its
  command line, after what it passes today: `--back=PATH`, the full path of the caller's own
  program (`app_dir()` and its name, in capitals as on the disk), with no spaces (a path with a
  space is not passed, and there is no round trip). Before it ends, it writes where the user was
  (account, folder, item, scroll) into its INF, written as any other setting (6.1).
- **The program started** reads `--back=` and keeps the path. When it ends by the user's Quit
  (not on an error that ends it), and only where the AES runs one program at a time (TOS, EmuTOS:
  not under MiNT or MagiC, where the caller is still running), it starts PATH with
  `shel_write(1, 1, 0, PATH, " --resume")` (the tail's first byte its length) before it returns.
  A PATH that no longer exists is let go quietly. It passes nothing else back.
- **The caller started with `--resume`** opens where its INF says the user was, from what it has
  cached, then goes on as at any start (a check, a sync) without holding the user up. Without the
  argument it starts as always.
- Neither side shows anything new: no alert, no setting. The words are the ones each already has.
- Rig: each side against a stand-in of the other (1.2: the app's tests run it alone), on TOS 4.04
  and 1.04; the hub's family check runs the real pair.

First use: EMail and EWeb (EMail's `--back` and `--resume`, EWeb's return), then any pair the same
way.

**Release order:** the program started goes first. A caller sends `--back=` only once a released version
of the program it starts reads it. Before that, the caller sends what it always did. The hub's family check
runs the real pair before the caller's release. (EMail 2.31 sent `--back=` to EWeb 1.26, which took the
whole line as the address, and links failed on plain TOS until 2.32, 27 Nov 2026.) A program reading
its command line stops an address at the first " --".

## 5. Windows, screen, fonts

### 5.1 Windows
Parts, title, place, grid, minimum sizes, panes, lists, status lines and the toolbar in detail, and every
app's main window: [ui/WINDOWS.md](ui/WINDOWS.md).
- **Window parts:** name, closer, mover, fuller, sizer, info line, plus sliders where content scrolls.
  The iconifier is added when `appl_getinfo(11)` reports it (`icon_kind()`). EWeb, EPDF and ClaudeST draw
  their own status instead of the info line (both stay: D40); EPlay gets the fuller, the iconifier and a saved
  place (D47), and EConvert, a fixed form (B2, D34), the iconifier.
- **Iconify (must, where the AES has it):**
  - Handle `WM_ICONIFY`, `WM_UNICONIFY` and `WM_ALLICONIFY`, in every window of the app's own.
  - The iconified window shows the app icon and a short status under it when there is room
    (`icon_draw()`): today's date for ECal, the number of contacts for EContact, unread mail for
    EMail, transfer % for EFTP, "busy" or "offline" for ClaudeST, the page for EPDF.
  - An iconified window takes no keys or clicks: they are taken and dropped, not left in the AES's
    buffer for when it comes back. Moving the icon doesn't change the place saved in the INF.
  - Nothing is laid out for the icon's small work area: the app lays out again when it comes back.
  - A page or file asked for (VA_START) brings back an iconified viewer (EHypView).
  - Reference: `common/ui/iconify.c`; ECal `ui/win.c`.
- **`WM_BOTTOMED` sends the window to the back** where the AES supports it.
- **Window title:** the name with a space each side (` EMail `), then " - " and the document or page
  (` EWeb - PAGE `). The **info line** is the status line (one leading space).
- **Position and size** are saved in the INF as `WINDOW=x,y,w,h`, with `PANES=` and `FONT=name,points` (D43), and
  checked against the current screen on the next start. The work area starts on a multiple of 8 pixels (`wind_x8`).
  A main window first appears on the whole desk and a small fixed one centerd (D39); a minimum size is what the
  content needs, a toolbar window is wide enough for its buttons, and the open check uses the same number as
  `WM_SIZED` (D38).
- **Lists:** a click selects, Shift+click toggles a row, Control+click adds a range from the last row
  clicked, ^A selects all; Up/Down a row, Shift+Up/Down a page, Clr/Home and Shift+Clr/Home the first and last
  row (WINDOWS 2.2). Column titles are bold dim (D41); row heights stay as WINDOWS 2.2 lists them (D36).
  **The window's arrows scroll the pane under the pointer, else the slider's pane; no wheel unless it is decided so**
  (D37). **⇧^S shows or hides every sidebar** (D45). A player's keys are an exception (EPlay: Clr/Home is Stop;
  D53). **In a window where a text field owns the keyboard** (ClaudeST's reply line) Tab moves the list cursor, Up
  and Down scroll, Return on an empty field opens the item, Insert opens the menu, and Esc stops or leaves a
  search and never empties the field (D46).
- **Redraw** uses the AES rectangle list. Nothing is drawn outside the work area.
- **The AES's widgets (must; decided 24 Oct 2026, after a MiNT tester's report).** What the AES
  draws in its own look (TOS, XaAES, N.AES and MyAES all have themes) is never drawn by hand:
  - **Resizing is the AES's sizer** (`SIZER` in the window's parts), never a corner of the app's
    own drawn in the work area.
  - **Where the window's content scrolls as one,** the AES's own sliders (`VSLIDE`, `HSLIDE`,
    the arrows).
  - **The pane at the window's right edge uses the AES's own slider column** (decided 24 Oct
    2026): `VSLIDE`, `UPARROW` and `DNARROW` in the window's parts, `WF_VSLIDE` and
    `WF_VSLSIZE` set from that pane, `WM_ARROWED` and `WM_VSLID` scroll it. With only a `SIZER`
    the AES keeps that column anyway, empty but for the box (on TOS 1.04 a row at the bottom
    too), so the pane's own bar would sit beside an empty one. Where two panes are stacked at
    the right edge, the larger one takes it; the other keeps its own bar.
  - **One click, one step** (decided 28 Oct 2026): a click on a window's arrow or slider track
    moves it a line or a page, once. The AES sends such a click twice (a second
    `WM_ARROWED`, the same, the next event, the button let go): TOS 4.04 every click, TOS 1.04
    now and then when the program draws between the messages;
    common's `evnt_multi_` drops it, so every program built on common has it with its next
    sync. A button held down repeats, as the AES does. `common/tests/arrowed` checks it.
  - **Any other pane that scrolls on its own** (a list beside a preview, EFTP's local side) has a bar
    at its right from `common/ui/panebar.c`: AES objects drawn by `objc_draw`, so it takes the
    AES's look for a window's own sliders, so it matches the bar beside it: TOS's dotted track
    and white slider on TOS and EmuTOS, even TOS 4's, which draws dialogs in 3D but window
    sliders flat (EContact on TOS 4.04, 27 Oct 2026: the list's bar 3D beside the card's
    flat one); 3D where the AES draws its windows so (MagiC, XaAES, N.AES, MyAES). It is as
    wide as the AES's own slider column (`wind_calc`: 19 pixels on TOS 1.04 in ST high, 23 on
    TOS 4 in VGA, 20 under XaAES; `graf_handle`'s box is only XaAES's character cell) and its
    arrows as high as the AES's gadgets. What scrolls sideways has a bar across its foot
    (`across`: as high as the AES's slider row, `wind_calc` again), and `pb_corner` fills the
    square where a bar down meets one across, in their ground. `pb_click` does the arrows (held: some 15 rows a
    second), the track (a page at a time until the slider reaches the pointer) and the slider
    (dragged); `pb_moved` names what to draw again after a scroll. An app that draws its window
    off the screen first (ECal, EContact) draws the bars after the copy, in the same rectangles.
  - Checked: `common/tests/panebar` (`make test`; `PBTEST.PRG` with `run.py` on TOS 1.04, TOS 4.04
    flat and in 3D, and under XaAES with `tests/xaaes/run.py`, clicks included).

### 5.2 Screen modes and color
- **These modes must work:**
  - ST High (640×400 mono)
  - ST Medium (640×200, 4 colors)
  - TT Medium
  - Falcon modes up to 640×480 in 256 colors
- **ST Low (320×200) gets an alert** ("ECal needs a screen 640 pixels wide") and quits, or closes its
  window if it's the ACC.
- **Colors:**
  - Use the 16 standard VDI pens.
  - In 256-color modes an app may set pens 16 to 31 for its theme (common's `theme.c`), and puts them
    back on exit.
  - **Pictures may borrow pens 192–255** (decided 22 Nov 2026) for a picture's own colors, in
    256-color modes. A fixed palette such as NVDI's 6×6×6 cube has no colors near skin, so a photo
    dithered to it breaks into specks; 64 colors of the photo's own look like the photo.
    - Only the app whose window is on top holds them. It reads the pens' colors (`vq_color`) when it
      takes them and gives them back when it closes or quits, when an accessory gets AC_CLOSE, and as
      soon as another window is on top (WM_UNTOPPED where the AES sends it, else `wind_get(WF_TOP)` at
      each event); its `crash_cleanup` gives them back too. Common's `ui/picpens.c` takes, saves and
      gives them back, linked into the program or run in PIC.OVL 1.4 (`pic_ovl_pens_take`,
      `pic_ovl_pens_give`: almost nothing resident, for a program short of memory).
    - While it doesn't hold them, its pictures are drawn with the screen's palette as before, and
      drawn again when it takes or gives them back, so a picture never shows in pens it doesn't
      hold.
    - The colors are chosen by common's `src/quant.c` (a median cut), linked in or as PIC.OVL 1.4's
      `quant` (`pic_ovl_quant`); the picture is then dithered to all 256 pens. Without them (an ST, a
      FireBee, an older PIC.OVL), pictures keep the screen's palette.
    - Only these 64: an app's other own pens (a theme, EConvert's band) stay in 16–31.
  - Pens 0–15 are only borrowed by the About box (1.3).
  - **A color the app uses but does not set itself comes from pens 0–15 only** (23 Oct 2026). That
    covers grays, lines and calendar colors. Take the color it has in TOS's standard palette and
    match it to the colors pens 0–15 really have now (`vq_color`): NVDI's 16 are not TOS's. Don't
    search pens 16 and up for such a color: they hold whatever palette is loaded (NVDI's, a
    saved one, EWeb's while it runs), and EContact 1.61's grays found there came out green on
    a real Falcon under NVDI. EContact 1.62 and ECal 2.23 do it this way. Pictures may still be
    matched against all 256 pens.
  - The same in 16 colors and fewer: a UI color is never a fixed pen number there either. A
    TT's 16 have light colors at 9 to 14 where a Falcon's have dark ones (EUpdate's "New release"
    came out pale yellow on white). Common's `pen_nearest` (`ui/dialog.h`) takes the pen nearest a
    color, for text one dark enough to read on white; when two of an app's colors land on one
    pen, their words still tell them apart (26 Oct 2026).
- **Never rely on color alone.** Every state also shows in mono, e.g. a selected row is inverted.

### 5.3 Fonts and text
- **Dialogs, alerts, menus and context menus use the system font.**
- **The content font can be chosen** through GDOS/NVDI (shared `font.c`) and is saved in the INF.
  Apps follow the font protocol `FONT_CHANGED` (EHypView).
- **The Font dialog lists only fonts the program can use** (decided 20 Oct 2026): never a grayed
  family or one that answers "can't be used" when chosen. A program that lays its text out in
  character cells (all of the family's so far) lists the system font and the fixed-width GDOS
  fonts only; proportional families are measured once (`NAME.FNT`) and left out of the list, not
  shown grayed. So are fonts without letters (Symbol Monospaced, dingbats: no 'A' where an 'A'
  should be), which can't show the program's text. The Size list offers only the sizes the chosen font draws. A font without Hebrew
  stays listed (Hebrew falls back to the system font; the Type line says so). An accessory under
  FONTGDOS or SpeedoGDOS may list the program's fonts for use from the next start, saying so: it
  can use them then.
- **One Font dialog for the family, laid out as Atari font selectors are** (decided 20 Oct 2026):
  shared code in `common/ui/fontsel.c`, which every program calls, never its own copy. Side by side:
  - a **Family** list with one row per family (Courier 10 Pitch, FreeMono, Liberation Mono…), the
    system font first;
  - a small **Style** list for the chosen family: Regular, Italic, Bold, Bold Italic and any other
    style it has (Light, Condensed…), usable ones only;
  - the **Size** list, the only place a size is chosen (no Pt: field: decided 20 Oct 2026);
  - below them the Type line and a small sample, "The quick brown fox jumps over the lazy dog" in
    the font, style and size chosen, then OK and Cancel. No Hebrew samples (decided 20 Oct 2026):
    the Type line says where a font's Hebrew comes from, and an app keeps the Hebrew layout of
    bitmap fonts it already has in its INF.
  Families and styles come from the VDI where it says them (NVDI and SpeedoGDOS: `vqt_xfntinfo`'s
  family and style names), else from the font's name (its trailing Bold, Italic, Oblique, Light…).
  The dialog is 48 by 17 cells of the system font, a quarter smaller than the first (20 Oct 2026).
  The keys work in all three lists (Tab moves between them; a letter jumps to a family), and the
  selection follows a click, never the pointer's rest (ClaudeST's stray row).
- **Hebrew:**
  - All text drawing goes through the shared bidi code, including alerts.
  - The Hebrew keyboard works the same way in every app: `common/ui/hebkey.c` holds the SI-1452
    `key_char` table, `hebrew_kbd` and `set_hebrew_kbd` (the four copies in ECal, EMail, EFTP and
    Claude ST were the same table; the common definitions are weak, so an app keeps its own until
    it drops them), F10 switches it (in a `dlg_do` dialog too), and `dlg_do` types dialogs through
    `key_char` (plain GEM fields as well). While it is on
    the app shows it, the same way in every app (decided 6 Nov 2026): the **badge** (the letters ayin
    and bet as a bitmap, 16 x 16 or 16 x 8, in any app and font: the AES's title bars and many VDI
    fonts have no Hebrew) at the **right end of a dialog's title band and of a main window's info
    line**, drawn by `hebrew_badge_right(vdi, x, y, w, h, colour)` (3 pixels in from the edge,
    centerd up and down); the words "Hebrew keyboard (F10)" are gone. Apps without an info line put it
    where the code does: EMail's pane header, EWeb's status bar, ClaudeST's reply field (WINDOWS 4). Where the info line is the AES's
    own (`WF_INFO`, which the AES redraws without telling the app), the badge goes at the right end of the
    toolbar row instead, the window's top right, which the app draws itself (EUpdate, 6 Nov). Pressing F10 redraws the
    band or line. In a dialog window under a multitasking AES the title is the AES's, so there the
    info line is the only place. ECal's and EContact's `field.c` drew "\xD3\xC3" as text (tsadi and
    bet, not ayin and bet); they switch to the common badge.
  - **No menu item for it** (decided 7 Nov 2026): the "Hebrew keyboard" menu entry is removed from every
    app; F10 switches it, as before, and everything else about it works as before (the badge, the
    dialogs, the INF). It is no longer shown in any menu. ECal's Hebrew dates is a setting, not a menu
    entry, and stays one. The help and the READMEs name F10, not the menu. A menu bar that held only that
    entry loses it (the shared menu builder takes the rows out, nothing else moves).
  - **No setting for it either** (decided 8 Nov 2026): "Start with the Hebrew keyboard" is removed from
    every app's Settings. The Hebrew keyboard is an F10 behavior only: it starts off in every program
    and dialog, F10 switches it, the badge shows while it is on. The INF has no `HEBREW=` key any more:
    an app neither reads nor writes it (a line left in an old INF is ignored). Nothing else changes (the
    badge, the dialogs, F10 in windows and dialogs). ECal's "Show Hebrew dates" is a different setting and
    stays. The help and the READMEs say F10 and nothing about a start-up choice.

### 5.4 Text fields (must)
- **A text field holds more than it shows** (decided 22 Oct 2026). What it takes is set by what goes
  into it, not by its width on the screen: the field shows a window of its text and scrolls it with
  the cursor. GEM's own fields (TOS 1 to 4, EmuTOS) take only as much as they show: EUpdate 1.2's
  token field, 30 wide, took 30 of a GitHub token's 93 characters.
- **As much as the setting holds:** a GitHub token 99 (a fine-grained one has 93), a folder or a file's
  path as long as the app keeps it, a server's address, a name, a search.
- **The keys** (`lf_edit`; the full list is [ui/CONTROLS.md](ui/CONTROLS.md) section 3): letters type at the
  cursor (the Hebrew keyboard too, in a dialog loop that maps it), Backspace and Delete; Left and Right one
  place; **Shift+Left and Shift+Right go to the start and the end, ClrHome to the start, Shift+ClrHome to the
  end**; **Esc empties the field** (3.5). The cursor enters a field at the **end** of its text. **There is no
  selection in any field:** ^C copies the whole text, ^X copies and empties, ^V inserts the clipboard's first
  line at the cursor (4.4); a click moves the cursor into the field, not within its text. A password shows
  stars and is never copied out, shown or hidden; pasting into it works.
- **Reference:** `common/ui/field.c`. `lf_init()` on a `G_FTEXT` or `G_FBOXTEXT` field, its template
  as wide as it shows; `dlg_do` and `dlg_modal` (`common/ui/dialog.c`) then take its keys, and a
  dialog loop of the app's own calls `lf_enter()` and `lf_key()`. Tested in `common/tests/dialog`.

### 5.5 App icons (must)
- **One family of icons** (decided 22 Oct 2026): each app's own object, alone, with no frame, monitor or
  badge round it. The family is in how they are drawn: 32 × 32, light from the top left, a
  near-black outline, a lighter top-left edge and a darker bottom-right one on every body, each
  color a step of one hue's ramp, no text (EPDF's "PDF" is the one exception: decided 30 Oct 2026).
  Every pixel is drawn, not reduced from a bigger picture. The [256] drawing is shaded as a
  256-color picture is, with the gray and red ramps' many steps (appicon.py's letters), not only
  the 16 colors' few (decided 30 Oct 2026).
- **The icons:**
  - ECal: a desk calendar with a clock.
  - EContact: an address card.
  - EMail: a letter out of its envelope.
  - EFTP: two folders, here and there, with an arrow each way.
  - EHypView: a lifebuoy.
  - ClaudeST: a terminal with Claude's spark.
  - EWeb: the globe.
  - EPDF: a red book with PDF on its cover; its documents get a file icon of their own, a page with
    its corner turned and a red PDF band (`EPDFDOC`, for the desktop's `*.PDF` entry).
  - EPlay: a loudspeaker sending out a play triangle, its ramps finer than the others' (decided 31 Oct
    2026: finer shading).
  - EUpdate: git's mark over a disk, with an arrow down. Git's logo is Jason Long's, CC BY 3.0, so
    EUpdate credits it in its README and in its About box's fine print.
  - EDOS: a screen with its menu, and a 5.25-inch disk (decided 24 Oct 2026).
  - EFTP_XL: a 5.25-inch disk on the air, and a server.
  - AERA-Gateway: the ST, the Raspberry Pi in its case, and the cloud, connected.

  The last three are drawn the same way, for the READMEs, the profile and the social previews only:
  the 8-bit programs and the Gateway have no GEM desktop, so `make icons` doesn't run there.

  A new app's icon is drawn with the owner in the hub, then added to `common/icons`.
- **Three depths, each drawn by hand:** 256 colors (the master, in TOS 4.04's own palette), TOS's
  16 system colors, and black and white. Desktop icons bring no palette, so every pixel is one of
  the screen's standard colors.
- **Selected:**
  - In color, every shade goes one step lighter, the outline stays, and a yellow glow goes round
    the outside (never into a hole).
  - In black and white the AES inverts the icon. It takes no picture of ours, so the drawing must
    read both ways: EFTP's arrows are white with an outline, and the lifebuoy's red is a gray.
- **One source, one tool:** the drawings are `common/icons/NAME.txt`. `common/tools/appicon.py`
  makes from them:
  - the desktop's `icons/NAME.RSC` (a G_CICON with the three depths and their selected images),
    in TOS's 256 colors: for TOS, EmuTOS, and NVDI with TOS's palette loaded (COLORVDI.CPX);
  - `icons/NAMENV.RSC` (`--rscnv`, decided 23 Oct 2026), the same with the 256-color image on NVDI's
    own palette. The desktop draws a pixel as a hardware register, and NVDI's 256 colors share
    only 4 registers with TOS's, so `NAME.RSC` comes out in other colors under NVDI without a
    palette loaded. The release carries both, and the README says which to take. The name keeps
    to 8.3: `ECALNV.RSC`, `ECONTNV.RSC`, `EMAILNV.RSC`, `EFTPNV.RSC`, `EHYPVNV.RSC`, `CLSTNV.RSC`,
    `EWEBNV.RSC`, `EUPDNV.RSC`, `EPDFNV.RSC` (and `EPDFDNV.RSC`, the file icon's), `EPLAYNV.RSC`;
  - the ICN files;
  - `icon.h`, `icon16.h` and `icon256.h` for the About box (1.3) and the iconified window (5.1):
    `icon16_px` is in TOS's 16 VDI pens, drawn as they are. With 256 colors or more the About box
    draws `icon256_px` (decided 22 Oct 2026): each of its colors with the pen that has it now (TOS's
    own, unless an app's theme took some: then the nearest), lending none;
  - the README's pictures.

  An app's `make icons` runs it, and the app's own drawing scripts are removed. A change to an icon
  is made in AERA-Atari and reaches the app with `tools/sync-common.sh` and `make icons`.

### 5.6 Dialogs: the 3D look (must; decided 24 Oct 2026)
- **Never build a window, dialog or menu from these words alone** (decided 9 Nov 2026; EPDF 2.1's Settings was
  drawn from the text and did not look like the family's). Before drawing one, **open the family's real one** in
  Hatari (EMail 2.14's Settings for a settings dialog, EUpdate's or EFTP's window for a job window, EWeb's or
  EMail's menus for a menu bar) on TOS 4.04 and TOS 1.04, and **copy its code** (the sources named in 6.1 and
  3.1), not its idea. Where these words and the real app differ, the real app is right: tell the hub, who
  corrects the words. A mock-up for the owner is a Hatari shot of the real thing changed, never a drawing.
- **Where the AES draws 3D objects, every dialog and alert has its 3D look.** That is AES 3.4 and
  newer, asked through `appl_getinfo(13)` where it can be: TOS 4, MagiC, N.AES, XaAES, and
  EmuTOS's AES in 16 colors or more (EHypView's session found it, 24 Oct 2026). The box and its
  text are on the 3D background, exit buttons and pop-ups are raised (activators; pop-ups as
  MagiC's and XaAES's, and ECal's), radio buttons and toggles show pressed in when chosen
  (indicators), and text fields and lists stay white (a list: a white box with a frame, its rows
  in it; EFTP, 24 Oct 2026). TOS 1 to 3 keep the flat
  look, as does EmuTOS in fewer colors: nothing changes there.
- **The shared code does it:** `dlg_3d(tree)` in `common/ui/dialog.c` sets the flags. `dlg_modal`,
  `dlg_modal_save` (so `alert()`) and the Font dialog call it themselves. An app that builds a
  tree and shows it some other way calls it once the tree is built (after `rsrc_obfix`), before
  it is drawn. No app sets the 3D flags by hand.
- **There is no setting for it** (a tester's report, 27 Oct 2026: an AES without 3D ignores the
  flags, so a setting only made dialogs flat where every other program's are 3D). The **3D
  dialogs** tick and `DIALOGS3D=` (24 Oct) are gone: an INF that still has the line is read
  without it, and the next save leaves it out. `dlg_3d_on` stays only for the tests.
- **A choice is never marked by `SELECTED` on a background object** (a page in a Settings
  sidebar, say): in 3D the AES inverts the gray, which comes out dark green in EmuTOS's 256
  colors (EUpdate, 24 Oct 2026). Mark it with a black bar, as the title band is drawn
  (`te_color` 0x1071), or with a radio button.
- **Exit buttons one under another get room between them** (half a line) when 3D is on: raised,
  they grow by a few pixels and touch.
- **Dialogs an app draws itself** (ECal's and EContact's) follow the same look where
  `dlg_3d_ok()`: the AES's 3D background color, raised exit buttons, white fields.
  Their sessions propose how before doing it.
- **Buttons are the AES's** (a tester's report, 27 Oct 2026, of EFTP's): an exit button is a
  `G_BUTTON` with the AES's flags, drawn by the AES, never one drawn by hand or a box made to
  look like one, so it looks as every other program's buttons do on that AES.
  This is about a dialog's buttons; a toolbar's hand-drawn buttons are accepted when they behave right (3.4, D33).
- **Ticks and radios** (D23, D24): a bitmap tick for on/off, radio buttons for one of up to four choices, a pop-up
  button above four; the shared engine grays a choice that does not apply.
- **Checked:** `common/tests/dialog` (`make test`, the flags for each kind of object; `run.py`,
  EmuTOS and `--xaaes`). Each app shows its Settings, the Font dialog and an alert in Hatari on a
  Falcon with TOS 4.04 (3D), under XaAES, and on an ST with TOS 1.04 (flat, unchanged). Anything the app draws into a dialog itself (a list, a sample, a line of
  text) clears its place by drawing the tree there (`objc_draw`), never with white, so it sits
  on the 3D background.

### 5.7 Pop-up buttons, frames and edges (must; a tester's report, 27 Oct 2026)
- **A button with a down arrow opens a pop-up menu there and then:** the shared `popup()` (3.3),
  over the button, the choice it shows checked; a click on another choice changes it at once.
  **How the button is drawn** (EHypView's `start_show`, EMail's `Translate into`): a `G_BOXTEXT` with
  `TOUCHEXIT` and `te_thickness = -1` (an outline), its text a space, the choice padded to the button's width, and
  the system font's down-arrow character `\x02` as the last character: `sprintf(label, " %-21s\x02", choice)`.
  It sits in the settings' value column (`SX + 30`) or after its label; it is never a plain button
  and never a drop-down drawn by the app. **The menu opens with the checked row over the button** (D27): EHypView
  does; EFTP, ECal, EContact, EMail and EPlay change (CONTROLS 5, ui/DEVIATIONS.md C8).
- **A choice from a long list is not a pop-up** (EMail's and ECal's time zones, some 400): its
  button shows the choice and ends in "…", with no arrow, and opens a dialog with the list (and a
  field that finds in it). An arrow that opens a dialog promises what it doesn't do.
- **Every text field you type into has a frame,** in a dialog or in a window: one line round it,
  white inside, flat or in 3D (a `G_FBOXTEXT`, or the app's own drawn the same). No field without
  one beside one with it.
- **Panes meet with one line,** and a pane's bar (5.1, `pb_draw`) sits against that line: its own
  frame is the line, never a second line beside it, never a gap. Where a pane meets the window's
  edge, the window's own frame is that line.
- **A splitter is not a gap** (EFTP, 27 Oct 2026): where panes can be resized by dragging between
  them, the 4-pixel splitter stays (EMail's and EFTP's `DIV`: the panel gray in color, dotted in
  mono, grabbed a little wider than it is drawn), as Atari programs have them. A pane bar beside
  it touches it, its own frame its edge on that side: no white pixels and no second line between
  the bar and the splitter.
- **Checked:** each app looks at every window and dialog of its own in Hatari on TOS 1.04 (flat),
  TOS 4.04 (3D) and under XaAES before its release; the hub then lays the releases' windows side by
  side and sends each app what differs.


### 5.8 A click in a list: selected on press, done on release (must; decided 1 Nov 2026)
Every list works this way: folders, messages, files, contacts, events, a library's entries, a
document's pages, a playlist.
- **Mouse down:** the row is shown selected at once, before anything else. Only the old and the
  new rows are drawn, within the 50 ms of the Speed table, and nothing waits for the action. Where
  both don't fit in 50 ms (an 8 MHz ST), the pressed row is drawn in the press's own turn and the old
  row in the next turn, before the release's action (ClaudeST, 1 Nov 2026).
- **Mouse up:** the action starts (the folder opened, the message or card shown, the file's
  details, the page) when the button is let go over the same row. Let go elsewhere, the selection
  stays and nothing else happens. Moved a few pixels while held, it is a drag (4.2), with no
  action at the end of it.
- **A list whose chosen row is what the window shows** (a folder list, a sidebar's books and
  groups): let go elsewhere, the old row is drawn chosen again, as a button let go elsewhere, so
  the row shown chosen is always the one shown (EContact's case, 1 Nov 2026).
- **Shift or Control held:** the selection changes on press (Shift a single row, Control a range:
  [ui/WINDOWS.md](ui/WINDOWS.md) 2.2), and nothing is opened on release.
- **A double click:** the first click as above; the double-click action runs when the second click
  is released.
- **Buttons the program draws itself** (toolbars, tabs, a Continue strip, a sidebar's entries, a
  player's Play and Stop) the same way: drawn pressed on press, their action on release over them,
  nothing if let go elsewhere, as GEM's own buttons in a dialog do.
- **The right button** opens the context menu on press, on the row it selects (3.3), as now.
- **What acts when:** buttons act on the release over them; menus, pop-ups, ticks, pop-up buttons, Settings page
  names and list rows act on the press. **The one exception is Stop in a job, which acts on the press** (EFTP; EUpdate's
  other toolbar buttons act on the release; D32). Where a click opens a menu and a double click does another thing
  (EContact's card values), the double-click wait stays.
- **No waiting for a second click:** a window's event loop asks for one click (evnt_multi's clicks 1), so
  the AES hands the press over at once; a loop asking for two holds every single press back for
  the double-click time. The program times the double click itself (evnt_dclick's setting).
  An accessory under TOS that waits for the release as an `MU_BUTTON` event (common's
  `press_track`) loses a double click's second press most times when it asks for one click (ECal,
  1 Nov 2026, TOS 1.04: 2 runs in 3, idle), so such an accessory keeps asking for two and uses
  evnt_multi's count (`breturn`). Waiting for the release by `graf_mkstate` instead didn't cure
  it (ECal: 4 runs in 5): the loss follows a first press handed over while the button is still
  down, after which TOS gives the second press to no one asking for one click. EContact's
  accessory asks for one and loses a double click only when one begins inside a stretch. Window event loops ask for one; dialog loops
  ask for two unless the app builds `-DDLG_CLICK` (ECal and EFTP do): ui/CONTROLS.md 6.
  **A multitasking AES** (XaAES under MiNT, rig of 4 Nov 2026) holds a double click's presses back
  and gives the pair to no one who asked for one click: EFTP's lists did nothing at all on a CT63,
  not even the first press selected. There common's `evnt_multi_` asks the AES for two (0x102,
  as the accessories do under TOS) whenever a program asks 0x101 or the plain one click for the left
  button's press (1, mask 1, state 1: filepick's and EFTP's loops; asked as two with the state 0, as
  the 0x101 callers do, because 0x102 with state 1 makes XaAES hand back the same press every 10 ms;
  filepick's double clicks did nothing under XaAES until 9 Nov 2026), and a pair the AES counted as
  two is the second press of a double click (`aes_double`, read by `press_double`): programs change
  nothing. A single press there selects after the double-click time. TOS is asked for one as before. Either way a double click begun while the
  app is inside a stretch can lose its second press: short stretches (Speed) keep that window
  small.
- **The press drawn at once, not at the release** (EHypView, 1 Nov 2026): TOS's AES (1.04 and
  4.04) holds `wind_update(BEG_UPDATE)` back while the left button is held still, so a row drawn
  "on press" under it showed only when the button was let go or the mouse moved (1.4 s for a
  1.5 s press, hidden from AESGAP, being inside an AES call). A press is drawn between common's
  `press_update_begin()` and `press_update_end()` (`click.h`): on a single-tasking AES they skip
  the lock while the button is down (nothing of another program's runs while we make no event
  call); a multitasking AES keeps it. The rigs check a held, still press by its pixels, not only
  by its stretch.
- The action's work runs after the release in slices, as any long job does (Speed). The rigs time
  the two apart: press to row drawn (50 ms) and release to the action's first stretch.


### 5.9 The progress bar (must; decided 3 Nov 2026)
One bar for a whole job, at the foot of the status bar, filling from left to right: common's
`progbar` (`ui/progbar.h`). Its colors are fixed along its width, so filling it reveals them, and a
bar nearly full shows them all:
- **256 colors: blue,** dark navy at the left edge to light sky blue at the right. The blues are
  the ones the palette loaded has, sorted dark to light and spread along the bar (TOS 4's 256 has no
  light blue, NVDI's and EWeb's do), up to 16 of them; never the bar's ground. A bar's pens are the
  exception to 5.2's "pens 0–15 only": `progbar_pens` reads them from the palette as it is, at the
  start and again whenever the app changes pens 16 and up.
- **16 colors: pens 1 to 15 in order,** left to right, less any pen the color of the bar's own
  ground (white, the bar's light gray), so every part shows.
- **Every other screen** (mono, 4 colors, true color): **black.**
- **One bar for the whole job,** not one a phase: the words beside it say what is being done
  ("Reading the page...", "Laying the page out..."). It is drawn only where it grew since the last
  turn (`progbar_fill` from..to, the Speed rule), and the app draws the ground beyond it.
- `common/tests/progbar`: `make test` (the pens in each kind of screen, against TOS's, a TT's,
  NVDI's and EWeb's palettes; a bar drawn in pieces is the bar drawn whole) and `run.py WORK
  MACHINE [--nvdi]` (PRBTEST.PRG's screenshot).
- EWeb and EPDF use it (their status bars, as decided; EConvert too); EFTP's rows, EContact's progress box and EWeb's
  quit box still draw their own bars; EPlay and the apps in maintenance when they next draw progress
  (section 8). The geometry is the app's: [ui/CONTROLS.md](ui/CONTROLS.md) 7.
- **Two written exceptions to one bar per job** (decided 9 Nov 2026): EFTP keeps a bar per running row in its Transfers
  pane, drawn with `progbar_fill` in the shared colors (D48), and EConvert keeps its two bars (D34).

### 5.10 How a dialog is run
Built in code from AES objects, always centerd, text on a multiple of 16 pixels across; in a window under a
multitasking AES. **Every dialog has a black title band** (in a MiNT or MagiC window the window's own title replaces
it; D22). Return picks the default, a click outside rings the bell, buttons are 10 cells wide, wider only if the label
needs it (D26), with Cancel then OK at `W - 24` and `W - 12`. **Keyboard reach is a rule** (D25): Space ticks a tick,
the arrows move between radio buttons and in lists, and the Settings pages have keys; today Tab and the arrows visit
the text fields only, and how the focus reaches the other controls is open. **An out-of-range number is refused with
an alert that says what to type; nothing is changed silently** (D30). On/off is a bitmap tick, one of up to four
choices radio buttons, more a pop-up (D23, D24). Everything, with the anatomy of each standard dialog:
[ui/CONTROLS.md](ui/CONTROLS.md) sections 1 and 10.

### 5.11 Job windows
A window or pane whose work is a run of items watched by the user. EFTP's Transfers pane is the reference for
a list of items; EUpdate's info line and EWeb's and EPDF's status bar with the 5.9 line are the others. The
rows, states, words and keys: [ui/WINDOWS.md](ui/WINDOWS.md) section 8. **In every job** the formats are `45%`,
`2 min left` and `12 KB of 3.4 MB` (D35), and `Stop` is the job's word (D31). EConvert keeps B2, a fixed form with two
bars (D34).

### 5.12 The file dialog: opening and saving (must; decided 25 Nov 2026)
The family's own file dialog, `common/ui/filepick.c`, is the default wherever an app saves a file:
`filepick_save()` (Save as with the proposed name, the folders and the files of the save type, one row chosen at a
time, the type's extension added, `* ? \ :` refused, 8+3 off MiNT, and "NAME is there already. Replace it?" before it
closes). Opening several files is `filepick_run()` (EPlay's Add files). It runs its own loop with the app's idle()
called, so music, transfers and jobs go on while it is open. **Every app that offers it has the setting "Use the system
file selector"** in its Settings, on the General page, or the first page where there is none (EMail: Mail) (off by default; `SYSFSEL=1` in the INF), which sends the same calls to the AES's own selector
(`filepick_system`), with the name filled in and the same replace question. The look is as approved on 25 Nov 2026
(common/tests/filepick/save.py takes its shots); the app writes the file itself, in steps where it is large (6.5).
**One exception, EContact** (decided 25 Nov 2026): its Export keeps the AES's own selector. The dialog adds about
20 KB to a program (filepick.o 12.3 KB of code and 4.7 KB of buffers, dirlist.o 2.6 KB, as a 68000 build for size),
and EContact's one build for the accessory and the program has 56 bytes left over the 1 MB ST's floor. Its Import and
folder choice use the AES's selector already.
EWeb's "for now" on plain TOS (decided 26 Nov 2026: the AES's selector there) ended on 27 Nov 2026 (decided: the
family's dialog again, from the release with EWEB.ACC): the press held after its download box is EWeb's own and shows
with no family dialog before it.

### 5.13 Sound (must; 27 Nov 2026)
An app that makes a sound of its own (EMail's new-mail bell first) does it through `common/ui/bell.c`, or keeps
these rules where it plays more than a bell (EPlay):
- **Never take sound from someone else.** With the Falcon's XBIOS sound calls (`_SND` bit 2) only once `Locksnd()`
  has succeeded; on an STE or TT not while the DMA's play bit is set; on the YM not while `Dosound` still plays. Busy
  means silent: no wait, no retry. EPlay holds the lock while it plays and gives it back on pause and stop.
- **On the Falcon, never route sound behind a driver's back** (decided 1 Dec 2026): with the matrix as TOS sets it,
  DMA playback feeds every destination, the DSP port's output too, so a digital audio interface there gets a sample
  played to the DAC as noise. A bell or other short sound of the family's on the Falcon is the YM chime; its DMA is
  never started and its matrix never written. A player (EPlay) routes the matrix itself and keeps its own rules.
- **Put back what you change** once the sound has ended, at the next event turn (`bell_poll()`): the DMA's mode,
  then, where locked, `Unlocksnd()`. **Never the user's volume** (the LMC1992, the Falcon's
  attenuation): the level is in the sample, a bell's peak -6 dBFS in 8-bit DMA (decided 29 Nov 2026: lower keeps too few bits and sounds grainy). The one exception is a player's own volume
control, which the user turns (EPlay): set only while it plays, and put back after. The STE's LMC1992 can't be
read back, so it goes back to 0 dB, the value TOS starts with. The YM goes only through `Dosound`, ends
  with its voices silent and leaves register 7's port bits as they were.
- **Never block:** the sound starts and the call returns; nothing waits on it to end.
- **Give the lock back while a box is up.** `bell_poll()` runs on every event turn, and inside the family's dialogs
  through `dlg_idle` (`dlg_idle = bell_poll`: every 20 ms), so an app that rings and then opens a modal box (EMail
  check's news) gives the lock back about 1.7 s after the ring, whatever the user does. The AES's own `form_alert`
  (MiNT or MagiC without BGEM.NG) has no idle: there the lock waits for the answer, known and accepted (27 Nov 2026).
- **Nothing on a machine with neither** (`_SND` says; TOS 1.00-1.04 sets no cookies, and no `_MCH` either means an
  ST, which has the YM). No ban under MiNT or MagiC: `Locksnd` decides there too.
- **A sound the user hears is a setting**, on by default where the owner chose so ("Ring a bell for new mail", EMail,
  `BELL=`), and one NatFeats line each time it rings or stays silent and why, for the rigs (`BELL dma`, `BELL ym`,
  `BELL silent: off`/`busy`/`none`), with a rig case beside a stand-in that holds the sound.
- An accessory calls `bell_init()` before its first event: the sample's ST-RAM copy, where the image is in TT RAM, is
  taken then through `acc_core` (2.2).

---

## 6. Settings, files, errors

### 6.1 Settings
- **Where the files live,** in an app that has an ACC:
  - Settings file: `X:\NAME.INF` in the **root of the boot drive**, where the ACC can always find it.
  - Data, and the encryption key `NAME.KEY`: a folder named by `FOLDER=` in the INF. The PRG uses the
    folder it was started from and writes it there; the ACC reads it, and asks when it is missing
    (ECal/EContact's `find_workdir` and `locate_folder`). A root (`C:\`) is a folder too.
  - An INF left next to the PRG by an older version is copied to the root the first time.
  - A PRG-only app keeps its INF and key next to the program.
  - **"The folder it was started from" is `app_dir()`** (`atari/gem.c`, from the command `shel_read`
    gives), never the current folder (decided 28 Oct 2026). TOS 1.04 and 4.04 start a program that
    another program starts with `shel_write` in the desktop's folder, whatever folder the caller set
    (EMail starting EWeb: EWeb missed its fonts). EmuTOS, MagiC and MiNT set it, so the emulated
    rigs never showed it; `common/tests/appdir` checks it on a real FAT floppy. Every file a program
    keeps beside itself (INF, key, fonts, `TLS.OVL`, `CACERT.PEM`, help) is found from there. An
    accessory has no command of its own: it keeps `FOLDER=`.
- **The INF is plain text:**
  - One `NAME=value` per line, CR/LF line ends.
  - `;` comment lines that explain each setting.
  - **An empty line after every setting** (decided 22 Oct 2026): a setting's `;` notes and its
    `NAME=value` line, then one empty line, so each reads as its own paragraph; a `[SECTION]` line
    has an empty line before it. A setting with no note of its own (EUpdate's `HAVEDATE=` under
    `HAVE=`) is a paragraph too. Reading skips empty lines; writing back keeps them.
  - The program writes it back keeping comments and unknown lines.
  - **The INF is written only when a setting changed** (decided 12 Nov 2026). Quitting, closing a window or
    leaving a dialog with nothing different from what was read at the start (or last written) writes no file:
    no open, no write, no rename, and the file's date stays. A change the user makes (a setting, a window's
    place or size, a pane's width, a font, a last-used folder or account) still writes it, once, at the
    moment the rules in 6.5 allow (at once for a setting the user just chose; at quit for the rest). The
    program keeps what it read and compares, or marks the setting dirty where it is changed; it never
    writes "to be safe". A program that rewrites a file in a new version's form (the old key read once,
    D43, D44) writes it once, on the first run that read an old form. This covers `NAME.INF` only; caches,
    logs and data files follow 6.5.
  - **Window, pane and font keys are `WINDOW=x,y,w,h`, `PANES=` and `FONT=name,points`** (decided 9 Nov 2026): the
    focus apps now, the others when they next move their settings. **An app that changes a key may read the old key
    once,** so the user keeps the window and the font: the new key wins and only the new one is written. This is the
    one exception to "no compatibility code" at the top of this file (D43, D44).
- **One Settings… dialog** (^,), the one EMail, EFTP, EUpdate, EWeb and EHypView have, built the same way
  (decided 9 Nov 2026: an app that draws its own look does not match the family's Settings dialog).
  **Copy the real one, not a description of it:** `settings_sidebar()` in EMail's `ui/dialogs.c` (EFTP's,
  EUpdate's and EWeb's `ui/dialogs.c` and EHypView's `src/gem/settings.c` are the same layout with their
  own pages). Its parts, in characters of the system font (a character is `gl_wchar` x `gl_hchar`), as
  built there:
  - **The box.** Width `SX + PW`, where `SW = 13` is the list's width, `SX = SW + 2 = 15` where a page
    starts, and `PW` = 42 (EMail, EFTP, EUpdate), 44 (EWeb). Height: the tallest page from row 2, plus the
    row of air, plus the button row, plus one empty row (2 rows fewer than with the headings before 3 Dec 2026). An `OUTLINED`
    `G_BOX`, as every dialog (5.6).
  - **The title band.** The first row, " Settings" (a space, then the word), in the dialog's title look
    (`d_band`, `G_BOXTEXT` 0x1071 in EHypView). In an AES window (`dlg_band`, 3.5) the window's title says it
    and the band is left out.
  - **The list of pages** at the left, `SW` wide, from row 1 to the bottom: a one-pixel line at its right
    edge (`G_BOX`, width 0, the line at column `SW`), plain words on white, each `"  Name"` (two spaces), one
    per `G_BOXTEXT` with `TOUCHEXIT`, rows 2, 4, 6 ... (every second row, each step a half character
    lower than the last: `gap = gl_hchar / 2`). **The chosen page is a black bar** (its `te_color` is 0x1071,
    the others' 0x1180; never `SELECTED`, 5.6), never a button, never a tab, never a frame.
  - **A page** at column `SX`: its settings from row 2, with **no heading and no line over them**
    (decided 3 Dec 2026: the list's black bar names the page already; a heading repeating it took space for
    nothing; common's settings.c, 3 Dec 2026). One page's objects are shown at a time (`page_of[]`, `show_page()`); a click on a name changes the
    page and the dialog stays open.
  - **The settings.** Labels are `G_STRING`s at column `SX`; the values' column is `SX + 30` (EMail's `FX`);
    a tick is `d_tick` (the family's check box, then its words), a field is `d_field` (framed, 5.4), a
    choice of up to four is radio buttons (the engine grays one that does not apply; D24), of more a pop-up button
    (5.7), from many a button ending in "..." (5.7). **No explanations in Settings** (decided 3 Dec 2026:
    explanations are for the help file): a page holds labels, ticks, fields, choices and their units (KB, %,
    min, hours) only; no line under a setting saying what it does, what it needs, where else it is set, its
    limits, or what to install on the Gateway. Each such text moves to the help file's Settings chapter (4.3),
    under the page's name. A number out of its limits says so in its alert (D30).
  - **The buttons.** On row `H - 2`, **Cancel then OK**, 10 wide each, OK at the right: Cancel at
    `W - 24`, OK at `W - 12` (EMail: `SX + 18` and `SX + 30`; EWeb is off by 2 and 1: ui/DEVIATIONS.md C3). OK is `DEFAULT`. Both `EXIT`. Return is OK, Esc
    and Undo are Cancel (3.5). No Apply, no Help button, no other buttons in the dialog's own row.
  - **What happens.** Nothing is kept until OK; Cancel, Esc and Undo keep nothing. The dialog stays open
    while ticks and pages change. A number out of its limits is refused with an alert (D30), and the controls and
    pages are reached from the keyboard (D25).
  - **Not allowed:** one long page with no list (EPDF 2.1 had one); the list as a row of tabs or buttons
    along the top; a dialog narrower than the list plus a page; the title in the middle; OK on the left (the Font and Languages dialogs and EPlay's Settings still have it: C1).
- **Which pages, and in what order.** The pages belong to the app, in one word of at most 11 characters (12 where the app gives the list 14 columns: EPDF's
  Optimization),
  in this order, each only if the app has it: **General** (what the app does, and its start), the app's own
  pages, **Look** (colors, pictures, text size, anything seen; a font is chosen in Options > Font..., not
  here), **Gateway**. **No Advanced page** (decided 3 Dec 2026): `Write a log` is in the Options menu only
  (6.4), and a setting that sat on Advanced goes to the page it belongs to (EUpdate's "Check certificates on
  the DSP" to Gateway, under Direct connection, as ECal's, EContact's and EMail's). **Gateway is the same in every app that talks to a server or the
  Gateway** (decided 2 Dec 2026: the page was "Secure", but the Gateway does far more than a secure
  connection): "Direct connection: TLS on this Atari (68020 or better)" as a tick (the same tick as the
  Options item "Direct connection", the two kept in step, the choice between the Gateway and a direct
  connection), and, under it, "Through the Gateway:" with its Address and Port fields (the words of 7.3).
  An app whose Gateway settings sit inside another page moves them to a Gateway page of its own (EMail's
  Connection, EPlay's Stations). Where each account names its own server (EMail: the Gateway's servers and
  login, or the provider's, in the account dialog), the Gateway page has the tick and no Address or Port: a
  line under it says where the address is ("The Gateway's address is each account's server (Options >
  Accounts... > Edit)"), and the servers stay with the accounts. A service the Gateway runs for an app's own work stays on
  that app's page (EMail's Translate on Connection, EPDF's on General, EWeb's Translate page). An edition
  with no TLS (EPlay's STE edition) names the tick "Direct connection" alone. Settings that are what the Gateway does for one app go on a page named for
  them, not "Gateway" (EPDF's document settings: **Optimization**). The pages (2 Dec 2026; 3 Dec 2026):
  EPDF: General, Optimization, Gateway; EConvert: General, Gateway; EWeb: General, Look, Gateway, Scripts,
  Translate (Look takes what is seen: pages' pictures, text size, EWeb's own colors in 256 colors, narrow
  letters for Arial's pages; the cookie jar moves from Gateway to General); ECal: General, Events, Time zones,
  Refresh, Contacts, Gateway; EContact: General, Refresh, Gateway; ClaudeST: General (the system file
  selector), Gateway; EUpdate: Checks, Files, GitHub, Look, Gateway; EFTP: Transfers, Names, Look, Connection, Gateway; EMail: Mail, Writing, Signature, Look,
  Contacts, Connection, Gateway; EPlay: Playing, Library, Files, Gateway (Stations held only the Gateway's address, so it goes); EHypView: General,
  Library. Each app makes the change with its next release. An app with one or two pages still has the list.
- **Air above the buttons, nothing left behind** (decided 2 Dec 2026): a page's last setting ends at least a
  full row above Cancel and OK (common's settings.c keeps the pages' area a row short of the buttons; an
  app gives the dialog the rows its fullest page needs plus that row, and `settings_crowded` is 0 after a
  build: its tests check it). Every object of a page lies inside the pages' area, so a page switch, which
  fills that area with the ground, leaves nothing of the page before. An app with its own dialog (ECal's and
  EContact's FIELD dialogs, until they move to the engine; EMail's own) keeps the same two rules, checked in its rigs by
  switching from its fullest page to each other page and comparing with that page opened fresh.
- **One engine** (decided 9 Nov 2026; the hub, 9 Nov): the dialog is `common/ui/settings.c` (`settings_run`), built with
  the object builder `common/ui/dlgbuild.c` (`db_begin`, `db_add`, `db_text`, `db_field`, `db_long`, `db_tick`,
  `db_button`, `db_band`, `db_end`), both lifted out of EMail 2.14's `settings_sidebar()`, `show_page()` and `d_*`
  (EFTP's, EUpdate's and EWeb's `ui/dialogs.c` and EHypView's `src/gem/settings.c` were copies of them). **An app writes only its pages**: an array of
  `{ "Name", build }` and, for each, a function that adds that page's words and values at column `x`, row `y`:
  `set_text`, `set_tick` (the family's check box), `set_field`, `set_long` (5.4), `set_popup` (the pop-up button of
  5.7, opened over its button with the choice checked), `set_button` and `set_value` (a button that opens an app's
  dialog or list), `set_y(s, n)` (row n with the family's air between rows). The list, the band, the line, the bar,
  the heading, Cancel and OK and the geometry above are the code's and are not passed in: an app gives the page
  width (42, EWeb 44), the height in rows, and its pages. The values are the app's own variables, passed by pointer;
  Cancel, Esc and Undo put every tick, pop-up and text back as it was when the dialog opened. Return is OK, Esc and
  Undo Cancel (3.5), the long fields take their keys, the dialog opens in a window of its own under MiNT and MagiC
  (`dlg_band`, `dlg_in_window`) and is drawn again after a pop-up or a dialog of the app's over it. The header
  `settings.h` has a complete example. **An app moves to it (EPDF first; the apps in maintenance, section 8, when the owner ends it) by deleting its own
  `settings_sidebar()`, `show_page()`, tick and page tables and loop, and says so in its commit**; no app keeps a copy. Checked in
  `common/tests/settings`: `make test` (the tree's geometry, the pages, ticks, fields, pop-ups, the keys, the limits,
  against a stand-in AES) and `run.py` (SETDEMO.PRG: EMail 2.14's six pages and EHypView 1.39's two, built with the
  engine, in Hatari on TOS 1.04 and TOS 4.04 and compared pixel for pixel with the real programs' releases;
  `--xaaes` under FreeMiNT and XaAES).

### 6.2 Alerts
Layout, wording and defaults in detail: [ui/CONTROLS.md](ui/CONTROLS.md) section 8.
- **One shared `alert()`** (`common/ui/alert.c`, from ECal's): it wraps text to 30 characters, at most 5
  lines (a sixth is dropped without a word), and runs bidi.
- **Icons:**
  - 1 (!) to inform
  - 2 (?) to ask
  - 3 (stop) when something failed
- **Text:** what happened, then what to do: "Can't reach the server. | Check the network and try again."
  Error numbers go at the end in brackets, if at all.
- **Buttons are verbs** ("Delete", "Keep"), at most 3 of about 10 characters (`alert()` takes 20). Every
  button is as wide as the longest label plus a cell; a lone OK is written `" OK "`. The first button repeats
  the question's verb and **Cancel comes last** (in a dialog box Cancel is the left one of two).
- **The default (`def`, Return)** is the safe button: Cancel for a destructive question, the first for the
  others; 0 is none. EFTP's "Already there" defaults to Skip (D29).
- **Esc and Undo pick the last button** (3.5), so it is always Cancel or the button that does nothing.
- **On a multitasking AES (MiNT, MagiC) it is the AES's `form_alert`**, with the same text (3.5).

### 6.3 Progress and status
- **A short status goes on the info line.**
- **Long work** (sync, transfer, download) shows progress inside the window with a **Stop** button
  (EFTP's Transfers pane is the reference: 5.11); `Stop` is a job's word and `Cancel` only a dialog's (D31).
  Playback is not a job (D54). A modal progress box only when there's no window to show it
  in. Esc and Undo stop it, the pointer is the busy bee, and the result goes on the info line.
- **The app stays usable while network work runs**, wherever the protocol allows it.

### 6.4 Crashes
Every app installs the shared crash handler (`common/atari/crash.c`, from EMail's). It writes `CRASH.LOG` next to the
INF, and on the next start the app offers to show it (`crash_offer()` in `common/ui/aboutbox.c`).

### 6.5 Disk access (must)
Every open costs real time on the family's disks (an SD card on SCSI under HDDRIVER, ACSI drives):
each `Fopen`, `Fcreate` and `Fsfirst` walks the FAT and the folder and reads sectors. Measured on
18 Oct 2026: EContact 1.49's accessory opened files 146 times to sync 25 photos, and EHypView 1.12's
opened its 491 KB index 123 times, 4 KB at a time. Decided 18 Oct 2026:
- **What the user does goes to disk at once.** An event, a contact, a message or a setting the user
  made or changed is saved there and then, in one safe save (`pf_save`). Nothing the user typed
  waits in memory.
- **Bulk work goes through memory.** A sync, a download, a transfer or an index gathers what it
  brings in memory and writes it in one go at the end of the job, or when its buffer is full: never
  a write per card, photo, event or block. What a reset loses is fetched again by the next sync.
- **The memory: TT RAM first, else ST RAM** (decided, as EFTP does it). A program takes
  its job's buffer with `big_alloc` (`common/atari/bigbuf.c`, from EFTP's `pf_bigbuf`): TT RAM, a
  TT's or an accelerated Falcon's Fast RAM, when there is enough of it, else ST RAM, with 64 KB of
  TT RAM and 32 KB of ST RAM left; Malloc on TOS 1.x. The heap prefers TT RAM too (`libc.c`,
  Mxalloc mode 3) and the programs are built with PRGFLAGS 7 (they load and Malloc in TT RAM). An
  accessory has only the memory it took at boot (2.2): its `acc_heap` takes it from TT RAM when
  there is some, and its buffers come out of that heap.
- **TT RAM to the disk** (18 Oct 2026, from EWGET's runs on a real Falcon): straight, in big pieces,
  when `big_direct()` says the driver bounces DMA itself (the `_FRB` cookie: HDDRIVER sets it);
  without `_FRB`, through a piece of ST RAM (8 to 32 KB) for each Fwrite and Fread. Copying through
  ST RAM didn't stop the Falcon's crash at exit, so it is not the cause. TOS 3.06 and 4.0x set
  `_FRB` themselves when there is TT RAM, so the copy is for unusual driver set-ups: it matters
  for bulk reads and writes; small, rare ones (the clipboard, CRASH.LOG) go straight.
- **The buffer has a fixed size.** The programs run in 1 MB, so the buffer is sized from what is
  free. A job that outgrows it writes a buffer at a time, each piece one open, write and close. A
  program edition writing a big file (EFTP's transfers) may keep that one file open for the whole
  job and write it in big pieces.
- **Read in one go.** A file is read whole in one open when it fits, otherwise in big pieces
  (32 KB on a 68030, 16 KB on a 68000, within a background step's slice), never in small ones.
- **Fewer files.** Many small items go into one file with an index (a pack), not a file each: every
  lookup in a folder of hundreds of files is slower.
- **One look per file.** Sizes and dates come from the folder listing's DTA (`Fsfirst`/`Fsnext`);
  a file isn't looked up again in the same job, nor opened twice for one request, and the settings
  file is read once per start.
- **No disk while idle.** Whether a file changed is checked when the window opens or a job starts,
  never on a timer.
- **NatFeats only where a test asks** (decided 15 Nov 2026: an INF setting the tests can
  add, with no bearing outside). The emulator's console (common's `nf_debug`, `nf_probe`,
  `nf_find`) is looked for only when the app sets `nf_on` (`tos.h`), from `NATFEATS=1` in its INF, read before
  its first log line; only the test rigs write the key, it is in no Settings page, the app writes it back only
  when it read it (EMail's way: a rig's key survives the INF rewritten, a user never gets it; a rig of a first start,
  with no INF, writes one holding NATFEATS=1 alone, or its NatFeats lines never come: EMail's xaaes_test), and with it absent nothing
  is probed and a real machine never runs the probe's illegal instruction. (A Vampire V4SA's Atari core, its
  VBR away from 0, ended EMail and EHypView and hung EWeb, EPDF and EPlay at that probe. nf.S also takes the
  vector from VBR now.) Common's own test programs set `nf_on = 1` themselves.
- **TLSFB.OVL for the FireBee** (decided 15 Nov 2026: TLSFB.OVL, and FireBee editions only when a report asks for one). Every
  app with a Direct connection ships `tlsfb.ovl` beside `tls.ovl` (common's `tlsovl/tlsfb.ovl`, the same sources
  built for the ColdFire: `make CPU=5475`); `tls_ovl.c` loads it by itself where the `_CF_` cookie is set, and
  `ovl.c` flushes the ColdFire's caches its own way there.
- **TLS060.OVL for the 68060** (decided 8 Dec 2026: every app with a Direct connection ships it, from its next
  release). The standard package carries `tls060.ovl` beside `tls.ovl` (common's `tlsovl/tls060.ovl`, the same
  sources built for the 68060: `make CPU=68060`, with none of the 68030 build's 64-bit `mulu.l`, which a 68060
  traps into its support package, an exception where there is none). `tls_ovl.c` loads it by itself on `_CPU`
  60 without `_CF_` where it is beside the program, else `tls.ovl`; the FireBee package doesn't carry it.
  Not on a 68080 (a Vampire V4SA), told by common's `cpu_is_080()` whatever `_CPU` says (its own TOS 80,
  EmuTOS 40, FreeMiNT 60 or 80): it does the 64-bit `mulu.l` in hardware, so the 68030 build is its
  faster one (decided 15 Dec 2026).
  Its tests: `common/tests/tls030` (`make CPU=68060 test`) and `common/tests/coldfire` (`make test060`).
- **The 68060 inside the standard package, picked at the start** (decided 12 Dec 2026: no third package
  for the 68060). A 68060 runs the 68030 builds, so a 68060 build is a speed option, not a must: the FireBee's
  reason for a package of its own (ColdFire code under the same names) doesn't hold, and a third zip has no safe
  place in the order EUpdate up to 2.14 unpacks them. So:
  - an app's 68060 code ships in `name-x.y.zip` beside its 68030 code, as a file of its own named with `60`
    (`tls060.ovl`, `ewebjs60.ovl`), never in a zip of its own and never in the FireBee package;
  - the program picks it itself at the start or at its first load: on `_CPU` 60 without `_CF_`, and not a
    68080 (common's `cpu_is_080()`, 15 Dec 2026), where the file is beside the program, else the 68030 file;
    the user never chooses a program by CPU;
  - one program file for every Atari of the standard package: no second program for the 68060 (`EWEB60.PRG`
    becomes an overlay the one `EWEB.PRG` loads);
  - its tests: the 68060 file under `common/tests/coldfire`'s `make test060` way or the app's own 68060 row, and
    the 68030 file's run with the 68060 file absent.
- **Every app has a native FireBee edition, in a package of its own** (decided 22 Nov 2026: every app
  native on the FireBee; then two packages, one for the FireBee and one for the ST, TT and Falcon, EUpdate
  fetching the one for the machine it runs on, and the same file names in both; it replaces 15 Nov's
  FireBee editions only on report).
  - **Two zips a release, and nothing else** (decided 22 Nov 2026: no loose files in the release,
    only two zips, one for each platform): `name-x.y.zip` for the ST, TT and Falcon and `name-x.y-firebee.zip`,
    no loose files beside them. Both hold the very same file names (`ecal.prg`, `ecal.acc`, `ecal.hyp`,
    `tls.ovl`...), the FireBee's built as ColdFire code: every file under its standard name ("rename all other
    FB files into their standard filename"), so the FireBee package's `tls.ovl` is TLS.OVL's ColdFire build
    (common's `tlsovl/tlsfb.ovl`, copied under that name; `tls_ovl.c` in a FireBee build loads `tls.ovl` as it
    is), EWeb's `ewebjs.ovl` and EPDF's `render.ovl` the same. Installing either package replaces the files in
    place, so two accessories never meet in a root. EWeb's, EUpdate's and EPlay's `*fb` files take the standard
    names from their next release.
  - **Built** by common's `tools/mkfirebee.py --elf build/NAME.elf OUT` from the app's own rules: cpucheck.c
    becomes `cpucheck_cf.S`, -lgcc common's `ll64.c`; the build fails on any EMAC instruction or hand-written
    Line-A word in the sources (their own assembly is read, not a disassembly) outside a file named with
    `--emac-ok`.
  - **Each build names the other package** on the wrong machine (decided: separate words for a program and an
    accessory). A program: "ECAL.PRG is for the ST, TT and Falcon. On the FireBee, install ECal's FireBee
    package." [Quit], and on the FireBee build "ECAL.PRG is for the FireBee. On an ST, a TT or a Falcon,
    install ECal's standard package." [Quit]. An accessory the same with ECAL.ACC and [OK]: it shows
    nothing at the boot (2.2), registers its Desk entry (`cpu_acc_name`) and shows its alert when opened,
    never ending (common's `cpucheck.c` and `cpucheck_cf.S`; `cpu_acc_alert`, `cpu_cf_acc_alert` for its own
    words; ECal found that returning stopped the machine).
  - **EUpdate** fetches the package for the machine it runs on, for AERA's own repositories only (decided 22 Nov
    2026: the FireBee handling is for AERA's apps only; other GitHub projects are not
    affected): `-firebee.zip` where `_CF_` is set, the other zip elsewhere. Any other repository is handled as
    before.
  - **The order of the zips**: an EUpdate up to 2.14 takes every zip of a release, in the order GitHub's API
    lists them, and the last one unpacked wins. GitHub lists a release's files by name, not by upload (EUpdate
    on v2.12-v2.14, 22 Nov 2026; not promised by its docs), and `name-x.y-firebee.zip` sorts before
    `name-x.y.zip` ('-' before '.'), so the standard package comes last. A release carries the two zips and
    nothing that sorts after the standard one, and checks through the API, before it is announced, that the
    list ends with the standard zip.
  - **The first zips-only release's notes** say, in one line: "If you set Files in EUpdate's Get info for this
    program, empty it." An EUpdate whose Files names a loose file finds nothing in a release of zips (EUpdate,
    22 Nov 2026: its row says no file is chosen); DEFAULTS.INF names none, so only Files typed by hand.
  - **EUpdate's own move** (decided 22 Nov 2026: 2.15 as the bridge): today's FireBee EUpdate is EUPDFB.PRG
    2.14, which knows no FireBee package. So EUpdate 2.15's standard package still carries EUPDFB.PRG, its
    2.15 ColdFire build, for that release only. 2.15 on a FireBee then takes the FireBee package, writes
    EUPDATE.PRG, removes EUPDFB.PRG (and EWeb's and EPlay's `*FB.PRG` as it writes theirs) and says once:
    "EUpdate is now EUPDATE.PRG on the FireBee too (EUPDFB.PRG is gone). Start EUPDATE.PRG from now on."
    From 2.16 the standard package has no EUPDFB.PRG.
  - **Tests**: the ColdFire code under qemu-m68k -cpu cfv4e where it runs as a Linux program (common's
    `tests/coldfire` way: an app's core against its host build); each build's alert on the wrong machine (the
    FireBee stand-in, a Falcon, an ST), an accessory's boot reaching the desktop. GEM, the screen and the real
    speed are a FireBee's: the release, and the tester's log.
- **The log is written as it happens, the file kept open a second at most** (decided 15 Nov 2026: a log written
  later is of little use for tracing faults; 17 Nov 2026: the middle way, in the fix release, and every other
  AERA app that opens and closes its log that often changes the same way). Each line is one write at once to a file kept open; the
  close, where GEMDOS writes the FAT and the directory (140 ms a line on an accelerated Falcon's IDE, against 1.4 ms for the
  write), comes in the event wait once a line has waited a second, at once before a connection, at an error, at
  a crash's report, a save, the quit and appl_exit, never inside a TLS handshake (common's `conn.c`, 7db762f). An
  accessory closes it before every event call (2.2). A freeze loses at most the last second's lines. An app's
  own logger outside `conn.c` does the same.
- **No log without its switch** (decided 14 Nov 2026: a menu item to turn the log on and off, kept as a
  setting). A program that writes a log of its own (`NAME.LOG`: connections, measurements, a quit's
  steps, anything else) has `Write a log` as a tick in Options (last, 3.1), not in Settings (decided 3 Dec 2026: the menu has
  it; it was in both from 14 Nov), stored in its INF as `LOG=` and off until the user ticks it. With it off, nothing is written: no
  file, not one line. `CRASH.LOG` is the one exception, written by the crash handler (6.4) only after a
  crash. Found without it on 14 Nov: EHypView (`ehypview.log`, its quit's steps), ClaudeST (`CLAUDEST.LOG`,
  the same) and EPlay (`EPLAY.LOG`, every run).
- **Mxalloc may not exist** (EPlay, 15 Nov 2026): TOS 1.x has no Mxalloc and answers -32 (EINVFN), which is
  not "no memory". Every call of an app's own (outside common, whose bigbuf.c, libc.c, aboutline.c and offpage.c
  already do) falls back to Malloc on -32, as EPlay's `x_alloc` does; Mxalloc(-1, mode) for a size is Malloc(-1)
  there. EPlay 1.38 and every release before it could add no file on a real STE (TOS 1.62); EmuTOS has Mxalloc,
  so no rig saw it until the rigs ran on real TOS.
- **The log is capped** (hub, 9 Nov 2026): `conn.c` writes `NAME.LOG` in blocks, one open a flush, and a
  write that would take it over 256 KB (`conn_log_max`) moves it to `NAME.OLD` (an older one goes) and
  starts a new one, so the last 256 to 512 KB are kept and no log grows without end. The size comes from
  the handle already open (the app sets `conn_log_size = pf_handle_size`), not a look at the folder. An
  app may write one `conn_log_start("NAME x.y")` line at its start; `conn.c` never does.
- **What a call costs on a real Falcon** (CALIB.PRG, 5 Nov 2026; `common/tests/slowdisk`), per call,
  TOS 4.04, IDE, a file of 1 to 32 KB:

  | call | stock 16 MHz | accelerated, 50 MHz |
  |---|---|---|
  | create, rename, delete | 245 ms | 75 to 115 ms |
  | make or remove a folder | 300 to 380 ms | 270 to 315 ms |
  | close after a write | 270 to 340 ms | 35 to 140 ms |
  | open and close, a lookup | 2.8 ms, 1.3 ms | 1.5 ms, 0.65 ms |
  | read 32 KB, in one piece | 20 ms | 18 ms |
  | seek and read 1 KB | 9 ms | 8 ms |

  Reading is cheap and writing that changes the folder or the FAT is not: a new file is half a
  second on the stock Falcon. So: few files, each written once, in one piece; no file made,
  renamed or deleted where one written in place does (EWeb's two-slot files); a pack's index read
  once and its records read in pieces. The speed rig charges these times (`slowdisk`): the stock
  column on `Falcon-4`, the accelerated one on `Falcon`.
- **TOS's pool:** every open file and every folder looked into takes an entry in TOS's small
  internal pool, and folders keep theirs; when it runs out TOS halts ("OUT OF INTERNAL MEMORY", on
  a real Falcon with the family's accessories, 19 Oct 2026). Fewer opens and fewer folders are
  the lasting cure; every README's Getting started also tells the user to put `FOLDR100.PRG`
  (renamed `FOLDR400.PRG`) first in `AUTO` (the repo template).
- **Checked:** the rigs count each job's opens and lookups from Hatari's GEMDOS trace (EContact's
  and EHypView's `tests/hatari/acc_files.py`) and fail above the job's budget: about one open per
  file the job touches, plus a safe save's rename. An accessory's first boot (no `MEMKB=` or
  `HEAPKB=` in its INF yet) has one look more: common's `acc_heap_take` lists the boot root's
  `*.ACC` once to share the memory free among them (2.1); every later boot reads only its INF.

### 6.6 File names in lowercase (must)
On MiNT a drive can be case-sensitive (ext2, minix): there `EWEB.INF` and `eweb.inf` are two
files, and a program that asks for one doesn't find the other. A tester found the family's programs
missing their own files on an ext2 drive (24 Oct and 2 Nov 2026). Decided 2 Nov 2026:
every name the family gives a file or a folder is in lowercase, in the code and in the releases,
for every app (the ones in maintenance too: section 8).
- **In the code**, every file and folder a program opens, creates, looks for, renames or deletes by
  a name of its own is written in lowercase: its INF, logs, caches and their folders, `tls.ovl`,
  `cacert.pem`, `roots.dat`, `seed.dat`, `sigs.dat`, `crash.log`, its help file and resource file,
  and another AERA program it starts (`ehypview.prg`). TOS's FAT, EmuTOS's and MagiC's take a name
  whatever its case, so nothing changes there.
- **In a release**, every file the release and its zip carry, and every folder in the zip, has a
  lowercase name (`eweb.prg`, `eweb.hyp`, `tls.ovl`). EUpdate installs them under those names.
- **Not file names**, and they stay as they are: AES program names (`appl_find("EWEB    ")`, the AV
  and VA_START names), drag-and-drop data types (`.TXT`), the clipboard's `SCRAP.*` (every GEM
  program's convention, on the boot drive), and names shown to the user in texts, alerts and help
  pages, where Atari users write them in capitals (`EWEB.INF`).
- **Names from outside** (a file chosen in the file selector, dropped, given by VA_START or found in
  a folder's listing) are used exactly as they came.
- **What is on a disk already** isn't looked for under its old name (decided 2 Nov 2026: a fresh
  start): someone who installed an earlier release on an ext2 drive deletes its folder and installs
  the new one, which each app's first release under this rule says once in its notes.
- **Checks.** The hub runs each app's release under FreeMiNT with its folder on an ext2 drive.
  Hatari's emulated drive keeps the case a program writes, so a rig that reads a program's files
  from the host looks for them whatever their case (`ci_path` in `common/tools/machines.py`).

---

## 7. Networking and security

### 7.1 Connections
- **Transport:** the shared `net_tos` (STinG, or MiNTnet when present). Every networked app's
  README (Getting started) and guide tell STinG users to set the Delay in `STING.CPX` to 10 on a
  Falcon or TT, 25-50 on an ST: STinG polls the card that often, and on a real Falcon with a
  NetUSBee Delay 10 took downloads from 40 to 75 KB/s (EFTP, 20 Oct 2026). No app's code can do
  better than STinG's pace.
- **DNS:** STinG's resolver, else the built-in one with a **random transaction ID**. Every count
  and length in the reply is checked against what came (`atari/dns.h`, tested and fuzzed in
  `tests/dns`).
- **A Direct connection does TLS 1.2 on the Atari** (a TT, a Falcon, any 68020 or better; TLS.OVL, 7.4):
  - BearSSL, with RSA and the curves on the Falcon's DSP.
  - **Session secrets never touch the disk** (decided 14 Nov 2026: session secrets stay off the disk): a
    TLS session is resumed only within a run, from memory (16 kept, `tls.c`'s `NSESS`). What may be kept
    between runs is what isn't secret: `ROOTS.DAT`, `SIGS.DAT`, `SEED.DAT`, and the hosts that need ECDSA or
    every cipher (`conn_hosts_path`).
  - The chain, host name and date are always checked against `ROOTS.DAT`, which is built from
    `CACERT.PEM`: once the handshake is over and before any data goes either way (TLS.OVL 1.1,
    25 Oct 2026). During it only the server's key is taken, so a server that drops a slow handshake
    (Gmail, on a TT without the DSP: 17 s of checking) isn't kept waiting; a chain that fails ends the
    connection before anything of the user's is sent.
  - **There is no "ignore certificate" option**, now or later.
- **A 68000, or anyone who chooses, goes through the Gateway**, which does the same checks.
- **Connections time out after 60 s, and every network operation can be stopped:**
  - Esc or Undo while the busy bee shows (`ui/busy.c`: the keys are read while `conn` waits, and
    any other key is kept for afterwards), or the app's own Stop button (EFTP).
  - A stop ends the operation as a timeout would; the alert says "stopped", and nothing new is
    connected for it.
- **Network data is untrusted:**
  - Every length or count read from the network is range-checked before use: IMAP literals, HTTP
    Content-Length and chunk sizes, FTP replies, XML depth.
  - Parsers get host unit tests under AddressSanitizer, and fuzz targets: `make fuzz` (libFuzzer;
    `tests/fuzz/fuzz_net.c` plays the servers, one part of the input for each connection).
  - What once broke a parser is kept in the app's `tests/fuzz/found`; `make test` runs it and the
    seeds again with the build machine's compiler (`tests/fuzz/replay.c`), so no fix comes undone.

### 7.2 Passwords
- **Kept encrypted** with `secret.c` (XTEA, key in `NAME.KEY`).
- **If a password can't be encrypted**, the user is told; it is never stored in plaintext silently.
  `secret_encode()` returns 0 then, and calls the app's `secret_warn` once a run with the key
  file's name, for an alert ("can't write its key file ..., so the passwords in NAME.INF are kept
  unencrypted").
- **Never logged**, never in `CRASH.LOG`, never in a screenshot used in docs.
- **The log stays small:** `NAME.LOG` is capped at 256 KB and rolls over to `NAME.OLD` (6.5), so a log
  a tester sends or a user attaches is bounded; what is never logged (above) is never kept in `.OLD` either.

### 7.3 The Gateway
- **They live in [AERA-Gateway](https://github.com/whomper/AERA-Gateway)**: emailgate (EMail),
  ecalgate (ECal and EContact), eftpgate (EFTP), and `aeragate.py`, the rules below in one place.
  The apps carry `gateway/` as a read-only copy (`tools/sync-gateway.sh`), as they carry `common/`.
  ClaudeST's bridge stays in ClaudeST until it moves (decided 5 Nov 2026).
- **The Gateway session owns the gateway as one unit** (decided 7 Nov 2026). Everything that runs on
  the Gateway (the services, the installer, `aeragate.py`, the port table, CI, the one `VERSION`, the
  release, `update-pi.sh`) is committed, tested and released by AERA-Gateway's own session. The app
  sessions are the experts: each writes and maintains its service and decides its protocol (EMail
  emailgate, ECal and EContact ecalgate, EFTP eftpgate, EWeb webgate, aerapens and aerajsc, EPDF
  pdfgate and aerapdf, ClaudeST's bridge, a translation service), but works inside the unit:
  - It hands its code to the Gateway session as a patch (`git format-patch`, plain text) with tests
    and the reason, or as source copied by a `tools/sync-NAME.sh` from a named commit of its own
    repository (never edited in AERA-Gateway). It does not push to AERA-Gateway, nor does the hub.
  - The Gateway session reviews it against the unit: the installer (install, update keeps
    everything, remove), `tests/systemd.sh`, the port table, 7.3's security rules, standard Python
    only, one `VERSION`. It integrates, runs the unit's checks and releases, then gives the link to
    the app session and the hub.
  - An app release that needs a gateway change names the gateway version it needs and goes out after
    that release; a port or a package on the Gateway is the owner's decision first.
  - In maintenance mode this is unchanged: what a focus app asks for goes on, through the same path.
- **The name is Gateway** (decided 7 Nov 2026): the user sees **Gateway**, never "Pi" or "Pi gateway",
  in every app: the status line ("Gateway"), Settings' Gateway page ("Through the Gateway: address,
  port"), menus, alerts ("The Gateway doesn't answer: is it on?"), the About box, the help guide, the
  README and the release notes. "Raspberry Pi" stays only where the hardware itself is meant (the
  install steps: "on a Raspberry Pi"). The INF keys (`GATE=`, `GATEPORT=`) and the code's names stay.
  Each app changes its words with its next release (the apps in maintenance with a release they
  make anyway, no release of their own for it).
- **Work handed to the Gateway shows three phases** (decided 7 Nov 2026): when an app sends something
  for the Gateway to process (a letter to translate, a PDF to convert, a page to render), the
  status line tells where the time goes, in the order it passes:
  1. **Sending**: "Sending to the Gateway... 12 KB" (the size, and as it goes the part already sent);
  2. **Working**: "The Gateway is translating..." (converting, loading the page: the verb is the
     job's); no figure unless the Gateway sends one (EPDF's pdfgate sends interim `102 Processing`
     lines with `X-Progress: DONE/TOTAL`: the client keeps Working through them and the status
     line may add "page 3 of 12"; Receiving starts at the final status line, never at a 1xx);
     the user can press Esc;
  3. **Receiving**: "Receiving from the Gateway... 3 KB".
  Then the status line returns to what it showed. The words are proposed here and are the owner's to
  change. The code is common's: a gateway client calls `conn_phase(GATE_SEND / GATE_WAIT /
  GATE_RECEIVE / GATE_DONE, bytes)` (`conn.h`; `translate.c` does for translating) and the app sets
  its status line from the handler; progress inside Sending and Receiving comes from
  `conn_bytes_out` / `conn_bytes` in `conn_tick`. "Sent" means handed to the network: the last
  few KB may still be on the way. Quick questions (a status check, a language list) show nothing.
  A phase that lasts under about 0.3 s need not be drawn (draw only when it changed and the last
  draw was over 100 ms ago, so the status line doesn't flicker).
- **One installer**, `gateway/aera-gateway` (install, update, status, remove): a systemd unit per
  gateway with its own user, `NoNewPrivileges`, `ProtectSystem=strict`, `ProtectHome` and
  `PrivateTmp`. A gateway on ports below 1024 gets `CAP_NET_BIND_SERVICE` and nothing else. An
  update keeps every setting and stored key, and a new gateway replaces the old one only once it
  answers.
- **Listening:**
  - With no `--allow` list, only private-network addresses are accepted.
  - `--allow IP` narrows it to the Atari.
  - If a firewall step can't be applied, the installer says so and stops.
- **Going onwards:** never back into the home network without `--allow-local`, and only to the
  address that was checked (no second look-up of the name); TLS 1.2 or newer, certificate and name
  checked.
- **The log** names who connected where, never a path, a message or a password.
- **The one exception: EChat's Signal link through the `chat` service (decided 25 Dec 2026).** The `chat` service (chatgate,
  with signal-cli behind it) is the only Gateway service whose onward connection is not made by the Gateway's own TLS code,
  and the only one that keeps what it is sent:
  1. **The only connection the Gateway makes outward for chat is signal-cli's, to Signal's own servers** (chat, storage, CDN,
     contact discovery, secure value recovery). chatgate itself makes none.
  2. **Its certificate check is Signal's, not the system's**: libsignal checks Signal's servers against Signal's own pinned root
     certificate, not the CA list of the Gateway's system. That is a root the Gateway can neither inspect nor change, and a new
     signal-cli release may pin a different one. The exception stands only while the roots are Signal's: a release that changes
     them needs a new decision.
  3. **No connection back home**: signal-cli runs as its own user, with the home network's ranges denied to it (the name
     servers only let through), and talks to chatgate over a Unix socket that only chatgate's group reaches.
  4. **What stays on the Gateway, in plain text**: signal-cli's account keys (0700) and the last 10,000 messages (a 0600
     SQLite file in the service's own folder), kept through an update and a remove unless `--forget`. The Atari's side of the
     wire is plain TCP on the home network, as mail is, behind a pairing secret's proofs (never the secret itself).
     Signal's pictures (profile photos) are kept on the Atari's disk as plain files, as the other services' are (decided 28 Dec 2026).
  5. **The log names no message, name, number, key or path.**
  The packages (signal-cli 0.14.11, Temurin's Java 25 runtime, libsignal built by the Gateway's own CI) and port 8880 are
  decided (25 Dec 2026), and the install is the owner's own (`install chat --signal`).
- **Ports are part of each app's protocol** (143/587/110, 8180, 2121 and 30000-30099, 2323, 8880 for EChat's `chat`, decided 25 Dec 2026): they
  change only with the app's OK.
- **No test-only switches** such as `--insecure` in the installed service.
- **Docs and examples use `192.168.1.x`** and `PI_IP` / `ATARI_IP`, never a real home network.
- **Every app with a gateway says how to set up the Gateway** (decided 21 Oct 2026), in its README and
  its help guide alike. It gives the steps from a fresh Raspberry Pi, with the app's own service line, then how
  to update and check, then where in the app the Gateway's address and port go:

  ```
  sudo apt install -y git                  (Raspberry Pi OS Lite only)
  git clone https://github.com/whomper/AERA-Gateway
  cd AERA-Gateway
  ./update-pi.sh
  sudo gateway/aera-gateway install SERVICE ... --allow ATARI_IP
  ```

  To update: `cd ~/AERA-Gateway && ./update-pi.sh`. To check: `gateway/aera-gateway status`.

  From AERA-Gateway 1.8 the manuals also give the short way, every gateway in one line, and may
  write `sudo aera-gateway` (update-pi.sh links it) in place of `sudo gateway/aera-gateway`:

  ```
  sudo apt install -y git && git clone https://github.com/whomper/AERA-Gateway ~/AERA-Gateway &&
    ~/AERA-Gateway/update-pi.sh --allow ATARI_IP [--mail IMAP SMTP[:587] [POP3]] [--browser]
  ```

### 7.4 Direct connection: TLS.OVL (must, 24 Oct 2026)
- **One program for every Atari** (decided 24 Oct 2026). TLS on the Atari (BearSSL, the DSP's RSA and
  curves, 68030 code: about 140 KB) is not in the program but in `TLS.OVL` next to it. An ST never
  loads it and keeps the memory; a TT, a Falcon or an accelerated ST (68020 or better) loads it the
  first time a Direct connection needs it, into the program's own memory (an accessory's heap, 2.2;
  its `MEMKB=` measure counts it). So there are no ST editions (`NAMEST.*`), except EWeb's, which is
  the whole browser built for the 68000.
- **One file for the family.** `common/tlsovl/TLS.OVL` is built in AERA-Atari from common's sources
  (`make -C common/tlsovl`). The build is reproducible, and CI checks that the committed file is its
  sources' build (`make check`). Every app takes it with `common/`, as it takes `certs/CACERT.PEM`,
  copies it to `binary/` and ships it unchanged in its release and zip, beside the program. No app
  builds its own.
- **Versions.** `common/tlsovl/VERSION`, 1.0 first. A new TLS.OVL raises it (`make release`) and is
  committed with it; the hub then tells every app, which syncs `common/` and releases. The program and
  TLS.OVL meet through two tables (`src/tlsovl.h`) that only grow at the end, so an older TLS.OVL works
  with a newer program and the other way round. A change that can't be an addition raises
  `TLSOVL_MAJOR`, and a program refuses a TLS.OVL of another major.
- **Saying what's wrong.** A missing, damaged or unsuitable TLS.OVL, or a 68000, gives
  `tls_ovl_load`'s error in an alert, never a crash. The program calls `tls_ovl_load` when Direct
  connection is checked in Settings, so the user hears at once, not at the first connection. The log
  says "TLS.OVL 1.0 loaded, 139 KB, 50 ms"; the About box names `tls_ovl_version()` beside the
  connection.
- **The name.** The user sees **Direct connection** (decided 24 Oct 2026) in the menu, Settings' Gateway
  page, alerts, the help file and the README, never "Falcon mode", which a TT owner doesn't relate to.
  The INF keeps `FALCON=` (its note says Direct connection), so settings carry over.
- **EUpdate uses TLS.OVL too** (decided 27 Oct 2026; 1.20): it loads the family's TLS.OVL at its
  first job, once its window is drawn, and a missing or damaged TLS.OVL gives an alert and a line in
  the log, with nothing asked of GitHub. Its program at start went from 423 KB to 278 KB. It brings
  TLS.OVL in each zip it unpacks, its own included, puts TLS.OVL next to each app it updates, and an
  app's single program in place of a hand-copied ST edition. (Until 1.19 it kept its TLS built in.)
- **In a program:** link `atari/tls_ovl.c`, `src/ovl.c` and `ui/dsp_ovl.c` in place of `src/tls.c`,
  BearSSL, `ui/dsp.c`, `ui/dsp_ec.c`, `src/ecdsp.c`, `atari/dsprsa.c` and `atari/dspec.c`, and set
  `tls_ovl_path` (the program's folder and `TLS.OVL`) where `CACERT.PEM`'s path is set. Builds on the
  build machine (`make test`, `make itest`) keep linking `src/tls.c`, which answers the same calls.
  Rigs copy `binary/TLS.OVL` beside `CACERT.PEM` (an accessory's folder, not the root); the Direct connection rigs run on a TT or Falcon
  and the gateway rigs on the 1 MB ST, with the same program.

### 1.8 US English (must; decided 25 Dec 2026)
Every text an AERA program or repository shows a person is in US English: the program's menus, dialogs,
alerts, tips and status lines, the help file (`docs/GUIDE.md`, `front.json`), the README and `docs/`, release
notes, the web pages and the Gateway's texts. It replaces British English, which the READMEs and
`standards/GITHUB-IDENTITY.md` had used until then.
- **Spelling:** color, gray, center, license (and the README's last section "License"), organize, optimize
  ("Optimized" badge), catalog, program, behavior, favorite, analyze, canceled → canceled, recognize,
  neighbor, defense; "-ize", "-or", "-er" (not "-ise", "-our", "-re") and US punctuation habits. Names of
  people, products and files stay as they are.
- **What changes, what does not:** text a person reads, the settings' names shown to the user and the notes
  that go with them in the INF files, the help file, the docs and the release notes change. Internal
  identifiers (function and variable names) and code comments change only when the file is next touched.
  Character sets, keyboard layouts and the Atari's own words (TOS, GEM names) are untouched.
- **"Check box", not "tick box"** (decided 26 Dec 2026): a box the user ticks is a check box, its state "checked" /
  "unchecked", the action "check" / "uncheck"; a menu item with a mark is "checked". "Tick" stays only for the
  200 Hz clock tick and the code's own names (`tick_image`, `tick()`): the user sees "check box", and the
  help file, README and docs say so. Done with each app's sweep (common's shown words: none).
- **Stored settings and wire words:** an INF key spelled the British way (a COLOUR... key) is read once
  under its old name and written under the new one, as D43 did (the new key wins); the old name is never
  written again. A word on a wire protocol (a request parameter, a Gateway option such as `colouronly`)
  is changed only with its other side: the Gateway accepts both spellings first, the app sends the new one
  after that Gateway release is out, and an older Gateway keeps working with the old one. Nothing the
  Atari sees changes by accident ("Nothing the Atari sees changes by accident", 7.3).
- **Tests follow the text:** a rig that looks for a word looks for the US spelling; a fixture or a
  recorded answer is changed with it. A candidate's message says the sweep was made (a search for the
  British forms over the app's own files: colour, grey, centre, licence, organis, optimis, catalogue,
  behaviour, favour, analys, -ise, cancell, neighbour).
- **Release:** the sweep rides the app's next release, with its other changes (fewer releases, 1.2); no
  release of its own, except where a changed word would be a regression (a rig, a help link).

---

### 1.9 Version numbers (must; decided 2 Jan 2027)
A version is two numbers, `X.Y`: the second runs from 0 to 99, and after 1.99 comes 2.0. There is no third
number: not `0.8.1`, not `2.5.1`. It is the same in `VERSION`, the tag, the release's name, the zip names, the
About box and the notes. A release that fixes an earlier one takes the next number and says in one line what
it fixes (1.2's "fix forward"); a number is never reused. EChat 0.8.1 (2 Jan 2027) was the last with three
numbers; its next release is 0.9.

## 8. Where each app stands (October 2026; checked with every app 22 Nov 2026)

**1.0 reached (decided 5 Dec 2026).** EWeb, EPDF and EPlay are at 1.0; they stay the active apps and go
on with new work in phases the owner approves. The apps in maintenance below stay in it (decided 5 Dec
2026), each until the owner says otherwise. A new program joins the active apps: **EVideo**, a video viewer
(decided 5 Dec 2026): through the Gateway's video service on every machine (port 8780; `aera-gateway
install video` adds yt-dlp and ffmpeg on the Pi), and a Direct connection without the Pi on the fast
machines (CT63, FireBee, V4SA: 144p, 240p where they keep up), the user setting the picture's size,
colors, frame rate and sound. The measurements behind it: `common/tests/vidbench`.

**EBackup** joins the active apps (decided 8 Dec 2026): folders and files of every Atari backed up to the
Gateway's storage. Backup sets (folders, things left out, by hand / daily at / every N hours / at start); a
file is copied when its archive bit is set or its date or size differs from the last backup, the bit cleared
once the Pi has it; up to N versions kept on the Pi (Settings, 5 by default), unchanged files shared between
versions; Compare marks new, changed, deleted and same; Restore a file, folder, set or older version. A
program, EBACKUP.PRG, and a small scheduler accessory, EBACKUP.ACC (Desk entry `"  E-Backup"`), as EMail
and EMail check: one EBACKUP.INF, one backup at a time, the twin hand-over; no accessory on 1 MB (2.1), the
program backing up while open there. Where the system multitasks (MiNT with XaAES or N.AES, MagiC) the accessory, resident as its own process, runs the backup in parallel with whatever else runs, the program included, and the program hands it the work rather than holding the window (decided 8 Dec 2026); on plain TOS it runs in short steps between other programs' events. The Gateway's `backup` service, backupgate, standard Python only, port
8980, its storage a folder named at install (SD card by default, a USB disk if given); a file deleted on the
Atari kept on the Pi until its versions expire. Phase 1: the program and backupgate; phase 2: the
accessory and the schedule. The 8-bit machines later, if wanted. The design:
https://claude.ai/artifact/Da2r1FbNvMtmKdzpNeAvpj.

**Focus and maintenance (decided 1 Nov 2026).** EWeb, EPDF and EPlay have the family's effort until
they reach 1.0. Every other app (ECal, EContact, EMail, EFTP, EHypView, ClaudeST, EUpdate, EDOS and
EFTP_XL) is in maintenance mode. **AERA-Gateway is not** (decided 28 Nov 2026: the Gateway mirrors the
apps that aren't in maintenance, so it moves with them; its first feature out of it, the dashboard's
admin views). Its releases wait for the owner's OK, each one, until he says otherwise (decided 28 Nov
2026). The apps in maintenance:
- no new features and no speed rounds of its own;
- **every family rule holds for it as for the focus apps** (decided 17 Nov 2026: the same behavior
  in every app; every app keeps the family rules and is told of each, and whether it needs a release
  is reviewed; an app in maintenance is not thereby an app with faults). The hub notifies every app, maintenance or not, of
  each new or changed rule and each shared fix; the app adopts it (with the shared code it needs) and
  ticks its row here. Whether that needs a release of its own is reviewed with the owner through the hub;
  a fault fix always does;
- a release otherwise only for a security or data-loss fault, a crash or breakage, something outside
  that stops it working (a certificate, a server), or something EWeb, EPDF or EPlay need from it;
- its session runs nothing in the background and waits for the owner or the hub.

One change goes to every app all the same (decided 2 Nov 2026): file names in lowercase (6.6), with
the shared code it needs and a release each.

EWeb's ST edition (`EWEBST.PRG`) is frozen after 1.0 (decided 4 Nov 2026, from EWeb's session): bug
fixes only, no new features; it stays in every release as 1.0 has it. Its rigs (the 1040 ST in
`hatarigui`, the 68000 checks) run for a release, not for each change (the accessories are not run beside it any more: 4 Nov 2026), and the
family's newer ST rules (the About box's 200 ms, NVDI on the ST of 2 Nov) apply to it as to an app in
maintenance: with its next release, if there is one. `EWEB.PRG` (Falcon and TT) is unchanged.

Only the owner ends it, by saying so explicitly. A rule added or changed here applies to every app; this
table's ✗ and ? are work for the app concerned, in maintenance too (decided 17 Nov 2026). What the frozen apps would do next is kept
in [PARKED.md](PARKED.md), to go through with the owner when the three reach 1.0.

✓ = done, ✗ = missing or different, ~ = partly done, ? = not reported yet. EWeb's column (0.11, a program for the TT and Falcon) is from its session's report. EPDF's
(from 0.1, 31 Oct 2026) is from its session's report and the hub's runs; ? where not reported yet. EPlay's (31 Oct 2026: a program for the Falcon and TT, `EPLAYST.PRG` for the STE; 1 Nov: MP3 on any 68030 too, by the 68030, the DSP or the FDI, chosen in its settings, Auto by default) is — until its first release.

3.5's MiNT and MagiC row (25 Oct 2026): `alert()` follows with a sync of `common/`; an app ticks the
row once its own dialogs open with `dlg_open` (or `dlg_open_area`) and close with `dlg_close`, its
dialog loops take their events through `dlg_evnt`, it sets `dlg_title` and `dlg_redraw_hook`, and it
has been run under XaAES (`common/tests/xaaes`), its dialogs moved, closed and behind another
program's window.

| Rule | ECal | EContact | EMail | EFTP | EHypView | ClaudeST | EWeb | EPDF | EPlay |
|---|---|---|---|---|---|---|---|---|---|
| Mode (decided 1 Nov 2026) | maintenance (2.62) | maintenance (2.19) | maintenance (2.37) | maintenance (2.19) | maintenance (2.13) | maintenance (2.25) | active (1.0 reached, 5 Dec 2026) | active (1.0 reached, 5 Dec 2026) | active (1.0 reached, 5 Dec 2026) |
| 1.1 Desk name = product name | ✓ | ✓ | n/a | n/a | ✓ | n/a | n/a (program only) | n/a (program only) | — |
| 1.2 Build doesn't change VERSION; releases | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (VERSION in st/claudest.c) | ✓ | ✓ (0.1) | — |
| 1.3 About: layout and GPL line | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (common's, 0.1) | — |
| 1.3 About reachable in every edition | ✓ | ✓ | ✓ | ✓ | ✓ (right-click menu) | ✓ | ✓ | ✓ | — |
| 1.4 README is a front page: about 600 words, 100 lines, ten Highlights, one Gateway paragraph (decided 9 Nov 2026) | ✓ (653 words, 86 lines) | ✓ (650, 89) | ✓ (677, 92) | ✓ (621, 87) | ✓ (661, 83) | ✓ (652, 94) | ✓ pilot (699, 95) | ✓ (405; ten Highlights not yet) | ✓ (646, 82) |
| 2.1 PRG + ACC (the app's choice) | ✓ | ✓ | ✓ PRG, and EMAILCHK.ACC beside it (1.57) | n/a (PRG only) | ✓ | n/a (PRG only) | ✓ PRG, and EWEB.ACC beside it (1.28; decided 26 and 27 Nov 2026: one file, only where there is TT RAM, its image and heap there; without TT RAM it takes nothing and its Desk entry gives acc_tt_alert) | PRG only | — |
| 2.2 ACC ignores AP_TERM | ✓ | ✓ | ✓ (EMAILCHK.ACC, 1.57: AP_TERM goes to av_message, which ignores it) | n/a | ✓ | n/a | ✓ 1.29 (EWEB.ACC: a load's idle and the download box's wait too; acc.py's apterm case) | n/a | — |
| 2.2 ACC quiet start (nothing before the first event call, ≤ 50 ms between calls) | ✓ (2.6: slices after START=, reminders from ALARMS.IDX; ≤ 50 ms Falcon, ≤ 100 ms ST, its session's Hatari run) | ✓ (1.40: loads in slices after START=; ≤ 50 ms Falcon, 90 ms ST, its session's Hatari run) | ✓ (EMAILCHK.ACC, 1.58: nothing before the first event call; ST-1 ≤ 100 ms a stretch through the gateway, Falcon ≤ 25; Direct's key exchange only while idle; the new-mail alert the AES's) | n/a | ✓ (1.7: index when opened, in steps; ≤ 40 ms between calls) | n/a | ✓ 1.28 (EWEB.ACC: its heap from TT RAM before the first event call, nothing else; tests/hatari/acc.py) | n/a | — |
| 2.1 v_opnvwk checked: handle 0 said, never drawn with (20 Oct) | ✓ 2.17 | ✓ 1.55 | ✓ 1.48 | ✓ 1.45 | ✓ 1.16 | ✓ 1.55 | ✓ 0.16 | ✓ (0.1) | — |
| 2.1 ACC memory: accmem.c, a fair first share, then MEMKB= as measured (20 Oct) | ✓ 2.17 | ✓ 1.55 | ✓ (EMAILCHK.ACC, 1.57: acc_heap_take, 64 KB first boot, Direct room only in TT RAM or HEAPKB=; the hub's family set with EMail in front on Falcon-4 + NVDI) | n/a | ✓ 1.16 (160 KB first start, no picture block) | n/a | ✓ 1.28 (EWEB.ACC: the TTLEAVE= share of TT RAM, as EWEB.PRG (decided 27 Nov 2026), through acc_heap_take's cap, HEAPKB= winning; MEMKB= not used: a browser's need is set by the next page, not a measured peak) | n/a | — |
| 2.2 ACC: no file open and no GEMDOS memory taken across an event call; GDOS fonts only at boot | ✓ (2.12: caches read per fill, writes and downloads in 8 KB pieces, CACERT.PEM through tls_read_at, GDOS at boot) | ✓ (1.49: pf_park before every event call, GDOS at boot) | ✓ (EMAILCHK.ACC, 1.58: the INF in a static buffer, the ST bounce before the first event call; acc_trace.py clean on Falcon, Falcon-4, ST-1, gateway and Direct) | n/a | ✓ (1.12: index file per step, About box in acc_heap, GDOS at boot) | n/a | ✓ 1.28 (EWEB.ACC: the cache's piece and a download's file closed each step) | n/a | — |
| 2.2 ACC fonts: under NVDI loaded at boot, the program's Font... list (19 Oct) | ✓ 2.16 (passed under NVDI on Falcon and Falcon-4, TOS 4.04; 2.14 withdrawn) | ✓ 1.53 (passed under NVDI on Falcon and Falcon-4, TOS 4.04) | n/a | n/a | ✓ 1.14 (PR #32; passed under NVDI on Falcon and Falcon-4, TOS 4.04) | n/a | n/a (EWEB.FNT, no GDOS fonts) | n/a | — |
| 2.3 One edition at a time, files read again, safe writes | ✓ | ✓ | ✓ (EMAILCHK.ACC, 1.57: twin_init; no check while EMAIL.PRG answers, one after it ends; emailchk_test on Falcon, Falcon-4 and ST-1) | n/a | ✓ | n/a | ✓ 1.28 (twin.c: EWEB.PRG hands VA_START to EWEB.ACC; xaaes_acc.sh) | n/a | — |
| 3.1 PRG menu bar | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| 3.2 Family shortcuts | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (0.1: ^F, ^G, ⇧^G, ^A, ^C; ⇧^F Font...) | — |
| 3.3 Context menus (shared popup) | ✓ | ✓ | ✓ | ✓ | ✓ (Back first) | ✓ | ✓ (Back first; a link's menu; the address field's) | ✓ (0.1: right button, Insert) | — |
| 3.5 Esc cancels every dialog and alert, as Cancel | ✓ (2.8; Undo no longer empties a field) | ✓ (1.42; Esc leaves the search field as it is) | ✓ (1.36) | ✓ (1.36; Esc during a transfer's question stops it) | ✓ (1.8; Esc leaves the library search as it is) | ✓ (1.43; Shift+Delete clears the reply line) | ✓ (the address field keeps its text) | ✓ | — |
| 4.1 Accepts VA_START | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (an address or a file) | ✓ (common's av.c) | — |
| 4.1 AV_PROTOKOLL / AV_EXIT | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| 4.1 VA_START sent to every edition: "EMAIL\|EMAILST" (20 Oct) | ✓ (ECONTACT and ECONTST, by hand) | ✓ (1.56: mailto: to EMAIL\|EMAILST) | ✓ (1.48: ECONTACT\|ECONTST) | n/a | n/a | n/a | n/a | n/a | — |
| 4.1 PEOPLE: names from EContact by message, no CONTACTS.TXT | ✓ (2.8: invitees by name, Add... picks in EContact; tried with EContact 1.42, PRG and ACC) | ✓ (1.41: answers names: and pick:, sends changed:; CONTACTS.TXT gone) | ✓ (1.35: names in lists and From:, ^B picks in EContact; tried with EContact 1.41 in Hatari) | n/a | n/a | n/a | n/a | n/a | — |
| 4.1 EContact's file when it isn't loaded (option, 21 Oct): CONTACTS.TXT, Settings PEOPLEFILE=/PEOPLEDIR= | ✓ (2.20: Settings > Contacts; ACC tried on Falcon-4 with NVDI, 65 KB file) | ✓ (1.58 writes CONTACTS.TXT) | ✓ (1.50: Settings > Contacts; tried on Falcon-4 with NVDI, ECal and EHypView loaded) | n/a | n/a | n/a | n/a | n/a | — |
| 4.2 Drag and drop in | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| 4.3 Help launcher (EHypView first, 0x2B memory) | ✓ | ✓ | ✓ | ✓ | n/a | ✓ | ✓ | ✓ | — |
| 4.3 Help front page (banner, window, diagram, contents) | ✓ (2.9) | ✓ (1.43; the picture a column in, 59a8d98, with the next) | ✓ (1.37; the picture a column in, 59a8d98, in 1.38) | ✓ (1.37; the picture a column in, 59a8d98, with the next) | ✓ (1.11) | ✓ (1.44) | ✓ (0.11) | ✓ (docs/front.json) | — |
| 4.4 Clipboard | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (0.1: Copy in slices, clip_put_begin/step/end) | — |
| 5.1 One click on a window's arrow or track, one step: the AES's second WM_ARROWED dropped by common's `evnt_multi_` (28 Oct; TOS 1.04 too, 7a37019) | ✓ (1622a020, 197b4f4b, 2.34; TOS 1.04 too) | ✓ (4eb13c80, 89c6dedd, 1.74; TOS 1.04's with the next sync) | ✓ (caff63437, 00bd5a7a0, 1.68; TOS 1.04 too) | ✓ (748710146, 1.68; TOS 1.04: 850eb812, 1.69) | ✓ (b7f290a, 66c8e52, 1.33; TOS 1.04: e185040, 1.34) | ✓ (1b33e50f, 198a9530, 1.69; TOS 1.04 too) | ✓ (f7bb380fc, 0.51; TOS 1.04 too; EUpdate ✓ c88eab48d, 1.22) | ✓ (common's evnt_multi_) | — |
| 5.1 Iconify | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (da73a428f, 1.13) |
| 5.1 WM_BOTTOMED | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (da73a428f, 1.13) |
| 5.2 ST Low gets an alert | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (0.1) | — |
| 5.3 Font dialog lists only usable fonts (20 Oct) | ✓ (fixed-width only, seen under NVDI) | ✓ (1.53: fixed-width only, seen under NVDI) | ✓ (fixed-width only, seen under NVDI) | ✓ (fixed-width only, seen under NVDI) | ✓ (1.15: fixed-width only, seen under NVDI) | ✓ (1.51: 9 fixed-width families, seen under NVDI on Falcon and Falcon-4) | n/a (no GDOS fonts) | ✓ (common's fontsel) | — |
| 5.3 One Font dialog: Family, Style and Size lists (common/ui/fontsel.c, 20 Oct) | ✓ (2.17) | ✓ (1.54) | ✓ (1.46; 1.47 the smaller one) | ✓ (1.44) | ✓ (1.15) | ✓ (1.52; 1.53 the smaller one, seen under NVDI) | n/a | ✓ (0.1) | — |
| 6.1 INF in boot root (apps with an ACC) | ✓ | ✓ | n/a | n/a | ✓ | n/a | n/a | n/a (PRG only: beside the program) | — |
| 6.2 Shared alert with bidi | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (0.1) | — |
| 6.4 Crash handler (offers to show CRASH.LOG) | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| 6.5 Disk: user's changes at once, bulk work through memory, one open per file per job | ✓ (2.13: ECAL.INF read once a start with no look; 3 looks a job; caches read in 16/32 KB pieces; a refresh gathered and written 16/32 KB at a time, ALARMS.IDX once; 10 changed: 6 opens and 8 looks, 2.11 8 and 34; idle 0; acc_files.py budgets; 2.32: written pieces count as read ones, ST-1 19/19, ST:mono 18/18) | ✓ (1.51: the photos in one pack, CACHE\PHOTOS.PAK; a job gathered in memory and written a buffer at a time; 192 photos: Falcon accessory 23 opens, program 17, a 4 MB ST's accessory 103 at a 64 KB heap (1.49: 127 for 25); a refresh with 10 changed 52 to 5; reads and writes in 16/32 KB pieces, through ST RAM without _FRB; the log held for a job; on a 1 MB ST photos are not synced in the accessory; acc_files.py budgets) | ✓ (1.42: the bodies in one pack per folder, gathered in memory: Download all 53 in 5 opens and lookups, 166 before; FOLDERS.LST once per job; disk_test.py budgets) | ✓ (1.42: one open per file, the date set on the handle, 64 KB writes and reads from TT or ST RAM, no lookup per file, Dfree once per job; disk_audit.py) | ✓ (1.13: a file looked at once and opened once a job, size and date from the open file; the INF read once a start; the index read in 32 KB pieces (16 KB on a 68000) and written in one go; acc_files.py budgets) | ✓ (1.49: Save to disk gathered in memory, one write on an ST, four on a 1 MB ST, 569 in 1.48; Attach in 16/32 KB pieces; the font list one safe save; disk_budget.sh) | ✓ (0.12: EWEB.FNT open start to quit, INF written only when changed, ZOOM at once; a later session's first secure page 2 opens and 2 looks; disk_files.py budgets) | ✓ (0.2: EPDF.TXC opened once a document; 16/32 KB reads; files-test counts the opens) | — |
| 6.6 File names in lowercase, in the code and the release (decided 2 Nov 2026; every app) | ✓ (2.42) | ✓ (1.77) | ✓ (1.72) | ✓ (1.76) | ✓ (1.39) | ✓ (1.74) | ✓ (0.62) | ✓ (0.5.4) | ✓ (0.16) |
| 5.4 Text fields hold more than they show (22 Oct) | ✓ (5e02c1a8, in 2.22: its own fields, as long as their settings: Server 399, Invite 255, Location 199; field_test.py) | ✓ (4f318ed7: its own fields, as long as their settings: server 399, phone 99, dlg_ask 63; long_field.py) | ✓ (17bf752c, in 1.51: accounts 63-95, signature rows 78, folders 199 and 63, passwords masked LFIELDs; field_test.py) | ✓ (aad64570, common at 6da68e1: Site Manager and Quick connect 63, folders 159, Rename 199 on the server; field_test.py on Falcon and ST-1) | ✓ (135ad790, in 1.20: Settings > Library PATHS= 128; gui-test on Falcon and ST:mono) | ✓ (125cb200, in 1.57: its own VDI fields, Rename and New project 71; long_field.sh) | ✓ (0e37396f, in 0.27: SEARCH= 255, GATE= 63, prompt() 255; EUpdate ✓ 3e85328, in 1.3) | ✓ (0.1: Find holds 64 in a 32-wide view) | — |
| 5.2 Colors not set by the app come from pens 0–15, matched by TOS's color (23 Oct) | ✓ (d8b1447f, 2.23) | ✓ (09e69cf2, 1.62) | ✓ (1ee7bb49, 1.53) | ✓ (939f2e5c, 1.47) | ✓ (b65c550c, 1.23) | ✓ (1f5e894b, 1.60) | ✓ (49353b4c 0.56; a07220da 0.82, the toolbar frame; EUpdate ✓ none found, 6f3e720) | ✓ (0.1: pens 0 and 1; pictures their own palette) | — |
| 5.5 The family's icon from `common/icons` (appicon.py: RSC, ICN, icon.h, README pictures; 22 Oct) | ✓ (cebd1930, in 2.22) | ✓ (db0e0d15, in 1.61) | ✓ (5df39bb8, in 1.52) | ✓ (f8a7953a, in 1.46) | ✓ (f099e6e6, in 1.22) | ✓ (b19bcbbb, in 1.58; 256-color About icon a0c1fd35, in 1.59) | ✓ (9dacc2ed, 256-color About icon 2d71a75e, in 0.27; EUpdate ✓ febb9d6, in 1.4) | ✓ (EPDF and EPDFDOC, 0.1) | — |
| 5.5 `NAMENV.RSC` (NVDI's own 256 colors) beside `NAME.RSC`, in `make icons` and the release (23 Oct) | ✓ (fc85273, 2.24) | ✓ (cb6ece4d, 1.63) | ✓ (b9973ba, 1.54) | ✓ (97210e83, 1.48) | ✓ (821e4c0a, 1.24) | ✓ (a939cc98, 1.61) | ✓ (0.30; EUpdate ✓ 41b06523, 1.5) | ✓ (EPDFNV.RSC, EPDFDNV.RSC; 0.1) | — |
| 5.1 The AES's widgets: its sizer, its sliders (the right-edge pane's too), pane bars from `panebar.c` (24 Oct) | n/a (the AES's sizer and slider already; no pane scrolls on its own, f19d1f0) | ✓ (e0842247, df0f1b10, 1.67: the list's bar; the card on the AES's slider) | ✓ (0225fde7, 824631ed, 1.57: SIZER, the folders' and list's bars, the message pane on the AES's slider) | ✓ (50fb72fe, 5ee44b97, 1.52: SIZER, the remote list on the AES's slider, panebar for the local list and transfers) | ✓ (2d0584bd, 1.26: the Subjects pane's bar; the rows on the AES's slider) | ✓ (a0383287, 1.63: the chat list's bar; the conversation on the AES's slider) | ✓ (fbdf8ca1, f4282b81, 0.34: SIZER and sliders for the page; a box's bars down and across, pb_corner; EUpdate ✓ 1a087e23, in 1.10: SIZER, the larger list on the AES's slider, the other's bar) | ✓ (0.1) | — |
| 4.3 On MiNT and MagiC the Help key starts EHYPVIEW.PRG; programs read their command line with `cmd_line()` (25 Oct) | ✓ (2.27: Help starts it; `av_command()` is `cmd_line()`, so an .ics passed opens) | ✓ (1.69: Help starts it; `av_command()` is `cmd_line()`, 16216e9) | ✓ (1.59: Help starts it; `av_command()` is `cmd_line()`) | ✓ (1.54: Help starts it; EFTP reads no command line) | ✓ (1.27: `command_line()` is `cmd_line()`; started by Help, it opens the page asked for) | ✓ (1.65: Help starts it; `cmd_line()`, common 19ddeee) | ✓ (393c3d8d, 0.40: Help starts it; `command_line()` is `cmd_line()`; EUpdate ✓ 1.13: Help starts it; `cmd_line()`) | ✓ (common's help.c; XaAES: the no-viewer alert) | — |
| 3.5 On MiNT and MagiC: the AES's alerts, dialogs in a window (`dlg_open`, `dlg_evnt`; 25 Oct) | ✓ (0c4aa22, 2.27: its dialogs in a window of the AES's on XaAES, N.AES, MyAES and MagiC; the AES's alerts) | ✓ (b3043454, 1.68: its hand-drawn dialogs, pick list and progress box by `dlg_open_area`; frame and band left to the AES) | ✓ (1.59: its dialogs in windows, the AES's alerts) | ✓ (e7b8ae06, 1.53: every dialog in a window, the hook; `dlg_band` 6814480e, 1.54) | ✓ (1.27: Settings by `dlg_band`, `dlg_open`, the hook; About and Font in windows; the @pnode pop-up stays a transient box, 3.3) | ✓ (e6aa47fc, 77b991d4, 1.64: its VDI dialogs in windows by `dlg_open_area`, headings left out) | ✓ (2c1626c0, 0.39: Settings and every ask() by `dlg_band`, `dlg_open`, the hook; EUpdate ✓ d94b0354, 1.11: its dialogs in windows, the hook; `dlg_band` 222a1975, 1.12) | ✓ (daab226: the Find window named; XaAES, About box and iconify not yet seen) | — |
| 5.6 3D dialogs where the AES has them (`dlg_3d`), the **3D dialogs** tick, `DIALOGS3D=` (24 Oct) | ✓ (2814e4e, 2.26: its own dialogs too) | ✓ (2929863, 7184106, 1.66: its own dialogs too) | ✓ (82cb846, 1.57) | ✓ (2e444e41, 32461bc8, 1.50) | ✓ (6cb6ef0e, 1.25) | ✓ (df6fc990, 1.62; its hand-drawn dialogs next) | ✓ (5bb03fd4, 480498d1, 0.33; EUpdate ✓ 63faf273, f940b5cb, in 1.7) | ✓ (0.1: Find through dlg_modal; seen under XaAES) | — |
| 6.1 INF: an empty line after every setting (22 Oct) | ✓ (calstore.c) | ✓ (abook.c) | ✓ (store.c) | ✓ (store.c) | ✓ (inf_put) | ✓ | ✓ (d0735abb, in 0.27; EUpdate ✓ f399852, in 1.2) | ✓ (0.1) | — |
| 7.1 Random DNS ID, checked lengths, fuzzed | ✓ | ✓ | ✓ | ✓ | n/a | n/a | ✓ (common's DNS; HTTP and URL parsers fuzzed) | n/a (no network) | — |
| 7.1 Every network operation can be stopped | ✓ (Esc) | ✓ (Esc) | ✓ (Esc) | ✓ (Stop, Esc) | n/a | n/a | ✓ (Esc, Undo, Stop) | n/a | — |
| 7.2 No silent plaintext passwords | ✓ | ✓ | ✓ | ✓ | n/a | n/a | n/a (no passwords in 0.11) | n/a | — |
| 7.3 Gateway in AERA-Gateway, private-only by default | ✓ | ✓ (ecalgate) | ✓ | ✓ | n/a | ✓ (bridge: its own check) | n/a | n/a | — |
| 7.3 EChat's Signal link through the `chat` service: the exception's five points (25 Dec 2026; signal-cli sandboxed, Signal's pinned roots, plain store of 10,000 messages, 8880) | n/a | n/a | n/a | n/a | n/a | n/a | n/a | n/a | n/a (EChat's own table; built on AERA-Gateway's chat-signal branch, not released) |
| 7.3 README and guide carry the Gateway's install steps (21 Oct) | ✓ (f97a703, in 2.21) | ✓ (b188b65) | ✓ (36a8c59) | ✓ (fa54f74) | n/a | ✓ (7a7e83e) | ✓ (8089f49, in 0.24) | n/a | — |
| 7.4 One program; TLS in TLS.OVL; "Direct connection" (24 Oct) | ✓ (a9b9d77, 80ef99d, 2.25) | ✓ (0d310f0b5, 1.64) | ✓ (06dfac1, 1.56) | ✓ (b6cb9b16, 1.49) | n/a | n/a | ✓ (the name: 16fd3b8e, 0.31; EWEBST.PRG stays; EUpdate ✓ 83905f8f1, 1.20: TLS.OVL in place of its own TLS; it carries TLS.OVL and replaces ST editions since a0d1a101, 1.6) | n/a | — |
| 1.2 No `-dev` label: every build shows `VERSION` | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| 1.2 Only formal releases leave the build machine (no CI artifacts) | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (Gateway too) | ✓ | ✓ (0.1 by the Release workflow) | — |
| 1.2 Releases go out without asking the owner (23 Oct; EUpdate and AERA-Gateway too) | ✓ (d86a7b18) | ✓ (dd24bbab) | ✓ (4597cfd7) | ✓ (35cffa8a) | ✓ (55d79818) | ✓ (c64ed776) | ✓ (061b500d; EUpdate ✓ 6f3e720; AERA-Gateway ✓ 6c72dfc) | ✓ | — |
| Who decides what: the owner's part (new programs, capabilities, how programs work together, the user experience, phases, priorities, conflicts) in CLAUDE.md (31 Oct; EUpdate ✓ c6c69ddad; AERA-Gateway ✓ 226cb5c) | ✓ (094b9afb) | ✓ (8a9d7888) | ✓ (16e2674b5) | ✓ (c844b2975) | ✓ (738d72c) | ✓ (e192cb83) | ✓ (d7893a129, 0.56) | ✓ (b90c64c) | ✓ (0e26f57) |
| Messages to the owner: milestones and conclusions only, no intermediate steps, in CLAUDE.md (12 Dec; EUpdate ✓ 7d66020e, EBackup ✓ f0a12e58c (0.8), EVideo ✓ 8780503c0a, EChat ✓ 9e55955c, EDOS ✓ 1cd23b4, EFTP_XL ✓ 5a1b3c3) | ✓ (a64b00c) | ✓ (928fd4d13) | ✓ (ec271934e, with 2.44) | ✓ (baeb3fd5c) | ✓ (5c401e657) | ✓ (eb864da02) | ✓ (4752cb4f3c, 56c8e60de2, with 1.42) | ✓ (31702f545) | ✓ (134bafa1b, with 1.76) |
| Speed: plain text, scrolls and selections through common's `text_plain`, `scr_rows`, `scr_xor` where the app draws them (31 Oct) | ✓ 2.35 (text_plain, scr_rows; selections are fills) | ✓ 1.75 (text_plain; its list, 240 px at most, keeps TOS's copy) | ✓ 1.69 (text_plain, scr_rows; scr_xor for the editor's cursor) | ✓ 1.70 (text_plain, scr_rows; selections are fills) | ✓ 1.35 (text_plain, scr_rows; scr_xor for the toolbar's pressed button) | ✓ 1.71 (text_plain, scr_rows; no XOR selections) | ✓ (d40227dd: text_plain, scr_rows; selections drawn in the page, not XOR) | ✓ 0.2 (text_plain, scr_rows, scr_xor) | — |
| Speed: the stock machines set it; a speed rig on `ST` and `Falcon-4` within the times (26 Oct) | ✗ (exception, decided 31 Oct: a line scrolled on ST:mono 115-155 ms, glide steps kept) | ✓ (2.11: books read 100 ST:mono, 95 Falcon-4:16; the ST's Clr/Home 60-70, arrow 80-90, Backspace 65, accepted 20 Nov) | ✓ (the speed rig on all three; 2.22 level with 2.21) | ✓ (speed.py since 1.76, 5cf85ff; timed at the shipped layout 946c3b4; 2.12 gate) | ✓ (rig within, the rows over in work since 22 Nov) | ✓ (tests/hatari/speed.py; timed at the shipped layout 7b34aac7; 2.11; the standing rows over the rig's times accepted 24 Dec 2026, 2.29's figures in ClaudeST's CLAUDE.md: a long chat's slice, a line up or down, About opened, a streamed piece on TT:ttmed) | ~ (0.56: the ST floor recorded, DESIGN.md 076f9a7c1, decided 31 Oct; Falcon-4: 3 actions still over; EUpdate ✓ 2.16, About within its 150 since 2.11) | ✓ (0.5, the hub's run on TOS 1.04/4.04: ST:mono, ST:med and Falcon-4, plain and under NVDI with Courier 14, all within; About 185 on ST:med, under 2 Nov's 200) | — |
| Speed: text through `text_n` and `text_fx` (`common/ui/text.c`), clipping off inside the clip (26 Oct) | ✓ (draw.c text_at; 2.34/2.39) | ✓ (2.11: draw.c's bold is text_fx, its v_gtext_n loops text_n; screens pixel for pixel the same) | ✓ (1.62: cb210535) | ✓ (1.61: 25e66d0) | ✓ (266db73, 1.28) | ✓ (1.66: 387e054) | ✓ (d89ee749, 0.43) | ✓ (0.1: textwin.c draw_rows) | — |
| Speed: the clip set to the area moved before a scroll's `vro_cpyfm` (26 Oct, EFTP) | ✓ (win.c clip_on before scr_rows) | ✓ (1.70: no change needed) | ✓ (1.62: scroll_copy, as it was) | ✓ (1.62: 71432ab9d) | ✓ (scroll_area's text_clip before scr_rows, 1.28) | ✓ (1.66: text_noclip before each copy) | ✓ (0.43: clip_on before both scrolls; EUpdate ✓ 1.15: 39ffae04a) | ✓ (0.1: textwin.c moved()) | — |
| 1.8 US English in every text a person reads: UI, help, README, docs, release notes, INF notes (decided 25 Dec 2026) | ✓ (c523a960, rides the next release) | ✓ (3c25da5f) | ✓ (2.50, f12955206) | ✓ (c78ddd87) | ✓ (369e0e55) | ✓ (1b8e6ce09) | ✓ (1.49, e5757690) | ✓ (2d91b1d849; the wire words after the Gateway takes both) | ~ (d36b7234a on branch next-178; main moves with its release) (done on main, rides each next release: EUpdate 04a0943, EBackup, EDOS 9ebe03b, EFTP_XL 160800c, EVideo 6b61e48a, the Gateway 458d849, yaary.music bb3d349; EChat and the Gateway's aliases open) |
| 1.9 Versions are `X.Y`, the second number 0 to 99; no third number (decided 2 Jan 2027) | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| 1.2 No app tests with another AERA program or accessory (decided 8 Nov): stand-ins in the app's repo, the real ones in the hub's family checks | ✓ (ECal ab0711a0: fakecontact.acc stand-in; hypview_test dropped; no fetch) | ✓ (EContact 78027a582: alertacc.acc stand-in; docs_shots no longer fetches EMail or ECal; the two screenshots stay) | ✓ (EMail e85fd2c, acb5b87: fakeweb/fakehelp/fakecontact/fakecal stand-ins; no getrelease; rig.py fix for Xvfb) | ✓ (EFTP 2954ee7: none loaded or fetched; THING.ACC stand-in; rig.py drops AERA_WITH_ACCS) | ✓ (EHypView c74277de: tests/fixtures/front test guide replaces the family's help in the color, speed and acc-files tests; nothing fetched; ASKHELP.PRG stand-in) | ✓ (ClaudeST bdc76da: font_gdos.py --release is now --prg FILE; nothing fetched) | ✓ (EWeb 7a43e307f: the gateway group runs EWeb alone; Gateway checks kept) | ✓ (EPDF ec7cbc52e, aa8b18e31: fakegate.py stand-in and the real pdfgate.py) | ✓ (EPlay: none loaded or fetched; no commit) |
| Machines: 68000 builds with `-fdisable-tree-bswap` (not `-fno-expensive-optimizations`) | ✓ (2.10) | ✓ (1.44) | ✓ (1.39) | ✓ (1.39) | ✓ (1.9, one 68000 build) | ✓ (1.46) | n/a (68030 only) | ✓ (0.1) | — |
| Machines: `-ffunction-sections -fdata-sections`, `--gc-sections` for every program and accessory (1 Nov) | ✓ (2.39: ECAL.ACC 16.3 KB, ECAL.PRG 9.7 KB less) | ✓ (1.76) | ✓ (6075a05e) | ✓ (1.74: 12.3 KB less) | ✓ (since before 1.16) | ✓ (4ca7128e, 2.11: 10 KB less) | ✓ (cb7143ab: every program and tool; EWEBJS.OVL an overlay, reached by its imports) | ✓ (since 0.1) | ✓ (since 0.1) |
| Machines: a 68020+ program says so on an ST (`cpucheck.c`, 27 Oct), and on a FireBee names its FireBee edition (`cpu_cf_alert`, 15 Nov) | ✓ (2.57: two packages, each alert names the other, 7.4) | n/a (68000) | ✓ (2.28: two packages, each alert names the other, 7.4) | ✓ (2.16: two packages, each alert names the other, 7.4) | ✓ (2.10: two packages, each alert names the other, 7.4) | ✓ (2.14: two packages, each alert names the other, 7.4) | ✓ (1.25: two packages, each alert names the other, 7.4) | n/a (a 68000 program) | ✓ (1.52: two packages, each alert names the other, 7.4) |
| Machines: `tlsfb.ovl` shipped beside `tls.ovl` for the FireBee, `tls_ovl.c` loading it by `_CF_` (15 Nov; EUpdate missed it in maintenance, 2.09 under way as decided, 17 Nov) | ✓ (2.57: superseded by the FireBee package, tls.ovl in it) | ✓ | ✓ (2.28: superseded by the FireBee package, tls.ovl in it) | ✓ (2.16: superseded by the FireBee package, tls.ovl in it) | n/a (no TLS) | n/a (no TLS) | ✓ (1.25: superseded by the FireBee package, tls.ovl in it) | n/a (no Direct TLS) | ✓ (1.52: superseded by the FireBee package, tls.ovl in it) |
| Machines: `tls060.ovl` shipped beside `tls.ovl` in the standard package for the 68060 (CT60, CT63), `tls_ovl.c` loading it on `_CPU` 60 without `_CF_` (8 Dec 2026; EUpdate and EVideo too) | ~ (on main 4b66d829a, next release) | ~ (on main d857c14e5, next release) | ~ (on main c33bdb5, next release) | ✓ (2.23) | n/a (no TLS) | n/a (no TLS) | ~ (next release) | n/a (no Direct TLS) | ✓ (1.74) |
| Machines: 68060 code inside the standard package, a `60` file beside the 68030 one, picked by the program on `_CPU` 60 without `_CF_`; one program file, no third package (12 Dec 2026) | n/a (no 68060 build) | n/a (no 68060 build) | n/a (no 68060 build) | n/a (no 68060 build) | n/a (no 68060 build) | n/a (no 68060 build) | ✗ (EWEB60.PRG a second program: to become an overlay EWEB.PRG loads; planned) | n/a (no 68060 build) | n/a (no 68060 build) |
| Machines: `oddaccess.py` in `make test`, no odd stack access (27 Oct) | ✓ (2.32: cal.elf and fakeguide.elf, 0 found; CI's `make oddaccess`) | ✓ (e0f1de1d, 1.73) | ✓ (f7b6b3a79, 1.65: pdir_pick fixed) | ✓ (1b0e7402, 1.66) | ✓ (0432c99, 1.31: in make atari) | ✓ (61d07b827, 1.68) | ✓ (EWEBST.PRG: 82bf60544, 0.47; EUpdate n/a, 68030) | ✓ (0.1) | — |
| Machines: rigs start Hatari through `machines.py` (ST, ST-1, TT, Falcon) | ✓ (043cc6a) | ✓ (da310a6) | ✓ (83734b70) | ✓ (2e58e3e) | ✓ (1450c68) | ✓ (a49765b) | ✓ (gui_test.py) | ✓ | — |
| 3.2 Shortcuts take Control through `key_ctrl()` | ✓ (2.11) | ✓ (1.46) | ✓ (1.40; key_ctrl on main ec5ec777) | ✓ (1.40) | ✓ (1.10) | ✓ (1.47) | ✓ (0.11) | ✓ (0.1) | — |
| 6.5 The log is capped at 256 KB and rolls over to `NAME.OLD` (`conn.c`, hub 9 Nov 2026; `conn_log_size = pf_handle_size`) | ✓ (d0d14172; 2.47) | ✓ (common's conn.c, 256 KB, since the 2.8 sync 8fdded8a) | ✓ (9e46a159, 2.22) | ✓ (ead05ee, on main: conn_log_size = pf_handle_size; the cap common's, in 2.12) | n/a (no conn.c; ehypview.log is made fresh each run) | ✓ (2.11: CLAUDEST.LOG holds only the quit's steps, started afresh each quit; never near 256 KB) | ✓ (conn_log_size = pf_open_size) | n/a (no log file: NatFeats only) | ✓ (6e1e79b59, 1.12) |
| 3.2 A Shift or Ctrl typed while busy keeps its state in `kstate` (`evnt_multi_`, `key_state_init`, hub 9 Nov 2026) | ✓ (0fd8fd4; 2.54) | ✓ (6336ab2c, 2.9: key_state_init) | ✓ (9e46a159, 2.22) | ✓ (ead05ee, on main: key_state_init after appl_init) | ✓ (key_state_init, 2.7) | ✓ (e88cc1dc, 2.11) | ✓ (de7fec4a) | ✓ (1d64dd809) | ✓ (6ba89f273, 1.14) |
| 3.5 Esc empties a text field, Undo cancels; Esc cancels a dialog without a field (GEM's way, 27 Oct; `dlg_cancel_key`) | ✓ (e918efde, 2.31) | ✓ (123d2791, 1.72) | ✓ (a10c706f6, 983af248b; 1.64: Esc in a message being written does nothing) | ✓ (aa652f00, 15b0bec4; 1.64) | ✓ (f8095de, 1.29: Esc empties the library search) | ✓ (51562d826, 1.67) | ✓ (8798a8dd9, 0.46: Esc in the address field puts the page's address back; EUpdate ✓ 375e2c0a8, 1.18) | ✓ (0.1: Find) | — |
| 3.1/3.2 ^U closes, ^W the next window; New in the item's menu (27 Oct) | ✓ (e918efde, 2.31: an Event menu) | ✓ (123d2791, 1.72: New in the Contact menu) | ✓ (9d934c959, 1.64: New message in the Message menu, Mark as unread ⇧^U) | ✓ (df507247, 1.64: ^U quits, one window) | ✓ (f8095de, 1.29: New window stays in File, its only New) | ✓ (51562d826, 1.67) | ✓ (8798a8dd9, 0.46; EUpdate ✓ 886bea54a, 1.18) | ✓ (one window: ^U quits, ^W nothing) | — |
| 4.3 Help: the viewer `STGUIDE=` names (27 Oct; common's `help.c`, comes with the sync) | ✓ (9ff93409, 2.31) | ✓ (123d2791, 1.72) | ✓ (5625a5d6f, 1.64) | ✓ (cb9a5492, 6be5c92c; 1.64) | ✓ (f8095de, 1.29: the guide says how to set STGUIDE) | ✓ (51562d826, 1.67) | ✓ (0.46, the sync; EUpdate ✓ 886bea54a, 1.18) | ✓ (common's help.c) | — |
| 4.5 Notifications through BGEM.NG (`notify.c`, 27 Oct) | ✓ (e918efde, 2.31: reminders) | ✓ (123d2791, 706b8301; 1.72: Contact photos synced) | ✓ (0d11c4766, 7465bb209; 1.64: new mail from a timed check and from EMail check) | ✓ (9d7f22da, 89137bcf; 1.64: Transfers done) | — (nothing to notify) | ✓ (51562d826, 1.67) | ✓ (8798a8dd9, 0.46: Download finished; EUpdate ✓ 261310153, 8c2870cf1, 1.18) | n/a (no news of its own) | — |
| 5.6 No 3D setting: the tick and `DIALOGS3D=` gone; the AES's buttons (27 Oct) | ✓ (e918efde, 2.31: its own dialogs' buttons the AES's) | ✓ (123d2791, 1.72: its own dialogs' buttons the AES's) | ✓ (6f9124b79, 1.64) | ✓ (4882999e, 1.64: the toolbar the AES's G_BUTTONs) | ✓ (f8095de, 1.29: the library's buttons the AES's) | ✓ (51562d826, 1.67) | ✓ (8798a8dd9, f8ca126f7; 0.46; EUpdate ✓ ee71a1d0f, 1.18) | ✓ (0.1) | — |
| 5.7 Pop-up buttons, field frames, pane edges (27 Oct) | ✓ (e918efde, 2.31) | ✓ (123d2791, 706b8301; 1.72) | ✓ (f20fa202b, 1.64) | ✓ (64965ec4, 1.64) | ✓ (f8095de, 1.29) | ✓ (51562d826, 1.67) | ✓ (0.46: nothing to change; EUpdate ✓ 2dc657d58, 1.18) | ✓ (0.1: no pop-up buttons or panes) | — |
| 1.3 About box: the three status lines, connection and memory from `aboutline.c` (27 Oct) | ✓ (e918efde, 2.31) | ✓ (706b8301, 1.72) | ✓ (7465bb209, 1.64) | ✓ (89137bcf, 1.64) | ✓ (2038e9b, 1.31: no line 1, no network) | ✓ (51562d826, 1.67) | ✓ (8798a8dd9, 0.46; EUpdate ✓ cbdc756d9, d1048f647, 1.18) | ✓ (0.1: no line 1, no network) | — |
| 6.1 A program's own files from `app_dir()` (`shel_read`), not the current folder (28 Oct) | ✓ (0fd8fd4; 2.54) | ✓ (57e480ac, 1.74) | ✓ (909ef989c, 1.67: work_dir()) | ✓ (6f14a42d, 1.67: work_dir()) | ✓ (3b2de1a, 1.32: start_dir) | ✓ (e3e4383, 1.69) | ✓ (890245b6f, 0.49: work_dir(); EUpdate ✓ 25580444d, 1.21) | ✓ (0.1) | — |
| Speed: the DSP shared, `Dsp_Lock` refused means the 68030 (31 Oct) | ✓ (TLS.OVL: common's dspec.c, dsprsa.c) | ✓ (TLS.OVL) | ✓ (TLS.OVL) | ✓ (TLS.OVL) | n/a (no DSP) | n/a (no DSP) | ✓ (TLS.OVL; dspjpeg.c) | — (no DSP yet; its pictures will use dspjpeg.c) | — |
| 5.8 A list click: selected on press, done on release (1 Nov) | ✓ (2.41: the program on one click; the accessory on two, its presses drawn while held) | ✓ (1.76: list, buttons and tabs on the release; the accessory one click too) | ✓ (46baa58b, 91de30ce) | ✓ (1.74: panes and the Site Manager on press, drawn while held) | ✓ (2.1) | ✓ | — | ✓ (0.4: a press selects at once, drawn while held; the word on release) | ✓ (0.4: its buttons drawn pressed on press, act on release over them) |
| 5.9 The progress bar: blue in 256, pens 1–15 in 16, black otherwise (`progbar`; 3 Nov) | — | ✓ (2.0, field.c on progbar) | n/a (progress in the info line, as text; decided 22 Nov 2026: the progress stays in the info line) | ✓ (2.5, UI 14) | n/a (none) | n/a | ✓ (0.63) | ✓ (0.6) | — |
| Speed: common's fast paths used (text_plain, text_fx, scr_rows, scr_fill, pb_vdi, DLG_CPU, offdraw), none slower under NVDI with a GDOS font (1 Nov) | ✓ (2.40: text_fx; scr_fill under scr_cpu_wins(); scr_xor under text_plain_state() > 0) | ✓ (1.76: its own audit; offdraw for the window) | — | ✓ (text_plain, text_fx, scr_rows, offdraw, scr_fill, pb_vdi, DLG_CPU) | ✓ | — | — | — | — |
| Speed: a redraw of 300 ms or less is drawn in one piece, a longer one in pieces of at most 100 ms (decided 4 Nov) | ✓ (2.56; the whole window in one piece, decided 20 Nov: whole, as 2.55) | ✓ (2.11: every redraw 300 or less in one piece; the whole window after ^S or sizing up to 390 on a real Falcon, whole: accepted 20 Nov; the ST whole, 28d08fc) | ✓ (2.25: a message, Find and a resize drawn in one piece; the main window whole on an ST, 380-480 ms, decided 19 Nov) | ✓ (2.15: nothing over 300 in one stretch on the Falcons and TT, whole redraw 225-275, resize 235; pieces cost 16-39 %, so whole; the ST whole, decided 19 Nov) | ✓ (the ST's whole draws accepted 19 Nov) | — | ✓ (EWEBST.PRG in pieces of 85 ms past 300; EWEB.PRG whole, decided 7 Nov: pieces only for the ST) | ✓ (dcf4ffd3a: bands of about 60 ms) | to check |
| 7.3 The name is Gateway, never "Pi" or "Pi gateway", in the status line, Settings' Gateway page, menus, alerts, About box, guide, README and notes (decided 7 Nov) | ✓ | ✓ | ✓ (dc310f2b) | ✓ (2.17, ac02729) | n/a (no network) | ✓ (2.15: "Waiting for the Gateway…"; 259191b21 "Pi" out of the guide, help and README) | ✓ | next release | ✓ |
| 7.3 Work handed to the Gateway shows three phases in the status line: Sending, Working, Receiving (`conn_phase`; decided 7 Nov) | — | n/a (dav passes CardDAV through) | ✓ (db649250) | — | n/a | — | ✓ (Sending / The Gateway is loading / Receiving) | with the Gateway mode | — |
| 1.2 The hub's checks follow the release; a fault is fixed forward by a new release, never rolled back (decided 7 Nov) | ✓ (2.55) | maintenance | ✓ (8dfe31a8) | ✓ (2.16) | maintenance | ✓ (2.12-2.14) | ✓ | next release | ✓ |
| 1.2 Fewer releases, each carrying more; only a data-loss, security or crash fault alone (decided 26 Nov) | ✓ (8cf2ae380) | ✓ (5ed3459d3) | ✓ (main, after 2.30) | ✓ (45508a8) | ✓ (352d00a) | ✓ (b0e0d11b7) | ~ (11cac5470 on its branch; EUpdate ✓ 9c00aaf2; AERA-Gateway ✓ 576f115) | ✓ (cb354f0) | ~ (113ff70a9 on midi; main with the next candidate) |
| 1.2 A feature ships whole, never split across releases (decided 6 Dec) | ✓ (9121498a4) | ✓ (4cabd76bf) | ✓ (e90ed6d83) | ✓ (331068d8c) | ✓ (54dfd192f) | ✓ (739660a) | ✓ (3f92d6b2e) | ✓ (02c94275b) | ✓ (a556e24d on after-167) |
| 1.2 Released only with the help file up to date; the candidate's message says so (decided 12 Dec) | ✓ (a1f897e) | ✓ (fbccc6558) | ~ (d37814e0a on wip/picture-viewer, with 2.44) | ✓ (d3aed2595) | ✓ (c109d5e01) | ✓ (2ab9c34a8) | ✗ (being fixed; EUpdate ✓ 53bb2f29) | ✓ (2e9a916d2) | ✓ (b55465f5e on next-176) |
| 1.2 Nothing known left in a queue behind a release; the candidate lists what it left out (26 Nov) | ✓ (40c363898) | ✓ (c0eeb3583) | ✓ (d9b27e54) | ✓ (2675285) | ✓ (d15fda2) | ✓ (55df8fc07) | ? (EUpdate ✓ 2aca8920; AERA-Gateway ✓ 63ec6ed) | ? | ✓ (9e71101) |
| 2.1 Desk entry `"  E-..."` in plain words: E-Calendar, E-Contacts, E-Mail check, E-Hyper View, E-Web (29 Nov) | ✓ (2.62) | ✓ (2.19) | ✓ (EMAILCHK.ACC, 2.34) | n/a (PRG only) | ✓ (2.13) | n/a (PRG only) | ✓ (EWEB.ACC, 1.31) | n/a (PRG only) | n/a (PRG only) |
| 2.1 No accessory on a 1 MB machine: `acc_small_machine()`, no heap, `acc_small_alert` from the Desk entry; ST rigs on ST-2 (26 Nov) | ✓ (2.61, a58b1a3c3) | ✓ (2.18, a10dbdf35) | ✓ (EMAILCHK.ACC, 2.31, 98cd01d4) | n/a (PRG only) | ✗ | n/a (PRG only) | n/a (PRG only) | n/a (PRG only) | n/a (PRG only) |
| 2.2 An accessory's GEMDOS memory through acc_core/acc_free, its own on plain TOS (26 Nov) | ✓ (2.61, ed706989e) | ✓ (2.18) | ✓ (EMAILCHK.ACC, 2.31, 3a7cb386) | n/a | ~ (on main; not exposed: all its memory taken before the first event call, the desktop current) | n/a | ✓ 1.28 (acc_core) | n/a | n/a |
| 1.2 At least 60% of an app's Atari boots per candidate run under NVDI, every app the same (decided 7 Nov); the app's session needs the NVDI copy copy | ✓ (2.61 gate: 44 of 69 boots under NVDI) | has NVDI; next release | ✓ (2.22: 35 of 58 boots under NVDI) | ✓ (2.17 gate: 33 of 55 boots under NVDI) | ✓ (2.9) | ✓ (2.15 gate.py, AERA_NVDI_ON; 2.25 rows 1 and 12 and the pairs under NVDI) | needs NVDI; next candidate | needs NVDI; next candidate | needs NVDI; next candidate |
| 3.1/6.1 Settings in the family's layout (sidebar list, page heading and line, Cancel and OK on row H-2) and in Options, not File (decided 9 Nov) | ✓ (common's Settings engine; 2.54) | ✓ (dc9ec257, 2.9: its own FIELD dialog in the engine's layout, for the 1 MB ST) | ✓ (the reference: settings_sidebar) | ✓ | ✓ (src/gem/settings.c) | ✓ (b736182e, 3e5e3a66; 2.11) | ✓ | ✓ (d9663a9cd, 762f5e0fe) | to check |
| 3.1 Settings: the Gateway page (was Secure), a row of air above Cancel and OK, nothing left after a page switch (decided 2 Dec) | ~ on main (d047c4973; settings_test.py), next release | ~ on main (bb218db65; settings_keys.py), next release | ~ on main (0a1e92a2; keys_test.py), next release | ✓ 2.20 (settings_air_test.py: ST:med's Gateway row fixed) | next release (the air rule) | ✓ (2.22, d788ce211: SETCROWDED 0) | 1.34 | ~ on main (c4f3cec64: General, Optimization, Gateway), next release | ✓ 1.66 (Stations gone; settings_test.py) |
| 3.1 Settings without page headings or explanations, no Advanced page, `Write a log` in the menu only; EWeb's Look page (decided 3 Dec 2026) | next release | next release | next release | next release | next release | ✓ (2.22) | next release | next release | next release |
| 3.1 A Window menu holds New window, Close window ^U, Next window ^W and the windows; File keeps Quit (decided 3 Dec 2026) | n/a | n/a | n/a | n/a | ✓ 2.14 | n/a | ✓ 1.34 | ✓ 2.54 | n/a |
| 3.1 to 6.3 and 5.10, 5.11: the UI standards in `ui/` (menus, controls, windows); each app answers the rows of `ui/DEVIATIONS.md` that name it (9 Nov) | maintenance | maintenance | maintenance | ✓ (UI backlog done but item 7, still to be decided) | maintenance | ✓ (DEVIATIONS rows done; UI-BACKLOG 10 of 10) | to check | to check | to check |
| 3.1 Options: the account or site item, Settings, Font (no key), a line, the ticks (D6, D7, D13) | ✓ (Add account or calendar... before Settings, 4ce7333; 2.47) | ✓ (eea9b0e0, 2.0) | ✓ (the Options menu) | ✓ (0930976) | ✓ (8d67995, acf737d) | ✓ (b736182e, 2.11) | ✓ | ✓ (762f5e0fe, b39b6cb6b) | ✓ (6ba89f273, 1.14) |
| 3.1 `Write a log` and `Direct connection`, in the menu and in Settings (D8, D9) | ✓ (4ce7333; 2.47) | ✓ (eea9b0e0; Settings dc9ec257, 2.9) | ✓ (6dd8edac, 2.15) | ✓ (0930976) | — | ✓ (2.10; Direct n/a, no TLS) | ✓ (menu and Settings) | — | ✓ (f51accc7f 1.37; f73f23477 1.1) |
| 6.5 No log without `Write a log` (a tick in Options and Settings, `LOG=`, off at first), CRASH.LOG excepted (decided 14 Nov) | ✓ | ✓ | ✓ | ✓ | ✓ (acf737d, 2.4) | ✓ (e69123d4, 2.10) | ✓ (EUpdate ✓) | ✓ (writes none) | ✓ (f51accc7f, 1.37) |
| 3.1 A one-window program lists Quit alone; a line above the Close/Next/Quit group (D3, MD9) | ✓ (4ce7333; 2.47) | ✓ (before 2.0) | ✓ (m_file) | ✓ (since 1.76; 0930976) | ✓ (8d67995: several windows, the line above Close/Next/Quit) | ✓ (f91eab33, 81fc5c12; 2.11) | n/a (several windows; File's line above Close window/Next window/Quit, MD9) | ✓ (762f5e0fe) | ✓ (bbdb3c506, 1.12) |
| 3.1 Find in Edit, an app's own search in its menu and named; Select all in the menu of the things selected (D4, D20, D21) | ✓ (decided 19 Nov 2026: Edit > Find event..., ^F; 94be7a8a) | ✓ (837156a7: Find in View, no Edit menu; Select all in Contact) | ✓ (29230f36) | ✓ (Select all ^A in Edit; no search of its own) | n/a (File > Library and search, named) | ✓ (Chat > Search chats ^F, named; no page to find in or select) | ✓ (Find... and Select all in Edit) | ✓ (menu.c Edit) | ✓ ("Find station..." in File, its only search, named) |
| 3.1, 4.3 Help is `NAME help  Help` and `Keys...`; EHypView `EHypView help`, its Help key the page (D10, D11) | ✓ (4ce7333; 2.47) | ✓ (eea9b0e0) | ✓ (m_help) | ✓ (since 1.76, 5cf85ff) | ✓ (83d404e, 2.0) | ✓ (51d8c298, 2.11) | ✓ (EWeb help  Help, Keys...) | ✓ (762f5e0fe, d9663a9cd) | ✓ (bbdb3c506, 1.12) |
| 3.2 No key means two things: Mark as unread off ⇧^U, Index off ^I (D1, D2) | n/a | n/a | ✓ (Mark as unread on ^J, off ⇧^U; the stale hint fixed dfc0c05e) | n/a | ✓ (8d67995: Index on ⇧^T) | n/a | — (EUpdate —) | — | — |
| 3.2 ⇧^S shows or hides every sidebar (D45) | ✓ (3209a8f; 2.34) | ✓ (before 2.0) | ✓ (94e0ebd5) | — | in work (the Subjects pane, 22 Nov) | ✓ (722facce, 2.11) | — (EUpdate —) | — | — |
| 3.3 Insert opens the context menu (D16, D17) | ✓ (selected event, else day, else the pointer; 2.54) | ✓ (bd01ff7c, 2.0) | ✓ (94e0ebd5) | ✓ (9443153) | ✓ (1.28) | ✓ (3f6dea76, 99c2d9f9; 2.11) | ✓ (de7fec4a) | ✓ (f8691e8a3) | ✓ (c3a76763d, 0.21) |
| 3.3 A pop-up's words and keys are the bar's, in sentence case; `popup_m()` adds the margin (D14, D15; hub done: apps change their calls and drop their padding as they sync) | ✓ (Copy event ^C, 4ce7333; 2.47) | ✓ (3a6f1f2e, 2.9: popup_m) | ✓ (6dd8edac) | ✓ (9443153) | ✓ (e5b671a, 2.1) | ✓ (4ad0b7ea, 2.11) | ✓ (5197f567) | ✓ (e3023e3f0) | ✓ (6e1e79b59, 1.12) |
| 3.4 Tooltips on every toolbar, from the shared `tooltip.c`, 0.7 s (D18; hub done: `common/ui/tooltip.c`, apps adopt it as they sync) | ✓ (tooltip.c: toolbar, events, dialogs; 2.54) | ✓ (bd01ff7c) | ✓ (ef7f9eca, 2.22) | ✓ (9443153) | ✓ (tooltip.c, 0.7 s, BubbleGEM first; 2.7) | ✓ | ✓ (de7fec4a) | — | ✓ (6ba89f273, 1.14) |
| 3.1 Commands that would start another job are grayed while a job runs (D19) | — | n/a (jobs in a modal box) | ✓ (e907a495, 2.22) | ✓ (9443153) | n/a (no command starts a job) | — | ✓ (ui/main.c's menu update grays them while a page loads) | ✓ (8a6dacf2f, 2.38) | — |
| 5.8, 3.4 Buttons act on the release over them; Stop in a job on the press (D32, D33) | ✓ (buttons on release; ticks and pop-ups on press still open, C7; 2.54) | ✓ (bd01ff7c; win.c win_button) | ✓ (21909158, 2.22) | ✓ (-DDLG_CLICK and the toolbar since 1.76) | ✓ (dedb7ab; no Stop in a job) | ✓ (f7f4320e, 2.11; no Stop) | ✓ (press_track; Stop on the press, win_stop_hit) | ✓ (-DDLG_CLICK; EConvert's Stop 8a6dacf2f, 2.38) | ? |
| 6.3 `Stop` for a job, `Cancel` for a dialog (D31) | — | ✓ (eea9b0e0) | ✓ (Esc/Undo stops; Save|Skip| n/a (Undo stops the search, 3ed23d4) | n/a | ✓ (the download box's Stop) | — | ~ (toolbar ✓; the download box's Cancel next release) | ✓ | — |
| 5.10 A black title band in every dialog (D22) | ✓ (4ce7333; 2.47) | ✓ (50c6d0d6, 2.1) | ✓ (7954a076) | ✓ (9443153) | ✓ (ask.c since 2.1; Settings on the engine, 2.7) | ✓ (f7f4320e, 2.11; Settings by the engine) | ✓ (5197f567: settings.c, dlgbuild) | ✓ (d9663a9cd, b39b6cb6b) | ✓ (bbdb3c506, 1.12) |
| 5.6 A bitmap tick for on/off, radio buttons for up to four choices, a pop-up above (D23, D24; the engine's `set_radio`, `set_radio_enable`, `set_popup_enable` are built, 9 Nov: apps adopt) | ✓ (9010f41, e8bf4cb, 1b4506b; the repeat end stays a pop-up, decided 17 Nov; 2.54) | ✓ (dc9ec257, 2.9: radios on their own rows; bitmap ticks since 2.0) | ✓ (6dd8edac; no 2-4 choice control) | ✓ (ticks bitmaps; the Protocol as four radios, 193b266 on main; the Site Manager 66 wide) | ✓ (START four radios, 2.9) | ✓ (e69123d4 and the engine; no radios left) | ✓ (bitmap ticks; Scripts' two ticks, a question to the owner) | ✓ (set_tick; EConvert's pop-ups) | ? |
| 5.10 The controls and the Settings pages can be reached from the keyboard (D25; `dlg_keys` and the engine's Tab, Space and arrows are built, 9 Nov: apps adopt) | ✓ (the engine and field.c; 2.54) | ✓ (dc9ec257, 2.9: Tab, Space, arrows, the ring; settings_keys.py) | ✓ (67bbc4ea, 2.22: its own reach) | ✓ (f78773f, ac44cda on dlg_do (C11); 2.13) | ✓ (Settings on settings.c; 2.7) | ✓ (d6944bfd and the engine; 2.11) | ✓ (5197f567: settings.c; the other dialogs a field and buttons) | ✓ (settings_run's keys) | ✓ (6ba89f273, 1.14) |
| 5.10 Dialog buttons 10 wide (D26) | ✓ (2.54) | ✓ (50c6d0d6) | ✓ (Languages... 14) | ✓ (0930976) | ✓ (ask.c and the engine) | ✓ (f7f4320e, 2.11) | ✓ | ✓ (b39b6cb6b) | ✓ (6ba89f273, 1.14) |
| 5.7 A pop-up opens with the checked row over its button (D27) | ✓ (4ce7333, 65e6cb5; 2.47) | ✓ (eea9b0e0) | ✓ (6dd8edac) | ✓ (9443153, popup_over) | ✓ (e5b671a, 2.1) | ✓ (2.5) | ✓ (5197f567) | ✓ (popup_m, e3023e3f0) | ✓ (6ba89f273, 1.14) |
| 3.5 Esc never cancels over a filter field (D28) | n/a (no filter field) | ✓ (eea9b0e0; esc_test.py) | ✓ (ui/find.c) | n/a (no filter field) | ✓ (the library's search field) | ✓ | — (EUpdate —) | — | ✗ |
| 5.10 An out-of-range number is refused with an alert that says what to type (D30) | ✓ (the model, D30; Settings' number_ok) | ✓ (f77dcc45, 2.9: the Gateway's port) | ✓ (6dd8edac) | ✓ (231cecb, 7fd7d21, on main) | n/a (no number field: START's seconds are chosen) | ✓ (b736182e, 2.11: port, IP address) | ✓ (9c21430c, de7fec4a) | ✓ (8a6dacf2f, 2.38) | ✓ (6ba89f273, 1.14) |
| 6.3 Job formats `45%`, `2 min left`, `12 KB of 3.4 MB` (D35) | — | ✓ (eea9b0e0) | — | ✓ (9443153; the Transfers rows keep "100/200KB": decided 22 Nov 2026) | ✓ (3ed23d4, "Searching... 45%") | n/a | ~ (12 KB of 3.4 MB done; % and time left to do) | ✓ (b39b6cb6b, 422e70dbb) | ? |
| 5.1 The window's arrows scroll the pane under the pointer, else the slider's pane; no wheel (D37; the code waits for the hub) | — | ✓ (bd01ff7c) | ✓ (6dd8edac, arrowed.c) | ✓ (9443153) | ✓ (b43ded4, 2.1) | ✓ (e23890ff, 2.11) | — (EUpdate ✓ 2.03) | — | — |
| 5.1 Minimum size content-bound and the open check the same number; the first window on the whole desk (D38, D39) | ✓ (4ce7333; 2.47) | ✓ (eea9b0e0: 44 x 12) | ✓ (d0323057, 2.22) | ✓ (9443153; the first window on the whole desk since 1.76) | ✓ (D38; D39: the library on the whole desk until WINDOW= is saved; 2.7) | ✓ (56067c88, 2.11: 48 x 14; the whole desk) | ✓ (40 x 12 both; the whole desk with no WINDOW=) | ✓ (textwin.c place()) | ? |
| 5.1 Column titles bold dim (D41; EPlay's design D stays, D42) | — | n/a (no column titles) | n/a (no column titles) | ✓ (D41's model) | n/a (no column titles) | n/a | — (EUpdate ✓ 2.03) | — | — |
| 5.2 One 16-color selection color, `theme.c` the family's (D42) | — | — | ✓ (20fd5bb4) | ✓ (9443153: common's theme.c) | in work (theme.c with theme_keep, 3ee44d0) | ✓ (theme.o) | — (EUpdate ✓ 2.03) | — | — |
| 6.1 INF written only when a setting changed, not on every exit (decided 12 Nov 2026) | ✓ (b588b7a, 0ced908; 2.54) | ✓ (eecefa6b, 2.9) | ✓ (f5b31a08, 2.22: compared at the save) | ✓ (797bb69, 2.6; d45ec2c; inf_test.py) | ✓ (fixed in 2.1, gui-test infsame) | ✓ (b2f87af4, b301f6ea; 2.11) | ✓ (only on change; 1.5 also for a hand-edited file; EUpdate ✓ 2.04, 082313b0) | ✓ (EPDF and EConvert; a permanent rig check next) | ✓ (9158f1538, 1.27) |
| 6.1 INF keys `WINDOW=x,y,w,h`, `PANES=`, `FONT=name,points`; the old key read once (D43, D44) | ✓ (WINDOW=, FONT=name,points; old keys read once; tests/inftest.sh; 2.54) | ✓ (50c6d0d6; no PANES=, SIDEBAR= stays) | ✓ (30855d5d) | ✓ (9443153) | ✓ (FONT=name,points, PANES=, WINDOW= for the library; old keys read once; 2.7) | ✓ (ce598788, 56067c88, 3e5e3a66; 2.11) | ✓ (WINDOW=, e1b165c2; no Font, no panes) | ✓ (9d096ae09, font.c) | ✓ (da73a428f, WINDOW=; no panes or font) |
| 4.4 The clipboard sentences on the status line, never an alert (D50) | ✓ (3209a8f; 2.34) | ✓ (eea9b0e0) | ✓ (6dd8edac) | ✓ (since 1.76: the status line, no alert) | ✓ (8d67995, 2.0) | ✓ (f91eab33, 2.11) | ✓ (9c21430c) | ✓ (b39b6cb6b) | — |
| 4.5 The notification button reads `Show` when it brings a window forward (D51) | ✓ (3209a8f; 2.34) | ✓ (eea9b0e0) | ✓ ("Open | ✓ (main.c "Show") |Later", W25; Show as decided) | ✓ (since 1.76: queue.c's Show) | — | ✓ (51562d82) | ✓ (8798a8dd) | — | — |
| 5.2 Pictures borrow pens 192–255 while on top, `ui/picpens.c`, PIC.OVL's `quant` (22 Nov) | — | ✓ (2.16) | — | — | — | — | ~ (1.26: its colors given back when not on top; its own palette still 16–254) | ? (pictures and pages; EConvert's band to 16–31) | — |
| 5.12 Saving through the family's file dialog, with "Use the system file selector" in Settings (25 Nov) | n/a (saves nothing a user names) | — (exception: system selector) | ✓ 2.30 (Save attachment) | n/a (no save) | n/a (no save) | ✓ 2.18 (Save artifact as) | ✓ 1.28 (Save page as, downloads; the family's dialog everywhere) | ✓ 2.46 (Save Optimized) | ✓ 1.58 (Save playlist) |
| 5.13 Sound: never taken from another, put back, never the volume, a setting (`bell.c`; 27 Nov) | n/a | n/a | ✓ 2.34 (the new-mail bell in EMail and EMail check, BELL=; the soft room at -6 dBFS) | n/a | n/a | n/a | n/a | n/a | ✓ 1.61 (the lock with every path, the matrix put back, its volume control only while it plays; the lock back 2 s after a pause: the next turn, next release) |
| 4.6 Going back to the program that started you: `--back=`, the place kept, `--resume` (26 Nov) | — | — | ✓ 2.33 (EWeb started for a link, back at the same message; with EWeb 1.27 or newer) | — | — | — | ✓ 1.27 (--back=: back to the program that started it) | — | — |
| 1.5 Showcase pictures: the richest view, 256 colors on the reference configuration, made by a rig, approved by the owner (10 Dec) | ? | ? | ? | ? | ? | ? | ? | ? | ? |
| 1.6 Real hardware said plainly: tested on a real Falcon and in daily use there, never "emulation only", in every text (10 Dec) | ? | ? | ? | ? | ? | ? | ? | ? | ? |
| 1.7 Real-world test corpus: rigs and speed pairs on what users open, listed in docs/ (10 Dec) | ? | ? | ? | ? | ? | ? | ? | ? | ? |

**Rows added on 9 Nov 2026** for the decisions D1 to D54 ([ui/DECISIONS-2026-11-09.md](ui/DECISIONS-2026-11-09.md)).
✗ = the evaluation of 9 Nov shows the app differs from the rule; ? = the app's reply says it already matches, or it
was not reported, or the rule is not checked against the final text yet; — = does not apply. **Nothing is checked**
until the app's session reports it. EUpdate has no column in this table: its mark is in the EWeb column, in
brackets. Maintenance apps (section 8's mode) take a ✗ with a release they make anyway; the focus apps take theirs
as work. A row marked "waits for the hub" cannot be met before the shared code is out.
