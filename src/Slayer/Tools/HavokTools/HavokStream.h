#ifndef HAVOKSTREAM_H
#define HAVOKSTREAM_H

#include "HavokSystemApi.h"

class hkStreamReader : public hkReferencedObject
{
public:
	enum SeekWhence { STREAM_SET, STREAM_CUR, STREAM_END };
	static void operator delete(void* p);
	virtual ~hkStreamReader();
	virtual hkBool isOk() const = 0;
	virtual int read(void* buf, int bytes) = 0;
	virtual int skip(int bytes);
	virtual hkBool markSupported() const;
	virtual hkResult setMark(int markLimit);
	virtual hkResult rewindToMark();
	virtual hkBool seekTellSupported() const;
	virtual hkResult seek(int offset, SeekWhence whence);
	virtual int tell() const;
};

class hkStreamWriter : public hkReferencedObject
{
public:
	enum SeekWhence { STREAM_SET, STREAM_CUR, STREAM_END };
	static void operator delete(void* p);
	virtual ~hkStreamWriter();
	virtual hkBool isOk() const = 0;
	virtual int write(const void* buf, int bytes) = 0;
	virtual void flush() {}
	virtual hkBool seekTellSupported() const;
	virtual hkResult seek(int offset, SeekWhence whence);
	virtual int tell() const;
};

#endif
