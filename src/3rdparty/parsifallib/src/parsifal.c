/*===========================================================================
  parsifal.c
    This module contains the main XML parser logic
    see parsifal.h for copyright info
===========================================================================*/

#include <stdlib.h> /* malloc */
#include <string.h> /* memmove, strcmp */
#include <stdio.h> /* vsnprintf */
#include <stdarg.h>
#include <ctype.h>
#include "parsifal.h"
#include "nametab.h"
#include "xmldef.h"
#define HAS_STRICMP /* the studio build calls the CRT's _stricmp */
#define stricmp _stricmp
#include "xmlcfg.h"
#include "../../../Slayer/Standard/StdMalloc.h"
static XMLCH *uriXMLNS = "http://www.w3.org/2000/xmlns/";
/* CLEANUP_ATTS is used in ParseStartTag and XMLParser_Parse. The caller
   declares LPXMLRUNTIMEATT pAtt. */
#define CLEANUP_ATTS \
if (RT->atts->length) { \
  int i; \
  for (i=0; i<RT->atts->length; i++) { \
    pAtt = XMLVector_Get(RT->atts, i); \
    XMLHTable_Remove(RT->namedAtts, pAtt->qname); \
    if (!pAtt->nameBuf.useStatic) XMLStringbuf_Free(&pAtt->nameBuf); \
    if (!pAtt->valBuf.useStatic) XMLStringbuf_Free(&pAtt->valBuf); \
  } \
  XMLVector_Resize(RT->atts, 0); \
}
static XMLCH *uriXML = "http://www.w3.org/XML/1998/namespace";
/* INIT_NSSCOPE is used in ParseAttributes.
   initializes new scope for pTag->Scope, copies namespaces from pTag->prevScope
   and sets RT->nsScope. After this we can refer to current namespace with
   RT->nsScope. pTag->Scope is only preserved to indicate that later this scope
   must be freed (at EndElement stage) */
#define INIT_NSSCOPE \
if (!pTag->Scope) { \
  pTag->Scope = (LPXMLHTABLE)StdMalloc(sizeof(XMLHTABLE)); \
  if (!pTag->Scope) \
    return Err(parser, ERR_XMLP_MEMORY_ALLOC); \
  XMLHTable_Create(pTag->Scope, 64); \
  if (!pTag->Scope->size) \
    return Err(parser, ERR_XMLP_MEMORY_ALLOC); \
  if (pTag->prevScope != NULL) { \
    pTag->prevScope->userdata = pTag->Scope; \
    if ((XMLHTable_Enumerate(pTag->prevScope, CopyUriTableProc))) \
      return Err(parser, ERR_XMLP_MEMORY_ALLOC); \
  } \
  RT->nsScope = pTag->Scope; \
}

static int ParseContent(LPXMLPARSER parser);
static int ParseComment(LPXMLPARSER parser, int skip);
static int ParsePI(LPXMLPARSER parser, int skip);
static int ParseCData(LPXMLPARSER parser);
static int ParseStartTag(LPXMLPARSER parser);
static int ParseEndTag(LPXMLPARSER parser);
static int ParseAttributes(LPXMLPARSER parser, LPXMLRUNTIMETAG pTag, int *isEmpty);
static int ParseXmlDecl(LPXMLPARSER parser, int skip);
static int ParseTagNS(LPXMLPARSER parser, LPXMLRUNTIMETAG ptag, int namelen, int pos);
static int DetectEncoding(LPXMLPARSER parser, int skip, LPFNENCODE defaultEncoding);
static int SetEncoding(LPXMLPARSER parser, XMLCH *encodingName);
static void SetReaderFatal(LPXMLPARSER parser, int errval);
static int Err(LPXMLPARSER parser, XMLERRCODE code, ...);
static int ErrP(LPXMLPARSER parser, XMLERRCODE code, int posOffset);
static void ParseInput(LPXMLPARSER parser);
static int DestroyUriTableProc(char *key, void *data, void *userdata);
static int CopyUriTableProc(char *key, void *data, void *userdata);
static XMLCH *prepUri(XMLCH *uri, int declHere);
static XMLCH *memdup(XMLCH *buf, int len);
static int ParseNameTok(LPXMLPARSER parser, int *len,
						int *prefixLen, XMLCH *endChars, int *cEndChars);
static XMLCH *ParseString(LPXMLPARSER parser, LPXMLSTRINGBUF sbuf,
	LPXMLRUNTIMEATT pAtt, int Normalize, int entHandling);
static XMLCH *ReadCh(LPXMLPARSER parser, int *chSize);
static int SkipWS(LPXMLPARSER parser, XMLCH *expectedErr);
static int RequireCh(LPXMLPARSER parser, XMLCH ch, int allowWS);
static int Require(LPXMLPARSER parser, XMLCH *tok, XMLCH *endChars, int *cEndChars);

static const XMLCH *ParserErrMsg[] = {
	0,
	"Out of memory",
	"Fatal error (code: %d)",
	"Invalid token",
	"Invalid name",
	"End tag '%s' was not expected here",
	"Reference to undefined entity '%s'",
	"Whitespace not allowed here",
	"Whitespace required",
	"Tag '%s' was not closed",
	"Expected '%s', found '%s'",
	"Expected '%s'",
	"Only one top level element is allowed",
	"Invalid at the top level of the document",
	"Undefined namespace prefix '%s'",
	"Duplicate attribute '%s'",
	"Encoding error",
	"Unsupported encoding '%s'",
	"Invalid %s declaration",
	"Invalid value for attribute '%s'",
	"Parsing aborted",
	"Illegal character #x%04X",
	"Recursive reference in entity '%s'"
};

/* predefined entities, see ParseEntityRef */
struct tagPREDEFENTITY {
	XMLCH *name;
	XMLCH c;
	int len;
};

static const struct tagPREDEFENTITY predefEntities[] = {
	{"gt", '>', 2},
	{"lt", '<', 2},
	{"amp", '&', 3},
	{"apos", '\'', 4},
	{"quot", '\"', 4},
	{NULL, 0, 0}
};

/*===========================================================================
  FUNCTION
    Err
  PARAMS
    parser      this
    code        error code
    ...         va_list for error string
  RETURNS
    0
  NOTES
    The studio's build reports one fixed message and leaves ErrorCode,
    ErrorLine and ErrorColumn alone, so the parser itself never sets
    ErrorCode.
===========================================================================*/
static int Err(LPXMLPARSER parser, XMLERRCODE code, ...) // FUNCTION: SHH 0x10cc2780 static Err
{
	strcpy(parser->ErrorString, "Parsifal error!\n");
	return 0;
}

/*===========================================================================
  FUNCTION
    ErrP
  PARAMS
    parser      this
    code        error code
    posOffset   bytes to go back in the PREADER->buf (usually token/chSize)
  NOTES
    PREADERDATA->col can go below 0 when WS_NOT_ALLOWED and position
    contains LF/CR, we cannot go to previous line cos PREADERDATA->col
    for prev line isn't known.
===========================================================================*/
static int ErrP(LPXMLPARSER parser, XMLERRCODE code, int posOffset) // FUNCTION: SHH 0x10cc3050 static ErrP
{
	DPOS(posOffset);
	if(PREADERDATA->col < 0) PREADERDATA->col = 0;
	return Err(parser, code);
}

/*===========================================================================
  FUNCTION
    SetReaderFatal
  DESC
    for EINPUT macro
===========================================================================*/
static void SetReaderFatal(LPXMLPARSER parser, int code) // FUNCTION: SHH 0x10cc2b10 static SetReaderFatal
{
	switch(code) {
		case BIS_ERR_MEMALLOC:
			Err(parser, ERR_XMLP_MEMORY_ALLOC);
		break;
		case BIS_ERR_ENCODING:
			Err(parser, ERR_XMLP_ENCODING);
		break;
		case BIS_ERR_USER:
			Err(parser, ERR_XMLP_ILLEGAL_CHAR, parser->ErrorCode);
		break;
		default: Err(parser, ERR_XMLP_READER_FATAL, code);
	}
}

/*===========================================================================
  FUNCTION
    ParseCharRef
  DESC
    Parses character reference
  PARAMS
    parser      this
    ref         out buffer for char ref (max 4 bytes UTF-8 char)
  RETURNS
    Success: 1
    Failure: 0 (Error is set)
===========================================================================*/
static int ParseCharRef(LPXMLPARSER parser, XMLCH *ref) // FUNCTION: SHH 0x10cc3770 static ParseCharRef
{
	int chSize, base, n, i = 0;
	UINT32 code = 0;
	XMLCH *c;

	if (!(c = ReadCh(parser, &chSize))) goto ExitErr;

	if (*c == 'x')
		base = 16;
	else {
		DPOS(chSize);
		base = 10;
	}

	while ((c = ReadCh(parser, &chSize))) {
		if (chSize != 1) goto ExitErr;

		if (*c == ';') {
			if (!i) goto ExitErr;
			break;
		}
		else if((*c >= '0' && *c <= '9') ||
			(base == 16 && ((*c >= 'A' && *c <= 'F') ||
				(*c >= 'a' && *c <= 'f'))))
				i++;
		else goto ExitErr;
	}

	if (!c)
		return Err(parser, ERR_XMLP_EXPECTED_TOKEN, ";");
	c = PREADER->buf+PREADER->pos-(i + 1);

	while(i--) {
		n = *c++;
		if(n >= '0' && n <= '9')
			code = code * base + (n - '0');
		else if(n >= 'A' && n <= 'F')
			code = code * base + 10 + (n - 'A');
		else
			code = code * base + 10 + (n - 'a');
	}

	if (code < 0x80) { /* < UTF_BYTE1 max */
		if (ISMAPCH(illByte, code))
			return Err(parser, ERR_XMLP_ILLEGAL_CHAR, code);
		ref[0] = (char)code;
		return 1;
	}
	else if (code < 0x800) { /* < UTF_BYTE2 max */
		if ((code > 0xD7FF && code < 0xE000) || code == 0xFFFE || code == 0xFFFF)
			return Err(parser, ERR_XMLP_ILLEGAL_CHAR, code);
		ref[0] = (char)((code >> 6) | UTF8_2BYTES);
		ref[1] = (char)((code & 0x3f) | 0x80);
		return 2;
	}
	else if (code < 0x10000) { /* < UTF_BYTE3 max */
		ref[0] = (char)((code >> 12) | UTF8_3BYTES);
		ref[1] = (char)(((code >> 6) & 0x3f) | 0x80);
		ref[2] = (char)((code & 0x3f) | 0x80);
		return 3;
	}
	else if (code < 0x110000) { /* < UTF_BYTE4 max */
		ref[0] = (char)((code >> 18) | UTF8_4BYTES);
		ref[1] = (char)(((code >> 12) & 0x3f) | 0x80);
		ref[2] = (char)(((code >> 6) & 0x3f) | 0x80);
		ref[3] = (char)((code & 0x3f) | 0x80);
		return 4;
	}

	return Err(parser, ERR_XMLP_ILLEGAL_CHAR, code);
ExitErr:
if (!parser->ErrorCode)
	ErrP(parser, ERR_XMLP_INVALID_TOKEN, (chSize) ? chSize : 1);
return 0;
}

/*===========================================================================
  FUNCTION
    ParseEntityRef
  DESC
    Parses and expands entity references
  PARAMS
    parser      this
    sbuf        output string buffer
    pAtt        indicates that current context is attribute value buffer
    Context     1: expand only char refs
  RETURNS
    Success: 1
    Failure: 0 (Error is set)
  NOTES
    Expands character references and the predefined entities; any other
    entity reference is copied to sbuf as it is.
===========================================================================*/
static int ParseEntityRef(LPXMLPARSER parser, LPXMLSTRINGBUF sbuf, // FUNCTION: SHH 0x10cc3390 static ParseEntityRef
						  LPXMLRUNTIMEATT pAtt, int Context)
{
	int chSize, namepos, i;
	XMLCH *c;

	if (!(c = ReadCh(parser, &chSize))) {
		if (!parser->ErrorCode)
			ErrP(parser, ERR_XMLP_INVALID_TOKEN, 1);
		return 0;
	}

	if (*c == '#') {
		XMLCH ref[4];
		namepos = PREADER->pos-2;
		if (!(i = ParseCharRef(parser, ref))) return 0;
		if (Context == 1 && i == 1 &&
			(ref[0] == (XMLCH)0xA || ref[0] == (XMLCH)0xD)) {
			/* expanding values in internal !ENTITY decl must preserve LF and CR
			note that &#13; can be something like &#00013; */
			if (!(XMLStringbuf_Append(sbuf, PREADER->buf+namepos,
				PREADER->pos-namepos)))
				return Err(parser, ERR_XMLP_MEMORY_ALLOC);
		}
		else if (!(XMLStringbuf_Append(sbuf, ref, i)))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	}
	else {
		int namelen, endChars;
		const struct tagPREDEFENTITY *e;
		endChars = 1;
		DPOS(chSize);
		namepos = ParseNameTok(parser, &namelen, (int*)NULL, ";", &endChars);
		if (namepos == -1) return 0;
		if (!endChars)
			return ErrP(parser, ERR_XMLP_WS_NOT_ALLOWED, 1);

		if (Context == 1) {
			if (!(XMLStringbuf_Append(sbuf, PREADER->buf+(namepos-1), namelen+2)))
				return Err(parser, ERR_XMLP_MEMORY_ALLOC);
			return 1;
		}

		/* we can use the actual buffer since name cannot end to CR or LF or
			to char that is significant to position functions */
		c = BUFTOSTR(PREADER->buf, namepos, namelen+namepos);

		if (namelen < 5) { /* expand predefined entities: */
			for (e = predefEntities; e->name; e++) {
				if (namelen == e->len && !memcmp(c, e->name, namelen)) {
					if (!(XMLStringbuf_AppendCh(sbuf, e->c)))
						return Err(parser, ERR_XMLP_MEMORY_ALLOC);
					return 1;
				}
			}
		}

		c = PREADER->buf+(namepos-1);
		c[namelen+1] = ';';
		if (!(XMLStringbuf_Append(sbuf, c, namelen+2)))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
		return 1;
	}
	return (parser->ErrorCode == 0);
}

/*===========================================================================
  FUNCTION
    ParseContent
  DESC
    Parses element content
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int ParseContent(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc4790 static ParseContent
{
	int chSize, iLT, iLF, isWS=1;
	XMLCH *c;
	iLT = iLF = 0;

	while((c = ReadCh(parser, &chSize))) {
		if (chSize == 1) {
			if (*c == (XMLCH)0xA) {
				iLF = PREADER->pos;
			}
			else {
				if (*c == '<') {
					if (iLF) iLT = PREADER->pos - iLF;
					else if (PREADER->pos > 4096) {
						iLF = PREADER->pos-1;
						iLT = 1;
					}
					break;
				}

				if (isWS && !isspace(*c)) {
					if (!RT->tagstack->length)
						return ErrP(parser,  ERR_XMLP_INVALID_AT_TOP, 1);
					isWS = 0;
				}

				if (*c == '&') {
					if (!ParseEntityRef(parser, &RT->charsBuf,
						(LPXMLRUNTIMEATT)NULL,  2)) return 0;
					continue;
				}
				else if (*c == '>' && RT->charsBuf.len > 1) {
					if (*(c-2) == ']' && *(c-1) == ']')
						return ErrP(parser, ERR_XMLP_INVALID_TOKEN, 3);
				}
			}
		}
		else if (isWS) {
			if (!RT->tagstack->length)
				return ErrP(parser,  ERR_XMLP_INVALID_AT_TOP, chSize);
			isWS = 0;
		}
		if (!(XMLStringbuf_Append(&RT->charsBuf, c, chSize)))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	}

	if (parser->ErrorCode) return 0;

	if (RT->charsBuf.len) {
		if (isWS) {
			if (HANDLER(ignorableWhitespace) && RT->tagstack->length) {
				if (HANDLER(ignorableWhitespace)(parser->UserData, RT->charsBuf.str,
					RT->charsBuf.len) == XML_ABORT)
					return Err(parser, ERR_XMLP_ABORT);
			}
		}
		else {
			if (HANDLER(characters)) {
				if (HANDLER(characters)(parser->UserData, RT->charsBuf.str, RT->charsBuf.len)
					== XML_ABORT)
					return Err(parser, ERR_XMLP_ABORT);
			}
		}
		if (!XMLStringbuf_SetLength(&RT->charsBuf, 0))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	}

	if (iLT) {
		if (EINPUT(BufferedIStream_ResetBuf(PREADER, iLF))) return 0;
		PREADER->pos+=iLT;
	}
	return (c != (XMLCH*)NULL);
	/* NOTE: we can exit returning 0 at any time, RT->charsBuf is emptied
	in error condition in _Parse. */
}

/*===========================================================================
  FUNCTION
    ParseEndTag
  DESC
    Parses end tag and compares it to tag at the top of tagstack.
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int ParseEndTag(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc4af0 static ParseEndTag
{
	int namepos, namelen, endChars = 1;
	LPXMLRUNTIMETAG pTag;
	XMLCH *s;

	IPOS(1); /* skip / */
	namepos = ParseNameTok(parser, &namelen, (int*)NULL, ">", &endChars);
	if (namepos == -1) return 0;

	if (!endChars) {
		if (!namelen)
			return ErrP(parser, ERR_XMLP_WS_NOT_ALLOWED, 1);
		if (!(RequireCh(parser, '>', 1))) return 0;
	}

	/* we get significant performance boost using BUFTOSTR instead of
	  memdup (no mallocs or frees) but have to be careful with these:
	  1) no bounds checking
	  2) buffer must have room for \0
	  3) no _Read operations when using BUFTOSTR buffer */
	s = BUFTOSTR(PREADER->buf, namepos, namelen+namepos);

	if ((RT->tagstack->length-1) < PREADERDATA->stackLevel)
		return Err(parser, ERR_XMLP_INVALID_END_TAG, s);

	if ((pTag = STACK_PEEK(RT->tagstack)))
	{
		if (!strcmp(pTag->qname, s)) {
			if (HANDLER(endElement)) {
				if (HANDLER(endElement)(parser->UserData, pTag->uri,
					pTag->localName, pTag->qname) == XML_ABORT) {
						Err(parser, ERR_XMLP_ABORT);
				}
			}
		}
		else {
			Err(parser, ERR_XMLP_EXPECTED_FOUND, pTag->qname, s);
		}

		XMLStringbuf_Free(&pTag->nameBuf); /* frees localName too */
		if (pTag->Scope!=NULL) {
			XMLHTable_Destroy(pTag->Scope, DestroyUriTableProc, 1);
			StdFree(pTag->Scope);
		}
		RT->nsScope = pTag->prevScope;
		STACK_REMOVE(RT->tagstack);
	}
	else {
		return Err(parser, ERR_XMLP_EXPECTED_TOKEN, s);
	}

	return (parser->ErrorCode == 0);
}

/*===========================================================================
  FUNCTION
    ParseString
  DESC
    Parses string literal
  PARAMS
    parser      this
    sbuf        output string buffer
    pAtt        indicates that current context is attribute value buffer
    Normalize   trim start and end and turn all other whitespace to single
                space
    entHandling 0: expand none, 1: expand char refs 2: expand all
  RETURNS
    Success: String
    Failure: NULL string (Error is set)
===========================================================================*/
static XMLCH *ParseString(LPXMLPARSER parser, LPXMLSTRINGBUF sbuf, // FUNCTION: SHH 0x10cc30c0 static ParseString
						  LPXMLRUNTIMEATT pAtt, int Normalize, int entHandling)
{
	int chSize;
	int startPos = sbuf->len;
	XMLCH *c, quote;

	if (SkipWS(parser, "String") == -1)
		return (XMLCH*)NULL;

	quote = CURCHAR;

	if (ISQUOTE(quote)) {
		IPOS(1);
		while((c = ReadCh(parser, &chSize))) {
			if (chSize == 1) {
				if (Normalize && isspace(*c)) {
					if (sbuf->len == startPos)
						continue; /* trim start */
					if (!(XMLStringbuf_AppendCh(sbuf, ' '))) {
						Err(parser, ERR_XMLP_MEMORY_ALLOC);
						return (XMLCH*)NULL;
					}
					while((c = ReadCh(parser, &chSize))) { /* normalize */
						if (chSize != 1) break;
						if (!isspace(*c)) break;
					}
					if (!c) break;
					if (chSize != 1) {
						if (!(XMLStringbuf_Append(sbuf, c, chSize))) {
							Err(parser, ERR_XMLP_MEMORY_ALLOC);
							return (XMLCH*)NULL;
						}
						continue;
					}
				}

				if (*c == quote) {
					if (Normalize && sbuf->len && sbuf->str[sbuf->len-1] == ' ')
						sbuf->len--; /* trim end */
					if (!(XMLStringbuf_ToString(sbuf))) {
						Err(parser, ERR_XMLP_MEMORY_ALLOC);
						return (XMLCH*)NULL;
					}
					return sbuf->str;
				}
				else if (entHandling && *c == '&') {
					if (!ParseEntityRef(parser, sbuf, pAtt, entHandling))
						return (XMLCH*)NULL;
					continue;
				}
				else if (*c == '<' && pAtt) {
					ErrP(parser, ERR_XMLP_INVALID_TOKEN, 1);
					return (XMLCH*)NULL;
				}
			}
			if (!(XMLStringbuf_Append(sbuf, c, chSize))) {
				Err(parser, ERR_XMLP_MEMORY_ALLOC);
				return (XMLCH*)NULL;
			}
		}
	}
	if (!parser->ErrorCode)
		Err(parser, ERR_XMLP_EXPECTED_TOKEN, "String");
	return (XMLCH*)NULL;
}

/*===========================================================================
  FUNCTION
    ReadCh
  DESC
    returns UTF-8 char from input
  PARAMS
    parser      this
    chSize      out: length of char
  RETURNS
    Success: XMLCH* to character
    Failure: NULL string (NOTE: Error might be set but not necessarily)
  NOTES
    ReadCh handles CR normalization + line and col stuff
    ReadCh is used as follows: if ReadCh returns NULL parser->errorCode
    is tested, if it's not set, set context specific error e.g. missing >
===========================================================================*/
static XMLCH *ReadCh(LPXMLPARSER parser, int *chSize) // FUNCTION: SHH 0x10cc3b00 static ReadCh
{
	XMLCH *c;
	int ret;

	if (!PREADER->buf || PREADER->pos >= PREADER->bytesavail) {
		ret = PEEKINPUT((const BYTE*)NULL, 1);
		if (EINPUT(ret) || ret) {
			*chSize = 0;
			return (XMLCH*)NULL;
		}
	}
	c = PREADER->buf+PREADER->pos;
	UTF8LEN(c,*chSize);

	if (*chSize == 1) {
		PREADER->pos++;
		if (*c == 0xD) {
			if (!PREADERDATA->noPos) {
				PREADERDATA->line++;
				PREADERDATA->col=0;
			}
			PREADER->buf[PREADER->pos-1] = 0xA;
			if (PREADER->pos >= PREADER->bytesavail) {
				ret = PEEKINPUT((const BYTE*)NULL, 1);
				if (EINPUT(ret)) {
					*chSize = 0;
					return (XMLCH*)NULL;
				}
				c = PREADER->buf+(PREADER->pos-1);
				if (ret) return(c);
			}
			if (CURCHAR == 0xA) PREADER->pos++;
		}
		else if (*c == 0xA && !PREADERDATA->noPos) {
			PREADERDATA->line++;
			PREADERDATA->col=0;
		}
		else if (!PREADERDATA->noPos) PREADERDATA->col++;
	}
	else {
		PREADER->pos += *chSize;
		if (!PREADERDATA->noPos) PREADERDATA->col += *chSize;
	}
	return(c);
}

/*===========================================================================
  FUNCTION
    SkipWS
  DESC
    Skips whitespace
  PARAMS
    parser          this
    expectedErr     token reported as expected when the input ends, or NULL
  RETURNS
    Success: count of whitespace chars skipped
    Failure: -1
===========================================================================*/
static int SkipWS(LPXMLPARSER parser, XMLCH *expectedErr) // FUNCTION: SHH 0x10cc3df0 static SkipWS
{
	int l=0, chSize;
	XMLCH *c;
	while((c = ReadCh(parser, &chSize))) {
		if (chSize != 1 || !isspace(*c)) {
			DPOS(chSize); /* ACHTUNG! */
			return l;
		}
		l++;
	}
	if (!parser->ErrorCode && expectedErr)
		Err(parser, ERR_XMLP_EXPECTED_TOKEN, expectedErr);
	return -1;
}

/*===========================================================================
  FUNCTION
    RequireCh
  DESC
    requires char in the input
  PARAMS
    parser      this
    ch          character that's required
    allowWS     whether to allow whitespace to appear before char is found
  RETURNS
    Success: 1
    Failure: 0 (error is set)
===========================================================================*/
static int RequireCh(LPXMLPARSER parser, XMLCH ch, int allowWS) // FUNCTION: SHH 0x10cc3ec0 static RequireCh
{
	XMLCH *c;
	int chSize;

	while((c = ReadCh(parser, &chSize))) {
		if (chSize == 1) {
			if (*c == ch) return 1;
			else if (isspace(*c)) {
				if (!allowWS)
					return ErrP(parser, ERR_XMLP_WS_NOT_ALLOWED, 1);
				continue;
			}
		}
		break;
	}
	if (!parser->ErrorCode) {/* ReadCh might set parser err */
		XMLCH tok[2];
		tok[0] = ch;
		tok[1] = '\0';
		if (chSize) DPOS(chSize); /* only pos: DPOS is two statements */
		Err(parser, ERR_XMLP_EXPECTED_TOKEN, tok);
	}
	return 0;
}

/*===========================================================================
  FUNCTION
    ParseNameTok
  DESC
    Parses name token
  PARAMS
    parser      this
    len         out pointer - length of name
    prefixLen   out pointer - length of prefix. Can be NULL pointer when
                prefix isn't needed
    endChars    chars that are legal to end name scanning (besides space chars)
    cEndChars   in/out pointer - in: count of endChars
                out: position of endChar found or 0 if whitespace
                was found instead
  RETURNS
    Success: start position of name in reader buffer
    Failure: -1 (Error is set)
===========================================================================*/
static int ParseNameTok(LPXMLPARSER parser, int *len, // FUNCTION: SHH 0x10cc3fb0 static ParseNameTok
						   int *prefixLen, XMLCH *endChars, int *cEndChars)
{
	int chSize, spos = PREADER->pos;
	int prefix = (prefixLen) ? 0 : -1;
	XMLCH *c;
	*len = 0;

	while ((c = ReadCh(parser, &chSize))) {
		if (!*len || (prefix == *len)) {
			if (chSize == 1) {
				if (!ISMAPCH(nameStartAscii, *c)) break;
			}
			else if (chSize == 2) {
				if (!utf8_isNmstrt2(c)) break;
			}
			else if (chSize == 3) {
				if (!utf8_isNmstrt3(c)) break;
			}
			else break;
		}
		else {
			if (chSize == 1) {
				if (!ISMAPCH(nameAscii, *c)) break;
				if (!prefix && *c == ':') prefix = *len+1;
			}
			else if (chSize == 2) {
				if (!utf8_isName2(c)) break;
			}
			else if (chSize == 3) {
				if (!utf8_isName3(c)) break;
			}
			/* else if ((*c & 0xf8) == 0xf0) { 4-byte sequence */
			else break;
		}
		(*len)+=chSize;
	}

	if (!c) {
		if (!parser->ErrorCode) {
			XMLCH t[5] = "Name";
			if (*cEndChars && *len) {
				t[0] = endChars[(*cEndChars)-1];
				t[1] = '\0';
			}
			Err(parser, ERR_XMLP_EXPECTED_TOKEN, t);
		}
		return -1;
	}

	while (*cEndChars) {
		if (*c == endChars[--(*cEndChars)]) {
			(*cEndChars)++;
			if (!*len) {
				Err(parser, ERR_XMLP_EXPECTED_TOKEN, "Name");
				return -1;
			}
			break;
		}
	}

	if (!*cEndChars) {
		if (!isspace(*c)) {
			ErrP(parser, ERR_XMLP_INVALID_NAME, chSize);
			return -1;
		}
	}
	if (prefixLen) *prefixLen = (prefix>0) ? prefix-1 : 0;
	return spos;
}

/*===========================================================================
  FUNCTION
    Require
  DESC
    requires token in the input, followed by whitespace or one of endChars
  PARAMS
    parser      this
    tok         token that's required
    endChars    chars that are legal to end the token (besides space chars)
    cEndChars   in/out pointer - in: count of endChars
                out: position of endChar found or 0 if whitespace
                was found instead
  RETURNS
    Success: 1
    Failure: 0 (error is set)
===========================================================================*/
static int Require(LPXMLPARSER parser, XMLCH *tok, XMLCH *endChars, int *cEndChars) // FUNCTION: SHH 0x10cc4350 static Require
{
	int chSize, bytesRead = 0;
	XMLCH *c, *token = tok;

	while (*tok) {
		if (!(c = ReadCh(parser, &chSize))) goto ExitErr;
		bytesRead += chSize;
		if (chSize > 1) goto ExitErr;
		if (*c != *tok) break;
		tok++;
	}
	if (*tok) goto ExitErr;

	if (!(c = ReadCh(parser, &chSize))) goto ExitErr;
	bytesRead += chSize;
	if (chSize > 1) goto ExitErr;
	while (*cEndChars) {
		if (*c == endChars[--(*cEndChars)]) {
			(*cEndChars)++;
			break;
		}
	}
	if (!*cEndChars && !isspace(*c)) goto ExitErr;
	return 1;
ExitErr:
	if (bytesRead) DPOS(bytesRead); /* only pos: DPOS is two statements */
	if (!parser->ErrorCode) Err(parser, ERR_XMLP_EXPECTED_TOKEN, token);
	return 0;
}

/*===========================================================================
  FUNCTION
    ParseStartTag
  DESC
    Parses start tag and its attributes
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int ParseStartTag(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc4da0 static ParseStartTag
{
	int namepos, namelen, prefixlen, isEmpty;
	int endChars = 2;
	XMLCH *s;
	LPXMLRUNTIMETAG pTag;
	LPXMLRUNTIMEATT pAtt;

	namepos = ParseNameTok(parser, &namelen, &prefixlen, "/>", &endChars);
	if (namepos == -1) return 0;

	if (!endChars) {
		if (!namelen) return ErrP(parser, ERR_XMLP_WS_NOT_ALLOWED, 1);
		/* empty check is handled by ParseAttributes */
	}
	else if (endChars == 1) {
		if (!(RequireCh(parser, '>', 0))) return 0;
		isEmpty = 1;
	}
	else isEmpty = 0; /* tag is simple start tag */

	if (!(pTag = STACK_PUSH(RT->tagstack, NULL)))
		return Err(parser, ERR_XMLP_MEMORY_ALLOC);

	if (!(XMLStringbuf_Init(&pTag->nameBuf, 64, 0)))
		return Err(parser, ERR_XMLP_MEMORY_ALLOC);

	pTag->localName = pTag->prefix = EmptyStr;
	pTag->prevScope = RT->nsScope;
	pTag->Scope = (LPXMLHTABLE)NULL;

	pTag->qname = XMLStringbuf_Append(&pTag->nameBuf, PREADER->buf+namepos, namelen+1);
	if (!(pTag->qname)) return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	pTag->qname[namelen] = '\0';

	if (!parser->DocumentElement) {
		if (RT->doctypeName) {
			if (strcmp(pTag->qname, RT->doctypeName))
				return Err(parser, ERR_XMLP_EXPECTED_FOUND, RT->doctypeName, pTag->qname);
			parser->DocumentElement = RT->doctypeName;
		}
		else if (!((parser->DocumentElement = memdup(pTag->qname, namelen+1))))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	}
 	else if (RT->tagstack->length == 1)
		return Err(parser, ERR_XMLP_MULTIPLE_TOP);

	if (PFLAG(XMLFLAG_NAMESPACES)) {
		/* if ws was found for this element, ParseAttributes is called: */
		if (!endChars) {
			if (!ParseAttributes(parser, pTag, &isEmpty)) return 0;
		}
		if (prefixlen) {
			if (!ParseTagNS(parser, pTag, namelen, prefixlen)) return 0;
		}
		else if (RT->nsScope != NULL &&
			((s = XMLHTable_Lookup(RT->nsScope, TOK_XMLNS))!=NULL)) {
			pTag->uri = s;
		}
		else {
			pTag->uri = EmptyStr;
		}
	}
	else {
		if (!endChars) {
			if (!ParseAttributes(parser, (LPXMLRUNTIMETAG)NULL, &isEmpty)) return 0;
		}
		pTag->uri = EmptyStr;
	}

	if (HANDLER(startElement)) {
		if (HANDLER(startElement)(parser->UserData, pTag->uri,
			pTag->localName, pTag->qname, RT->atts) == XML_ABORT)
				return Err(parser, ERR_XMLP_ABORT);
	}

	if (isEmpty) {
		if (HANDLER(endElement)) {
			if (HANDLER(endElement)(parser->UserData, pTag->uri,
				pTag->localName, pTag->qname) == XML_ABORT)
				return Err(parser, ERR_XMLP_ABORT);
		}
		XMLStringbuf_Free(&pTag->nameBuf);
		if (pTag->Scope!=NULL) {
			XMLHTable_Destroy(pTag->Scope, DestroyUriTableProc, 1);
			StdFree(pTag->Scope);
		}

		RT->nsScope = pTag->prevScope;
		STACK_REMOVE(RT->tagstack);
	}

	CLEANUP_ATTS;
	return 1;
}

/*===========================================================================
  FUNCTION
    ParseTagNS
  DESC
    Set tag's namespace uri, localName and prefix
  PARAMS
    parser      this
    pTag        tag from ParseStartTag()
    pos         position of ':' character in pTag->qname
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int ParseTagNS(LPXMLPARSER parser, LPXMLRUNTIMETAG pTag, int namelen, int pos) // FUNCTION: SHH 0x10cc52c0 static ParseTagNS
{
	pTag->qname = XMLStringbuf_Append(&pTag->nameBuf, pTag->qname, namelen+1);
	if (!pTag->qname) return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	/* qname can be relocated! */

	pTag->prefix=pTag->qname+namelen+1;
	if (pos == 3 && ISXMLPREFIX(pTag->prefix))
		return ErrP(parser, ERR_XMLP_INVALID_NAME, 3);

	pTag->prefix[pos] = '\0';
	pTag->localName = pTag->prefix+pos+1;

	if (RT->nsScope == NULL ||
		((pTag->uri = XMLHTable_Lookup(RT->nsScope, pTag->prefix))==NULL)) {
			pTag->uri = EmptyStr;
			return Err(parser, ERR_XMLP_UNDEF_NSPREFIX, pTag->prefix);
	}
	return 1;
}

/*===========================================================================
  FUNCTION
    ParseAttributes
  DESC
    Parse attributes and resolve namespace declarations
  PARAMS
    parser      this
    pTag        tag from ParseStartTag or NULL if ns handling isn't needed.
    isEmpty     for ParseStartTag to indicate that element doesn't have any
                content.
  RETURNS
    0 failure
    1 success
  TODO
    split into smaller routines? separate ns decl handling?
===========================================================================*/
static int ParseAttributes(LPXMLPARSER parser, LPXMLRUNTIMETAG pTag, int *isEmpty) // FUNCTION: SHH 0x10cc53d0 static ParseAttributes
{
	int attCount, i, nsDefdecl, namepos, namelen, prefixlen, endChars;
	int attType;
	int processNS = (pTag != NULL);
	int NSprefixes = _XMLParser_GetFlag(parser, XMLFLAG_NAMESPACE_PREFIXES);
	XMLCH *uri, *s, c;
	LPXMLRUNTIMEATT pAtt;
	*isEmpty = 0;
	attCount = nsDefdecl = 0;

	while (1)
	{
		if ((i = SkipWS(parser, ">")) == -1) return 0;

		c = CURCHAR;
		if (c == '>') {
			IPOS(1);
			break;
		}
		if (c == '/') {
			IPOS(1);
			if (!(RequireCh(parser, '>', 0))) return 0;
			*isEmpty = 1;
			break;
		}

		if (attCount++ && !i)
			return ErrP(parser, ERR_XMLP_WS_REQUIRED, 0);

 		endChars = 1;
		namepos = ParseNameTok(parser, &namelen, &prefixlen, "=", &endChars);
		if (namepos == -1) return 0; /* error is set */

		if (!endChars && !namelen)
			return Err(parser, ERR_XMLP_EXPECTED_TOKEN, ">");

		if(!(pAtt = XMLVector_Append(RT->atts, NULL)))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
		pAtt->localName = pAtt->prefix = pAtt->uri = EmptyStr;

		if (!XMLStringbuf_Init(&pAtt->nameBuf, 64, 0))
				return Err(parser, ERR_XMLP_MEMORY_ALLOC);
		pAtt->qname = XMLStringbuf_Append(&pAtt->nameBuf,
			PREADER->buf+namepos, namelen+1);
		if (!pAtt->qname)
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
		pAtt->qname[namelen] = '\0';

		if (!endChars) {
			if (!(RequireCh(parser, '=', 1))) return 0;
		}

		if (!XMLStringbuf_Init(&pAtt->valBuf, 64, 0))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
		pAtt->value = ParseString(parser, &pAtt->valBuf, pAtt,
			(!(_XMLParser_GetFlag(parser, XMLFLAG_PRESERVE_WS_ATTRIBUTES))), 2);
 		if (!pAtt->value) return 0;

		/* determine the type of attribute: */
		if (!processNS)
			attType = XMLATT_NORMAL;
		else {
			if (prefixlen) {
				if (prefixlen == 5 && ISXMLNSPREFIX(pAtt->qname))
					attType = XMLATT_PREFIXDECL;
				else if (prefixlen == 3 && ISXMLPREFIX(pAtt->qname))
					attType = XMLATT_XMLPREFIXDECL;
				else
					attType = XMLATT_WITHNS;
			}
			else {
				if (namelen == 5 && ISXMLNSPREFIX(pAtt->qname))
					attType = XMLATT_DEFAULTDECL;
				else
					attType = XMLATT_NORMAL;
			}
		}

		if (processNS) {

		if (attType == XMLATT_PREFIXDECL) {
			/* namespace declaration: */
			if (!pAtt->valBuf.len)
				return Err(parser, ERR_XMLP_INVALID_ATT_VALUE, pAtt->qname);

			INIT_NSSCOPE; /* initialize RT->nsScope */

			if (!(uri = prepUri(pAtt->value, 1)))
				return Err(parser, ERR_XMLP_MEMORY_ALLOC);

			s = XMLHTable_Insert(RT->nsScope,
				pAtt->qname+prefixlen+1, (void*)uri);
			if (!s) return Err(parser, ERR_XMLP_MEMORY_ALLOC);
			else if (uri != s) {
				if (*(s-1)) { /* check if declared in this element. see prepURI */
					StdFree((s-1));
					return Err(parser, ERR_XMLP_DUPL_ATTRIBUTE, pAtt->qname);
				}
				StdFree((s-1));
			}
			if (!NSprefixes) {
				XMLStringbuf_Free(&pAtt->nameBuf);
				XMLStringbuf_Free(&pAtt->valBuf);
				XMLVector_Remove(RT->atts, RT->atts->length-1);
				continue;
			}
			pAtt->uri = uriXMLNS; /* note that xmlns or xml prefixes aren't set,
								only static uris */
		}
		else if (attType == XMLATT_XMLPREFIXDECL) {
			/* predefined xml namespace: */
			pAtt->localName = pAtt->qname+prefixlen+1;

			if (!strcmp(pAtt->localName, "space")) {
				if (!(!strcmp(pAtt->value, "default") ||
					!strcmp(pAtt->value, "preserve")))
					return Err(parser, ERR_XMLP_INVALID_ATT_VALUE, pAtt->qname);
			}

			INIT_NSSCOPE; /* initialize RT->nsScope */

			if (!(uri = prepUri(pAtt->value, 1)))
				return Err(parser, ERR_XMLP_MEMORY_ALLOC);

			s = XMLHTable_Insert(RT->nsScope, pAtt->qname, (void*)uri);
			if (!s) return Err(parser, ERR_XMLP_MEMORY_ALLOC);
			else if (uri != s) StdFree((s-1)); /* note that pointer must be decremented */

			pAtt->uri = uriXML; /* static uri */
		}
		else if (attType == XMLATT_WITHNS) {
				/* set prefix and localName (they will be examined later when
				all atts are collected into vector) */
				/* note that qname can be relocated */
				pAtt->qname = XMLStringbuf_Append(&pAtt->nameBuf,
					pAtt->qname, namelen+1);
				if (!pAtt->qname)
					return Err(parser, ERR_XMLP_MEMORY_ALLOC);
				pAtt->prefix=pAtt->qname+namelen+1;
				pAtt->prefix[prefixlen] = '\0';
				pAtt->localName = pAtt->prefix+prefixlen+1;
		}
		/* test default declaration: */
		else if (attType == XMLATT_DEFAULTDECL) {

			if (nsDefdecl)
				return Err(parser, ERR_XMLP_DUPL_ATTRIBUTE, pAtt->qname);

			nsDefdecl = 1;
			INIT_NSSCOPE;

			if (!pAtt->valBuf.len) { /* undeclaration: */
				if ((uri = XMLHTable_Remove(RT->nsScope, TOK_XMLNS)) != NULL)
					StdFree((uri-1)); /* note that pointer must be decremented */
			}
			else {
				if (!(uri = prepUri(pAtt->value, 1)))
					return Err(parser, ERR_XMLP_MEMORY_ALLOC);

				s = XMLHTable_Insert(RT->nsScope, TOK_XMLNS, (void*)uri);
				if (!s) return Err(parser, ERR_XMLP_MEMORY_ALLOC);
				else if (uri != s) StdFree((s-1));
			}
			if (!NSprefixes) {
				XMLStringbuf_Free(&pAtt->nameBuf);
				XMLStringbuf_Free(&pAtt->valBuf);
				XMLVector_Remove(RT->atts, RT->atts->length-1);
				continue;
			}
			pAtt->uri = uriXMLNS;
		}
		} /* processNS (namespaces on) */
		/* store attribute into namedAtts hashtable; we cannot store
			direct pointer to Vector item 'cos it might get relocated thus
			we have to store index to newly added
			vector item. Same thing applies to RT->entitiesTable.
			We just use void* hashtable item to hold index, this might change
			when hashtable gets changed/optimized. */
		i = (int)XMLHTable_Insert(RT->namedAtts, pAtt->qname, (void*)RT->atts->length);
		if (RT->atts->length != i) {
			if (!i) return Err(parser, ERR_XMLP_MEMORY_ALLOC);
			return Err(parser, ERR_XMLP_DUPL_ATTRIBUTE, pAtt->qname);
		}
	}

	if (processNS && RT->atts->length) {
		/* test Vector for declared namespace prefixes and set uris. Cannot
			test attribute prefixes "on the fly" 'cos declaration can follow
			the prefixed attribute i.e. x:att='val' xmlns:x='uri.org'
			is legal. */
		for (i=0; i<RT->atts->length; i++) {
			pAtt = XMLVector_Get(RT->atts, i);
			if (pAtt->prefix != EmptyStr) {
				if (RT->nsScope == NULL ||
					((uri = XMLHTable_Lookup(RT->nsScope, pAtt->prefix))==NULL))
				{
					pAtt->uri = EmptyStr;
					return Err(parser, ERR_XMLP_UNDEF_NSPREFIX, pAtt->prefix);
				}
				pAtt->uri = uri;
			}
		}
	}
	return 1;
	/* NOTE: if there's attributes in the vector and error occurs,
	vector will be emptied in XMLParser_Parse */
}

/*===========================================================================
  FUNCTION
    ParseComment
  DESC
    Parses comment tag
  PARAMS
    parser      this
    skip        TRUE when parsing External DTD
  RETURNS
    0 failure
    1 success
===========================================================================*/
/* NOTE: RT->charsBuf will be emptied in _parse in error condition
  thus we can return 0 at any time in ParseComment, ParseCData etc. */
static int ParseComment(LPXMLPARSER parser, int skip) // FUNCTION: SHH 0x10cc6050 static ParseComment
{
	int chSize, startPos;
	XMLCH *c;
	int bReport = (!skip && HANDLER(comment));

	IPOS(3); /* skip !-- */
	startPos = PREADER->pos + 1;

	while((c = ReadCh(parser, &chSize))) {
		if (chSize == 1) {
			if (*c == '-' && PREADER->pos > startPos) {
				if (*(c-1) == '-') {
					if (!RequireCh(parser, '>', 0)) break;
					if (bReport) {
						if (HANDLER(comment)(parser->UserData, RT->charsBuf.str,
							RT->charsBuf.len-1) == XML_ABORT)
								return Err(parser, ERR_XMLP_ABORT);
						if (!XMLStringbuf_SetLength(&RT->charsBuf, 0))
							return Err(parser, ERR_XMLP_MEMORY_ALLOC);
					}
					return 1;
				}
			}
		}
		if (bReport) {
			if (!(XMLStringbuf_Append(&RT->charsBuf, c, chSize)))
				return Err(parser, ERR_XMLP_MEMORY_ALLOC);
		}
	}

	if (!parser->ErrorCode)
		Err(parser, ERR_XMLP_EXPECTED_TOKEN, "-->");
	return 0;
}

/*===========================================================================
  FUNCTION
    ParseCData
  DESC
    Parses CData tag
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int ParseCData(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc6210 static ParseCData
{
	int chSize, startPos;
	XMLCH *c;

	if (!RT->tagstack->length)
		return ErrP(parser,  ERR_XMLP_INVALID_AT_TOP, 1);
	IPOS(8); /* skip ![CDATA[ */
	startPos = PREADER->pos + 2; /* start testing ]] when > found */

	while((c = ReadCh(parser, &chSize))) {
		if (chSize == 1) {
			if (*c == '>' && PREADER->pos > startPos) {
				if (*(c-1) == ']' && *(c-2) == ']') {
					if (HANDLER(startCDATA)) {
						if (HANDLER(startCDATA)(parser->UserData) == XML_ABORT)
							return Err(parser, ERR_XMLP_ABORT);

						if (HANDLER(characters) && (RT->charsBuf.len - 2) > 0) {
								if (HANDLER(characters)(parser->UserData,
									RT->charsBuf.str, RT->charsBuf.len - 2) == XML_ABORT)
										return Err(parser, ERR_XMLP_ABORT);
						}
					}

					if (HANDLER(endCDATA)) {
						if (HANDLER(endCDATA)(parser->UserData) == XML_ABORT)
								return Err(parser, ERR_XMLP_ABORT);
					}
					if (!XMLStringbuf_SetLength(&RT->charsBuf, 0))
						return Err(parser, ERR_XMLP_MEMORY_ALLOC);
					return 1;
				}
			}
		}
		if (!(XMLStringbuf_Append(&RT->charsBuf, c, chSize)))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	}

	if (!parser->ErrorCode)
		Err(parser, ERR_XMLP_EXPECTED_TOKEN, "]]>");
	return 0;
}

/*===========================================================================
  FUNCTION
    ParsePI
  DESC
    Parses processing instruction tag
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int ParsePI(LPXMLPARSER parser, int skip) // FUNCTION: SHH 0x10cc6450 static ParsePI
{
	int namepos, namelen, l, endChars = 1;
	int bReport = (!skip && HANDLER(processingInstruction));
	XMLCH *target, *data = EmptyStr;

	IPOS(1); /* skip ? */
	if ((l = SkipWS(parser, "?>")) == -1) return 0;
	if (l) return ErrP(parser, ERR_XMLP_WS_NOT_ALLOWED, 1);
	namepos = ParseNameTok(parser, &namelen, (int*)NULL, "?", &endChars);
	if (namepos == -1) return 0; /* error is set */
	target = BUFTOSTR(PREADER->buf, namepos, namepos+namelen);

	if (namelen == 3 && !stricmp(target, TOK_XML))
		return Err(parser, ERR_XMLP_INVALID_DECL, TOK_XML);

	if (endChars) {
		if (!RequireCh(parser, '>', 0)) return 0;
	}
	else {
		int startPos, chSize;
		XMLCH *c;

		if (SkipWS(parser, "?>") == -1) return 0;
		startPos = PREADER->pos + 1;

		while((c = ReadCh(parser, &chSize))) {
			if (chSize == 1) {
				if (*c == '>' && PREADER->pos > startPos) {
					if (*(c-1) == '?') {
						if (bReport && (RT->charsBuf.len - 1) > 0) {
							data = RT->charsBuf.str;
							data[RT->charsBuf.len-1] = '\0';
						}
						break;
					}
				}
			}
			if (bReport) {
				if (!(XMLStringbuf_Append(&RT->charsBuf, c, chSize)))
					return Err(parser, ERR_XMLP_MEMORY_ALLOC);
			}
		}
		if (parser->ErrorCode) return 0;
		if (!c) return Err(parser, ERR_XMLP_EXPECTED_TOKEN, "?>");
	}

	if (bReport) {
		if (HANDLER(processingInstruction)(parser->UserData,
			target, data) == XML_ABORT) {
			return Err(parser, ERR_XMLP_ABORT);
		}
		if (!XMLStringbuf_SetLength(&RT->charsBuf, 0))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	}
	return 1;
}

/*===========================================================================
  FUNCTION
    SetEncoding
  DESC
    Sets parser's BUFFEREDISTREAM encode handler
  PARAMS
    parser          this
    encodingName    encoding name string
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int SetEncoding(LPXMLPARSER parser, XMLCH *encodingName) // FUNCTION: SHH 0x10cc27c0 static SetEncoding
{
	LPFNENCODE fnEncode;

	if (!stricmp(encodingName, "UTF-8"))
		fnEncode = Utf8Validator;
	else if (!stricmp(encodingName, "ISO-8859-1"))
		fnEncode = Latin1ToUtf8;
	else if (!stricmp(encodingName, "US-ASCII"))
		fnEncode = Latin1ToUtf8;
	else
		return Err(parser, ERR_XMLP_UNSUP_ENCODING, encodingName);

	if (!PREADER->encode) PREADER->encode = fnEncode;
	return 1;
}

/*===========================================================================
  FUNCTION
    ParseXmlDecl
  DESC
    Parses xmldecl / textdecl
  PARAMS
    parser      this
    skip        TRUE when parsing External entity or external DTD
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int ParseXmlDecl(LPXMLPARSER parser, int skip) // FUNCTION: SHH 0x10cc2b80 static ParseXmlDecl
{
	int l, iver, ienc, ista, count=0;
	XMLCH *enc, *sta, *ver, c;
	iver = ienc = ista = -1;
	IPOS(5); /* skip <?xml */

	while (1) {
		if ((l = SkipWS(parser, (XMLCH*)NULL)) == -1) return 0;

		c = CURCHAR;
		if (c == '?') {
			IPOS(1);
			if (!(RequireCh(parser, '>', 0))) return 0;
			break;
		}

		if (!l)
			return ErrP(parser, ERR_XMLP_WS_REQUIRED, 0);

		l = 1; /* endChars count for Require */
		if (c == 'v') {
			if (iver != -1 || count) return 0;
			if (!Require(parser, "version", "=", &l)) return 0;
			iver = RT->charsBuf.len;
		}
		else if (c == 'e') {
			if (skip) {
				if (ienc != -1) return 0;
			}
			else {
				if (count != 1 || ienc != -1) return 0;
			}
			if (!Require(parser, "encoding", "=", &l)) return 0;
			ienc = RT->charsBuf.len;
		}
		else if (c == 's') {
			if (iver == -1 || ista != -1 || skip) return 0;
			if (!Require(parser, "standalone", "=", &l)) return 0;
			ista = RT->charsBuf.len;
		}
		else return 0;

		if (!l) {
			if (!RequireCh(parser, '=', 1)) return 0;
		}
		if (!ParseString(parser, &RT->charsBuf, NULL, 0, 0)) return 0;
		RT->charsBuf.len++; /* skip NUL in XMLStringbuf buffer */
		count++;
	}

	if (!count) return 0;

	ver = (iver == -1) ? (XMLCH*)NULL : RT->charsBuf.str+iver;
	enc = (ienc == -1) ? (XMLCH*)NULL : RT->charsBuf.str+ienc;
	sta = (ista == -1) ? (XMLCH*)NULL : RT->charsBuf.str+ista;

	if (ver) {
		if (strcmp(ver, "1.0")) return 0;
	}
	else {
		if (!skip) return 0;
	}

	if (enc && !SetEncoding(parser, enc)) return 0;
	if (sta) {
		if (strcmp(sta, "no")) {
			if (strcmp(sta, "yes")) return 0;
		}
	}

	if (!skip && HANDLER(xmlDecl)) {
		if (HANDLER(xmlDecl)(parser->UserData, ver, enc, sta) == XML_ABORT)
			return Err(parser, ERR_XMLP_ABORT);
	}
	return 1;
}

/*===========================================================================
  FUNCTION
    DetectEncoding
  DESC
    Detects document encoding and parses xml declaration
  PARAMS
    parser              this
    skip                for ParseXmlDecl call
    defaultEncoding     encode handler when neither a BOM nor the xml
                        declaration sets one
  RETURNS
    0 failure
    1 success
===========================================================================*/
static int DetectEncoding(LPXMLPARSER parser, int skip, LPFNENCODE defaultEncoding) // FUNCTION: SHH 0x10cc2860 static DetectEncoding
{
	int ret = PEEKINPUT((const BYTE*)NULL, 4);

	if (!ret) {
		if (PREADER->buf[0]==0xEF && PREADER->buf[1]==0xBB && PREADER->buf[2]==0xBF) {
			/* UTF-8 bom must be skipped: */
			if (!PREADER->encode) PREADER->encode = Utf8Validator;
			if (EINPUT(BufferedIStream_ResetBuf(PREADER, 3))) return 0;
		}
		else if (!PREADER->buf[0] || PREADER->buf[0]==0xFE || PREADER->buf[0]==0xFF)
			return Err(parser, ERR_XMLP_UNSUP_ENCODING, "UNKNOWN");
	}
	if (EINPUT(ret)) return 0;

	ret = PEEKINPUT("<?xml", 5);
	if (!ret) {
		if (!ParseXmlDecl(parser, skip)) {
			if (!parser->ErrorCode) Err(parser, ERR_XMLP_INVALID_DECL, TOK_XML);
			return 0;
		}
		if (!XMLStringbuf_SetLength(&RT->charsBuf, 0))
			return Err(parser, ERR_XMLP_MEMORY_ALLOC);
	}
	if (EINPUT(ret)) return 0;

	/* set default encoding if there wasn't any specified: */
	if (!PREADER->encode) PREADER->encode = defaultEncoding;

	/* drop the bytes parsed so far and encode the rest of the buffer: */
	if (PREADER->pos) {
		if (EINPUT(BufferedIStream_ResetBuf(PREADER, PREADER->pos))) return 0;
	}
	if ((ret = BufferedIStream_EncodeBuffer(PREADER, 0))) {
		SetReaderFatal(parser, ret);
		return 0;
	}
	return 1;
}

static XMLCH *memdup(XMLCH *buf, int len) // FUNCTION: SHH 0x10cc6750 static memdup
{
	XMLCH *d = (XMLCH*)StdMalloc(len*sizeof(XMLCH));
	if (d) memcpy(d, buf, len);
	return d;
}

/*===========================================================================
  FUNCTION
    DestroyUriTableProc
  DESC
    enumeration callback for removing nsScope hashtable keys and data.
  TODO
    endPrefixMapping handler must be implemented here...
=================================c==========================================*/
static int DestroyUriTableProc(char *key, void *data, void *userdata) // FUNCTION: SHH 0x10cc44d0 static DestroyUriTableProc
{
	char *d = (char*)data;
	XMLHTable_Remove((LPXMLHTABLE)userdata, key);
	if (d) StdFree(--d);
	return 0;
}

/*===========================================================================
  FUNCTION
    prepUri
  DESC
    duplicates uri string and sets "declared here" flag
  PARAMS
    uri       string to duplicate
    declHere  whether this is declared in this element (bool)
  RETURNS
    duplicate string, NULL if unsuccessful
  NOTES
    uri string's first char contains flag that specifies whether
    this uri is declared in this element or copied from previous scope.
    see CopyUriTableProc. Have to be careful with this hack...
===========================================================================*/
static XMLCH* prepUri(XMLCH *uri, int declHere) // FUNCTION: SHH 0x10cc6790 static prepUri
{
	int len = strlen(uri);
	XMLCH *dup = (XMLCH*)StdMalloc((len + 2) * sizeof(XMLCH));
	if (!dup) return (XMLCH*)NULL;
	*(dup) = (char)declHere;
	memcpy(++dup, uri, len+1);
	return dup;
}

/*===========================================================================
  FUNCTION
    CopyUriTableProc
  DESC
    enumeration callback for copying nsScope hashtable.
===========================================================================*/
static int CopyUriTableProc(char *key, void *data, void *userdata) // FUNCTION: SHH 0x10cc6820 static CopyUriTableProc
{
	XMLCH *dup = prepUri((XMLCH*)data, 0);
	if (!dup) return 1;
	if (!(XMLHTable_Insert((LPXMLHTABLE)userdata, key, (void*)dup))) return 1;
	return 0;
}

/*===========================================================================
  FUNCTION
    XMLNormalizeBuf
  DESC
    Normalizes whitespace and line breaks in buffer and trims the buffer
  RETURNS
    new length of normalized buf
  NOTES
    Doesn't NUL terminate buf to new length - returns the length only.
===========================================================================*/
int XMLAPI XMLNormalizeBuf(XMLCH *buf, int len) // FUNCTION: SHH 0x10cc1e40
{
	int i, j, n;
	for (i=0; i<len; i++, buf++) {
		switch(*buf) {
			case 0xA: case 0xD: /* a line break run becomes one space */
				if (i+1 < len && isspace(buf[1])) {
					n = 2; j = i+2;
					while (j < len && isspace(buf[n])) { n++; j++; }
					len -= n-1;
					if (len-i-1) memcpy(buf+1, buf+n, len-i-1);
				}
			case 0x9: case 0xC: *buf = 0x20;
		}
	}
	return len;
}

/*===========================================================================
  FUNCTION
    XMLParser_Create
  DESC
    XML parser create routine
  RETURNS
    Pointer to parser of NULL if there was a memory allocation problems.
===========================================================================*/
/* retail's older Create: no locals, every failure clears *parser (and leaks what it already allocated) */
LPXMLPARSER XMLAPI XMLParser_Create(LPXMLPARSER *parser) // FUNCTION: SHH 0x10cc1f90
{	
	*parser = (LPXMLPARSER)StdMalloc(sizeof(XMLPARSER));
	if (!*parser) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }
	memset(*parser, 0, sizeof(XMLPARSER));

	(*parser)->reader = (LPBUFFEREDISTREAM)StdMalloc(sizeof(BUFFEREDISTREAM));
	if (!(*parser)->reader) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }
	(*parser)->reader->buf = (*parser)->reader->ubuf = (BYTE*)NULL;

	(*parser)->reader->userdata = (LPBISREADERDATA)StdMalloc(sizeof(BISREADERDATA));
	if (!(*parser)->reader->userdata) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }

	(*parser)->prt = (LPXMLPARSERRUNTIME)StdMalloc(sizeof(XMLPARSERRUNTIME));
	if (!(*parser)->prt) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }

	(*parser)->XMLFlags = XMLFLAG_NAMESPACES | XMLFLAG_EXTERNAL_GENERAL_ENTITIES | XMLFLAG_REPORT_DTD_EXT;

	(*parser)->prt->atts = XMLVector_Create(&(*parser)->prt->atts, 16, sizeof(XMLRUNTIMEATT));
	if (!(*parser)->prt->atts) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }
	(*parser)->prt->atts->capacityIncrement = 16;

	(*parser)->prt->tagstack = XMLVector_Create(&(*parser)->prt->tagstack, 16, sizeof(XMLRUNTIMETAG));
	if (!(*parser)->prt->tagstack) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }
	(*parser)->prt->tagstack->capacityIncrement = 16;

	(*parser)->prt->namedAtts = (LPXMLHTABLE)StdMalloc(sizeof(XMLHTABLE));
	if (!(*parser)->prt->namedAtts) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }
	XMLHTable_Create((*parser)->prt->namedAtts, 255);
	if (!(*parser)->prt->namedAtts->size) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }

	if (!XMLStringbuf_Init(&(*parser)->prt->charsBuf, 256, 0)) { *parser = (LPXMLPARSER)NULL; return (LPXMLPARSER)NULL; }

	return *parser;
}




























/*===========================================================================
  FUNCTION
    XMLParser_Free
  DESC
    XML parser free routine
===========================================================================*/
void XMLAPI XMLParser_Free(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc21d0
{
	StdFree(PREADERDATA);
	StdFree(PREADER);
	XMLVector_Free(RT->atts);
	XMLVector_Free(RT->tagstack);
	StdFree(RT->namedAtts->table); /* should be empty by now so
		we don't need to call XMLHTable_Destroy... */
	StdFree(RT->namedAtts);
	SAFE_FREESTR(parser->DocumentElement);
	XMLStringbuf_Free(&RT->charsBuf);
	StdFree(RT);
	StdFree(parser);
}




















/*===========================================================================
  FUNCTION
    XMLParser_GetNamedItem
  DESC
    Looks up an attribute by name
  PARAMS
    parser      this
    name        name to look for
  RETURNS
    attribute or NULL if not found
  NOTES
    this should be called only in startElement
===========================================================================*/

LPXMLRUNTIMEATT XMLAPI XMLParser_GetNamedItem(LPXMLPARSER parser, // FUNCTION: SHH 0x10cc2290
											  const XMLCH *name)
{
	int index = (int)XMLHTable_Lookup(RT->namedAtts, (XMLCH*)name);
	return ((index) ? (LPXMLRUNTIMEATT)XMLVector_Get(RT->atts, index-1) :
		(LPXMLRUNTIMEATT)NULL);
}

XMLCH XMLAPI *XMLParser_GetPrefixMapping(LPXMLPARSER parser, const XMLCH *prefix) // FUNCTION: SHH 0x10cc22f0
{
	return (!parser || !RT->nsScope) ? (XMLCH*)NULL :
		(XMLCH*)XMLHTable_Lookup(RT->nsScope, (XMLCH*)prefix);	
}


XMLCH XMLAPI *XMLParser_GetSystemID(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc2330
{
#ifdef DTD_SUPPORT
	return (PREADER == RT->refReader) ? (XMLCH*)NULL : RT->systemID;
#else
	return (XMLCH*)NULL;
#endif
}

XMLCH XMLAPI *XMLParser_GetPublicID(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc2340
{
#ifdef DTD_SUPPORT
	return (PREADER == RT->refReader) ? (XMLCH*)NULL : RT->publicID;
#else
	return (XMLCH*)NULL;
#endif
}


int XMLAPI XMLParser_GetCurrentLine(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc2350
{	
	return ((!parser || !PREADER->bytesavail) ? -1 : PREADERDATA->line+1);
}


int XMLAPI XMLParser_GetCurrentColumn(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc2390
{	
	return ((!parser || !PREADER->bytesavail) ? -1 : PREADERDATA->col+1);
}

/*===========================================================================
  FUNCTION
    XMLParser_Parse
  PARAMS
    parser      this
    inputSrc    input source callback of type LPFNINPUTSRC
    inputData   to be passed to input source callback
    encoding    overrides xml declaration or BOM marker encoding
  RETURNS
     0 failure (parser->ErrorCode was set)
     1 success
===========================================================================*/
int XMLAPI XMLParser_Parse(LPXMLPARSER parser, LPFNINPUTSRC inputSrc, // FUNCTION: SHH 0x10cc23d0
						   void *inputData, const XMLCH *encoding)
{
	LPXMLRUNTIMETAG pTag;
	LPXMLRUNTIMEATT pAtt;

	BufferedIStream_Init(PREADER, BIS_DEFAULT_BLOCKSIZE);
	PREADER->inputsrc = inputSrc;
	PREADER->inputData = inputData;
	PREADERDATA->line = PREADERDATA->col = PREADERDATA->noPos = 0;
	PREADERDATA->ubufsize = PREADERDATA->stackLevel = 0;
	PREADERDATA->parser = parser;
	PREADERDATA->curEnt = (LPXMLENTITY)NULL;
	RT->refReader = PREADER; /* save ref to main reader */
	RT->nsScope = (LPXMLHTABLE)NULL;
	RT->doctypeName = (XMLCH*)NULL;

	SAFE_FREESTR(parser->DocumentElement);
	if (*parser->ErrorString) *parser->ErrorString = '\0';
	parser->ErrorCode = parser->ErrorLine = parser->ErrorColumn = 0;

	if (encoding && !SetEncoding(parser, (XMLCH*)encoding))
		return (parser->ErrorCode == 0);

	if (HANDLER(startDocument)) {
		if (HANDLER(startDocument)(parser->UserData) == XML_ABORT) {
			Err(parser, ERR_XMLP_ABORT);
			return (parser->ErrorCode == 0);
		}
	}

	if (DetectEncoding(parser, 0, Utf8Validator))
		ParseInput(parser);

	while(RT->tagstack->length) {
		pTag = STACK_PEEK(RT->tagstack);
		if (!parser->ErrorCode) Err(parser, ERR_XMLP_UNCLOSED_TAG, pTag->qname);
		XMLStringbuf_Free(&pTag->nameBuf); /* frees localName too */
		if (pTag->Scope!=NULL) {
			XMLHTable_Destroy(pTag->Scope, DestroyUriTableProc, 1);
			StdFree(pTag->Scope);
		}
		STACK_REMOVE(RT->tagstack);
	}

	if (parser->ErrorCode) {
		CLEANUP_ATTS;
		XMLStringbuf_SetLength(&RT->charsBuf, 0);
	}
	else if (!parser->DocumentElement)
		Err(parser, ERR_XMLP_EXPECTED_TOKEN, "document element");
	else if (HANDLER(endDocument))
		HANDLER(endDocument)(parser->UserData);

	BufferedIStream_Free(PREADER); /* doesn't free the parser->reader itself,
		only buffers */
	return (parser->ErrorCode == 0);
}

/*===========================================================================
  FUNCTION
    ParseInput
  DESC
    Main parsing loop
  PARAMS
    parser          this
===========================================================================*/
static void ParseInput(LPXMLPARSER parser) // FUNCTION: SHH 0x10cc4510 static ParseInput
{
	int ret;

	while (ParseContent(parser)) {
		if (!(ret = PEEKINPUT("![CDATA[", 8))) {
			if (!ParseCData(parser)) return;
		}
		else if (EINPUT(ret)) return;
		else if (!(ret = PEEKINPUT("?", 1))) {
			if (!ParsePI(parser, 0)) return;
		}
		else if (EINPUT(ret)) return;
		else if (!(ret = PEEKINPUT("!--", 3))) {
			if (!ParseComment(parser, 0)) return;
		}
		else if (EINPUT(ret)) return;
		else if (!(ret = PEEKINPUT("/", 1))) {
			if (!ParseEndTag(parser)) return;
		}
		else if (EINPUT(ret)) return;
		else if (!RT->doctypeName && !(ret = PEEKINPUT("!DOCTYPE", 8))) {
			/* DTDs aren't supported */
			if (!ErrP(parser, ERR_XMLP_INVALID_TOKEN, 1)) return;
		}
		else if (EINPUT(ret)) return;
		else if (!(ret = ParseStartTag(parser))) return;
	}
}
