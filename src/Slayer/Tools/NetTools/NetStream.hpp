#ifndef NETSTREAM_HPP
#define NETSTREAM_HPP

#include "../../Standard/StdArchive.h"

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
	virtual bool IsReading();
	void SetMode(TStreamMode);
	virtual void Serialize(void* buffer, int len);
	virtual TArchive& operator<<(bool& v);
	virtual TArchive& operator<<(int& v);
	virtual TArchive& operator<<(unsigned int& v);
	virtual TArchive& operator<<(char& v);
	virtual TArchive& operator<<(unsigned char& v);
	virtual TArchive& operator<<(short& v);
	virtual TArchive& operator<<(unsigned short& v);
	virtual TArchive& operator<<(float& v);
	virtual TArchive& operator<<(double& v);
	virtual TArchive& operator<<(unsigned __int64& v);
	virtual TArchive& operator<<(char*& v);
	virtual const char* GetName();
	virtual void Flush();
	virtual bool Tag(const char*);
	virtual void LabelBegin(const char*);
	virtual void LabelEnd();
	virtual unsigned int Pos();
	virtual unsigned int Length();
	virtual bool SeekPosition(int);
	virtual bool IsFileEIFF();
	virtual void BeginEIFFMode();
	virtual void ChunkBegin(const char*, unsigned int, unsigned char, bool);
	virtual void ChunkEnd(const char*);
	virtual void EndEIFFMode();
	virtual void FileDependencies(int&, TEIFFFileDependency*&);
	virtual int SizePush();
	virtual int SizePop();
	virtual void MarkPushLocation();
	virtual void MarkPopLocation();
	virtual void MarkSkip(bool);
	TNetStream(TSocket* socket, TStreamMode mode);
	virtual ~TNetStream();
private:
	TStreamMode m_mode;
	TSocket* m_socket;
};
}

#endif
