#ifndef RNDSHADERPAK_H
#define RNDSHADERPAK_H

struct TString;
template <class T> struct TArray;
template <class T> struct THash;
struct TRefFile;
struct TStdFileHandle;
struct TRndPShader;
struct TRndVShader;

struct TRndShaderPak
{
	struct TPakFileHeader
	{
		char header[4];
		unsigned int version;
		unsigned int numFiles;
		unsigned int pad;
	};

	struct TPakFileEntry
	{
		char fileName[64];
		unsigned int filePos;
		unsigned int fileSize;
		unsigned int type;
	};

	enum ShaderType
	{
		RND_PIXELSHADER,
		RND_VERTEXSHADER,
		RND_SHADERBIN
	};

	typedef TArray<TRefFile*> TFileRefList;

	static bool Open(const char* pakPath);
	static void ReadEntry(const char* filename, char* buffer);
	static void Close();
	static void Load(const char* pakPath);
	static void ShutDown();
	static unsigned int GetEntrySize(const char* filename);
	static unsigned int GetFileCount();
	static TString GetFilename(unsigned int);
	static bool GetFileInfo(const char*, TPakFileEntry&);
	static void WriteShaderPak(const char* sourcePath, const char* pakPath, bool bRequiresEndianSwap);

private:
	static void GetFileList(TString folder, TString extension, TFileRefList& files);
	static THash<TPakFileEntry> m_entries;
	static TArray<TString> m_entryNames;
	static const TStdFileHandle* m_pakHandle;
	static char** m_fileNames;
	static char** m_functionNames;
	static bool m_initialized;
	static bool m_divisorSet;
	static int m_allocatedCount;
	static TArray<TRndPShader*> m_pixelShaders;
	static TArray<TRndVShader*> m_vertexShaders;
};

int CompareRefList(const TRefFile** ppFile1, const TRefFile** ppFile2);
extern char szConvertBuffer[128];
extern const char* const s_shaderPakFile;
extern const char* const s_shaderPakFileLOW;

#endif
