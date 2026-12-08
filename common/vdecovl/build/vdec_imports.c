/* SPDX-License-Identifier: GPL-2.0-or-later
 * Copyright (C) 2026 AERA | Erez Yaary */
/* Made by common/tools/mkovl.py: what vdec060.ovl and vdecfb.ovl and vdec040.ovl takes from the program, in its order. */

extern char abs[];
extern char atoi[];
extern char free[];
extern char malloc[];
extern char memchr[];
extern char memcmp[];
extern char memcpy[];
extern char memmove[];
extern char memset[];
extern char qsort[];
extern char realloc[];
extern char snprintf[];
extern char strchr[];
extern char strcmp[];
extern char strcpy[];
extern char strcspn[];
extern char strlen[];
extern char strncmp[];
extern char strrchr[];
extern char strspn[];
extern char strstr[];
extern char strtol[];
extern char strtoul[];
extern char vsnprintf[];

const void *const vdec_imports[] = {
	abs,
	atoi,
	free,
	malloc,
	memchr,
	memcmp,
	memcpy,
	memmove,
	memset,
	qsort,
	realloc,
	snprintf,
	strchr,
	strcmp,
	strcpy,
	strcspn,
	strlen,
	strncmp,
	strrchr,
	strspn,
	strstr,
	strtol,
	strtoul,
	vsnprintf,
};
const unsigned long vdec_imports_n = 24, vdec_imports_crc = 0x96a62478UL;
