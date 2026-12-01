/* SPDX-License-Identifier: GPL-2.0-or-later
 * Copyright (C) 2026 AERA | Erez Yaary */
/* stubs.c - the platform for test_ftp.c: nothing here reaches a file or the
   network (the parsers and lists don't), so each call says it failed */
#include <stdlib.h>
#include "plat.h"

void (*pf_idle)(void);
int  pf_open(const char *path, int mode) { return -1; }
long pf_write(int h, const void *buf, long n) { return -1; }
long pf_read(int h, void *buf, long n) { return -1; }
void pf_close(int h) { }
long pf_size(const char *path) { return -1; }
int  pf_remove(const char *path) { return -1; }
int  pf_rename(const char *from, const char *to) { return -1; }
long pf_seek(int h, long off) { return -1; }
void pf_now(PFTIME *t) { t->year = 2026; t->mon = 12; t->day = 1; t->hour = t->min = t->sec = 0; }
unsigned long pf_ms(void) { return 0; }
int  net_open(const char *host, unsigned short port, char *err, int errlen) { return -1; }
long net_write(int h, const void *buf, long n) { return -1; }
long net_read(int h, void *buf, long max) { return -1; }
void net_close(int h) { }
void net_close_wait(int h, int seconds) { }
void *pf_bigbuf(long want, long *got, int *tt) { return 0; }
void pf_bigfree(void *p) { }
int  pf_settime_h(int h, const PFTIME *t) { return -1; }
