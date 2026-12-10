# Hub: where things stand (10 Dec 2026, before the credit pause)

## Released today
ECal 2.66, EHypView 2.16, EUpdate 2.22, EMail 2.43, EWeb 1.41, EVideo 0.10, AERA-Gateway 1.90.

## In common today
13f5694c repo.c Library calls (EPDF); c0708972 tcyuv8 cube of 6 (EVideo);
listview.c (EPDF); 713ed068 PIC.OVL 1.6 (-mtune=68020-60, 68060-safe).
Every app with PIC.OVL takes 1.6 with its next release.

## Candidates still to come (family check + go each)
- EContact 2.22: fixing three slower rows (decided 10 Dec: fix, not accept); sync PIC.OVL 1.6.
- EPlay 1.75: gate restarted on 0f46f3e9c (the DSP-stall race fixed); pictures ride it.
- EFTP 2.23: showcase retake with real-Falcon speeds (decided 10 Dec), then candidate.
- EPDF: Library window (#27, #33) + epdfpic.ovl and epdfui.ovl for ST-1, then the gate.
- EBackup 0.6: waits for the 0.5 EBACKUP.LOG and ALLOCMEM.
- EMail 2.44: picture viewer, EMAILPIC.OVL, ui/picview.c for common.

## Waiting on the owner
- EChat: push its tree to whomper/EChat (created 10 Dec), in its own session.
- ClaudeST: delete bridge-files and shots; EBackup: delete corpus-wip (and shots) - in their sessions.
- AERA-Gateway: the CLAUDE.md package line and push rule, in its session; disk mount path ("not now").
- Telegram api_id (not this week); EFTP_XL test disk run.

## The hub's own
- EChat patches 0001 (tlscrypto) and 0002 (DSP modexp for any exponent): review, land, TLS.OVL 1.26.
- ST:mono quick double click in a dialog (EMail ui_test; 2.42 too): click.c's press_double vs TOS 1.04.
- #12 press latch, #39 FAKESTNG, #40 aboutbox bold, #46 TLS.OVL 1.25 notice.
- Section 8: tick 1.5/1.6/1.7 rows as apps report; EUpdate W24/C11/C12.
- yaary.music: the line for EPDF, EFTP, EWeb, EPlay, EVideo, EBackup still to go live.
