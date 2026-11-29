#include "RndShaderPak.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../StdOS/PC/pcStdFile.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdHash.h"
#include "StdIDString.hpp"
#include "StdMem_Track.h"
#include "StdTimer.h"
#include <string.h>

// GLOBAL: SHH 0x11e5b070
char szConvertBuffer[128];

const TStdFileHandle* TRndShaderPak::m_pakHandle;
bool TRndShaderPak::m_initialized;
bool TRndShaderPak::m_divisorSet;
char** TRndShaderPak::m_functionNames;
char** TRndShaderPak::m_fileNames;
int TRndShaderPak::m_allocatedCount;
THash<TRndShaderPak::TPakFileEntry> TRndShaderPak::m_entries;
TArray<TRndPShader*> TRndShaderPak::m_pixelShaders;
TArray<TString> TRndShaderPak::m_entryNames;
TArray<TRndVShader*> TRndShaderPak::m_vertexShaders;
// The name is inferred from the timer label and the retail call to Mem_Verify_Ext.
#define MEM_VERIFY(description) \
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG); \
	TTimerManager::PushTimer(__FILE__, __LINE__, "\"MemVerify\""); \
	Mem_Verify_Ext(__FILE__, __LINE__, description, 0); \
	TTimerManager::PopTimer(__FILE__, __LINE__); \
	TTimerManager::PopGroup(TIMERCAT_DEBUG)


int CompareRefList(const TRefFile** ppFile1, const TRefFile** ppFile2) // FUNCTION: SHH 0x11155070
{
	bool greaterOrEqual = TString((*ppFile1)->name) >= TString((*ppFile2)->name);
	if (greaterOrEqual) return 1;
	return -1;
}


void TRndShaderPak::GetFileList(TString folder, TString extension, TFileRefList& files) // STUB: SHH 0x11155110 // The filename temporary and the string concatenation use different unwind and argument storage.
{
	TString extensionMask = folder + TString("/*") + extension;
	TFileName filter(extensionMask, LOWERCASE); Dir_Find(files, filter, true, false, false);
}


void TRndShaderPak::Load(const char* pakPath) // STUB: SHH 0x111551f0 // The shader-name parsing and filename allocation are present. The PC local layout and unwind records still differ.
{
	if (m_initialized)
		return;

	if (!Open(pakPath))
		return;

	m_allocatedCount = m_entryNames.Length();
	m_fileNames = new char*[m_allocatedCount];
	m_functionNames = new char*[m_allocatedCount];

	TString filename;
	TString file;
	TString function;
	int functionStart = 0;

	for (int i = 0; i < m_allocatedCount; ++i)
	{
		filename = m_entryNames[i];
		filename.ToUpper();

		TPakFileEntry entry;
		if (!m_entries.Find(entry, static_cast<unsigned int>(TIDString(*filename).ToUlong())))
			continue;

		if (entry.type == RND_SHADERBIN)
			continue;
		else if (entry.type == RND_PIXELSHADER)
			functionStart = filename.InStr("PS_");
		else if (entry.type == RND_VERTEXSHADER)
			functionStart = filename.InStr("VS_");

		if (functionStart < 0)
			continue;

		file = filename.Left(functionStart - 1);
		m_fileNames[i] = new char[file.Length() + 1];
		StrCpy(m_fileNames[i], *file);

		function = TString(filename.GetSubStr(functionStart));
		m_functionNames[i] = new char[function.Length() + 1];
		StrCpy(m_functionNames[i], *function);

		if (entry.type == RND_PIXELSHADER)
			m_pixelShaders.Add(TRndShaderLib::GetPShaderByName(m_fileNames[i], m_functionNames[i]));
		else if (entry.type == RND_VERTEXSHADER)
			m_vertexShaders.Add(TRndShaderLib::GetVShaderByName(m_fileNames[i], m_functionNames[i]));







		MEM_VERIFY("TRndShaderPak::Load");
	}
	Close();
	m_initialized = true;
}

bool TRndShaderPak::Open(const char* pakPath) // STUB: SHH 0x11155700 // The archive reader is reconstructed. The PC option lookup that selects the low-spec pak and logs failures is open.
{
	if (!m_divisorSet)
	{
		enum { ENTRY_HASH_DIVISOR = 3000 };
		m_entries.SetDivisor(ENTRY_HASH_DIVISOR);
		m_divisorSet = true;
	}

	// The PC path selection consults the application options before opening the archive.
	TString pak(pakPath);
	m_pakHandle = StdFile::Open(ReadAccess, *pak, false);
	if (StdFile::GetError(m_pakHandle))
		return false;

	TArchiveReadFile archive(m_pakHandle, false);
	TPakFileHeader header;
	archive.Serialize(header.header, sizeof(header.header));
	archive << header.version;
	archive << header.numFiles;
	archive << header.pad;

	TIDString hashedEntry;
	for (unsigned int i = 0; i < header.numFiles; ++i)
	{
		TPakFileEntry entry;
		archive.Serialize(entry.fileName, sizeof(entry.fileName));
		_strupr(entry.fileName);
		archive << entry.filePos;
		archive << entry.fileSize;
		archive << entry.type;
		hashedEntry = TIDString(entry.fileName);
		m_entries.Insert(hashedEntry.ToUlong(), entry);
		m_entryNames.Add(TString(entry.fileName));
	}
	return true;









}


void TRndShaderPak::ReadEntry(const char* filename, char* buffer) // STUB: SHH 0x11155b80 // The file read and seek are present. The hash-key spill layout and assertion unwind record still differ.
{
	StrCpy(szConvertBuffer, filename);
	_strupr(szConvertBuffer);




	TIDString hashedEntry(szConvertBuffer);
	TPakFileEntry entry;
	if (!m_entries.Find(entry, hashedEntry.ToUlong()))
		return;
	unsigned int pos = StdFile::Pos(m_pakHandle);
	unsigned int length = StdFile::Length(m_pakHandle);
	int offset = entry.filePos - pos;

	StdFile::Seek(m_pakHandle, SeekPosStart, entry.filePos);


















	ASSERTMSG(entry.fileSize > 0, "Trying to load a missing resource!");
	StdFile::SetFileCompressionType(m_pakHandle, COMP_NONE);
	if (entry.fileSize > 0)
		StdFile::Serialize(m_pakHandle, entry.fileSize, buffer);





}

void TRndShaderPak::Close() // FUNCTION: SHH 0x11155d20
{
	StdFile::Close(m_pakHandle);
	m_entryNames.Clear();
	m_entries.Clear();
}


void TRndShaderPak::ShutDown() // FUNCTION: SHH 0x11155d50
{
	for (int i = 0; i < m_vertexShaders.Length(); ++i)
		TRndShaderLib::ReleaseVShader(m_vertexShaders[i]);
	for (int i = 0; i < m_pixelShaders.Length(); ++i)
		TRndShaderLib::ReleasePShader(m_pixelShaders[i]);

	m_vertexShaders.Clear();
	m_pixelShaders.Clear();

	for (int i = 0; i < m_allocatedCount; ++i)
	{
		delete[] m_functionNames[i];
		delete[] m_fileNames[i];
	}

	delete[] m_functionNames;
	m_functionNames = 0;

	delete[] m_fileNames;
	m_fileNames = 0;

	m_allocatedCount = 0;
	m_initialized = false;
}















































































































































































































unsigned int TRndShaderPak::GetEntrySize(const char* filename) // STUB: SHH 0x11156f40 // The lookup uses the right hash table. The 64-bit ID narrowing still emits a different register sequence.
{
	if (!filename)
		return 0;

	StrCpy(szConvertBuffer, filename);
	_strupr(szConvertBuffer);

	TIDString id(szConvertBuffer);
	TPakFileEntry entry;

	if (m_entries.Find(entry, id.ToUlong()))
		return entry.fileSize;
	else
		return 0;
}

void TRndShaderPak::WriteShaderPak(const char* sourcePath, const char* pakPath, bool overwrite) // STUB: SHH 0x11155ea0 // File discovery and the entry table are present. Archive output, payload copying and cleanup remain open.
{
	TFileRefList pixelShaders;
	TFileRefList shaderBins;
	TFileRefList vertexShaders;
	TFileRefList files;
	GetFileList(TString(sourcePath), TString("*.pso"), pixelShaders);
	files.Add(pixelShaders);
	GetFileList(TString(sourcePath), TString("*.bin"), shaderBins);
	files.Add(shaderBins);
	GetFileList(TString(sourcePath), TString("*.vso"), vertexShaders);
	files.Add(vertexShaders);
	files.Sort(reinterpret_cast<TFileRefList::CmpProc>(CompareRefList));

	TArray<TPakFileEntry> entries;
	for (int i = 0; i < files.Length(); ++i)
	{
		TString filename(files[i]->name);
		TPakFileEntry entry;
		MemSet(&entry, 0, sizeof(entry));
		StrCpy(entry.fileName, *filename.Left(sizeof(entry.fileName) - 1));
		if (StrICmp(*filename.Right(4), ".pso") == 0)
			entry.type = RND_PIXELSHADER;
		else if (StrICmp(*filename.Right(4), ".vso") == 0)
			entry.type = RND_VERTEXSHADER;
		else
			entry.type = RND_SHADERBIN;
		entries.Add(entry);
	}
}

// STUB: SHH 0x11157fb0 (no PDB evidence: ?Add@?$TArray@PAUTRefFile@@@@QAEXABU1@@Z) // The shared array template emits different copy, allocation or unwind instructions for this instance.

// FUNCTION: SHH 0x11158040 (no PDB evidence: ?Sort@?$TArray@PAUTRefFile@@@@QAEXP6AHPBQAUTRefFile@@0@Z@Z)

// FUNCTION: SHH 0x11158070 (no PDB evidence: ??0?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAE@XZ)

// STUB: SHH 0x111580f0 (no PDB evidence: ??1?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAE@XZ) // The shared array template emits different copy, allocation or unwind instructions for this instance.

// FUNCTION: SHH 0x11158200 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAEXXZ)

// STUB: SHH 0x11158240 (no PDB evidence: ?OnHeapReset@?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAEXXZ) // The shared array template emits different copy, allocation or unwind instructions for this instance.

// STUB: SHH 0x11158320 (no PDB evidence: ?Add@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEHABUTPakFileEntry@TRndShaderPak@@@Z) // The shared array template emits different copy, allocation or unwind instructions for this instance.

// FUNCTION: SHH 0x11158c90 (no PDB evidence: ?Sort@?$TArray@PAUTRefFile@@@@QAEXHHP6AHPBQAUTRefFile@@0@Z@Z)

// FUNCTION: SHH 0x11158da0 (no PDB evidence: ??$Add@PBQAUTRefFile@@@?$TArray@PAUTRefFile@@@@QAEXPBQAUTRefFile@@0@Z)

// STUB: SHH 0x11158de0 (no PDB evidence: ?At@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEAAUTPakFileEntry@TRndShaderPak@@H@Z) // The original caller has yet to emit this out-of-line instance.

// FUNCTION: SHH 0x11158ed0 (no PDB evidence: ?Expand@?$TArray@UTPakFileEntry@TRndShaderPak@@@@AAEXH@Z)

// FUNCTION: SHH 0x11158f70 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTPakFileEntry@TRndShaderPak@@@@AAEXXZ)

// STUB: SHH 0x11159450 (no PDB evidence: ?SetAllocLength@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEXH@Z) // The shared array template emits different copy, allocation or unwind instructions for this instance.

// STUB: SHH 0x11159680 (no PDB evidence: ?Allocate@?$TArray@UTPakFileEntry@TRndShaderPak@@@@CAPAUTPakFileEntry@TRndShaderPak@@H@Z) // The shared array template emits different copy, allocation or unwind instructions for this instance.

// FUNCTION: SHH 0x11159890 (no PDB evidence: ?Erase@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEXPAUTPakFileEntry@TRndShaderPak@@0@Z)


// Compiler-generated in this object:
// FUNCTION: SHH 0x11158470 ??_E?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11159b90 ??_E?$TArray@PAUTRndPShader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11159e40 ??_G?$TArray@PAUTRndVShader@@@@UAEPAXI@Z

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11157830 ?SetDivisor@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAEXI@Z
// STUB: SHH 0x11157a10 ?Insert@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE_NIUTPakFileEntry@TRndShaderPak@@@Z // The shared hash template emits different node handling or working locals for this entry type.
// STUB: SHH 0x11157ab0 ?Find@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE_NAAUTPakFileEntry@TRndShaderPak@@I@Z // The shared hash template emits different node handling or working locals for this entry type.
// FUNCTION: SHH 0x11157b50 ?Clear@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAEXXZ
// FUNCTION: SHH 0x11157bf0 ?Clear@?$TArray@PAUTRndPShader@@@@QAEXXZ
// STUB: SHH 0x11157c70 ?Add@?$TArray@PAUTRndPShader@@@@QAEHABQAUTRndPShader@@@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11157dd0 ?Clear@?$TArray@PAUTRndVShader@@@@QAEXXZ
// STUB: SHH 0x11157e50 ?Add@?$TArray@PAUTRndVShader@@@@QAEHABQAUTRndVShader@@@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x111584b0 ??0iterator@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x11158500 ??Eiterator@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x11158570 ??Eiterator@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAEAAU01@XZ
// STUB: SHH 0x11158640 ?FindItem@?$THash@UTPakFileEntry@TRndShaderPak@@@@QBE?AUiterator@1@I@Z // The shared hash template emits different node handling or working locals for this entry type.
// STUB: SHH 0x11158700 ?AllocNode@?$THash@UTPakFileEntry@TRndShaderPak@@@@IAEPAUTHashNode@1@XZ // The shared hash template emits different node handling or working locals for this entry type.
// FUNCTION: SHH 0x11158780 ?FreeNode@?$THash@UTPakFileEntry@TRndShaderPak@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x11158810 ?At@?$TArray@PAUTRndPShader@@@@QAEAAPAUTRndPShader@@H@Z
// FUNCTION: SHH 0x11158900 ?Expand@?$TArray@PAUTRndPShader@@@@AAEXH@Z
// FUNCTION: SHH 0x111589a0 ?MoveToNewBuffer@?$TArray@PAUTRndPShader@@@@AAEXXZ
// FUNCTION: SHH 0x11158a50 ?At@?$TArray@PAUTRndVShader@@@@QAEAAPAUTRndVShader@@H@Z
// FUNCTION: SHH 0x11158b40 ?Expand@?$TArray@PAUTRndVShader@@@@AAEXH@Z
// FUNCTION: SHH 0x11158be0 ?MoveToNewBuffer@?$TArray@PAUTRndVShader@@@@AAEXXZ
// STUB: SHH 0x11159050 ?SetAllocLength@?$TArray@PAUTRndPShader@@@@QAEXH@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x11159200 ?Allocate@?$TArray@PAUTRndPShader@@@@CAPAPAUTRndPShader@@H@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x11159250 ?SetAllocLength@?$TArray@PAUTRndVShader@@@@QAEXH@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x11159400 ?Allocate@?$TArray@PAUTRndVShader@@@@CAPAPAUTRndVShader@@H@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x111596d0 ?Erase@?$TArray@PAUTRndPShader@@@@QAEXPAPAUTRndPShader@@0@Z
// FUNCTION: SHH 0x111597b0 ?Erase@?$TArray@PAUTRndVShader@@@@QAEXPAPAUTRndVShader@@0@Z
// FUNCTION: SHH 0x111599a0 ??0?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE@XZ
// FUNCTION: SHH 0x11159a10 ??0?$TArray@PAUTRndPShader@@@@QAE@XZ
// FUNCTION: SHH 0x11159a90 ?OnHeapSwitch@?$TArray@PAUTRndPShader@@@@UAEXXZ
// STUB: SHH 0x11159ad0 ?OnHeapReset@?$TArray@PAUTRndPShader@@@@UAEXXZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x11159bd0 ??1?$TArray@PAUTRndPShader@@@@UAE@XZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11159cc0 ??0?$TArray@PAUTRndVShader@@@@QAE@XZ
// FUNCTION: SHH 0x11159d40 ?OnHeapSwitch@?$TArray@PAUTRndVShader@@@@UAEXXZ
// STUB: SHH 0x11159d80 ?OnHeapReset@?$TArray@PAUTRndVShader@@@@UAEXXZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x11159e80 ??1?$TArray@PAUTRndVShader@@@@UAE@XZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
