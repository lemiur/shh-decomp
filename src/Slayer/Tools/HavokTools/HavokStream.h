#ifndef HAVOKSTREAM_H
#define HAVOKSTREAM_H

#include "HavokSystemApi.h"

class hkStreamReader : public hkReferencedObject
{
public:
	enum SeekWhence { STREAM_SET, STREAM_CUR, STREAM_END };
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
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
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
	virtual hkBool isOk() const = 0;
	virtual int write(const void* buf, int bytes) = 0;
	virtual void flush() {}
	virtual hkBool seekTellSupported() const;
	virtual hkResult seek(int offset, SeekWhence whence);
	virtual int tell() const;
};

class hkIArchive : public hkReferencedObject
{
public:
	hkIArchive(hkStreamReader* sr, hkBool bs = false);
	virtual ~hkIArchive();
	void readArrayGeneric(void* array, int elemSize, int arraySize);
	hkBool isOk() const;
	int read32() { int x; readArrayGeneric(&x, 4, 1); return x; }
	float readFloat32() { float x; readArrayGeneric(&x, 4, 1); return x; }
	unsigned short read16u() { unsigned short x; readArrayGeneric(&x, 2, 1); return x; }
protected:
	hkStreamReader* m_streamReader;
	hkBool m_byteSwap;
};

class hkOArchive : public hkReferencedObject
{
public:
	hkOArchive(hkStreamWriter* sw, hkBool bs = false);
	virtual ~hkOArchive();
	void write16u(unsigned short u);
	void write32(int i);
	void writeFloat32(float f);
	void writeArrayGeneric(const void* array, int elemSize, int arraySize);
	hkBool isOk() const;
protected:
	hkStreamWriter* m_writer;
	hkBool m_byteSwap;
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
	hkBufferedStreamWriter(void* buf, int bufSize, hkBool memoryIsOwned);
	hkBufferedStreamWriter(hkStreamWriter* s, int bufSize);
	virtual ~hkBufferedStreamWriter();
	virtual int write(const void* buf, int nbytes);
	virtual void flush();
	virtual hkBool isOk() const;
	virtual hkBool seekTellSupported() const;
	virtual hkResult seek(int offset, SeekWhence whence);
	virtual int tell() const;
protected:
	hkStreamWriter* m_stream;
	char* m_buf;
	int m_bufSize;
	int m_bufCapacity;
	hkBool m_ownBuffer;
	int flushBuffer();
};

class hkStackTracer : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE)
	hkStackTracer();
	virtual ~hkStackTracer();
	typedef void (*printFunc)(const char*, void*);
	void dumpStackTrace(const unsigned long* trace, int numtrace, printFunc pfunc, void* context);
	int getStackTrace(unsigned long* trace, int maxtrace);
};

inline void hkDefaultError::showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace)
{
	char idAsHex[12];
	hkString::sprintf(idAsHex, "0x%x", id);

	char buf[512];
	hkBufferedStreamWriter writer(buf, sizeof(buf), true);
	hkOstream os(&writer);
	os << file << '(' << line << "): [" << idAsHex << "] " << what << " : '" << desc << "'\n";
	m_errorFunction(buf, m_errorObject);

	if (stackTrace)
	{
		hkStackTracer strace;
		unsigned long trace[20];
		int numTrace = strace.getStackTrace(trace, 20);
		if (numTrace > 2)
		{
			m_errorFunction("Stack trace is:\n", m_errorObject);
			strace.dumpStackTrace(trace + 2, numTrace - 2, m_errorFunction, m_errorObject);
		}
	}
}

inline int hkDefaultError::message(Message msg, int id, const char* description, const char* file, int line)
{
	if (id == -1 && m_sectionIds.getSize())
	{
		id = m_sectionIds.back();
	}

	if (!isEnabled(id))
	{
		return 0;
	}

	const char* what = "";
	hkBool stackTrace = false;
	switch (msg)
	{
	case MESSAGE_REPORT:
		what = "Report";
		break;
	case MESSAGE_WARNING:
		what = "Warning";
		break;
	case MESSAGE_ASSERT:
		what = "Assert";
		stackTrace = true;
		break;
	case MESSAGE_ERROR:
		what = "Error";
		stackTrace = true;
		break;
	}

	showMessage(what, id, description, file, line, stackTrace);
	return (msg == MESSAGE_ASSERT || msg == MESSAGE_ERROR) ? 1 : 0;
}

#endif
