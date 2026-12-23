#include "RenderAPI.h"
#include "RndShaderPak.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../StdOS/PC/pcStdFile.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdHash.h"
#include "StdIDString.hpp"
#include "StdMem_Track.h"
#include "StdTimer.h"
#include <string.h>
#include "StdSimple.h"
// GLOBAL: SHH 0x11e5b070
char szConvertBuffer[128];
#include "../../../StdGlobal/EGInterface.h"
const TStdFileHandle* TRndShaderPak::m_pakHandle;
bool TRndShaderPak::m_initialized = false;
bool TRndShaderPak::m_divisorSet = false;
char** TRndShaderPak::m_functionNames = 0;
char** TRndShaderPak::m_fileNames = 0;
int TRndShaderPak::m_allocatedCount = 0;
THash<TRndShaderPak::TPakFileEntry> TRndShaderPak::m_entries;
TArray<TString> TRndShaderPak::m_entryNames;
TArray<TRndPShader*> TRndShaderPak::m_pixelShaders;
TArray<TRndVShader*> TRndShaderPak::m_vertexShaders;
// The name is inferred from the timer label and the retail call to Mem_Verify_Ext.
#define MEM_VERIFY(description) \
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG); \
	TTimerManager::PushTimer(__FILE__, __LINE__, "\"MemVerify\""); \
	Mem_Verify_Ext(__FILE__, __LINE__, description, 0); \
	TTimerManager::PopTimer(__FILE__, __LINE__); \
	TTimerManager::PopGroup(TIMERCAT_DEBUG)
#include "../../../StdGlobal/StdGlobalParams.h"
const char* s_shaderPakFile = "SHADERS.PAK";
int CompareRefList(const TRefFile** ppFile1, const TRefFile** ppFile2) // FUNCTION: SHH 0x11155070
{
	bool greaterOrEqual = TString((*ppFile1)->name) >= TString((*ppFile2)->name);
	if (greaterOrEqual) return 1;
	return -1;
}

// Finds the files in a folder that match the extension mask, without looking in subfolders.
void TRndShaderPak::GetFileList(TString folder, TString extension, TFileRefList& files) // FUNCTION: SHH 0x11155110
{
	TString extensionMask = folder + "/*" + extension;
	Dir_Find(files, extensionMask, true, false, false);
}

// Loads the pixel and vertex shaders of the pak and holds a reference to each. pakPath is not used.
void TRndShaderPak::Load(const char* pakPath) // FUNCTION: SHH 0x111551f0
{
	if (m_initialized)
		return;

	if (!Open(pakPath))
		return;

	m_allocatedCount = m_entryNames.Length();
	m_fileNames = new char*[m_allocatedCount];
	m_functionNames = new char*[m_allocatedCount];

	TString filename;
	TPakFileEntry entry;
	TString file;
	TString function;
	int split = 0;

	for (int fileIndex = 0; fileIndex < m_allocatedCount; ++fileIndex)
	{
		filename = m_entryNames[fileIndex];
		filename.ToUpper();

		if (!m_entries.Find(entry, static_cast<unsigned int>(TIDString(*filename).ToUlong())))
			continue;

		if (entry.type == RND_SHADERBIN)
			continue;
		else if (entry.type == RND_PIXELSHADER)
			split = filename.InStr("PS_");
		else if (entry.type == RND_VERTEXSHADER)
			split = filename.InStr("VS_");

		if (split < 0)
			continue;

		file = filename.Left(split - 1);
		m_fileNames[fileIndex] = new char[file.Length() + 1];
		StrCpy(m_fileNames[fileIndex], *file);

		function = TString(filename.GetSubStr(split));
		m_functionNames[fileIndex] = new char[function.Length() + 1];
		StrCpy(m_functionNames[fileIndex], *function);

		if (entry.type == RND_PIXELSHADER)
			m_pixelShaders.Add(TRndShaderLib::GetPShaderByName(m_fileNames[fileIndex], m_functionNames[fileIndex]));
		else if (entry.type == RND_VERTEXSHADER)
			m_vertexShaders.Add(TRndShaderLib::GetVShaderByName(m_fileNames[fileIndex], m_functionNames[fileIndex]));







		MEM_VERIFY("TRndShaderPak::Load");
	}
	Close();
	m_initialized = true;
}
const char* s_shaderPakFileLOW = "SHADERSL.PAK";
bool TRndShaderPak::Open(const char* pakPath) // FUNCTION: SHH 0x11155700
{
	if (!m_divisorSet)
	{
		enum { ENTRY_HASH_DIVISOR = 3000 };
		m_entries.SetDivisor(ENTRY_HASH_DIVISOR);
		m_divisorSet = true;
	}

	TString pak;
	bool bLowQualityShaders = false;
	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pDynamicParams)
		bLowQualityShaders = IStandard->base.pIF->pDynamicParams->LowQualityShaders;
	if (IStandard->base.pIF->pStaticParams->relaunch)
		bLowQualityShaders = IStandard->base.pIF->pStaticParams->reloadLowQualityShaders;
	if (bLowQualityShaders)
		pak = TString("Pak\\PC\\%s", s_shaderPakFileLOW).GetBufPtr();
	else
		pak = TString("Pak\\PC\\%s", s_shaderPakFile).GetBufPtr();
	m_pakHandle = StdFile::Open(ReadAccess, *pak, false);
	if (StdFile::GetError(m_pakHandle))
	{
		Abort(TErrorString("Unable to open shader pak file for reading."));
		return false;
	}
	TArchiveReadFile archive(m_pakHandle, false);
	TPakFileHeader header;
	TPakFileEntry entry;
	archive.Serialize(header.header, sizeof(header.header));
	archive << header.version;
	archive << header.numFiles;
	archive << header.pad;
	TIDString hashedEntry;
	for (int i = 0; i < header.numFiles; ++i)
	{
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

// Copies one shader from the open pak into buffer. An unknown name leaves the buffer unchanged.
void TRndShaderPak::ReadEntry(const char* filename, char* buffer) // FUNCTION: SHH 0x11155b80
{
	StrCpy(szConvertBuffer, filename);
	_strupr(szConvertBuffer);




	TIDString hashedEntry(szConvertBuffer);
	TPakFileEntry entry;
	if (!m_entries.Find(entry, hashedEntry.ToUlong()))
		return;
	unsigned int curPos = StdFile::Pos(m_pakHandle);
	unsigned int length = StdFile::Length(m_pakHandle);
	int seekDist = entry.filePos - curPos;

	StdFile::Seek(m_pakHandle, SeekPosStart, entry.filePos);


















	ASSERTMSG(entry.fileSize > 0, "Trying to load a missing resource!");
	StdFile::SetFileCompressionType(m_pakHandle, COMP_NONE);
	if (entry.fileSize > 0)
		StdFile::Serialize(m_pakHandle, entry.fileSize, buffer);





}
// Closes the pak file and forgets its entries; shaders that were already loaded stay.
void TRndShaderPak::Close() // FUNCTION: SHH 0x11155d20
{
	StdFile::Close(m_pakHandle);
	m_entryNames.Clear();
	m_entries.Clear();
}

// Releases the pak's shaders and name tables. Entries that Load skipped have uninitialised name pointers.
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

#include "../../../StdOS/PC/StdFilePC.h"
#include <stdio.h>
// Name invented. The pak data is aligned to PAK_ALIGNMENT bytes; on PC that is 1, so the alignment folds to a copy.
#define PAK_ALIGNMENT 1
#define PAK_ALIGN(pos) (((pos) + (PAK_ALIGNMENT - 1)) & ~(PAK_ALIGNMENT - 1))
// Packs the compiled shaders of a folder into SHADERS.PAK and lists them in Shaders.csv.
void TRndShaderPak::WriteShaderPak(const char* sourcePath, const char* pakPath, bool bRequiresEndianSwap) // FUNCTION: SHH 0x11155ea0
{
	TFileRefList vsoFiles;
	TFileRefList psoFiles;
	TFileRefList binFiles;
	TFileRefList filesToPak;
	GetFileList(TString(sourcePath), TString("*.pso"), psoFiles);
	filesToPak.Add(psoFiles);
	GetFileList(TString(sourcePath), TString("*.bin"), binFiles);
	filesToPak.Add(binFiles);
	GetFileList(TString(sourcePath), TString("*.vso"), vsoFiles);
	filesToPak.Add(vsoFiles);
	filesToPak.Sort(reinterpret_cast<TFileRefList::CmpProc>(CompareRefList));
	if (filesToPak.Length() == 0)
	{
		printf("No files found in the shader path provided: %s\n", sourcePath);
		return;
	}

	TPakFileEntry entry;
	TArray<TPakFileEntry> pakEntryArray;
	for (int i = 0; i < filesToPak.Length(); ++i)
	{
		TString filename(filesToPak[i]->name);
		MemSet(entry.fileName, 0, sizeof(entry.fileName));
		StrCpy(entry.fileName, filename.Left(filename.Length() - 4).GetBufPtr());
		if (StrICmp(".pso", filename.Right(4).GetBufPtr()) == 0)
			entry.type = RND_PIXELSHADER;
		else if (StrICmp(".vso", filename.Right(4).GetBufPtr()) == 0)
			entry.type = RND_VERTEXSHADER;
		else
			entry.type = RND_SHADERBIN;
		pakEntryArray.Add(entry);
	}

	int csvOffset = 0;
	const TStdFileHandle* pCsvFile = StdFile::Open(CreateAccess, *TString("%s\\%s", pakPath, "Shaders.csv"), false);
	const TStdFileHandle* pPakFile = StdFile::Open(CreateAccess, *TString("%s\\%s", pakPath, s_shaderPakFile), false);
	TArchiveWriteFile archive(pPakFile, false);
	archive.SetRequiresEndianSwap(bRequiresEndianSwap);

	TPakFileHeader header;
	StrCpy(header.header, "PAK_");
	header.version = 1;
	header.numFiles = pakEntryArray.Length();
	header.pad = 0;
	archive.Serialize(header.header, sizeof(header.header));
	archive << header.version;
	archive << header.numFiles;
	archive << header.pad;

	unsigned int filePos = header.numFiles * sizeof(TPakFileEntry) + sizeof(TPakFileHeader);
	unsigned int padding = PAK_ALIGN(filePos);
	padding -= filePos;
	filePos += padding;
	csvOffset = filePos;
	int unk1 = -3;
	for (int i = 0; i < pakEntryArray.Length(); ++i)
	{
		entry = pakEntryArray[i];
		entry.filePos = filePos;
		TString extension;
		if (entry.type == RND_PIXELSHADER)
			extension = ".pso";
		else if (entry.type == RND_VERTEXSHADER)
			extension = ".vso";
		else
			extension = ".bin";
		TString path = TString(sourcePath) + "\\" + TString(pakEntryArray[i].fileName) + extension;
		int fileSize = -1;
		fileSize = StdFile::Length(*path);
		if (fileSize > 0)
		{
			entry.fileSize = fileSize;
			filePos += fileSize;
			filePos = PAK_ALIGN(filePos);
			filePos = PAK_ALIGN(filePos);
		}
		else
		{
			entry.filePos = 0;
			entry.fileSize = -1;
		}
		archive.Serialize(entry.fileName, sizeof(entry.fileName));
		archive << entry.filePos;
		archive << entry.fileSize;
		archive << entry.type;
	}

	char* pPad = new char[padding];
	archive.Serialize(pPad, padding);
	delete[] pPad;

	TString line;
	for (int i = 0; i < pakEntryArray.Length(); ++i)
	{
		if (pakEntryArray[i].type == RND_VERTEXSHADER)
		{
			int breakHere = 0;
			breakHere++;
			breakHere += 10;
		}
		TString extension;
		if (pakEntryArray[i].type == RND_PIXELSHADER)
			extension = ".pso";
		else if (pakEntryArray[i].type == RND_VERTEXSHADER)
			extension = ".vso";
		else
			extension = ".bin";
		TString path = TString(sourcePath) + "\\" + TString(pakEntryArray[i].fileName) + extension;
		FILE* fp = 0;
		if (!StdFile::Exists(*path, false))
			Warning(WARNING_Programming, TString("File not found on disk: %s", pakEntryArray[i].fileName));
		if (pakEntryArray[i].fileSize > 0)
		{
			fp = fopen(*path, "rb");
			if (fp == 0)
				Abort(TErrorString("Error opening file to include in pak: %s", *path));
		}
		TString entryName = TString(pakEntryArray[i].fileName) + extension;
		entryName.ToLower();
		if (fp)
		{
			int fileSize = -1;
			int readSize = -1;
			fseek(fp, 0, SEEK_END);
			fileSize = ftell(fp);
			fseek(fp, 0, SEEK_SET);
			readSize = fileSize;
			char* pFileBuffer = new char[readSize];
			fread(pFileBuffer, 1, fileSize, fp);
			archive.Serialize(pFileBuffer, readSize);
			delete[] pFileBuffer;
			fclose(fp);
			FileData fileData;
			StdFile::TimeAndDate(sourcePath, &fileData);
			line.Set("%d,0x%p,\"%s\",%i,%i,%i/%i/%i %i:%02i\n", i, csvOffset, *entryName, pakEntryArray[i].type, fileSize, fileData.write.Year, fileData.write.Month, fileData.write.Day, fileData.write.Hour, fileData.write.Minute);
			StdFile::Serialize(pCsvFile, line.Length(), (void*)*line);
			csvOffset += readSize;
		}
		else
		{
			line.Set("%d,MISSING,\"%s\",\"%s\",%i\n", i, *sourcePath, *entryName, pakEntryArray[i].type);
			StdFile::Serialize(pCsvFile, line.Length(), (void*)*line);
		}
	}
	StdFile::Close(pPakFile);
	StdFile::Close(pCsvFile);
}

















































// Returns the size in bytes of a shader in the open pak, or 0 when it is not there. Upper and lower case make
// no difference.
unsigned int TRndShaderPak::GetEntrySize(const char* filename) // FUNCTION: SHH 0x11156f40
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

// FUNCTION: SHH 0x11157fb0 (no PDB evidence: ?Add@?$TArray@PAUTRefFile@@@@QAEXABU1@@Z) // The shared array template emits different copy, allocation or unwind instructions for this instance.

// FUNCTION: SHH 0x11158040 (no PDB evidence: ?Sort@?$TArray@PAUTRefFile@@@@QAEXP6AHPBQAUTRefFile@@0@Z@Z)

// FUNCTION: SHH 0x11158070 (no PDB evidence: ??0?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAE@XZ)

// FUNCTION: SHH 0x111580f0 ??1?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAE@XZ

// FUNCTION: SHH 0x11158200 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAEXXZ)

// FUNCTION: SHH 0x11158240 ?OnHeapReset@?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAEXXZ

// FUNCTION: SHH 0x11158320 ?Add@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEHABUTPakFileEntry@TRndShaderPak@@@Z

// FUNCTION: SHH 0x11158c90 (no PDB evidence: ?Sort@?$TArray@PAUTRefFile@@@@QAEXHHP6AHPBQAUTRefFile@@0@Z@Z)

// FUNCTION: SHH 0x11158da0 (no PDB evidence: ??$Add@PBQAUTRefFile@@@?$TArray@PAUTRefFile@@@@QAEXPBQAUTRefFile@@0@Z)

// FUNCTION: SHH 0x11158de0 (no PDB evidence: ?At@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEAAUTPakFileEntry@TRndShaderPak@@H@Z)

// FUNCTION: SHH 0x11158ed0 (no PDB evidence: ?Expand@?$TArray@UTPakFileEntry@TRndShaderPak@@@@AAEXH@Z)

// FUNCTION: SHH 0x11158f70 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTPakFileEntry@TRndShaderPak@@@@AAEXXZ)

// FUNCTION: SHH 0x11159450 ?SetAllocLength@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEXH@Z

// FUNCTION: SHH 0x11159680 ?Allocate@?$TArray@UTPakFileEntry@TRndShaderPak@@@@CAPAUTPakFileEntry@TRndShaderPak@@H@Z

// FUNCTION: SHH 0x11159890 (no PDB evidence: ?Erase@?$TArray@UTPakFileEntry@TRndShaderPak@@@@QAEXPAUTPakFileEntry@TRndShaderPak@@0@Z)


// Compiler-generated in this object:
// FUNCTION: SHH 0x11158470 ??_E?$TArray@UTPakFileEntry@TRndShaderPak@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11159b90 ??_E?$TArray@PAUTRndPShader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11159e40 ??_G?$TArray@PAUTRndVShader@@@@UAEPAXI@Z

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11157830 ?SetDivisor@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAEXI@Z
// FUNCTION: SHH 0x11157a10 ?Insert@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE_NIUTPakFileEntry@TRndShaderPak@@@Z
// FUNCTION: SHH 0x11157ab0 ?Find@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE_NAAUTPakFileEntry@TRndShaderPak@@I@Z
// FUNCTION: SHH 0x11157b50 ?Clear@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAEXXZ
// FUNCTION: SHH 0x11157bf0 ?Clear@?$TArray@PAUTRndPShader@@@@QAEXXZ
// FUNCTION: SHH 0x11157c70 ?Add@?$TArray@PAUTRndPShader@@@@QAEHABQAUTRndPShader@@@Z
// FUNCTION: SHH 0x11157dd0 ?Clear@?$TArray@PAUTRndVShader@@@@QAEXXZ
// FUNCTION: SHH 0x11157e50 ?Add@?$TArray@PAUTRndVShader@@@@QAEHABQAUTRndVShader@@@Z
// FUNCTION: SHH 0x111584b0 ??0iterator@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x11158500 ??Eiterator@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x11158570 ??Eiterator@?$THash@UTPakFileEntry@TRndShaderPak@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x11158640 ?FindItem@?$THash@UTPakFileEntry@TRndShaderPak@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x11158700 ?AllocNode@?$THash@UTPakFileEntry@TRndShaderPak@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x11158780 ?FreeNode@?$THash@UTPakFileEntry@TRndShaderPak@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x11158810 ?At@?$TArray@PAUTRndPShader@@@@QAEAAPAUTRndPShader@@H@Z
// FUNCTION: SHH 0x11158900 ?Expand@?$TArray@PAUTRndPShader@@@@AAEXH@Z
// FUNCTION: SHH 0x111589a0 ?MoveToNewBuffer@?$TArray@PAUTRndPShader@@@@AAEXXZ
// FUNCTION: SHH 0x11158a50 ?At@?$TArray@PAUTRndVShader@@@@QAEAAPAUTRndVShader@@H@Z
// FUNCTION: SHH 0x11158b40 ?Expand@?$TArray@PAUTRndVShader@@@@AAEXH@Z
// FUNCTION: SHH 0x11158be0 ?MoveToNewBuffer@?$TArray@PAUTRndVShader@@@@AAEXXZ
// FUNCTION: SHH 0x11159050 ?SetAllocLength@?$TArray@PAUTRndPShader@@@@QAEXH@Z
// FUNCTION: SHH 0x11159200 ?Allocate@?$TArray@PAUTRndPShader@@@@CAPAPAUTRndPShader@@H@Z
// FUNCTION: SHH 0x11159250 ?SetAllocLength@?$TArray@PAUTRndVShader@@@@QAEXH@Z
// FUNCTION: SHH 0x11159400 ?Allocate@?$TArray@PAUTRndVShader@@@@CAPAPAUTRndVShader@@H@Z
// FUNCTION: SHH 0x111596d0 ?Erase@?$TArray@PAUTRndPShader@@@@QAEXPAPAUTRndPShader@@0@Z
// FUNCTION: SHH 0x111597b0 ?Erase@?$TArray@PAUTRndVShader@@@@QAEXPAPAUTRndVShader@@0@Z
// FUNCTION: SHH 0x111599a0 ??0?$THash@UTPakFileEntry@TRndShaderPak@@@@QAE@XZ
// FUNCTION: SHH 0x11159a10 ??0?$TArray@PAUTRndPShader@@@@QAE@XZ
// FUNCTION: SHH 0x11159a90 ?OnHeapSwitch@?$TArray@PAUTRndPShader@@@@UAEXXZ
// FUNCTION: SHH 0x11159ad0 ?OnHeapReset@?$TArray@PAUTRndPShader@@@@UAEXXZ
// FUNCTION: SHH 0x11159bd0 ??1?$TArray@PAUTRndPShader@@@@UAE@XZ
// FUNCTION: SHH 0x11159cc0 ??0?$TArray@PAUTRndVShader@@@@QAE@XZ
// FUNCTION: SHH 0x11159d40 ?OnHeapSwitch@?$TArray@PAUTRndVShader@@@@UAEXXZ
// FUNCTION: SHH 0x11159d80 ?OnHeapReset@?$TArray@PAUTRndVShader@@@@UAEXXZ
// FUNCTION: SHH 0x11159e80 ??1?$TArray@PAUTRndVShader@@@@UAE@XZ
