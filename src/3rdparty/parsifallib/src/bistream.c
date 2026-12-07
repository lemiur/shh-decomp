/*===========================================================================
  bistream.c
    This module contains BufferedIStream (buffered inputstream reader)
    see parsifal.h for copyright info
===========================================================================*/

#include <stdlib.h>
#include <string.h>
#include "bistream.h"
#include "xmlcfg.h"
#include "../../../Slayer/Standard/StdMalloc.h"

#ifdef _MSC_VER
#pragma intrinsic(memcmp, memcpy, memset, strcmp, strlen)
#endif

/* BIS_MEMNEQ macro gives us about 20% performance increase!
   tests memory buffer for non-equality */
#define BIS_MEMNEQ(b1,b2,l) \
( ((l)==1) ? (*(b1)!=*(b2)) : (memcmp((b1),(b2),(l))) )

/* encodes cBytesActual bytes at r->buf+offset in place; an encoder that
   produces more bytes than it was given returns them in r->ubuf */
#define HANDLE_ENCODE(offset) \
if ((l = r->encode(r, r->buf+(offset), &cBytesActual)) == 0) \
    r->bytesavail += cBytesActual; \
else { \
    if (l < 0 || !r->ubuf) return (r->err=l); \
    if (l > cBytesActual) { \
        BISFIXBUF(r->bytesavail+l); \
    } \
    memcpy(r->buf+(offset), r->ubuf, l); \
    r->bytesavail += l; \
}

/*===========================================================================
  FUNCTION
    BufferedIStream_EncodeBuffer
  DESC
    Encodes current reader buffer starting at offset
  PARAMS
    r           this
    offset      first byte to encode
  NOTES
    _Peek handles buffer encoding (if LPFNENCODE is specified)
    so this isn't used very often but can be used for "late encoding"
    i.e. you read data without encoding it and then encode only
    some of it.
===========================================================================*/
int BufferedIStream_EncodeBuffer(LPBUFFEREDISTREAM r, int offset) // FUNCTION: SHH 0x10f6c840
{
	int NewBufSize, cBytesActual, l;
	if (r->encode && offset <= r->bytesavail && offset >= 0) {
		if ((cBytesActual = r->bytesavail - offset)) {
			r->bytesavail -= cBytesActual;
			HANDLE_ENCODE(offset);
		}
		return 0; /* success */
	}
	return BIS_ERR_ENCODING;
}

/*===========================================================================
  FUNCTION
    BufferedIStream_Peek
  DESC
    Peeks current buffer position
  PARAMS
    r           this
    tok         token to search (or NULL if you want to ensure len bytes)
    len         length of token
    offset      bytes to skip at current posision
 RETURNS
    0           token found or len bytes ensured
    -1          token not found
    < -1        some error (see BISTREAM.H)
===========================================================================*/
int BufferedIStream_Peek(LPBUFFEREDISTREAM r,  // FUNCTION: SHH 0x10f6ca30
						 const BYTE *tok,
						 int len,
						 int offset)
{
	int pos;

	if (r->pos < 0) return r->pos;
	if ((pos = r->pos + offset) < 0)
		return (r->err=BIS_ERR_INVALIDARG);

	if (r->buf == NULL || (pos + len) > r->bytesavail) {
		int NewBufSize, cBytesActual, l;
		BISFIXBUF(pos + len);
		r->eof = r->inputsrc(r->buf+r->bytesavail, r->bufsize-r->bytesavail,
			&cBytesActual, r->inputData);
		if (cBytesActual) {
			if (r->encode) {
				HANDLE_ENCODE(r->bytesavail);
			}
			else r->bytesavail += cBytesActual;
		}
		if ((pos + len) > r->bytesavail) return -1;
	}
	return ((tok) ? (BIS_MEMNEQ(r->buf + pos, tok, len) ? -1 : 0) : 0);
}

int BufferedIStream_AppendBytes(LPBUFFEREDISTREAM r, const BYTE *bytes, int len)
{
	if (r->bytesavail + len > r->bufsize) {
		int NewBufSize;
		BISFIXBUF(r->bytesavail + len);
	}
	if (r->bytesavail && r->pos<r->bytesavail)
		memmove(r->buf+r->pos+len, r->buf+r->pos, r->bytesavail-r->pos);
	memcpy(r->buf+r->pos, bytes, len);
	r->bytesavail+=len;
	return 0;
}

/*===========================================================================
  FUNCTION
    BufferedIStream_ResetBuf
  DESC
    Resets BufferedIStream buffer
  PARAMS
    r           this
    numBytes    bytes to skip from start of buffer (usually r->pos)
  RETURNS
    TRUE        SUCCESS
    0           FAILURE
  NOTES
    _ResetBuf resets the position to 0 and ALWAYS
    skip bytes from the start of reader buffer.
===========================================================================*/
int BufferedIStream_ResetBuf(LPBUFFEREDISTREAM r,  // FUNCTION: SHH 0x10f6ced0
						 int numBytes)
{
	int NewBufSize;
	if (!numBytes) return 0;
	if (numBytes > r->bytesavail) return BIS_ERR_INVALIDARG;
	r->pos = 0;
	r->bytesavail -= numBytes;
	memmove(r->buf, r->buf+numBytes, r->bytesavail);
	BISFIXBUF(r->bytesavail);
	return 0;
}

LPBUFFEREDISTREAM BufferedIStream_Init(LPBUFFEREDISTREAM r, int blocksize) // FUNCTION: SHH 0x10f6d030
{
	r->buf = r->ubuf = (BYTE*)NULL;
	r->bufsize = r->bytesavail = r->pos = r->eof = 0;
	r->err = r->usererr = 0;
	r->inputData = NULL;
		/* note that we don't initialize userdata */
	r->inputsrc = (LPFNINPUTSRC)NULL;
	r->encode = (LPFNENCODE)NULL;
	r->blocksize = blocksize;
	r->maxbufsize = BIS_DEFAULT_MAXBUFSIZE;
	return r;
}

void BufferedIStream_Free(LPBUFFEREDISTREAM r) // FUNCTION: SHH 0x10f6d0c0
{
	if (r->buf != (BYTE*)NULL) {
		StdFree(r->buf);
		r->buf = (BYTE*)NULL;
	}
	if (r->ubuf != (BYTE*)NULL) {
		StdFree(r->ubuf);
		r->ubuf = (BYTE*)NULL;
	}
}
