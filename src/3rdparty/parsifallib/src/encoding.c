/*===========================================================================
  encoding.c
    This module contains encoding "plug-ins" for BufferedIStream
    see parsifal.h for copyright info
  NOTES
    A plug-in gets the *cBytes bytes the reader has just read at bufp.
    It returns 0 when the bytes can stay in r->buf as they are, the number
    of converted bytes it has written to r->ubuf, or a BIS_ERR_* code.
===========================================================================*/

#include <stdlib.h>
#include <string.h>
#include "parsifal.h"
#include "xmldef.h"
#include "../../../Slayer/Standard/StdMalloc.h"

#define RDATA ((LPBISREADERDATA)r->userdata)

/* makes room for n more bytes in r->ubuf */
#define UBUF_RESERVE(n) \
if (len + (n) > RDATA->ubufsize) { \
	RDATA->ubufsize += BIS_CHAR_MAX; \
	r->ubuf = (BYTE*)StdRealloc(r->ubuf, RDATA->ubufsize); \
	dst = r->ubuf + len; \
	r->ubuf = r->ubuf; \
	if (!r->ubuf) return BIS_ERR_MEMALLOC; \
}

int Latin1ToUtf8(LPBUFFEREDISTREAM r, BYTE *bufp, int *cBytes) // FUNCTION: SHH 0x10cc15f0
{
	BYTE *dst;
	int i;
	int len = 0;
	int converted = 0;

	if (RDATA->ubufsize < *cBytes || RDATA->ubufsize - *cBytes > 256) {
		RDATA->ubufsize = COUNTBUFSIZE(*cBytes, BIS_CHAR_MAX);
		r->ubuf = (BYTE*)StdRealloc(r->ubuf, RDATA->ubufsize);
		if (!r->ubuf) return BIS_ERR_MEMALLOC;
	}

	dst = r->ubuf;
	for (i = 0; i < *cBytes; bufp++, i++) {
		if (*bufp & 0x80) { /* > 127 */
			if (!converted) converted = 1;
			UBUF_RESERVE(2);
			*dst++ = ((*bufp >> 6) | 0xc0);
			*dst++ = ((*bufp & 0x3f) | 0x80);
			len += 2;
		}
		else {
			if (ISMAPCH(illByte, *bufp)) {
				r->usererr = ERR_XMLP_ILLEGAL_CHAR;
				RDATA->parser->ErrorCode = (int)*bufp;
				return BIS_ERR_USER;
			}
			UBUF_RESERVE(1);
			*dst++ = *bufp;
			len++;
		}
	}
	return (converted) ? len : 0;
}

int Utf8Validator(LPBUFFEREDISTREAM r, BYTE *bufp, int *cBytes) // FUNCTION: SHH 0x10cc18b0
{
	int NewBufSize;
	int i;

	i = NewBufSize = 0;
	while (i < *cBytes) {
		int min, more, k, c;
		if (!(*bufp & 0x80)) { /* < 128 */
			if (ISMAPCH(illByte, *bufp)) {
				r->usererr = ERR_XMLP_ILLEGAL_CHAR;
				RDATA->parser->ErrorCode = (int)*bufp;
				return BIS_ERR_USER;
			}
			bufp++;
			i++;
			continue;
		}
		c = *bufp;
		if (c < 0xc0 || c >= 0xfe) return BIS_ERR_ENCODING;

		if (c <= 0xdf) {
			c &= 0x1f;
			more = 1;
			min = 0x80;
		}
		else if (c <= 0xef) {
			c &= 0x0f;
			more = 2;
			min = 0x800;
		}
		else if (c <= 0xf7) {
			c &= 0x07;
			more = 3;
			min = 0x10000;
		}
		else if (c <= 0xfb) {
			c &= 0x03;
			more = 4;
			min = 0x200000;
		}
		else {
			c &= 0x01;
			more = 5;
			min = 0x4000000;
		}

		if (i + more + 1 > *cBytes) {
			/* the sequence continues past the bytes read: read the rest */
			int need = i + more - *cBytes + 1;
			BISFIXBUF(r->bytesavail + *cBytes + need);
			r->eof = r->inputsrc(r->buf + r->bytesavail + *cBytes, need,
				&NewBufSize, r->inputData);
			if (NewBufSize != need) return BIS_ERR_ENCODING;
			bufp = r->buf + r->bytesavail + i;
			*cBytes += NewBufSize;
			NewBufSize = 1;
		}

		bufp++;
		i++;
		for (k = 0; k < more; k++) {
			if ((*bufp & 0xc0) != 0x80) return BIS_ERR_ENCODING;
			c = (c << 6) + (*bufp & 0x3f);
			bufp++;
			i++;
		}

		if (c < min) return BIS_ERR_ENCODING;
		if (more == 2 && ((c > 0xd7ff && c < 0xe000) || c == 0xfffe || c == 0xffff)) {
			r->usererr = ERR_XMLP_ILLEGAL_CHAR;
			RDATA->parser->ErrorCode = c;
			return BIS_ERR_USER;
		}
		/* a sequence completed by an extra read ends the buffer */
		if (NewBufSize) return 0;
	}
	return 0;
}
