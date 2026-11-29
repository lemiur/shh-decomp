#ifndef NETSTREAM_HPP
#define NETSTREAM_HPP

#include "../../Standard/StdArchive.h"
#include "../../Standard/StdMem_Helper.h"

namespace net_tools
{
struct TSocket;

enum TStreamMode
{
	MODE_Read,
	MODE_Write
};

struct TNetStream : public TArchive
{
	int Read(void* dst, unsigned int len);
	virtual int Write(const void* src, unsigned int len);
	bool IsDataAvailable() const;
	int GetAvailableSize() const;
	virtual bool IsReading() { return m_mode == MODE_Read; } // FUNCTION: SHH 0x111bb460
	void SetMode(TStreamMode);
	virtual void Serialize(void* buffer, int len) // FUNCTION: SHH 0x111bb480
	{
		if (m_mode == MODE_Write)
			Write(buffer, len);
		else
			Read(buffer, len);
	}
	virtual TArchive& operator<<(bool& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb4d0
	virtual TArchive& operator<<(int& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb500
	virtual TArchive& operator<<(unsigned int& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb530
	virtual TArchive& operator<<(char& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb560
	virtual TArchive& operator<<(unsigned char& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb590
	virtual TArchive& operator<<(short& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb5c0
	virtual TArchive& operator<<(unsigned short& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb5f0
	virtual TArchive& operator<<(float& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb620
	virtual TArchive& operator<<(double& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb650
	virtual TArchive& operator<<(unsigned __int64& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb680
	virtual TArchive& operator<<(char*& v) { Serialize(v, StrLen(v)); return *this; } // FUNCTION: SHH 0x111bb6b0
	virtual const char* GetName() { return "<network>"; } // FUNCTION: SHH 0x111bb6f0
	virtual void Flush() {} // FUNCTION: SHH 0x111bb710
	virtual bool Tag(const char*) { return false; } // FUNCTION: SHH 0x111bb720
	virtual void LabelBegin(const char*) {} // FUNCTION: SHH 0x111bb740
	virtual void LabelEnd() {} // FUNCTION: SHH 0x111bb750
	virtual unsigned int Pos() { return 0; } // FUNCTION: SHH 0x111bb760
	virtual unsigned int Length() { return 0; } // FUNCTION: SHH 0x111bb770
	virtual bool SeekPosition(int) { return false; } // FUNCTION: SHH 0x111bb780
	virtual bool IsFileEIFF() { return false; } // FUNCTION: SHH 0x111bb7a0
	virtual void BeginEIFFMode() {} // FUNCTION: SHH 0x111bb7b0
	virtual void ChunkBegin(const char*, unsigned int, unsigned char, bool) {} // FUNCTION: SHH 0x111bb7c0
	virtual void ChunkEnd(const char*) {} // FUNCTION: SHH 0x111bb7d0
	virtual void EndEIFFMode() {} // FUNCTION: SHH 0x111bb7e0
	virtual void FileDependencies(int&, TEIFFFileDependency*&) {} // FUNCTION: SHH 0x111bb7f0
	virtual int SizePush() { return 0; } // FUNCTION: SHH 0x111bb800
	virtual int SizePop() { return 0; } // FUNCTION: SHH 0x111bb810
	virtual void MarkPushLocation() {} // FUNCTION: SHH 0x111bb820
	virtual void MarkPopLocation() {} // FUNCTION: SHH 0x111bb830
	virtual void MarkSkip(bool) {} // FUNCTION: SHH 0x111bb840
	TNetStream(TSocket* socket, TStreamMode mode);
	virtual ~TNetStream();
private:
	TStreamMode m_mode;
	TSocket* m_socket;
};

struct TNetBufferedStreamWriter : public TNetStream
{
	TNetBufferedStreamWriter(TSocket* socket, int bufferSize);
	virtual ~TNetBufferedStreamWriter();
	virtual bool IsReading() const { return false; } // FUNCTION: SHH 0x111bb890
	virtual void Flush();
	virtual int Write(const void* src, unsigned int len);
	virtual TArchive& operator<<(const char* v) { Serialize(&v, StrLen(v)); return *this; } // FUNCTION: SHH 0x111bb8a0

private:
	int m_pos;
	unsigned char* m_buffer;
	int m_bufferSize;
};
}

#endif
