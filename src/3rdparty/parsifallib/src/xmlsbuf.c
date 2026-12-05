/*===========================================================================
  xmlsbuf.c
    This module contains simple StringBuffer for Parsifal XML Parser
    see parsifal.h for copyright info

  USAGE
    _Init buffer and _Append strings to it. when you're done, call:
    XMLCH *mystr = XMLStringbuf_ToString(&sb);
    All functions return sbuf->str or NULL on failure (except _SetLength
    which returns 0 on failure).

    The studio's buffer starts in its own storage[] and moves to the heap
    once it outgrows it (this replaces 0.9.0's XMLPool option).
===========================================================================*/

#include <stdlib.h>
#include <string.h>
#include "xmlsbuf.h"
#include "xmlcfg.h"
#include "../../../Slayer/Standard/StdMalloc.h"

#define GROWSBUF(l) \
if (sbuf->useStatic) { \
  if ((sbuf->len + (l)) > XMLSTRINGBUF_STATICSIZE) { \
    sbuf->useStatic = 0; \
    sbuf->capacity = COUNTBUFSIZE((sbuf->len + (l)), sbuf->blocksize); \
    sbuf->str = (XMLCH*)StdMalloc(sbuf->capacity * sizeof(XMLCH)); \
    if (!sbuf->str) return ((XMLCH*)NULL); \
    memcpy(sbuf->str, sbuf->storage, sbuf->len); \
  } \
} \
else if ((sbuf->len + (l)) > sbuf->capacity) { \
  sbuf->capacity = COUNTBUFSIZE((sbuf->len + (l)), sbuf->blocksize); \
  sbuf->str = (XMLCH*)StdRealloc(sbuf->str, sbuf->capacity * sizeof(XMLCH)); \
  if (!sbuf->str) return ((XMLCH*)NULL); \
}

XMLCH XMLAPI *XMLStringbuf_Append(LPXMLSTRINGBUF sbuf, XMLCH *str, int len) // FUNCTION: SHH 0x10cc7af0
{
	XMLCH *dest;
	GROWSBUF(len);
	dest = sbuf->str + sbuf->len;
	sbuf->len += len;
	while (len--)
		*dest++ = *str++;
	return (sbuf->str);
}

XMLCH XMLAPI *XMLStringbuf_AppendCh(LPXMLSTRINGBUF sbuf, XMLCH c) // FUNCTION: SHH 0x10cc7cc0
{
	GROWSBUF(1);
	sbuf->str[sbuf->len] = c;
	sbuf->len++;
	return (sbuf->str);
}

XMLCH XMLAPI *XMLStringbuf_Init(LPXMLSTRINGBUF sbuf, int blockSize, int initSize) // FUNCTION: SHH 0x10cc7e70
{
	sbuf->len = 0;
	sbuf->blocksize = blockSize;
	if (initSize > XMLSTRINGBUF_STATICSIZE) {
		sbuf->useStatic = 0;
		sbuf->capacity = initSize;
		sbuf->str = (XMLCH*)StdMalloc(sbuf->capacity * sizeof(XMLCH));
		return sbuf->str;
	}
	else {
		sbuf->capacity = 0;
		sbuf->useStatic = 1;
		sbuf->str = sbuf->storage;
		return sbuf->str;
	}
}

void XMLAPI XMLStringbuf_Free(LPXMLSTRINGBUF sbuf) // FUNCTION: SHH 0x10cc7ef0
{
	sbuf->len = sbuf->capacity = 0;
	if (!sbuf->useStatic) {
		if (sbuf->str) StdFree(sbuf->str);
		sbuf->str = (XMLCH*)NULL;
	}
}

/* SetLength can be used to truncate buffer to certain length or to
   initialize buffer to be reused (setting length to 0).
  _SetLength adjusts stringbuffer capacity unlike setting sbuf.len member directly.
  note: SetLength returns TRUE on success, FALSE on failure (mem alloc problem) */
int XMLAPI XMLStringbuf_SetLength(LPXMLSTRINGBUF sbuf, int len) // FUNCTION: SHH 0x10cc7f40
{
	if (sbuf->useStatic) {
		if (len > XMLSTRINGBUF_STATICSIZE) return 0;
		sbuf->len = len;
	}
	else if (sbuf->str && len != sbuf->len) {
		sbuf->len = len;
		len = (len) ? (COUNTBUFSIZE(len, sbuf->blocksize)) : sbuf->blocksize;
		if (len != sbuf->capacity) {
			sbuf->capacity = len;
			sbuf->str = (XMLCH*)StdRealloc(sbuf->str, sbuf->capacity * sizeof(XMLCH));
			return ((sbuf->str) ? -1 : 0);
		}
	}
	return -1;
}

XMLCH XMLAPI *XMLStringbuf_ToString(LPXMLSTRINGBUF sbuf) // FUNCTION: SHH 0x10cc8040
{
	GROWSBUF(1);
	if (sbuf->str[sbuf->len]) sbuf->str[sbuf->len] = '\0';
	return (sbuf->str);
}
