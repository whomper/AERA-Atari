# Test matrix: what a release candidate goes through (draft, 7 Nov 2026; consolidated, with all four apps)

The rules (decided 7 Nov 2026): NVDI is the configuration that counts; the same check without NVDI runs
once per candidate; one boot per test, not several of the same (guideline 1.2). Minutes are measured
on the hub's machine from its queue logs (a Falcon boot is about 2.4 min, a speed run 2-7 min per
machine, the whole EPlay set about 30 min); an app's own column is that session's figure.

## The regression gate's six (decided 30 Nov 2026): a core of six configurations, the rest when the change touches them

The 17 Nov gate ran every row below for every candidate: 16 to 18 configurations an app (EPDF's 18). From
30 Nov 2026 every code candidate runs its rigs on **the core six** it runs on, on real TOS images and NVDI,
each named in the report with `describe()`; the other rows run **only when the change touches what they test**,
and the report says which ran and why the rest didn't. The paired speed run is unchanged: rows 1, 2 and 3 below
(no row slower beyond a tick on any). Then the hub's family check, then the release.

**The core six** (every candidate):

| # | Configuration | Machine (`machines.py`) | TOS | VDI | AES | Which apps |
|---|---|---|---|---|---|---|
| 1 | the reference configuration (speed pair) | `Falcon-4:256` | 4.04 | NVDI | TOS | all GEM apps |
| 2 | stock Falcon, 16 colours, no NVDI (speed pair) | `Falcon-4:16` | 4.04 | TOS's | TOS | all GEM apps |
| 3 | 8 MHz ST, mono (speed pair) | `ST:mono` | 1.04 | TOS's | TOS | apps with 68000 code |
| 4 | TT, medium | `TT:ttmed` | 3.06 | TOS's | TOS | all GEM apps |
| 5 | MiNT + XaAES on a 32-bit screen (decided 8 Dec 2026; was Hatari's TT) | `common/tests/aranym/run.py` (ARAnyM, 68040, fVDI at 800x600x32) | EmuTOS 1.4 | fVDI | XaAES | all GEM apps |
| 6 | accessories, first and second boot | the app's own acc rigs (`ST-2:mono` or `Falcon:16`) | 1.04 / 4.04 | NVDI | TOS | apps with an accessory |

Row 5 (decided 8 Dec 2026): a graphics card's screen, 24 or 32 bits a pixel (a CT60's Radeon, a FireBee, a
Vampire), is no Atari's own and Hatari has none: ARAnyM with fVDI's driver gives one, under FreeMiNT and XaAES
as row 5 was. EmuTOS is the only TOS ARAnyM runs, so this row is the one the real-TOS rule doesn't cover; the
TT stays in row 4 under TOS 3.06, and `common/tests/xaaes --machine tt` stays for an app's own MiNT rigs. Its
rigs start the program, open its menu, About and one dialog, show a picture where the app has them, move and
close a window, quit, and leave no CRASH.LOG (the rig reads the disk back) and no bus error in the log.

One boot with NatFeats off (`NATFEATS=` absent from the INF: starts, runs, quits, no CRASH.LOG) is folded into
one of the six, not a boot of its own.

**When the change touches them** (the report names the trigger):

| Configuration | Runs when the candidate changes |
|---|---|
| FireBee stand-in (`FireBee:16`), `common/tests/coldfire` | the ColdFire build: `mkfirebee.py`, assembly, `__mcoldfire__` code, the CPU alerts |
| network paths (plain STinG, the Gateway, Direct with TLS.OVL / tlsfb.ovl, MiNTnet) | network code, the app's gateway service or `gateway/`, TLS.OVL |
| ST colour (`ST:med`, `ST:low`), STE, `ST-1` | drawing on a 68000, memory use or the start (`ST-1`: anything that moves the program's size or heap) |
| `Falcon:65536`, `TT:ttlow`, TT with NVDI | drawing, colours or the palette |
| a 68060 (`xaaes --machine ct60`), XaAES's `--ext2` | 68030-specific code, the overlays, file names or file access |

A shared fix from the hub names the rows it touches. Where in doubt, the row runs. A sync of `common/` by itself
is no trigger: common's code always goes into the ColdFire build too, and strings and code moving in memory is no
"memory change" (that is the heap, a buffer, what the program takes). The shared fixes since 26 Nov 2026:

| Common commit | What it is | Rows beyond the six |
|---|---|---|
| 9fd1335, 2058fe5, 83e8bab | an accessory's memory its own (`acc_core`) | `ST-1`'s small-machine check, for apps with an accessory |
| 688f567, 0ca061e | the About box's text height put back | none |
| 998cc2c | redraws behind a family dialog (`app_redraw`) | none |
| abd43e5 | the progress bar's fill state put back | `Falcon:65536` |
| c743817, 4f51a6a | the bell's sample (EMail alone) | none |
| a6dacbb | a letter typed at a long field's end drawn by the AES | none |
| 9723174 | the Desk entry `"  E-..."` | the FireBee stand-in where `cpu_acc_name` changed |

### How deep each rig runs (decided 30 Nov 2026, at once for every gate running)

The configurations are the six and their triggers; inside them, each rig runs **once**:
- **one boot a rig a configuration**; a second only to confirm a failure;
- **the speed pairs: one interleaved pair** on each of the three speed rows (A B, the minimum of each); a second
  and third pair only for a row the first flags;
- **what "slower" means** (decided 30 Nov 2026, the hub; the method ClaudeST's and EHypView's speedcmp already
  use): a row is slower only when the candidate's fastest run is beyond the last release's slowest run by more
  than a tick (5 ms), over all the pairs run for it. Runs that overlap are the 200 Hz clock's phase, not work
  added, and go to nobody; a row slower by this rule is fixed first, and only the owner accepts one;
- **long rigs once, and only when their code changes**: a print run (one boot of its own cases), a whole-corpus
  run (`big.py` and its like: once, on the machine the change concerns: `ST-1` for memory, the reference
  configuration for drawing), zoom, translation and the like run when the change touches printing, the reader's
  memory, zoom or translation; otherwise the six's short rigs cover them;
- a rig already passed on this candidate's code is not run again for a commit that changes only docs or rigs.

A gate running now drops what this takes out from its remaining rows; its report says what was dropped.

## The regression gate (decided 17 Nov 2026): the full list of rows, now the source of the core six and the triggers above

The table below stays as the list of every row and its rigs. Since 30 Nov 2026 it is no longer run whole for
every candidate: the six above are, and the rest by their triggers.


Extra care over regressions, as the software has users: testing across all configurations and no loss of
performance. Every code candidate runs its rigs on each row below that the app runs on, on real TOS images and NVDI; then the
paired speed run against the last release on rows 1, 2 and 8 (no row slower beyond a tick on any); then the
hub's family check; and only then is released (guidelines 1.2, "The regression gate"). The sections after this
one stay as the record of each check; where they say "follows the release" or "no longer a gate", this wins.

| # | Configuration | Machine (`machines.py`) | TOS | VDI | AES | Which apps |
|---|---|---|---|---|---|---|
| 1 | the reference configuration (speed pair too) | `Falcon-4:256` | 4.04 | NVDI | TOS | all GEM apps |
| 2 | stock Falcon, 16 colours, no NVDI (speed pair too) | `Falcon-4:16` | 4.04 | TOS's | TOS | all GEM apps |
| 3 | Falcon, true colour | `Falcon:65536` | 4.04 | NVDI | TOS | all GEM apps |
| 4 | TT | `TT:ttmed`, `TT:ttlow`; NVDI with `AERA_WITH_NVDI=1 AERA_NVDI_ON=Falcon,TT` | 3.06 | TOS's and NVDI | TOS | all GEM apps |
| 5 | MiNT + XaAES | `common/tests/xaaes` (`--machine tt`, `--machine ct60`, `--ext2`) | 4.04 / 3.06 | NVDI | XaAES | all GEM apps |
| 6 | 68060 (a CT60's stand-in) | `common/tests/xaaes --machine ct60`, and plain TOS | 4.04 | NVDI | TOS, XaAES | all that run on a 68030 |
| 7 | FireBee stand-in | `FireBee:16`, `FireBee:256` | EmuTOS | — | TOS | all GEM apps; ColdFire code also `common/tests/coldfire` |
| 8 | ST, mono and colour (speed pair on `ST:mono`) | `ST:mono`, `ST:med`, `ST:low`; `ST-1` where an app runs in 1 MB | 1.04 | TOS's and NVDI | TOS | apps with 68000 code |
| 9 | STE | `STE` | 1.62 | TOS's | TOS | apps with 68000 code (EPlay's STE sound) |
| 10 | accessories, first and second boot | `ST-2:mono`, `Falcon:16` (`acc_all` and the app's own acc rigs); on `ST-1:mono` only the accessory's small-machine check (26 Nov 2026: no accessory on 1 MB) | 1.04 / 4.04 | NVDI | TOS | apps with an accessory |
| 11 | network paths | the app's own: plain (STinG), through the Gateway, Direct (TLS.OVL, tlsfb.ovl) | — | — | — | apps that connect |
| 12 | NatFeats off | one boot with no `NATFEATS=` in the INF: starts, runs, quits, no CRASH.LOG | 4.04 | NVDI | TOS | all GEM apps |

Each row is one boot per rig unless it fails. A row the app can't run (no 68000 code, no network) is named in the
report with why. The hub's family check is rows 1 and 5 with the real programs together, and `acc_all` on row 10.

## Decided 10 Nov 2026: one configuration, and the lighter set

**The reference configuration** is the one every AERA app's testing has once: **a Falcon with TOS 4.04, 4 MB and NVDI, in
256 colours** (`Falcon-4:256`, `AERA_WITH_NVDI=1`; `machines.ERZ_MACHINE`, `machines.erz_env()`). A real Falcon may have
14 MB, but 4 MB runs it as well and is the stock Falcon (68030 at 16 MHz, no FPU). Each app **replaces one of its
Falcon runs with it** and does not run the same function twice on two Falcons. Where a session's container has no
TOS images or NVDI (EMail, EPDF, EPlay), the same rig runs on EmuTOS without NVDI and says so in its report
(`describe()` names "the reference configuration" only when it really was real TOS and NVDI); **the hub runs it for real**.
This holds for every app, maintenance apps at the next release they make anyway.

**The hub's set per candidate (kind 3: a change that draws, starts or loops over data), replacing the old one:**

| # | What | Machine | Minutes |
|---|---|---|---|
| 1 | clean clone, `make`, `make test` (only the hash and a build if the session reported the checks) | host | 1 |
| 2 | the speed rows, paired: the last release and the candidate, one run each | the reference configuration | 5 |
| 3 | the same, for an app with an ST edition | `ST-1:mono` (TOS 1.04) | 5-12 |
| 4 | start, menu, About, one dialog, move and close a window, quit, no CRASH.LOG, no alert | TT 1280x960 + MiNT + XaAES (`common/tests/xaaes/run.py --machine tt`) | 1 |
| 5 | a true-colour shot | `Falcon:65536` + NVDI, drawing candidates only | 3 |

About 15 minutes of hub time a candidate, one queue at a time. **No longer a gate:** `acc_all` (monthly, first and
second boot, on the reference configuration), the plain-VDI Falcon run (once, only for a drawing candidate), repeated runs
of a row (a second and third pair only for a row the first pair flags), the app's own `make test` again, and runs
of an ST row on a second ST. A change to the docs alone takes no run (guidelines 1.2).

## Axes

| Axis | Values |
|---|---|
| Machine and screen | ST, ST-1 (mono, med, low); TT (ttmed, mono, med); Falcon, Falcon-4 (16 colours, 256, true colour) |
| TOS | real TOS images (1.04, 3.06, 4.04); EmuTOS 1.4 (development and CI only) |
| VDI | NVDI (the one that counts); TOS's own VDI (once) |
| AES | TOS; MiNT + XaAES (dialogs in windows, multitasking) |
| Edition | program; accessory |
| Boot | first boot; second boot (the accessories' measured memory) |
| Network | plain; through the Gateway; Direct (TLS.OVL on a 68020+) |

## Hub's family checks (today, per candidate of kind 3)

| Check | Machines, boots | Min | What it catches | Proposal (hub) |
|---|---|---|---|---|
| acc_all | Falcon:16: plain, NVDI, NVDI again (3 boots) | 7 | the program and four accessories breaking each other: memory, a menu, a crash | NVDI once, NVDI again once, plain once only on a drawing/start change: 2 boots, 3 on kind 3 |
| acc_all, 2 MB | ST-2:mono, TOS 1.04 (since 26 Nov 2026: no accessory on a 1 MB ST, ST-1 refused): each accessory candidate with each of the family's ST programs in front (EFTP, EMail, ClaudeST, EHypView), and each ST program candidate beside each accessory (one a run) | 1 a pair | an accessory's growth taking a program's room, or the other way (22 Nov 2026: EContact 2.13 left EFTP no room, unseen while its accessory ran alone); a pair already refused by the last releases is named, not counted | every candidate that grows the load (text+data+bss) or the accessory's first heap |
| speed, Falcon | Falcon-4:16 plain, NVDI | 4-14 | an action over its time on a stock Falcon | NVDI full run; plain once, and only the rows that differ in drawing (not repeated for a repeat) |
| speed, ST | ST:mono, ST:med | 12 | the same on an 8 MHz ST (TOS 1.04: no NVDI) | unchanged |
| speed, 256 | Falcon-4:256 (EPDF, EWeb) | 3 | 256-colour drawing | only when the change is in drawing |
| compare | 5 runs a side, speedcmp | 5 x above | host noise | replaced by one paired run when the deterministic-input work (hub task) is done |

### Decided 7 Nov 2026, on the hub's checks (second round)

1. **Add MiNT + XaAES and the TT beside the Falcon.** The apps' own rigs already test TOS and the ST and
   Falcon; the hub's family run covers what they don't: FreeMiNT + XaAES (a multitasking AES: dialogs in
   windows, iconify, drag and drop) and a TT (68030 at 32 MHz, TT RAM, mono or TT medium), next to the
   Falcon under NVDI. Proposed hub run per candidate: Falcon:16 NVDI, TT:ttmed, MiNT + XaAES on a Falcon;
   each starts the program, opens its menu, About and one dialog, moves and closes a window, quits with
   ^Q, and leaves no CRASH.LOG and no alert. No speed limits on the TT (the stock-machine rule is for the
   ST and Falcon-4); speed stays on ST:mono, ST:med and Falcon-4 under NVDI.
2. **The accessory test (`acc_all`) is a memory test** (decided 7 Nov 2026: once the apps' memory and
   speed are optimised, testing accessories only shows what fits, and that depends on the user's data).
   Proposed: not a release gate any more. Each accessory keeps its own memory rows (KB free, MEMKB) in
   its repo's rigs; `acc_all` stays in common/tests/family for a one-off question ("what fits with
   these four"), and the hub runs it only when asked. Still to be confirmed: it also caught crashes
   and menu clashes when several accessories load, which the TT and MiNT runs do not.

### Decided 7 Nov 2026, third round, and the recommended configurations

- **A monthly accessory test**: `acc_all` (the four accessories at once, on Falcon:16 under NVDI, first
  and second boot) once a month, not per candidate.
- **TT in high resolution** (1280x960, mono) to see how a large screen works with the AERA programs, and
  **true colour** testing (Falcon, 16 bits, NVDI: `Falcon:65536`, added to machines.py).

| # | Configuration (emulated) | What it is for | When |
|---|---|---|---|
| 1 | `Falcon-4:16`, NVDI | the stock Falcon (16 MHz 030, 4 MB, no FPU): speed rows and function | every candidate (kind 3) |
| 2 | **`ST-1:mono`, TOS 1.04, 1 MB** | the 8 MHz ST with 1 MB (the smallest the family runs on): speed rows, function, file-access budget, memory refused and recovered | every candidate |
| 3 | **`ST:med`, 4 MB** | ST medium (640x200, 4 colours) on the 1040 ST (4 MB): the larger activities (big pages, long documents, many messages) and speed | kind 3 only |
| 4 | **TT, 1280x960 mono, with MiNT + XaAES** (one configuration) | the TT (68030 at 32 MHz, TT RAM) on the large screen, under a multitasking AES: dialogs in windows, iconify, drag and drop, layout at 1280x960 | every candidate |
| 5 | `Falcon:65536`, NVDI | true colour (16 bits, Motorola order: EWeb's byte-swap bug lived here) | drawing candidates, and monthly |
| 6 | `Falcon:16` without NVDI | TOS's own VDI, once | once per drawing candidate |
| 7 | `acc_all` | the four accessories together | monthly |

ST mono is the 1 MB machine (decided 7 Nov): the separate 1 MB row is gone; ST medium is the 4 MB machine, for
larger activities (decided 7 Nov). **EWeb's ST edition** (`EWEBST.PRG`) has a 4 MB floor since 23 Oct (DESIGN.md): its ST
rows run on the 4 MB ST (medium in row 3, and its mono rows on `ST:mono` with 4 MB, its one exception to row 2).
EPlay has no ST edition. Every other app's mono ST rows move to `ST-1:mono`.

Removed (decided 7 Nov): the separate TT 640x480 and MiNT runs (merged into 4); "Falcon:16 NVDI, start and quit"
(the apps' own tests run on Falcons plenty); the monthly TT 1280x960 (4 has that resolution); the monthly
Falcon 256 colours (each app's own matrix must include a 256-colour run on a Falcon: EPDF has it in speed,
prepared and econv_fsel; EWeb, EMail and EPlay to confirm).

Row 4 is built (7 Nov, `common/tests/xaaes/run.py --machine tt`): a TT030 (68030 at 32 MHz, 4 MB + 16 MB TT RAM,
FPU) on its high-resolution monitor, 1280x960 mono, EmuTOS 512k, FreeMiNT 1.17 with XaAES, the same IDE disk image the
Falcon run uses (Hatari's TT takes IDE too; SCSI also works and is left aside). Shown working: ICONTEST (a
window with XaAES's closer, iconifier and full gadgets) opens at 11 s; EWeb (the 0.72 fix build) starts, draws its page
at full size under XaAES's gadgets, quits with ^Q (sent by scan code) and saves its settings, about 40 s a run. Each
app runs its existing xaaes test or a short tour with `--machine tt` (it needs its ready and quit lines through
NatFeats, as EWeb's "EWEB shown" and "EWEB quit"). There is no real TT image: EmuTOS is the TOS here.

Not covered by emulation, and tested on a real Falcon: an accelerated Falcon (50 MHz, 128 MB TT RAM), real
disks, a NetUSBee, graphics cards (1024x768 and up, true colour), and the tester's CT63 (68060 under MiNT).
For a large screen with a card, the closest the rig can come is EmuTOS's own VDI at 1024x768 and 16 bits
(not yet built).

### Decided 7 Nov 2026, fourth round: NVDI is the norm

**At least 60% of each app's Atari boots per candidate run under NVDI, every app the same** (NVDI is the norm today, and every app has the same NVDI testing policy, not only the focus apps; a maintenance app applies it at its next release). Counted over all the
boots of the app's own checks, ST boots included in the count: TOS 1.04 on an ST cannot run NVDI, so on a candidate
with a fifth of its boots on the ST, 72% of the Falcon and TT boots must. The NVDI copy goes into each of the four
focus apps' sessions (decided 7 Nov 2026, replacing "the hub runs every NVDI row"): the apps run their function rigs,
and their speed rows on the Falcon, with AERA_WITH_NVDI=1 in parallel with each other. The hub keeps the paired speed
comparison for a candidate, the TT + MiNT run and the true-colour shot. Where a rig cannot run under NVDI (FreeMiNT
with XaAES: not yet tried; the ST), it stays as it is and counts in the denominator. A run without NVDI stays once
per candidate on a Falcon (guideline 1.2). EMail's 30 boots become about 18 under NVDI, EPlay's 20 play_test cases
run under NVDI, EPDF's gui, prepared and econv rigs on Falcon:16 and Falcon:256 too, EWeb's groups already take
AERA_WITH_NVDI=1. Each app's next matrix names its share.

## Consolidated matrix (the four focus apps and the hub, 7 Nov 2026)

One row per configuration, one column per app: what runs today per candidate, and what is proposed. "-" = not run.
NVDI cannot be had in the apps' containers (EMail, EPDF, EPlay have none; EWeb's rigs take it from the hub), so
**the hub runs every NVDI row**; an app's own container runs the same rig once without NVDI. Times are each
session's figure in its container.

| Configuration | Hub | EMail | EPDF | EWeb | EPlay | Proposed |
|---|---|---|---|---|---|---|
| host: make, make test, itest/pi-test, fuzz | - | make test < 1, itest 3 | make 2, test 1, pi-test 0.5 | make 6, test 10, itest 12 | make 1, test 1, dsptest 7 | unchanged: fast, catch logic with no GEM |
| `Falcon-4:16` NVDI (the stock Falcon) | speed, 4-14 | redraw, font, speed (23 with ST) | speed (EmuTOS) | speed (4 boots with --nvdi) | speed 5 sessions (12), play_test 20 cases (5) | **hub runs it, every kind-3 candidate**; apps run it once on EmuTOS/TOS 4.04 without NVDI |
| `ST-1:mono`, TOS 1.04, 1 MB | acc_all refuses | net, badge, emailchk (3 rows) | files, big (dropped), gateway | - (4 MB exception) | - (no ST edition) | every app with an ST edition; EMail drops its duplicate ST rows |
| `ST:mono`/`ST:med`, 4 MB | speed 12 | drag, badge (dupes) | speed, gui, hold, prepared | st group on 4 MB | - | ST:med only where a colour picture or a larger activity matters |
| `Falcon:16`, TOS 4.04, no NVDI | acc_all (3 boots) | 24 rigs, ~55 | gui, prepared, econv_fsel | browse, scripts, files, net | play_test (second, 32 MHz), acc_all | the function rigs, once; EPlay's 32 MHz run weekly; acc_all monthly |
| `Falcon:256` | speed (EPDF, EWeb) | **none today** | speed, prepared, econv_fsel | 3 groups | **none today** | **every app has one run** (EMail's net_test moves here; EPlay's row 11 added), drawing candidates only |
| `Falcon:65536` NVDI (true colour) | planned | - | - | screens group | - | EWeb every drawing candidate; hub monthly for the others |
| TT:mono 1280x960 + MiNT + XaAES | row built | xaaes_test (Falcon:16, EmuTOS), help_test TT:mono | - | screens group TT:ttmed + TT:mono | XaAES rig (Falcon:16) | **one hub run per candidate on the TT**; the app supplies its ready and quit lines; app-side XaAES rigs on dialog or window changes only |
| other apps' releases (EContact, ECal, EHypView) | - | people, invite, econtact, help (4 rows) | - | - | - | run the cross-app row only when the code that talks to it changes |
| `acc_all` (four accessories) | per candidate | - | - | - | row 8 | **monthly** (decided 7 Nov), not a gate |

Per candidate today and proposed: EMail ~100 min (77 rigs, 23 speed) to ~60; EPDF ~85 min without big.py and EDOS (65
of the 150 minutes were those two); EWeb ~125 min to ~115; EPlay ~45 min to ~25 on a draw-class change, ~12 on a
DSP-only change; the hub ~35 min of speed and ~7 of the monthly accessory test. Boots total about 140 today, about 80
proposed.

Decisions the hub took on the apps' proposals (all within the team's remit; the owner sees them here):
- **Accepted:** EPlay row 5 weekly, row 7 only when flagged, row 8 monthly (wavvol stays its own case, 7 Nov: merging it into wav needs a key pressed at a moment the rig cannot pin down, a flaky check to save about 15 s); EMail's emailchk on
  ST-1 only (Falcon monthly), one Falcon:256 run, the ST duplicates dropped, disk_test's mailbox trimmed when next
  touched, rig 5/8/9/10/11/12/13 merged into one boot when next touched; EWeb's cuts (dialogs weekly on EmuTOS, scripts
  as one boot, deep ST weekly, hatarinet TT weekly).
- **Not accepted as put:** EMail's "base speed runs from the last release's saved numbers". Runs on different days or
  machines differ by more than the rows' limits (EPlay's unpaired comparisons flagged host noise), and the 1.2 rule
  is paired runs in one session. Counter-proposal, cheaper still: one paired pair (base and candidate, interleaved);
  a second and third pair only for a row the first pair flags. That is 2 runs in the normal case, not 10.
- **For the hub to do:** the NVDI runs of every app (above), the TT + MiNT run, a Falcon:65536 shot for each drawing
  candidate; none exceeds what the hub runs today.

## App's own checks (each session's own figures)

Each session sends: every script or command it runs before it asks the hub (make, test, itest, each
Hatari rig), with machines/screens, NVDI or not, TOS, boots, minutes, and what it catches that no other
row catches. The hub merges, removes duplicates and sends back the table for the owner.

### EPDF (its own checks, all on EmuTOS 1.4: that container has no TOS images or NVDI; minutes in that container)

| Row | Machine, screen | Boots | Min | Catches that no other row does |
|---|---|---|---|---|
| make | host and m68k builds | - | 2 | warnings, link, no-FPU check, odd-access check |
| make test | host | - | 1 | layout, store, view, INF, search, CCITT, object table, glyphwise, convtext |
| make pi-test | host + pdfgate.py | - | 0.5 | the Gateway exchange byte for byte, stop, refusal, a log naming no file |
| speed.py | ST:mono, ST:med, Falcon-4:16, Falcon-4:256 | 4 | 8 each | the guidelines' times, the About box, held keys |
| gui.py | ST:mono, Falcon:16 | 2 | 3 each | menus, dialogs, keys, Find, Copy, context menu |
| hold.py | ST:mono | 1 | 2 | a held key against a whole redraw |
| prepared.py | ST:mono, Falcon:16, Falcon:256 (+EDOS) | 3 (4) | 3 each | converted PDFs in mono / 16 / 256 |
| files.py | ST-1 | 1 | 4 | GEMDOS opens against the 6.5 budget |
| big.py | ST-1 | 1 | 40 | **dropped (decided 7 Nov): performance is judged from simpler files that cost far less time.** What it alone covered, memory refused and recovered on 1 MB, is to be covered by a mid-size file on ST-1 with a tight memory limit |
| econv.py | Falcon-4:16 (+EDOS, +ST:mono) | 1 (+1, +1) | 3 (EDOS 25) | EConvert's conversion, Stop; ST Gateway-only start |
| econv_speed.py | Falcon-4:16 | 1 | 4 | EConvert's times |
| econv_fsel.py | Falcon:16, Falcon:256 | 2 | 2 each | the file selector by the mouse |
| gateway.py | ST:mono (+Falcon-4:16) | 4 (+2) | 8 | Gateway mode through FAKESTNG to the real pdfgate |

About 30 boots and 2.5 hours for a full run, 65 minutes of it big.py and EDOS econv. EPDF's proposed cuts (hub to
judge): big.py and the EDOS conversion weekly or on a reader/converter memory change; gui.py on Falcon:16, prepared on
Falcon:256 and econv_fsel on Falcon:256 only on a class-3 or palette change; gateway.py on Falcon-4:16 only when
EConvert's 68030 path or EPDF's drawing changes; its Falcon-4 speed rows on EmuTOS dropped if the hub always runs
Falcon-4 with NVDI (ST:mono stays as the quick gate). No row boots the same test twice.

Decided 7 Nov 2026: no heavy file in any app's test for performance; simpler files give the same answer for a fraction of the time. EPDF's big.py (40 min) and every EDOS_01.PDF row (the conversion 25 min, prepared on the converted copy) go: decided 7 Nov, removed altogether; performance comes from generated books (pdfgen's book(n)) and the corpus. The hub's runs never used them.

### EWeb (its own checks; real TOS on every Falcon and TT boot, TOS 1.04 on the ST; no NVDI in its container, every rig takes AERA_WITH_NVDI=1 and the hub runs them so)

| Row | Machine and screen | Boots | Min | What only it catches |
|---|---|---|---|---|
| make, make test, make itest | host (ASan, UBSan; local servers + webgate) | 0 | ~6, ~10, ~12 | warnings, FPU/68020 instructions, 43 layout pages, CSS/forms/cookies/cache, Hebrew, svg, fuzz seeds, 157 end-to-end checks |
| hatarigui, 13 groups | browse Falcon:16; scripts Falcon:16 (4 boots); **screens: Falcon:256, Falcon:16 true colour, TT:ttmed, TT:mono, Falcon:256 palette**; st (ST:mono, ST:med); gateway; falcon (256); falcon4; deep; refresh; details; wide; boxes; dialogs (5 boots) | ~29 | 56 | the GEM side in every mode |
| hatarifiles | Falcon:16 | ~8 | ~10 | opens and lookups against 6.5's budget |
| hatarinet | Falcon:16 and TT | ~4 | ~8 | EWGET, TLS.OVL, DSP crypto, Gateway path |
| hatarispeed | Falcon-4:16, ST:mono (4 boots with --nvdi) | 2-4 | ~15 | AESGAP stretches |
| appdir.py, h5test, hebtest68k, bc68k, csscmp, urltest, fuzz | Falcon:16 / host / QEMU | 0-1 | 2-5 each | start by another program; parser, bytecode, CSS and URL parity |

EWeb already runs TT:mono (1280x960) and Falcon true colour in its screens group, and Falcon:256 in three groups, on
every drawing candidate. Its proposed cuts (about 5 boots, 10 minutes a candidate): dialogs on EmuTOS weekly; details on
ST:mono dropped at 1.0; scripts "all" and "none" as one boot; deep's ST run weekly after 1.0; hatarinet's TT run weekly.
It would keep speed at the stock 16 colours.

### EMail (its own checks: the 2.0 candidate round of 7 Nov; real TOS 1.04 and 4.04, TT on EmuTOS 1.4, no NVDI in its container, so every row is without NVDI; network "serial" = FAKESTNG over the serial bridge to Dovecot and a test SMTP)

| # | Rig | Machine:screen | TOS | PRG/ACC | Boots | Min | Repeat of |
|---|---|---|---|---|---|---|---|
| 1, 2 | net_test | Falcon:16; ST-1:mono | 4.04; 1.04 | PRG | 1 each | 2.0 each | 2 repeats 1 (68000 path) |
| 3 | stop_test | Falcon:16 | 4.04 | PRG | 1 | 0.7 | - |
| 4 | disk_test (opens budget, GEMDOS trace) | Falcon:16 | 4.04 | PRG | 1 | 5.5 | - |
| 5, 8-13 | select, esc, field, find, rename, scroll, tip | Falcon:16 | 4.04 | PRG | 1 each | 1.3-2.5 each (~13) | each mirrors the inbox, ~40 s |
| 6, 7 | drag_test | Falcon:16; ST:mono | 4.04; 1.04 | PRG | 1 each | 1.1 each | 7 repeats 6 |
| 14 | startoffline_test | Falcon:16 | 4.04 | PRG | 2 | 4.2 | - |
| 15 | redraw_test | Falcon-4:16 | 4.04 | PRG | 1 | 2.2 | NVDI-capable |
| 16 | tlsovl_test (present, missing; ST) | Falcon:16 x2, ST:mono | 4.04/1.04 | PRG | 3 | 2.1 | - |
| 17 | falcon_test (TLS direct) | Falcon:16 | 4.04 | PRG | 1 | 2.2 | - |
| 18-21 | people, people_file (EContact ACC), invite (ECal), econtact_test | Falcon:16 | 4.04 | PRG+ACC | 1 each | 1.9, 2.6, 2.5, 3.7 | 19, 21 partly repeat 18 |
| 22 | help_test (EHypView release) | Falcon:16, TT:mono | 4.04/EmuTOS | PRG | 2 | 1.4 | - |
| 23, 24 | badge_test | Falcon:16; ST-1:mono | 4.04; 1.04 | PRG | 1 each | 1.2 each | 24 repeats 23 |
| 25 | translate_test (Translate off, then on, against translategate :8480) | Falcon:16 | 4.04 | PRG (trace build) | 2 | 3.1 | - |
| 26-28 | emailchk_test; EMAILCHK "KB free before" | Falcon:16; ST-1:mono | 4.04/1.04 | ACC (+PRG) | 1 each | 7.0, 7.1, 7.1 | 27, 28 repeat 26's boot shape |
| 29 | xaaes_test: first, account, bgemng | Falcon:16 | EmuTOS + XaAES | PRG | 3 | 1.8 | - |
| 30 | speed.py + speedcmp, base and candidate x5 each | ST:mono, Falcon-4:16 | 1.04/4.04 | PRG | 20 | 23 | the 5-fold repeats; base = last release |

About 77 minutes of rigs and 23 of speed (~100). A GEM-free change needs only make test (<1 min) and make itest (Dovecot,
128 checks, plus TLS=1 and FALCON=1 on connection changes, ~3 min). Proposed cuts (EMail): net_test to Falcon:256 (cost
0); NVDI rows 15 and 30 and font_test the hub's; emailchk on ST-1 only (-14 min); speed base from the last release's
numbers (-11; not accepted as put, see the consolidated matrix); rigs 5, 8-13 in one boot (-7, next rig round); drop
drag_test on ST:mono and the ST:med badge run (-6); trim disk_test's mailbox; run people_file only when people code
changes. After: ~60 minutes.

### EPlay (its own checks, as run for 0.28; every Atari row on EmuTOS 1.4, its container has neither real TOS nor NVDI, so the NVDI run of row 4 is the hub's; minutes in that 2-core container)

| # | Row | Machine and screen | Boots | Min | What only it catches |
|---|---|---|---|---|---|
| 1 | `make` (-Werror on EPlay's own code) | host | 0 | 1 | build breaks, warnings, the a56 listing |
| 2 | `make test` | host, ASan | 0 | 1 | WAV/AIFF/MP3 parsing, tags, INF, M3U, order, dirlist, probe lengths |
| 3a | `make dsptest`: the decoder bit for bit | host, Hatari's DSP core | 0 | ~4 | any arithmetic change in dsp/mp3.a56 against the C model |
| 3b | dsptest's stream harness, 10 runs | host | 0 | ~2 | host interrupt, ring, HF2, packet breaks |
| 3c | the harness at SIMLAT 300, SIMLOAD 103 | host | 0 | ~1 | a stock Falcon's timing: late granules at 49,170 Hz |
| 4 | play_test, 20 cases (10 sound, 10 GEM) | Falcon-4:16 | 20 | ~5 | sound recorded and checked; the GEM cases |
| 5 | play_test, the same 20 | Falcon:16 (32 MHz, as an accelerated Falcon) | 20 | ~5 | a 68030 faster than the DSP |
| 6 | speed.py, 5 sessions, base and candidate | Falcon-4:16 | 10 | ~12 | AESGAP rows against the release before |
| 7 | speed medians of 3, rows speedcmp flags only | Falcon-4:16 | 4 a row | ~3 a pair | a real step against noise |
| 8 | acc_all --prg EPlay | Falcon:16 | 1 | ~2 | EPlay with the four accessories loaded |
| 9 | the XaAES rig | Falcon:16, FreeMiNT + XaAES | 1 | ~4 | MiNT and windowed dialogs |
| 10 | `make help` (hcp) | host | 0 | <1 | the guide compiles, every link has a page |
| 11 | speed's list session + shots of the player window, the cover on the DSP path, the list | Falcon:256 | 1 | ~3 | pens 16-22 and the cover's dither in 256 colours (class 3 only; from now on) |

Rows 6, 7, 4's ten GEM cases, 9 and 11 only for a change that draws, starts or loops over data (kind 3); a DSP-only
change like 0.28 needs rows 1-3 and the ten sound cases of 4. Proposed cuts (EPlay): row 5 weekly (the 32 MHz machine
has caught nothing Falcon-4 missed in 0.20-0.28; -20 boots); (wavvol folded into wav, withdrawn by EPlay the same day: it stays a case of its own, 20 cases); row 8 dropped as a gate
(monthly with the hub's accessory test); row 7 only when flagged; row 3b to 6 runs (host time only); row 9 monthly once
the hub's MiNT+XaAES 1280x960 row exists, unless dialogs or windows change. EPlay's row 4 under NVDI is the hub's run.
