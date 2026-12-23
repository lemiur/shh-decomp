#ifndef STDARCHIVE_H
#define STDARCHIVE_H

struct TString;
struct TEIFFFileDependency;
struct TArchive {
	// vfptr /* +0x000 */, 34-slot vtable
	static unsigned int s_techVersion;
	unsigned int version; /* +0x004 */
	unsigned int minRequiredVersion; /* +0x008 */
	bool m_bArchiveDefaults; /* +0x00C */
	TString* errorMessage; /* +0x010 */
	TArchive() { version = -1; m_bArchiveDefaults = false; minRequiredVersion = 0; errorMessage = 0; } // stdarchive.h:46
	virtual ~TArchive() {} // vtbl slot 0, stdarchive.h:47
	virtual bool IsReading() = 0; // vtbl slot 1
	virtual bool GetRequiresEndianSwap() const { return false; } // vtbl slot 2, stdarchive.h:51
	virtual TArchive& operator<<(bool&) = 0; // vtbl slot 13
	virtual TArchive& operator<<(int&) = 0; // vtbl slot 12
	virtual TArchive& operator<<(unsigned int&) = 0; // vtbl slot 11
	virtual TArchive& operator<<(char&) = 0; // vtbl slot 10
	virtual TArchive& operator<<(unsigned char&) = 0; // vtbl slot 9
	virtual TArchive& operator<<(short&) = 0; // vtbl slot 8
	virtual TArchive& operator<<(unsigned short&) = 0; // vtbl slot 7
	virtual TArchive& operator<<(float&) = 0; // vtbl slot 6
	virtual TArchive& operator<<(double&) = 0; // vtbl slot 5
	virtual TArchive& operator<<(unsigned __int64&) = 0; // vtbl slot 4
	virtual TArchive& operator<<(char*&) = 0; // vtbl slot 3
	virtual void Serialize(void*, int) = 0; // vtbl slot 14
	virtual bool Tag(const char*) = 0; // vtbl slot 15
	virtual void LabelBegin(const char*) = 0; // vtbl slot 16
	virtual void LabelEnd() = 0; // vtbl slot 17
	virtual void Flush() = 0; // vtbl slot 18
	virtual unsigned int Pos() = 0; // vtbl slot 19
	virtual unsigned int Length() = 0; // vtbl slot 20
	virtual bool SeekPosition(int) = 0; // vtbl slot 21
	virtual const char* GetName() = 0; // vtbl slot 22
	virtual bool IsFileEIFF() = 0; // vtbl slot 23
	virtual void BeginEIFFMode() = 0; // vtbl slot 24
	virtual void ChunkBegin(const char*, unsigned int, unsigned char, bool) = 0; // vtbl slot 25
	virtual void ChunkEnd(const char*) = 0; // vtbl slot 26
	virtual void EndEIFFMode() = 0; // vtbl slot 27
	virtual void FileDependencies(int&, TEIFFFileDependency*&) = 0; // vtbl slot 28
	virtual int SizePush() = 0; // vtbl slot 29
	virtual int SizePop() = 0; // vtbl slot 30
	virtual void MarkPushLocation() = 0; // vtbl slot 31
	virtual void MarkPopLocation() = 0; // vtbl slot 32
	virtual void MarkSkip(bool) = 0; // vtbl slot 33
}; // sizeof 0x14

TArchive& operator<<(TArchive& archive, TString& string);

unsigned int Version_GetTech(); // stdarchive.cpp:5
#define TECH_VERSION Version_GetTech()

#endif
