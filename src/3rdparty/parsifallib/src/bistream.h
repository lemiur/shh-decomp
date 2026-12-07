/*===========================================================================
  bistream.h
    see parsifal.h for copyright info
===========================================================================*/
#ifndef BISTREAM__H
#define BISTREAM__H

#include <stddef.h>
#include <limits.h>
#ifdef ICONV_SUPPORT
#include "iconv.h"
#endif

#ifndef BYTE
 #define BYTE unsigned char
#endif

#ifndef COUNTBUFSIZE
#define COUNTBUFSIZE(cBytes, blocksize) \
((!(cBytes)) ? (blocksize) : (!( (cBytes) % (blocksize) ) ? (int)(cBytes) : (int)( (((cBytes) / (blocksize)) + 1) * (blocksize) )) )
#endif

/* grows r->buf for size bytes; the caller declares int NewBufSize */
#define BISFIXBUF(size) \
if (r->buf == (BYTE*)NULL) { \
    r->bytesavail = 0; \
    if ((r->buf = (BYTE*)StdMalloc(r->blocksize)) == NULL) \
		return BIS_ERR_MEMALLOC; \
    r->bufsize = r->blocksize; \
} \
else if ((NewBufSize = COUNTBUFSIZE((size), r->blocksize))!= r->bufsize) { \
    if (NewBufSize > r->maxbufsize) return BIS_ERR_MAXBUF; \
    if ((r->buf = (BYTE*)StdRealloc(r->buf, NewBufSize)) == NULL) { \
        r->bytesavail = 0; \
        return BIS_ERR_MEMALLOC; \
    } \
    r->bufsize = NewBufSize; \
}

#define BIS_DEFAULT_MAXBUFSIZE INT_MAX
#define BIS_DEFAULT_BLOCKSIZE 512
#define BIS_CHAR_MAX 16

enum BIS_ERRORS {	BIS_ERR_MEMALLOC = -40,			
					BIS_ERR_MAXBUF, 
					BIS_ERR_INVALIDARG,
					BIS_ERR_ENCODING,
					BIS_ERR_USER,
					BIS_BREAKCHAR = -2 };

typedef int (*LPFNINPUTSRC)(BYTE *buf, int cBytes, int *cBytesActual, void *inputData);

typedef struct tagBUFFEREDISTREAM 
{
	BYTE *buf;
	BYTE *ubuf;
	int bufsize;
	int maxbufsize;
	int blocksize;
	int bytesavail;
	int pos;
	int eof;
	int err;
	int usererr;
	void *userdata;
	void *inputData;
	LPFNINPUTSRC inputsrc;
	int (*encode) (struct tagBUFFEREDISTREAM *r, BYTE *bufp, int *cBytes);
} BUFFEREDISTREAM, *LPBUFFEREDISTREAM;




typedef int (*LPFNENCODE) (LPBUFFEREDISTREAM r, BYTE *bufp, int *cBytes);

#ifdef __cplusplus
   extern "C" {
#endif

int BufferedIStream_EncodeBuffer(LPBUFFEREDISTREAM r, int offset);

int BufferedIStream_Peek(LPBUFFEREDISTREAM r, 
						const BYTE *tok, 
						int len, 
						int offset);

int BufferedIStream_ResetBuf(LPBUFFEREDISTREAM r, 
						 int numBytes);

LPBUFFEREDISTREAM BufferedIStream_Init(LPBUFFEREDISTREAM r, 
						int blocksize);

int BufferedIStream_AppendBytes(LPBUFFEREDISTREAM r, 
						 const BYTE *bytes, 
						 int len);

void BufferedIStream_Free(LPBUFFEREDISTREAM r);

#ifdef __cplusplus
   }
#endif /* __cplusplus */
#endif /* BISTREAM__H */



