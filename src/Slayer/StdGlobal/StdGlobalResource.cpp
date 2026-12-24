#include "XMLHeader.h"
#include "StdGlobalResource.h"
#include "StdGlobalStream.h"
#include "EGInterface.h"
#include "../Standard/StdTimer.h"
#include "../Standard/StdMem_util.h"
#include "Material/RndSTImageBase.h"
#include "StdGlobalParams.h"
#include "StdDynArray.hpp"
#include "../Standard/StdTextReader.h"
#include "../StdAssetManagement/AssetTree.h"
#include "../StdOS/PC/StdThreading_PCXbox.h"
#include "../StdOS/StdThreading.h"
#include "StdSlayEdStreamingCache.h"
#include <math.h>
#include <stdio.h>
#include "../Standard/StdMalloc.h"
#include "../StdOS/PC/StdFilePC.h"
bool TResourceManager::s_bUseResourceManager = true;
static unsigned char* s_pAlignedReadBuffer;
TResourceManager::TAssetStatCallback TResourceManager::m_callbackStat[RESOURCETYPE_COUNT];
TResourceManager::TInitCallback TResourceManager::m_callbackInit[RESOURCETYPE_COUNT];
bool TResourceManager::m_assetIsStandardText[RESOURCETYPE_COUNT];
bool TResourceManager::m_assetIsRawData[RESOURCETYPE_COUNT];
TResourceManager::TUnloadCallback TResourceManager::m_callbackUnload[RESOURCETYPE_COUNT];
bool TResourceManager::m_assetRequiresEndianSwap[RESOURCETYPE_COUNT];
bool TResourceManager::m_callbackCanBeImmediateApplied[RESOURCETYPE_COUNT];
TResourceManager::TLoadCallback TResourceManager::m_callbackLoad[RESOURCETYPE_COUNT];
bool TResourceManager::m_callbackIsInitialized[RESOURCETYPE_COUNT];
TResourceManager::TMapUnloadCallback TResourceManager::m_callbackMapUnload[RESOURCETYPE_COUNT];
TResourceManager* s_pResMgr = 0;
TResourceManager::TDependencyCallback TResourceManager::m_callbackDep[RESOURCETYPE_COUNT];
unsigned __int64 s_clocksStart = 0;
enum { RESOURCEFLAG_PLATFORM_XENON = 4, RESOURCEFLAG_PLATFORM_PS3 = 8, RESOURCEFLAG_PLATFORM_ALL = 0xe, RESOURCEFLAG_FORCE_LOOSE = 0x2000 };
bool TResourceManager::m_callbackSystemInitialized = false;
bool s_bUnloadingMap = false;
static float s_gameTitleMemoryBudget[MEMORYGROUP_MAX] = { 175.0f, 50.0f, 25.0f, 10.0f, 5.0f, 10.0f, 10.0f, 15.0f, 100.0f, 0.0f, 0.0f };
TSynchronizationEvent* TResourceManager::s_pIOSyncEvent = 0;
unsigned int TResourceManager::s_streamingThread = 0;
static unsigned int s_iLevelResIndexBegin = 0;
TResource_Base* s_pLastResToLoad = 0;
#include "../Standard/StdFileHandle.h"
bool g_isThisProgramExemptFromPrecaching = true;
inline bool TFileName::IsValidPath() const { return pathIndex != -1; }
const TResource<void> TResource<void>::Null; // GLOBAL: SHH 0x11df3a0c
enum { PACKED_ASSET_PAD_BYTES = 2048, RESOURCE_KEY_GROUP_SHIFT = 24, MAX_SEGMENT_INIT_STACK = 64, PAK_FILE_VERSION = 1 };
#define RunningFromMainThread (Threading_GetCurrentThreadIndex() == 0)





// Start of a .pak file. The entry table follows it.
struct TPakFileHeader
{
	char header[4]; unsigned int version; unsigned int numFiles; unsigned int pad;
};
struct TPakFileEntry
{
	char fileName[64]; unsigned int flags; float origSize; unsigned int filePos;
	unsigned int fileSize; short streamGroup; unsigned short type; unsigned int unCompressedSize;
};
static const char* s_resourceFlagNames[15] = {
	"resourceflag_precached", "resourceflag_platform_pc", "resourceflag_platform_x360",
	"resourceflag_platform_ps3", "resourceflag_compressed", "resourceflag_streaming",
	"resourceflag_scriptbound", "resourceflag_has_instances", "resourceflag_globalpak",
	"resourceflag_missing", "resourceflag_ignore", "resourceflag_dead",
	"resourceflag_nofailmessage", "resourceflag_noautoload", "resourceflag_xboxcompressed"
};
static const char* s_pakFlagNames[] = { "PreCached", "PC", "X360", "PS3", "Compressed", "Streaming", "ScriptBound", "Has Instances", "GlobalPak", "Missing", "Ignored", "Dead", "", "NoAutoLoad", "XboxCompressed" }; // GLOBAL: SHH 0x118ffaac














































static TArray<TString> s_looseAssetOnlyFiles; // GLOBAL: SHH 0x11df3a10
// Drops the mips of a texture that exceed the size limit, in the header only. Returns the smaller file size.
int AdjustTextureSizeForDownresing(int nSize, TSYTImageHeader& header) // FUNCTION: SHH 0x10f11d20
{
	bool bAutoDownRes = IStandard->base.pIF->pDynamicParams->AutoDownResTextures > 0;
	bool bSkipMip = IStandard->base.pIF->pStaticParams->skipFirstTextureMIP < 4096;
	unsigned int autoDownResLimit = IStandard->base.pIF->pDynamicParams->AutoDownResTextures;
	unsigned int mipLimit = IStandard->base.pIF->pStaticParams->skipFirstTextureMIP;
	unsigned int nOrigMips = header.m_NumMipmap;
	bool skippedFirst = false;
	unsigned int nLevelsSkipped = 0;

	if (bAutoDownRes)
	{
		while (header.m_NumMipmap > 1 && (header.m_Width > autoDownResLimit || header.m_Height > autoDownResLimit))
		{
			++nLevelsSkipped;
			--header.m_NumMipmap;
			header.m_Width >>= 1;
			header.m_Height >>= 1;
		}
	}
	else if (nOrigMips > 1 && (header.m_Width >= mipLimit || header.m_Height >= mipLimit))
	{
		skippedFirst = true;
		--header.m_NumMipmap;
		header.m_Width >>= 1;
		header.m_Height >>= 1;
	}

	for (unsigned int i = 0; i < nOrigMips; ++i)
	{
		if (skippedFirst && i == 0)
		{
			unsigned int w, h;
			header.ComputeMipmapDim(i, &w, &h);
			unsigned int pitch;
			switch (header.m_DataType)
			{
			case 0:
				pitch = w * 4;
				break;
			case 1:
				pitch = w / 2;
				break;
			case 3:
			case 5:
				pitch = w;
				break;
			default:
				pitch = 0;
				break;
			}
			pitch *= 2;
			h *= 2;
			nSize -= pitch * h;
		}
		else if (nLevelsSkipped && static_cast<int>(nLevelsSkipped - i) > 0)
		{
			unsigned int w, h;
			header.ComputeMipmapDim(0, &w, &h);
			unsigned int pitch;
			switch (header.m_DataType)
			{
			case 0:
				pitch = w * 4;
				break;
			case 1:
				pitch = w / 2;
				break;
			case 3:
			case 5:
				pitch = w;
				break;
			default:
				pitch = 0;
				break;
			}
			pitch = static_cast<unsigned int>(pitch * pow(2.0, static_cast<double>(nLevelsSkipped - i)));
			h = static_cast<unsigned int>(h * powl(2.0, static_cast<double>(nLevelsSkipped - i)));

			nSize -= pitch * h;
		}
	}
	return nSize;
}

// Returns true for a texture that is not compressed. Flag 0x4000 marks files compressed for the Xbox 360.
bool ShouldApplyDownRes(TResource_Base& resource) // FUNCTION: SHH 0x10f120a0
{
	if (resource.GetType() == RESOURCETYPE_TEXTURE &&
		!(resource.m_flags & RESOURCEFLAG_NO_DOWNRES) &&
		!(resource.m_flags & RESOURCEFLAG_ALREADY_DOWNRESSED))
		return true;
	return false;
}


















































































































// Returns the memory report category for a resource type. Only animations, Havok collision, Havok data and
// skinned models have one of their own.
EUntrackedMemCat TResourceManager::GetUntrackedCategory(unsigned int resType) // FUNCTION: SHH 0x10f120e0
{
	switch (resType)
	{
	case RESOURCETYPE_SKELETON_ANIM:
		return UNTRACKED_HavokAnim;
	case RESOURCETYPE_HAVOK_COLLISION:
		return UNTRACKED_HavokCollision;
	case RESOURCETYPE_HAVOK_DATA:
		return UNTRACKED_HavokData;
	case RESOURCETYPE_SKELETON_MODEL:
		return UNTRACKED_SkinnedModel;
	default:
		return UNTRACKED_Uncategorized;
	}
}
// Names a resource type for the memory report, which passes a category instead and so always gets "Unknown".
const char* TResourceManager::GetUntrackedCategoryName(unsigned int resType) // FUNCTION: SHH 0x10f12150
{
	switch (resType)
	{
	case RESOURCETYPE_SKELETON_ANIM:
		return "Animation";
	case RESOURCETYPE_HAVOK_COLLISION:
		return "Havok Collision";
	case RESOURCETYPE_HAVOK_DATA:
		return "Havok Data";
	case RESOURCETYPE_SKELETON_MODEL:
		return "Models";
	default:
		return "Unknown";
	}
}



// Reads the header of a texture from its own file on disk. Returns false if the file can't be opened or read.
bool Report_LoadTextureHeader(const TResource_Base& res, TSYTImageHeader& header) // FUNCTION: SHH 0x10f121c0
{
	TFileName path;
	IStandard->base.pIF->pRes->QueryPath(res.m_filename.ToCharPtr(), res.m_type, path);

	bool bSuccess = false;
	const TStdFileHandle* hFile = StdFile::Open(ReadAccess, path.GetFilePath(KEEP_EXT), false);
	if (!StdFile::GetError(hFile))
	{
		StdFile::Serialize(hFile, sizeof(header), &header);
		bSuccess = StdFile::GetError(hFile) == 0;
		StdFile::Close(hFile);
	}
	return bSuccess;
}

// Requests every asset listed in global_resources.cfg. A line holds a file name, or the start of a path plus
// '*' and extension, and optional flags like "resourceflag_streaming". Does nothing if the game uses pak files.
void TResourceManager::PreCacheGlobalResources() // FUNCTION: SHH 0x10f122b0
{
	if (IsPackMode())
		return;
	bool bWasInGlobalPhase = m_bIsGlobalPreCachePhase;
	if (!bWasInGlobalPhase)
		m_bIsGlobalPreCachePhase = true;
	char extensions[45][10] = { 0 };
	for (int i = 0; i < 45; ++i)
	{
		StrCpy(extensions[i], QueryResourceTypeExtension(i));
		if (!StrNICmp(extensions[i], ".x2_", 4))
			StrCpy(&extensions[i][1], &extensions[i][4]);
		else if (!StrNICmp(extensions[i], ".p3_", 4))
			StrCpy(&extensions[i][1], &extensions[i][4]);
		else if (!StrNICmp(extensions[i], ".ps3_", 5))
			StrCpy(&extensions[i][1], &extensions[i][5]);
	}
	TTextReaderParams textparams("", "'\"", " \t", "#");
	textparams.bIgnoreEmptyLines = textparams.bConvertToLowerCase = true;
	TResource<TTextReader> pReader;
	IStandard->base.pIF->pRes->PreCache(pReader, "global_resources.cfg", RESOURCETYPE_STANDARDTEXT, 0);
	IStandard->base.pIF->Res()->Lock(pReader.m_pResBase, &textparams);
	if (pReader.IsPtrValid())
	{
		TArray<TFileName> matches;
		char file[1024];
		for (unsigned int iLine = 0; iLine < pReader->nLines; ++iLine)
		{
			StrNCpy(file, pReader->GetLineString(iLine, 0), 1024);
			unsigned int type = 0;
			unsigned int flags = 0;
			for (unsigned int i = 0; i < 45; ++i)
			{
				const char* ext = extensions[i];
				unsigned int fileLen = StrLen(file);
				unsigned int extLen = StrLen(ext);
				if (extLen > 0 && fileLen > extLen && !StrICmp(&file[fileLen - extLen], ext))
				{
					type = i;
					file[fileLen - extLen] = 0;
					break;
				}
			}
			int numStrings = pReader->GetLineStringCount(iLine);
			for (unsigned int iString = 1; iString < static_cast<unsigned int>(numStrings); ++iString)
			{
				const char* str = pReader->GetLineString(iLine, iString);
				bool found = false;
				for (unsigned int iFlag = 0; iFlag < 15; ++iFlag)
				{
					if (!StrCmp(s_resourceFlagNames[iFlag], str))
					{
						flags |= (1 << iFlag);
						found = true;
						break;
					}
				}
			}
			if (StrStr(file, "*"))
				m_pTree->QueryWildcards(file, type, matches);
			else
				matches.Add(file);
			unsigned int numMatches = matches.Length();
			for (unsigned int i = 0; i < numMatches; ++i)
				PreCache(matches[i].GetFile(REMOVE_EXT), type, flags);
			matches.Clear();
		}
	}
	IStandard->base.pIF->Res()->Unlock(pReader.m_pResBase, false, false);
	if (!bWasInGlobalPhase)
		m_bIsGlobalPreCachePhase = false;
}



























// Starts the phase in which resources can be requested; DonePreCaching() ends it.
void TResourceManager::BeginPreCaching() // FUNCTION: SHH 0x10f12940
{
	m_isPrecaching = true;
}
// Ends the precache phase: sets up streaming and loads the resources, or writes pak files and quits the game.
void TResourceManager::DonePreCaching() // FUNCTION: SHH 0x10f12960
{

	ConsolidateStreamingResources();


	RegisterStreamingResources();




	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableStreaming && IStandard->base.pIF->pStreamMgr)

		IStandard->base.pIF->pStreamMgr->InitStreamGroups();


	m_isPrecaching = false;



	if (IStandard->base.pIF->pStaticParams->logLock)
	{
		for (unsigned int i = 0; i < m_numResources; ++i)
		{
			TResource_Base& res = m_resources[i];
			Log(TString("ResMgr Precache <idx=%3d> <res->m_type=%2d, %s> %s", i, res.m_type, QueryResourceTypeExtension(res.m_type), res.m_filename.ToCharPtr()));
		}
	}


























	HandlePakCreation();
	LoadAllResources(false);

}
// Turns a missing streaming material or texture into a global resource. Aborts for any other type.
void TResourceManager::HandleMissingStreamingResource(const TIDString filename, unsigned int type, unsigned int& flags, int& streamGroup) // FUNCTION: SHH 0x10f12b00
{

	TString resourceName = filename.ToString();
	resourceName.Append(QueryResourceTypeExtension(type));
	resourceName.ToLower();

	ASSERTMSG(flags & RESOURCEFLAG_STREAMING, TErrorString("How did \"%s\" get to be considered a missing streaming resource?", resourceName.GetBufPtr()));


	flags &= ~RESOURCEFLAG_STREAMING;
	streamGroup = GlobalStreamingGroup;

	if (type == RESOURCETYPE_MATERIAL || type == RESOURCETYPE_TEXTURE)
	{

		TString message(*TString("\"%s\" was set to stream, but this resource can not be found.", resourceName.GetBufPtr()));

		message.Append(*TString(" We will use the global \"%s\" resource instead.", type == RESOURCETYPE_MATERIAL ? "missing_material" : "missing_texture"));
		IStandard->base.pIF->pStreamMgr->StreamingLog(message);
		Log(message.GetBufPtr());
	}
	else
	{

		Abort(TErrorString("Streaming resource \"%s\" not found! There is no way to load or stream this resource!", resourceName.GetBufPtr()));
	}

}

// Requests the files a resource needs, unless it is from a pak. Only models and scenes warn of missing ones.
void TResourceManager::PreCacheDependencies(TResource_Base& resource) // FUNCTION: SHH 0x10f12db0
{
	if (resource.m_pakFilePos)
		return;

	TArray<TFileDependency> fileDependencies;
	BeginStreamGroup(resource.m_streamGroup);
	GetDependencies(&resource, fileDependencies);
	EndStreamGroup();

	int numDeps = fileDependencies.Length();
	for (int i = 0; i < numDeps; ++i)
	{
		TFileDependency& dep = fileDependencies.At(i);
		bool bPreCache = true;
		BeginStreamGroup(dep.m_iStreamGroup);
		TResource_Base* pRes = FindResource(dep.m_strFileName, dep.m_iFileType);
		EndStreamGroup();
		if (pRes)
			continue;

		if (dep.m_iFileType != RESOURCETYPE_GAT && dep.m_iFileType != RESOURCETYPE_HAVOK_COLLISION && dep.m_iFileType != RESOURCETYPE_HAVOK_DATA)
		{
			TFileName fullPath;
			IStandard->base.pIF->pRes->QueryPath(dep.m_strFileName.ToCharPtr(), dep.m_iFileType, fullPath);
			TString depName(fullPath.GetPathFromIndex());
			if (depName.IsEmpty())
			{
				depName.Set(dep.m_strFileName.ToCharPtr());
				depName.Append(IStandard->base.pIF->pRes->QueryResourceTypeExtension(dep.m_iFileType));
				depName.ToLower();
				TString resName;
				resName.Set(resource.m_filename.ToCharPtr());
				resName.Append(IStandard->base.pIF->pRes->QueryResourceTypeExtension(resource.m_type));
				resName.ToLower();
				if (!(resource.m_type & RESOURCETYPE_SKELETON_ANIM))
					Warning(WARNING_MiscArt, *TString("MISSING \"%s\" expects to find \"%s\", but didn't.", resName.GetBufPtr(), depName.GetBufPtr()));
				bPreCache = false;
			}
		}
		if (bPreCache)
		{
			BeginStreamGroup(dep.m_iStreamGroup);
			unsigned int prevNum = m_numResources;
			TResource_Base* pDepRes = PreCache(dep.m_strFileName, dep.m_iFileType, resource.m_flags & RESOURCEFLAG_FORCE_LOOSE);
			if (resource.m_flags & RESOURCEFLAG_FORCE_LOOSE)
			{
				if (prevNum != m_numResources)
					pDepRes->m_flags |= RESOURCEFLAG_FORCE_LOOSE;
			}
			else
				pDepRes->m_flags &= ~RESOURCEFLAG_FORCE_LOOSE;
			EndStreamGroup();
		}
	}
}



























// Looks up a registered resource by name and type: first the global one, then, with streaming enabled, the one
// in the current stream group. Returns NULL if there is none; nothing is loaded.
TResource_Base* TResourceManager::FindResource(const TIDString& filename, unsigned int type) // FUNCTION: SHH 0x10f13230
{
	TResource_Base* pResult = 0;
	if (filename.IsEmpty())
		return pResult;

	unsigned int key = (unsigned int)(filename.ToUlong() + type);
	pResult = m_resourceHash.Find(key);

	if (pResult)
		return pResult;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableStreaming)
	{
		int streamGroup = QueryStreamingGroup();
		unsigned int streamKey = ((streamGroup + 1) << RESOURCE_KEY_GROUP_SHIFT) + key;
		pResult = m_resourceHash.Find(streamKey);
		if (pResult)
			return pResult;
	}
	return pResult;
}





























// Appends a batch of resources to the table and enters them in the lookup. The lookup points at the caller's
// array, not at the copies in the table, so that array has to stay alive.
void TResourceManager::AddResourceBatch(TArray<TResource_Base>& dBatchResources) // FUNCTION: SHH 0x10f13350
{
	if (m_numResources + dBatchResources.Length() >= MAX_RESOURCES)
	{
		Abort(TErrorString("Reached maximum number of resources (%d).", MAX_RESOURCES));
		return;
	}
	TTimerManager::PushTimer(__FILE__, __LINE__, "AddResFromPakEntry");
	MemCpy(&m_resources[m_numResources], &dBatchResources[0], sizeof(TResource_Base) * dBatchResources.Length());
	for (unsigned int iRes = 0; iRes < (unsigned int)dBatchResources.Length(); ++iRes)
	{
		TResource_Base& res = dBatchResources[iRes];
		unsigned int key = (unsigned int)(res.m_filename.ToUlong() + res.m_type +
			(unsigned int)((res.m_streamGroup + 1) << RESOURCE_KEY_GROUP_SHIFT));
		m_resourceHash.Insert(key, &res);
	}
	m_numResources += dBatchResources.Length();








	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Registers a new resource without loading it. With streaming enabled, a sector, model, material or texture
// inside a stream group is marked for streaming. Aborts when the table of 10000 is full.
TResource_Base* TResourceManager::AddResource(const TIDString& filename, unsigned int type, unsigned int flags) // FUNCTION: SHH 0x10f13530
{
	if (m_numResources >= MAX_RESOURCES)
	{
		Abort(TErrorString("Reached maximum number of resources (%d).", MAX_RESOURCES));
		return 0;
	}
	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugLoadResource.IsEmpty())
	{
		TString strFilename("%s%s", filename.ToCharPtr(), QueryResourceTypeExtension(type));
		if (StrICmp(*strFilename, *IStandard->base.pIF->pStaticParams->strDebugLoadResource) == 0)
		{
			ASSERTMSG(0, "Adding debug resource");
		}
	}
	int streamGroup = -1;
	int size = 0;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableStreaming &&
		(type == RESOURCETYPE_TEXTURE || type == RESOURCETYPE_MATERIAL || type == RESOURCETYPE_MODEL || type == RESOURCETYPE_SECTOR))
	{
		streamGroup = QueryStreamingGroup();
		if (streamGroup != -1)
		{
			flags |= RESOURCEFLAG_STREAMING;
			if (m_numStreamGroups <= streamGroup)
				m_numStreamGroups = streamGroup + 1;
			if (IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty() && !IStandard->base.pIF->pStaticParams->emulateStreaming && !IStandard->base.pIF->pStaticParams->setPackMode)
			{
				TFileName fullPath;
				if (QueryPath(filename.ToCharPtr(), type, fullPath))
				{
					if (type == RESOURCETYPE_MODEL && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
						fullPath.SetExt("pc_mdl");
					const TStdFileHandle* hFile = StdFile::Open(ReadAccess, fullPath.GetFullFilePath(), false);




































					ASSERTMSG(hFile, TErrorString("The asset tree claims file '%s' exists, but this isn't found on disk!  Make sure you've run assetscanner on your latest \\engine folder", fullPath.GetFilePath(KEEP_EXT)));
					size = StdFile::Length(hFile);
					flags |= hFile->unk153 ? RESOURCEFLAG_NO_DOWNRES : 0;
					StdFile::Close(hFile);
				}
				else
					HandleMissingStreamingResource(filename, type, flags, streamGroup);
			}
		}
	}
	if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->setPackMode)
	{
		if (((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableStreaming) ||
			(IStandard->base.pIF->pStaticParams && (IStandard->base.pIF->pStaticParams->skipFirstTextureMIP < 4096 || IStandard->base.pIF->pDynamicParams->AutoDownResTextures))) &&
			(type == RESOURCETYPE_TEXTURE || type == RESOURCETYPE_MATERIAL || type == RESOURCETYPE_MODEL || type == RESOURCETYPE_SECTOR) &&
			!size &&
			IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logXML &&
			IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty() && !IStandard->base.pIF->pStaticParams->emulateStreaming && !IStandard->base.pIF->pStaticParams->setPackMode)
		{
			TFileName fullPath;
			if (QueryPath(filename.ToCharPtr(), type, fullPath))
			{
				if (type == RESOURCETYPE_MODEL && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
					fullPath.SetExt("pc_mdl");
				const TStdFileHandle* hFile = StdFile::Open(ReadAccess, fullPath.GetFullFilePath(), false);






























				ASSERTMSG(hFile, TErrorString("The asset tree claims file '%s' exists, but this isn't found on disk!  Make sure you've run assetscanner on your latest \\engine folder", fullPath.GetFilePath(KEEP_EXT)));
				size = StdFile::Length(hFile);
				StdFile::Close(hFile);
			}
		}
		if (GetUntrackedCategory(type) != UNTRACKED_Uncategorized && (float)size == 0.0)
		{
			TFileName fullPath;
			if (QueryPath(filename.ToCharPtr(), type, fullPath))
			{
				if (type == RESOURCETYPE_MODEL && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
					fullPath.SetExt("pc_mdl");
				const TStdFileHandle* hFile = StdFile::Open(ReadAccess, fullPath.GetFullFilePath(), false);
















				ASSERTMSG(hFile, TErrorString("The asset tree claims file '%s' exists, but this isn't found on disk!  Make sure you've run assetscanner on your latest \\engine folder", fullPath.GetFilePath(KEEP_EXT)));
				size = StdFile::Length(hFile);
				StdFile::Close(hFile);
			}
		}
	}
	if (!Mem_IsInLevelHeap() && !(flags & RESOURCEFLAG_STREAMING))
		flags |= RESOURCEFLAG_GLOBALPAK;
	unsigned int key = (unsigned int)(filename.ToUlong() + type + (unsigned int)((streamGroup + 1) << RESOURCE_KEY_GROUP_SHIFT));
	QueryPath(filename.ToCharPtr(), type, m_resources[m_numResources].m_resourceManagerFilename);
	TResource_Base* pRes = &m_resources[m_numResources];
	pRes->m_filename = filename;
	pRes->m_type = type;
	pRes->m_lockCount = 0;
	pRes->m_streamGroup = streamGroup;
	pRes->m_flags = flags & ~RESOURCEFLAG_PLATFORM_ALL;
	pRes->m_pData = 0;
	pRes->m_pStreamedData = 0;
	pRes->m_origSize = (float)size;
	pRes->m_fileSize = size;
	pRes->m_pakFilePos = 0;
	pRes->m_unCompressedSize = size;


























	ASSERT(size >= 0 && size < 100000000);
	pRes->m_refinementCategory = 0;
	pRes->m_hasBeenLoaded = false;
	m_resourceHash.Insert(key, pRes);
	m_numResources++;
	return pRes;
}










// Returns the table entry of a resource; the data is not loaded by this call. A resource that is not known yet
// is registered, but not during the game's precache phase, unless precaching is disabled. Returns NULL for an
// empty name, for an unknown resource that was not registered, or for one missing from the pak files when the
// game runs from them.
TResource_Base* TResourceManager::GetResource(const TIDString& filename, unsigned int type) // FUNCTION: SHH 0x10f14030
{
	if (filename.IsEmpty())
		return 0;

	TResource_Base* pRes = FindResource(filename, type);
	if (!pRes)
	{
		if (m_eResourceManagerMode == eGame && !m_debugLock)
		{
			TString resourceName = filename.ToString();
			resourceName.Append(QueryResourceTypeExtension(type));
			resourceName.ToLower();
			if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->bDisablePrecache)
			{
				if (QueryResourceExists(filename.ToCharPtr(), type))
				{




					ASSERTMSG(0, *TString("%s needs to be registered with the Resource Manager during the precache phase so it can be placed on the final game disc.", resourceName.GetBufPtr()));
				}
			}
		}

		if (m_isPrecaching && !m_debugLock)
		{
			if (g_isThisProgramExemptFromPrecaching)
				pRes = PreCache(filename, type, 0);
			else if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->bDisablePrecache)
				pRes = PreCache(filename, type, 0);
		}
		else if (!IsPackMode())
		{
			pRes = AddResource(filename, type, RESOURCEFLAG_PLATFORM_ALL);
		}
		else if (!m_debugLock && QueryResourceExists(filename.ToCharPtr(), type))
		{
			Log(TErrorString("WARNING: Attempting to retrieve resource that was not in the pack files. %s of type %d", filename.ToCharPtr(), type));
		}
	}
	return pRes;
}











































// Marks a resource as disabled, so Lock() no longer loads it. Unknown names are ignored.
void TResourceManager::DisableResource(const TIDString& filename, unsigned int type) // FUNCTION: SHH 0x10f14430
{
	TResource_Base* pResource = FindResource(filename, type);
	if (pResource)
		DisableResource(pResource);
}


// Marks a resource as disabled, so Lock() no longer loads it. Data already in memory stays.
void TResourceManager::DisableResource(TResource_Base* pResource) // FUNCTION: SHH 0x10f14470
{
	ASSERT(pResource);
	pResource->m_flags |= RESOURCEFLAG_DISABLED;
}








// Disables every resource whose loaded data is at this address. A NULL address matches nothing.
void TResourceManager::DisableResource(void* pData) // FUNCTION: SHH 0x10f144c0
{
	for (unsigned int i = 0; i < m_numResources; ++i)
	{
		if (pData && m_resources[i].m_pData == pData)
			DisableResource(&m_resources[i]);
	}
}

// Registers a resource for loading by its file name, ignoring the path and the extension. Returns NULL if it is
// missing from the pak files.
TResource_Base* TResourceManager::PreCache(const TFileName& filename, unsigned int type, unsigned int flags) // FUNCTION: SHH 0x10f14530
{
	return PreCache(TIDString(filename.GetFile(REMOVE_EXT)), type, flags);
}
// Reports a resource and its dependencies to SlayEd's cache: sectors, models, materials and textures only.
void TResourceManager::RecursiveSendDependenciesToSlayEd(const TIDString& filename, unsigned int type, int nDepth) // FUNCTION: SHH 0x10f145b0
{
	if (type == RESOURCETYPE_SECTOR || type == RESOURCETYPE_MODEL || type == RESOURCETYPE_MATERIAL || type == RESOURCETYPE_TEXTURE)
		m_pSlayEdStreamingCacheManager->SetPreCachedAsset(filename, type, nDepth);

	if (type != RESOURCETYPE_TEXTURE)
	{
		TResource_Base aResource;
		aResource.m_filename = filename;
		aResource.m_type = type;

		TArray<TFileDependency> aDependencies;
		GetDependencies(&aResource, aDependencies);
		for (int i = 0, nDependencies = aDependencies.Length(); i < nDependencies; ++i)
			RecursiveSendDependenciesToSlayEd(aDependencies[i].m_strFileName, aDependencies[i].m_iFileType, nDepth);
	}
}











// Sets the editor's streaming cache. While one is set, PreCache() reports sectors, models, materials and
// textures to it, including those that the requested resource depends on.
void TResourceManager::SetSlayEdStreamingCacheManager(TSlayEdStreamingCacheManager* pStreamingCacheManager) // FUNCTION: SHH 0x10f14730
{
	m_pSlayEdStreamingCacheManager = pStreamingCacheManager;
}
// Returns the streaming cache of the SlayEd editor, or NULL if none is set.
TSlayEdStreamingCacheManager* TResourceManager::GetSlayEdStreamingCacheManager() // FUNCTION: SHH 0x10f14750
{
	return m_pSlayEdStreamingCacheManager;
}
// Registers a resource and what it depends on for loading. Returns NULL if it is missing from the pak files.
TResource_Base* TResourceManager::PreCache(const TIDString& filename, unsigned int type, unsigned int flags) // FUNCTION: SHH 0x10f14770
{
	if (0 == filename.ToUlong())
		return 0;
	if (m_pSlayEdStreamingCacheManager)
		RecursiveSendDependenciesToSlayEd(filename, type, 0);
	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugPrecacheResource.IsEmpty())
	{
		if (!StrICmp(filename.ToCharPtr(), IStandard->base.pIF->pStaticParams->strDebugPrecacheResource.GetBufPtr()))
		{
			ASSERTMSG(0, "Pre-caching debug resource");
		}
	}
	TResource_Base* resource = FindResource(filename, type);
	if (IsPackMode() && !resource)
	{
		if (QueryResourceExists(filename.ToCharPtr(), type))
		{



			ASSERTMSG(0, TErrorString("Attempting to add resource %s in pak mode - this resource should be in the pak files!", filename.ToCharPtr()));
		}
		return 0;
	}
	if (resource && (flags & 0x2000))
		resource->m_flags |= 0x2000;
	if (resource)
		return resource;
	TString resourceName = filename.ToString();
	resourceName.Append(QueryResourceTypeExtension(type));
	resourceName.ToLower();
	if (m_eResourceManagerMode == eGame && !m_isPrecaching)
	{
		if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->bDisablePrecache)
		{
			bool bExists = QueryResourceExists(filename.ToCharPtr(), type);
			if (bExists)
			{














				ASSERTMSG(m_debugLock || ( m_isPrecaching || IsGameReinitializing() ), *TString("%s needs to be pre-cached BEFORE the PreCache phase is complete in order to be placed on the final game disc.", *resourceName));
			}
		}
		if (!m_debugOut)
			StdFile::Serialize(m_debugOut, resourceName.Length(), (void*)resourceName.GetBufPtr());
	}
	int streamGroup = QueryStreamingGroup();
	if (streamGroup != -1)
		resourceName.Append(*TString(" in stream group %d", streamGroup));
	flags |= 1;
	resource = AddResource(filename, type, flags);
	if (m_eResourceManagerMode != eToolDebug && !m_pSlayEdStreamingCacheManager)
		PreCacheDependencies(*resource);
	return resource;
}


































































































// Loads a resource from the current position in a pak file by calling the load function of its type. The data
// is unpacked with LZO if the resource is marked as compressed.
void TResourceManager::LoadFromPakFile(const TStdFileHandle* pakHandle, TResource_Base* resource, TTextReaderParams* textReaderParams) // FUNCTION: SHH 0x10f14d80
{
	TArchiveReadFile readArchive(pakHandle, false);



	ASSERTMSG(resource->m_fileSize > 0, "Trying to load a missing resource!");
	if (resource->m_fileSize > 0)
	{
		readArchive.SetFakeSize(resource->m_fileSize, 0);
		readArchive.SetRequiresEndianSwap(m_assetRequiresEndianSwap[resource->m_type]);
		ECompressionMethod compType = (resource->m_flags & RESOURCEFLAG_NO_DOWNRES) ? COMP_LZO : COMP_NONE;
		StdFile::SetFileCompressionType(pakHandle, compType);
		TFileName& resFile = resource->m_resourceManagerFilename;
		readArchive.SetFakeName(TString("%s", resFile.GetFullFilePath()));
		if (m_callbackLoad[resource->m_type])
		{
			if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugLoadResource.IsEmpty())
			{
				TString strFilename("%s%s", resource->m_filename.ToCharPtr(), QueryResourceTypeExtension(resource->m_type));
				if (!StrICmp(strFilename.GetBufPtr(), IStandard->base.pIF->pStaticParams->strDebugLoadResource.GetBufPtr()))
				{




















					ASSERTMSG(0, "Loading debug resource from pak");
				}
			}
			resource->m_pData = m_callbackLoad[resource->m_type](readArchive, resource->m_fileSize, resFile, textReaderParams);
		}
	}
}






















































































































































































// Loads a resource from the global pak file. When one load triggers another, the inner one puts the file
// position back for the outer one. A gap of up to 2048 bytes is read over instead of seeking. Returns true if
// the resource has data.
bool TResourceManager::LoadFromGlobalPakFile(const TStdFileHandle* pakHandle, TResource_Base* resource, TTextReaderParams* textReaderParams, int& bytesRead) // FUNCTION: SHH 0x10f150d0
{
	if (resource->m_pData)
		return true;
	static int s_globalPakLoadDepth = 0;
	++s_globalPakLoadDepth;
	if (RunningFromMainThread == false)
		s_pIOSyncEvent->WaitDone();
	StdFile::SetFileCompressionType(pakHandle, COMP_NONE);

	int filePos = StdFile::Pos(pakHandle);
	int seekDistance = resource->m_pakFilePos - filePos;
	if (seekDistance > 0 && seekDistance <= PACKED_ASSET_PAD_BYTES)
		StdFile::Serialize(pakHandle, seekDistance, s_pAlignedReadBuffer);
	else
		StdFile::Seek(pakHandle, SeekPosStart, resource->m_pakFilePos);

	LoadFromPakFile(pakHandle, resource, textReaderParams);
	s_pLastResToLoad = resource;
	if (--s_globalPakLoadDepth)
	{
		StdFile::SetFileCompressionType(pakHandle, COMP_NONE);
		StdFile::Seek(pakHandle, SeekPosStart, filePos);
	}

	bytesRead = resource->m_fileSize;
	return resource->m_pData != 0;
}















// Same as LoadFromGlobalPakFile(), but for the pak file of the current level. It counts its nested loads
// separately.
bool TResourceManager::LoadFromLevelPakFile(const TStdFileHandle* pakHandle, TResource_Base* resource, TTextReaderParams* textReaderParams, int& bytesRead) // FUNCTION: SHH 0x10f151e0
{
	if (resource->m_pData)
		return true;
	static int s_levelPakLoadDepth = 0;
	++s_levelPakLoadDepth;
	if (RunningFromMainThread == false)
		s_pIOSyncEvent->WaitDone();
	StdFile::SetFileCompressionType(pakHandle, COMP_NONE);

	int filePos = StdFile::Pos(pakHandle);
	int seekDistance = resource->m_pakFilePos - filePos;
	if (seekDistance > 0 && seekDistance <= PACKED_ASSET_PAD_BYTES)
		StdFile::Serialize(pakHandle, seekDistance, s_pAlignedReadBuffer);
	else
		StdFile::Seek(pakHandle, SeekPosStart, resource->m_pakFilePos);

	LoadFromPakFile(pakHandle, resource, textReaderParams);
	s_pLastResToLoad = resource;
	if (--s_levelPakLoadDepth)
	{
		StdFile::SetFileCompressionType(pakHandle, COMP_NONE);
		StdFile::Seek(pakHandle, SeekPosStart, filePos);
	}

	bytesRead = resource->m_fileSize;
	return resource->m_pData != 0;
}












// Returns true if the resource is on the list of files that are loaded from disk even when the game runs from
// pak files.
bool ForceLooseAssetMode(TResourceManager* pResMgr, TResource_Base* pResource) // FUNCTION: SHH 0x10f152f0
{
	if (!pResource)
		return false;

	static char filename[256];
	sprintf(filename, "%s%s", pResource->m_filename.ToCharPtr(), pResMgr->QueryResourceTypeExtension(pResource->m_type));
	for (unsigned int i = 0; i < (unsigned int)s_looseAssetOnlyFiles.Length(); ++i)
	{
		if (!StrICmp(*s_looseAssetOnlyFiles[i], filename))
			return true;
	}
	return false;
}



// Loads a resource from its own file on disk. When the game runs from pak files, this aborts unless the file is
// on the loose file list. While pak files are being created, textures are skipped, apart from a few basic ones.
// Returns true if the resource has data.
bool TResourceManager::LoadFromLooseAsset(TResource_Base* resource, TTextReaderParams* textReaderParams, int& bytesRead) // FUNCTION: SHH 0x10f15390
{
	if (!resource)
		return false;
	if (resource->m_pData)
		return true;
	if (RunningFromMainThread == false)
		s_pIOSyncEvent->WaitDone();
	TFileName& fullPath = resource->m_resourceManagerFilename;
	if (resource->m_type == RESOURCETYPE_MODEL && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
		fullPath.SetExt("pc_mdl");
	if (fullPath.IsValidPath())
	{
		ASSERTMSG(m_callbackIsInitialized[resource->m_type], TString("You are attempting to lock resource %s of type %d (extension %s), but there is no defined load process!", fullPath.GetFile(REMOVE_EXT), resource->m_type, QueryResourceTypeExtension(resource->m_type)));
		if (IsPackMode() && !ForceLooseAssetMode(this, resource))
			Abort(TErrorString("\"%s\" was not found in a .PAK file so we are attempting to load it from loose assets.", fullPath.GetFilePath(KEEP_EXT)));
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fullPath.GetFilePath(KEEP_EXT), false);
		if (!StdFile::GetError(fileHandle))
		{
			if (!m_assetIsStandardText[resource->m_type] && StdFile::Length(fullPath.GetFilePath(KEEP_EXT)) == 0)
				Abort(TErrorString("File '%s' is 0-bytes in length, which will fail to load correctly!", fullPath.GetFilePath(KEEP_EXT)));
			else
			{
				int length = StdFile::Length(fileHandle);
				TArchiveReadFile archiveRead(fileHandle, false);
				if (m_assetRequiresEndianSwap[resource->m_type])
					archiveRead.SetRequiresEndianSwap(true);
				if (m_pResPreLoadCallback)
					m_pResPreLoadCallback(*resource);
				if (resource->m_type == RESOURCETYPE_TEXTURE &&
					IStandard->base.pIF->pStaticParams &&
					!IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty() &&
					StrICmp(fullPath.GetFile(REMOVE_EXT), "stdfont") &&
					StrICmp(fullPath.GetFile(REMOVE_EXT), "__missingtexture") &&
					StrICmp(fullPath.GetFile(REMOVE_EXT), "up") &&
					StrICmp(fullPath.GetFile(REMOVE_EXT), "blackCube") &&
					StrICmp(fullPath.GetFile(REMOVE_EXT), "black") &&
					StrICmp(fullPath.GetFile(REMOVE_EXT), "white") &&
					StrICmp(fullPath.GetFile(REMOVE_EXT), "waterdebug"))
				{
					// Skipped during pak creation (debug log stripped in Release).
				}
				else
				{
					resource->m_pData = m_callbackLoad[resource->m_type](archiveRead, length, fullPath, textReaderParams);
				}
				if (m_pResPostLoadCallback)
					m_pResPostLoadCallback(*resource);
				bytesRead = StdFile::QueryBytesRead(fileHandle, false);
			}
			StdFile::Close(fileHandle);
		}
		else
			Abort(TErrorString("The asset tree claims file '%s' exists, but this isn't found on disk!  Make sure you've run assetscanner on your latest \\engine folder", fullPath.GetFilePath(KEEP_EXT)));
	}
	else
		_MissingAsset(resource->m_filename, resource->m_type, resource->m_flags);
	return resource->m_pData != 0;
}
























































// Loads a resource if it has no data yet and adds one to its lock count. Returns true if the data is available.
// A streaming resource that is not in memory is left to the streaming system, and a disabled one is not loaded;
// both return false without a lock.
bool TResourceManager::Lock(TResource_Base* resource, TTextReaderParams* textReaderParams) // FUNCTION: SHH 0x10f159b0
{
	if (m_eResourceManagerMode == eToolDebug)
	{
		ASSERTMSG(m_callbackLoad[resource->m_type], TErrorString("Lock type %d isn't registered!", resource->m_type));
		const TStdFileHandle* h;
		TArchiveReadFile dummy(h, false);
		TFileName fn(resource->m_filename.ToCharPtr());
		resource->m_pData = m_callbackLoad[resource->m_type](dummy, 0, fn, 0);
		return resource->m_pData != 0;
	}
	if (resource)
	{
		if (!resource->m_pData)
		{
			if ((resource->m_flags & RESOURCEFLAG_STREAMING) && !IStandard->base.pIF->pStaticParams->emulateStreaming)
				return false;
			if (resource->m_flags & RESOURCEFLAG_DISABLED)
				return false;

































































			if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugLoadResource.IsEmpty())
			{
				TString strFilename("%s%s", resource->m_filename.ToCharPtr(), QueryResourceTypeExtension(resource->m_type));
				if (StrICmp(*strFilename, *IStandard->base.pIF->pStaticParams->strDebugLoadResource) == 0)
				{
					ASSERTMSG(0, "Loading debug resource");
				}
			}
			static float accumTime[32]; static bool firstTime = true;
			if (firstTime) { firstTime = false; for (int i = 0; i < 32; ++i) accumTime[i] = 0.0f; }
			int saveMemCategory = Mem_GetRefinementCategory();
			static int s_iLockIndent = 0; static int s_iLockIndex = 0;
			char indent[128];
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logLock)
			{
				indent[0] = 0;
				for (int s = 0; s < s_iLockIndent; ++s) StrCat(indent, "  ");
				Log(TString("%sResMgr Locking <idx=%3d> <res->m_type=%2d, %s> %s", indent, s_iLockIndex++, resource->m_type, QueryResourceTypeExtension(resource->m_type), resource->m_filename.ToCharPtr()));
			}
			s_iLockIndent++;
			unsigned __int64 clocks;
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logLoad)
				clocks = TTimerManager::GetClocks();
			static int depth = -1;
			depth++;
			resource->m_refinementCategory = m_refinementCategory;
			Mem_SetRefinementCategory(m_refinementCategory++);
			int bytesRead = 0; bool success = false;
			if (!IsPackMode() || !resource->m_pakFilePos || ForceLooseAssetMode(this, resource))
				success = LoadFromLooseAsset(resource, textReaderParams, bytesRead);
			else if (resource->m_flags & RESOURCEFLAG_GLOBALPAK)
				success = LoadFromGlobalPakFile(m_globalPakHandle, resource, textReaderParams, bytesRead);
			else
				success = LoadFromLevelPakFile(m_levelPakHandle, resource, textReaderParams, bytesRead);
			if (success && m_callbackInit[resource->m_type])
				m_callbackInit[resource->m_type](resource->m_pData);
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logLoad && depth >= 0 && depth < 32)
			{
				float time = TTimerManager::GetClocksDeltaAndConvertMs(clocks) * 0.001f;
				accumTime[depth] += time;
				if (depth < 31) { time -= accumTime[depth + 1]; accumTime[depth + 1] = 0.0f; }
				m_dLoadCount[resource->m_type]++;
				m_dLoadTime[resource->m_type] += time;
				m_dLoadBytes[resource->m_type] += bytesRead;
			}
			depth--;
			Mem_SetRefinementCategory(0);
			s_iLockIndent--;
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logLock)
			{
				indent[0] = 0;
				for (int s = 0; s < s_iLockIndent; ++s) StrCat(indent, "  ");
				Log(TString("%sResMgr Locking Done %s", indent, resource->m_filename.ToCharPtr()));
			}
			Mem_SetRefinementCategory(saveMemCategory);
		}
		resource->m_hasBeenLoaded = true;
		resource->m_lockCount++;
		return resource->m_pData != 0;
	}
	return false;
}




























































































































































static int s_loadOrder[] =
{
	4, 3, 2, 39, 40, 10, 11, 13, 14, 18, 16, 17, 19, 20, 24, 26, 27, 28, 29, 21, 22, 25, 41, 42,
	-1,
	30, 34, 1, 12, 6, 9, 23, 15, 31, 0, 33, 35, 32, 7, 8, 43, 44, 38
};
static unsigned int s_loadOrderCount = sizeof(s_loadOrder) / sizeof(s_loadOrder[0]);



// Removes one lock, or all of them, and frees the data when no lock is left. Data in the global heap is kept
// unless unloadEvenIfPersistent is set. While a map unloads, only resources marked for it are unlocked. Returns
// false only for a NULL resource.
bool TResourceManager::Unlock(TResource_Base* resource, bool unlockAll, bool unloadEvenIfPersistent) // FUNCTION: SHH 0x10f16350
{
	if (s_bUnloadingMap && resource && !(resource->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD))
		return true;
	if (resource)
	{
		if (unlockAll) resource->m_lockCount = 0;
		else if (resource->m_lockCount) --resource->m_lockCount;
		if (!resource->m_lockCount && resource->m_pData && (!IStandard->base.pIF->pStreamMgr || IStandard->base.pIF->pStreamMgr->AllowDataDeletion(resource->m_pData)) && (unloadEvenIfPersistent || !Mem_DataIsInGlobalHeap(resource->m_pData)))
		{
			if (m_callbackUnload[resource->m_type]) m_callbackUnload[resource->m_type](resource->m_pData);
			resource->m_pData = 0;
		}
		return true;
	}
	return false;
}





























// Returns true if the game runs from pak files instead of loose files.
bool TResourceManager::IsPackMode() // FUNCTION: SHH 0x10f16460
{
	return IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode;
}
// Lists the files a resource needs, read from its own file. A model also gets its Havok data or collision file.
void TResourceManager::GetDependencies(TResource_Base* resource, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x10f164b0
{
	if (resource && m_callbackDep[resource->m_type])
	{
		TFileName fnFullPath;
		if (QueryPath(resource->m_filename.ToCharPtr(), resource->m_type, fnFullPath))
		{
			if (resource->m_type == RESOURCETYPE_MODEL && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
				fnFullPath.SetExt("pc_mdl");

			const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fnFullPath.GetFullFilePath(), false);
			if (!StdFile::GetError(fileHandle))
			{
				TArchiveReadFile readArchive(fileHandle, false);
				readArchive.SetRequiresEndianSwap(QueryAssetEndianSwap(resource->m_type));
				if (m_callbackDep[resource->m_type])
					m_callbackDep[resource->m_type](readArchive, fileDependencies);
				if (resource->m_type == RESOURCETYPE_MODEL)
				{
					if (IStandard->base.pIF->pRes->QueryResourceExists(resource->m_filename.ToString(), RESOURCETYPE_HAVOK_DATA))
					{
						TFileDependency& dep = fileDependencies.AddAndGet(TFileDependency());
						dep.m_strFileName = resource->m_filename;
						dep.m_iFileType = RESOURCETYPE_HAVOK_DATA;
						dep.m_iStreamGroup = -1;
					}
					else if (IStandard->base.pIF->pRes->QueryResourceExists(resource->m_filename.ToString(), RESOURCETYPE_HAVOK_COLLISION))
					{
						TFileDependency& dep = fileDependencies.AddAndGet(TFileDependency());
						dep.m_strFileName = resource->m_filename;
						dep.m_iFileType = RESOURCETYPE_HAVOK_COLLISION;
						dep.m_iStreamGroup = -1;
					}
				}
				StdFile::Close(fileHandle);
			}
		}
	}
}

// LoadAllResources placed on its PC timer lines below.


























































































// Lists all resources in the order the pak files store them: by stream group and then by the load order of the
// types. Within a group, resources that are not loaded automatically come near the end, and disabled ones last.
// Asserts if a resource is missing from the list.
void TResourceManager::SortResourcesForPakFile(TArray<TResource_Base*>& sortedResources) // FUNCTION: SHH 0x10f16880
{
	sortedResources.SetLength(m_numResources, 0);
	int numGroups = IStandard->base.pIF->pStreamMgr->GetNumStreamGroups();
	int iEntry = 0;
	int numSkipped = 0; // original dead local (debug-only logging stripped in Release)
	int count = 0;
	bool bHasErrors = false;
	for (unsigned int iResource = 0; iResource < m_numResources; ++iResource)
	{
		TResource_Base* pRes = &m_resources[iResource];
		if ((pRes->m_flags & 0x40) && (pRes->m_flags & RESOURCEFLAG_GLOBALPAK))
		{
			pRes->m_flags &= ~RESOURCEFLAG_DISABLED;
			pRes->m_flags |= RESOURCEFLAG_FORCE_LOOSE;
		}
	}
	for (int streamGroup = -2; streamGroup < numGroups; ++streamGroup)
	{
		int numTypes = RESOURCETYPE_COUNT;
		int iType = 0;
		int startEntry = iEntry;
		while (s_loadOrder[iType] != -1)
		{
			unsigned short type = static_cast<unsigned short>(s_loadOrder[iType]);
			if (streamGroup < 0 || type == RESOURCETYPE_TEXTURE || type == RESOURCETYPE_MODEL)
			{
				for (unsigned int iResource = 0; iResource < m_numResources; ++iResource)
				{
					TResource_Base& Res = m_resources[iResource];
					if (Res.m_type != type)
						continue;
					if ((Res.m_flags & RESOURCEFLAG_DISABLED) || (Res.m_type != RESOURCETYPE_MATERIAL && (Res.m_flags & RESOURCEFLAG_FORCE_LOOSE)))
						continue;
					if (Res.m_type == RESOURCETYPE_MATERIAL && Res.m_streamGroup >= 0)
					{
						if (streamGroup == -1)
						{
							sortedResources[iEntry++] = &m_resources[iResource];
						}
						continue;
					}
					if (Res.m_streamGroup != streamGroup)
						continue;
					sortedResources[iEntry++] = &m_resources[iResource];
				}
			}
			++iType;
		}
		++iType;
		numTypes = sizeof(s_loadOrder) / sizeof(s_loadOrder[0]);
		while (iType < numTypes)
		{
			unsigned short type = static_cast<unsigned short>(s_loadOrder[iType]);
			if (streamGroup < 0 || type == RESOURCETYPE_SECTOR)
			{
				for (unsigned int iResource = 0; iResource < m_numResources; ++iResource)
				{
					TResource_Base* pRes = &m_resources[iResource];
					if (pRes->m_flags & (RESOURCEFLAG_DISABLED | RESOURCEFLAG_FORCE_LOOSE))
						continue;
					if (pRes->m_streamGroup == streamGroup && pRes->m_type == s_loadOrder[iType])
					{
						sortedResources[iEntry++] = pRes;
					}
				}
			}
			++iType;
		}
		for (unsigned int iResource = 0; iResource < m_numResources; ++iResource)
		{
			TResource_Base* pRes = &m_resources[iResource];
			if (pRes->m_streamGroup != streamGroup)
				continue;
			if (pRes->m_type == RESOURCETYPE_MATERIAL && (pRes->m_flags & RESOURCEFLAG_FORCE_LOOSE))
				continue;
			if ((pRes->m_flags & RESOURCEFLAG_FORCE_LOOSE) && !(pRes->m_flags & RESOURCEFLAG_DISABLED))
			{
				sortedResources[iEntry++] = pRes;
			}
		}
		for (unsigned int iResource = 0; iResource < m_numResources; ++iResource)
		{
			TResource_Base* pRes = &m_resources[iResource];
			if (pRes->m_streamGroup != streamGroup)
				continue;
			if (pRes && (pRes->m_flags & RESOURCEFLAG_DISABLED))
			{
				sortedResources[iEntry++] = pRes;
			}
		}
	}





	int nRemoved = 0;
	unsigned int i = m_numResources;
	while (i--)
	{
		if (sortedResources[i] == 0)
		{
			ASSERTMSG(0, "Some resources failed to add during pak sorting!");
			sortedResources.Remove(i);
			++nRemoved;
		}
		else
			break;
	}









	for (unsigned int iResource = 0; iResource < m_numResources; ++iResource)
	{
		TResource_Base& Res = m_resources[iResource];
		bool WasFound = false;
		for (int iSortedResource = 0, cSortedResource = sortedResources.Length(); iSortedResource < cSortedResource; ++iSortedResource)
		{
			if (sortedResources[iSortedResource] == &Res)
			{
				WasFound = true;
				break;
			}
		}
		ASSERTMSG(WasFound, TErrorString("Asset sorting issue during pack creation, asset %s is missing from the sort list.", Res.m_filename.ToCharPtr()));
	}
}



// Disables every streaming resource that also exists as a global resource, because the global copy is used
// instead. Does nothing without streaming or when the game runs from pak files.
void TResourceManager::ConsolidateStreamingResources() // FUNCTION: SHH 0x10f16f10
{
	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->setPackMode && IStandard->base.pIF->pStaticParams->enableStreaming)
	{
		BeginStreamGroup(GlobalStreamingGroup);
		unsigned int i = m_numResources;
		while (i--)
		{
			TResource_Base& res = m_resources[i];
			if (res.m_flags & RESOURCEFLAG_STREAMING)
			{
				if (FindResource(res.m_filename, res.m_type))
				{
					if (IStandard->base.pIF->pStreamMgr)
					{
						TString resourcename = res.m_filename.ToString();
						resourcename.Append(QueryResourceTypeExtension(res.m_type));
						resourcename.ToLower();
						IStandard->base.pIF->pStreamMgr->StreamingLog(TString("Resource %s set to stream in group %d but a global version exists.", resourcename.GetBufPtr(), res.m_streamGroup));
					}
					res.m_flags &= ~RESOURCEFLAG_STREAMING;
					res.m_flags |= RESOURCEFLAG_DISABLED | RESOURCEFLAG_DEAD;
				}
			}
		}
		EndStreamGroup();
	}
}














// Hands every streaming resource over to the stream manager. Materials are the exception: they lose the
// streaming flag and load normally. Does nothing if streaming is disabled.
void TResourceManager::RegisterStreamingResources() // FUNCTION: SHH 0x10f170d0
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStreamMgr && IStandard->base.pIF->pStaticParams->enableStreaming)
	{
		for (unsigned int i = 0; i < m_numResources; ++i)
		{
			TResource_Base* pResource = &m_resources[i];
			if (pResource->m_flags & RESOURCEFLAG_STREAMING)
			{
				if (pResource->m_type == RESOURCETYPE_MATERIAL)
					pResource->m_flags &= ~RESOURCEFLAG_STREAMING;
				else
					IStandard->base.pIF->pStreamMgr->RegisterStreamingResource(&m_resources[i]);
			}
		}
	}
}










// Loads the resources that stay in memory for the whole game, and logs the memory use if XML logging is on.
void TResourceManager::LoadGlobalResources() // FUNCTION: SHH 0x10f171a0
{
	LoadAllResources(true);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logXML)
		LogMemoryStats();
}

// Loads and locks every registered resource whose type is in the first half of the load order. Skips resources
// that are loaded, streamed, disabled or marked as not loaded automatically. With bGlobalOnly, only the global
// ones are loaded.
void TResourceManager::LoadAllResources(bool bGlobalOnly) // FUNCTION: SHH 0x10f171f0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "Load_All_Resources");
	bool loadResource[RESOURCETYPE_COUNT] = { false };
	bool bLoad = true;
	for (unsigned int i = 0; i < s_loadOrderCount; ++i)
	{
		if (s_loadOrder[i] == -1)
		{
			bLoad = false;
			continue;
		}
		loadResource[s_loadOrder[i]] = bLoad;
	}
	bool bStreaming = IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableStreaming;
	for (unsigned int i = 0; i < m_numResources; ++i)
	{
		if (loadResource[m_resources[i].m_type])
		{
			TResource_Base* pResource = &m_resources[i];
			unsigned int flags = pResource->m_flags;
			if (bGlobalOnly && !(pResource->m_flags & RESOURCEFLAG_GLOBALPAK))
				continue;
			if (pResource->m_lockCount || pResource->m_pData)
				continue;
			if (flags & RESOURCEFLAG_FORCE_LOOSE)
				continue;
			if (bStreaming && (flags & RESOURCEFLAG_STREAMING))
				continue;
			if (flags & RESOURCEFLAG_DISABLED)
				continue;
			if (IsPackMode() && !pResource->m_pakFilePos)
				continue;
			BeginStreamGroup(pResource->m_streamGroup);
			Lock(pResource, 0);
			EndStreamGroup();
		}
	}












































	TTimerManager::PopTimer(__FILE__, __LINE__);
}

extern "C" {
struct XMEMCODEC_PARAMETERS_LZX { unsigned long Flags; unsigned long WindowSize; unsigned long CompressionPartitionSize; };
long __stdcall XMemCreateCompressionContext(int CodecType, const void* pCodecParams, unsigned long Flags, void** pContext);
void __stdcall XMemDestroyCompressionContext(void* Context);
long __stdcall XMemCompress(void* Context, void* pDestination, unsigned long* pDestSize, const void* pSource, unsigned long SrcSize);
}
// Compresses a file with the Xbox 360 LZX compressor. The output starts with the original and compressed sizes.
bool CreateXBox360CompressedFile(unsigned short, TString& strInFile, TString& strOutFile) // FUNCTION: SHH 0x10f173d0
{
	int fileSize = StdFile::Length(strInFile.GetBufPtr());
	FILE* inFile = 0;
	if (fileSize > 0)
	{
		inFile = fopen(strInFile.GetBufPtr(), "rb");
		if (!inFile)
			Abort(TErrorString("Error opening file to include in pak: %s", strInFile.GetBufPtr()));
	}
	unsigned char* pInData = (unsigned char*)StdMalloc(fileSize);
	if (!pInData)
		return false;
	fread(pInData, 1, fileSize, inFile);
	fclose(inFile);

	void* compContext = 0;
	XMEMCODEC_PARAMETERS_LZX codecParams;
	codecParams.Flags = 0;
	codecParams.WindowSize = 0x40000;
	codecParams.CompressionPartitionSize = 0x80000;
	long hr = XMemCreateCompressionContext(1, &codecParams, 0, &compContext);
	if (hr < 0)
	{
		StdFree(pInData);
		return false;
	}
	unsigned int nMask = (s_pResMgr->GetPlatform() == RESOURCEFLAG_PLATFORM_PS3 ? 2048 : 2048) - 1;
	unsigned long outSize = (fileSize * 2 + nMask) & ~nMask;
	unsigned char* pCompressed = (unsigned char*)StdMalloc(outSize);
	if (!pCompressed)
	{
		StdFree(pInData);
		XMemDestroyCompressionContext(compContext);
		return false;
	}
	hr = XMemCompress(compContext, pCompressed, &outSize, pInData, fileSize);
	if (hr < 0 || hr == (long)0x81de2001)
	{
		StdFree(pCompressed);
		StdFree(pInData);
		XMemDestroyCompressionContext(compContext);
		return false;
	}
	XMemDestroyCompressionContext(compContext);

	unsigned int header[2] = { 0, 0 };
	header[0] = fileSize;
	header[1] = outSize;
	FILE* outFile = fopen(strOutFile.GetBufPtr(), "wb");
	fwrite(header, 1, 8, outFile);
	fwrite(pCompressed, 1, outSize, outFile);
	fclose(outFile);
	StdFree(pCompressed);
	StdFree(pInData);
	return true;
}

// Writes the level pak file, one per stream group and, if asked to, the global one. Aborts on a bad platform.
void TResourceManager::WritePakFiles(const TFileName& mapName) // FUNCTION: SHH 0x10f17670
{
	unsigned int resCount = m_numResources;
	while (resCount--)
	{
		TResource_Base* pRes = &m_resources[resCount];
		if (pRes->m_flags & RESOURCEFLAG_GLOBALPAK)
		{
			if (pRes->m_flags & RESOURCEFLAG_STREAMING)
				pRes->m_flags &= ~RESOURCEFLAG_GLOBALPAK;
			else
				pRes->m_streamGroup = -2;
		}
	}

	TArray<TResource_Base*> sortedResources;
	SortResourcesForPakFile(sortedResources);

	TString mode(IStandard->base.pIF->pStaticParams->createPakMode);
	mode.ToLower();
	TString globalName("Pak\\");
	if (mode == "pc")
		globalName.Append("PC\\");
	else if (mode == "x360")
		globalName.Append("X360\\");
	else if (mode == "ps3")
		globalName.Append("PS3\\");
	else
		Abort(TErrorString("Invalid CreatePack string: %s", mode.GetBufPtr()));

	TString strLevel(globalName);
	globalName.Append("global");
	strLevel.Append(mapName.GetFile(REMOVE_EXT));
	strLevel.ToLower();

	Log("\n\n");
	if (IStandard->base.pIF->pStaticParams->createGlobalPak)
	{
		Log(TString("\n\n=================\n=== Creating pack file %s.\n=================\n\n", globalName.GetBufPtr()));
		WritePakFile(sortedResources, globalName.GetBufPtr(), PakFileType_Global, -2);
	}
	Log(TString("\n\n=================\n=== Creating pack file %s.\n=================\n\n", strLevel.GetBufPtr()));
	WritePakFile(sortedResources, strLevel.GetBufPtr(), PakFileType_Level, -1);

	int numGroups = IStandard->base.pIF->pStreamMgr->GetNumStreamGroups();
	for (int j = 0; j < numGroups; ++j)
	{
		Log(TString("\n\n=================\n=== Creating pack file %s_%d.\n=================\n\n", strLevel.GetBufPtr(), j));
		WritePakFile(sortedResources, strLevel.GetBufPtr(), PakFileType_Streaming, j);
	}
	Log(TString("\n\nFinished writing pak files\n\n"));
}





















































































// Writes one pak file and its .csv file list. Animations and skeletons are first converted to the platform's
// native Havok format, and textures are reduced to the size limit. The header of a level pak also describes the
// files in its streaming paks, which have no header of their own.
void TResourceManager::WritePakFile(TArray<TResource_Base*>& resources, const char* filename, EPakFileType pakFileType, int streamGroup) // FUNCTION: SHH 0x10f17c90
{
	bool bIsGlobalPak = false;
	bool bIsLevelPak = false;
	bool bIsStreamingPak = false;

	unsigned int nMask = (s_pResMgr->GetPlatform() == RESOURCEFLAG_PLATFORM_PS3 ? 2048 : 2048) - 1; // Both platforms use the same asset alignment in the PC packer.
	unsigned int nPakSizeMask = (s_pResMgr->GetPlatform() == RESOURCEFLAG_PLATFORM_PS3 ? 65536 : 32768) - 1;
	switch (pakFileType)
	{
	case PakFileType_Global:    bIsGlobalPak = true; break;
	case PakFileType_Level:     bIsLevelPak = true; break;
	case PakFileType_Streaming: bIsStreamingPak = true;
	}

	if (bIsGlobalPak || bIsLevelPak || bIsStreamingPak)
	{
		Log(TString("Writing assets to %s pak file: \"%s.pak\"", bIsGlobalPak ? "global" : bIsLevelPak ? "level" : "streaming", filename).GetBufPtr());
	}
	else
	{
		TString message("Ignoring pak file: \"%s.pak\" with invalid EPakFileType\n", filename);
		Log(*message);
		ASSERTMSG((bIsGlobalPak || bIsLevelPak || bIsStreamingPak), *message);
		return;
	}
	TString strPakFileName(filename);
	TString strListName(strPakFileName);
	if (pakFileType == PakFileType_Streaming)
		strPakFileName.Append(TString("_%02d", streamGroup));
	strPakFileName.Append(".pak");
	strListName.Append(".csv");
	strPakFileName.ToUpper();
	const TStdFileHandle* pPakFile = StdFile::Open(CreateAccess, strPakFileName.GetBufPtr(), false);
	if (StdFile::GetError(pPakFile))
		Abort(TErrorString("Error opening pack file for writing: %s", strPakFileName.GetBufPtr()));
	EStdFileAccess eAccess = pakFileType == PakFileType_Streaming ? AppendAccess : CreateAccess;
	const TStdFileHandle* hPakFileList = StdFile::Open(eAccess, strListName.GetBufPtr(), false);
	TString text;
	if (StdFile::GetError(hPakFileList))
		Abort(TErrorString("Error opening pack list file for writing: %s", strListName.GetBufPtr()));
	if (pakFileType != PakFileType_Streaming)
	{
		text.Set("\"Index\",\"Offset\",\"Directory\",\"Filename\",\"Type\",\"File size\",\"File Timestamp\",\"Stream Group\",\"Flags\",\"Compressed File Size\",\n");
		StdFile::Serialize(hPakFileList, text.Length(), (void*)text.GetBufPtr());
	}
	TArchiveWriteFile archive(pPakFile, false);
	TArray<TResource_Base*> pakResources;
	for (int i = 0; i < resources.Length(); ++i)
	{
		TResource_Base* res = resources.At(i);
		if (!res)
			Abort("Null reference to resource found while saving .PAK file; did you edit g_typeOrder?");
		if (!(res->m_flags & RESOURCEFLAG_DEAD))
		{
			if (bIsGlobalPak)
			{
				if (!(res->m_flags & RESOURCEFLAG_GLOBALPAK))
					break;
			}
			else if (bIsLevelPak)
			{
				if (res->m_flags & RESOURCEFLAG_GLOBALPAK)
					continue;
				if (res->m_flags & RESOURCEFLAG_DISABLED)
					continue;
			}
			else if (bIsStreamingPak)
			{
				if (res->m_streamGroup != streamGroup || res->m_type == RESOURCETYPE_MATERIAL)
					continue;
			}
			pakResources.Add(res);
		}
	}
	int nFileCount = pakResources.Length();
	unsigned int fileOffset = 0;
	bool bAutoDownRes = IStandard->base.pIF->pDynamicParams->AutoDownResTextures > 0;
	bool bSkipFirstMip = IStandard->base.pIF->pStaticParams->skipFirstTextureMIP < 4096;
	bool bSwapEndianness = !StrICmp(*IStandard->base.pIF->pStaticParams->createPakMode, "x360") || !StrICmp(*IStandard->base.pIF->pStaticParams->createPakMode, "ps3");
	bool bTargetXbox360 = !StrICmp(*IStandard->base.pIF->pStaticParams->createPakMode, "x360");
	bool bTargetPS3 = !StrICmp(*IStandard->base.pIF->pStaticParams->createPakMode, "ps3");
	if (bSwapEndianness)
		archive.SetRequiresEndianSwap(true);
	Log("\n=================\n=== Convert animations to latest Havok version and or compress files if they meet criteria for compression.\n=================\n");
	for (int i = 0; i < nFileCount; ++i)
	{
		TResource_Base& res = *pakResources.At(i);
		if (res.m_type == RESOURCETYPE_STREAMED_WAVEBANK)
			continue;
		TString strInFile; // The conversion pass builds the input path even though compression is disabled.
		TFileName path;
		if (QueryPath(res.m_filename.ToCharPtr(), res.m_type, path))
		{
			if (res.m_type == RESOURCETYPE_SKELETON_ANIM || res.m_type == RESOURCETYPE_SKELETON_MODEL)
			{
				TString strOutFile(path.GetFullFilePath());
				TString strSrcFile(path.GetFullFilePath());
				if (res.m_type == RESOURCETYPE_SKELETON_ANIM)
				{
					TFileName src(path);
					src.SetExt("hka");
					strSrcFile = src.GetFullFilePath();
				}
				else if (res.m_type == RESOURCETYPE_SKELETON_MODEL)
				{
					TFileName src(path);
					src.SetExt("hks");
					strSrcFile = src.GetFullFilePath();
				}
				int nSrcTime = StdFile::TimeAndDate(*strSrcFile);
				strOutFile.Append(".hnf");
				int nTargetTime = StdFile::TimeAndDate(*strOutFile);
				if (nSrcTime > nTargetTime && IStandard && IStandard->base.pIF->HavokUtil())
					IStandard->base.pIF->HavokUtil()->CreateHavokNativeFile(res.m_type, strSrcFile, strOutFile, bTargetXbox360, bTargetPS3);
				strInFile = strOutFile;
			}
			else
				strInFile = path.GetFullFilePath();
		}
	}




























































































































	Log("\n=================\n=== Conversion and compression done.");
	Log(TString("=== Creating pack header %s.\n=================\n", filename));
	if (bIsGlobalPak || bIsLevelPak)
	{
		TPakFileHeader header;
		StrCpy(header.header, "PAK_");
		header.version = PAK_FILE_VERSION;
		header.numFiles = pakResources.Length();
		header.pad = 0;
		archive.Serialize(header.header, sizeof(header.header));
		archive << header.version;
		archive << header.numFiles;
		archive << header.pad;
		unsigned int startPosition = archive.Pos(); // Retail records the archive positions and header sizes even without reporting them.
		unsigned int headerMask = (s_pResMgr->GetPlatform() == RESOURCEFLAG_PLATFORM_PS3 ? 65536 : 32768) - 1;
		unsigned int filePos = sizeof(TPakFileHeader) + nFileCount * sizeof(TPakFileEntry);
		ASSERTMSG(sizeof(TPakFileHeader) == archive.Pos(), "Error building pack file!");
		filePos += headerMask;
		filePos &= ~headerMask;
		fileOffset = filePos;
		int currentGroup = -3;
		unsigned int paddedSize = filePos;
		unsigned int tableStart = archive.Pos();








		TPakFileEntry entry;
		for (int i = 0; i < nFileCount; ++i)
		{
			TResource_Base& res = *pakResources.At(i);
			if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugLoadResource.IsEmpty())
			{
				TString strFilename("%s%s", res.m_filename.ToCharPtr(), QueryResourceTypeExtension(res.m_type));
				if (!StrICmp(*strFilename, *IStandard->base.pIF->pStaticParams->strDebugLoadResource))
					ASSERTMSG(0, "Writing debug resource pak header");
			}
			if (bIsLevelPak && res.m_streamGroup != currentGroup && res.m_streamGroup >= 0 && res.m_type != RESOURCETYPE_MATERIAL)
			{
				currentGroup = res.m_streamGroup;
				filePos = 0;
			}
			MemSet(entry.fileName, 0, sizeof(entry.fileName)); // Only the filename is zeroed before the entry is filled.
			StrCpy(entry.fileName, res.m_filename.ToCharPtr());
			entry.flags = res.m_flags & ~(RESOURCEFLAG_IN_MEMORY | RESOURCEFLAG_HAS_STREAMING_INSTANCES | RESOURCEFLAG_DISABLED);
			int fileSize = static_cast<int>(res.m_origSize);
			res.m_fileSize = fileSize;
			res.m_unCompressedSize = fileSize;
			entry.origSize = static_cast<float>(fileSize);
			entry.fileSize = fileSize;
			entry.unCompressedSize = fileSize;
			if (res.m_type == RESOURCETYPE_STREAMED_WAVEBANK)
			{
				entry.filePos = 0;
				entry.fileSize = 0;
			}
			else
			{
				entry.filePos = filePos;
				TFileName path;
				if (QueryPath(res.m_filename.ToCharPtr(), res.m_type, path))
				{
					if (res.m_type == RESOURCETYPE_SKELETON_ANIM || res.m_type == RESOURCETYPE_SKELETON_MODEL)
					{
						TString nativeName(path.GetFullFilePath());
						nativeName.Append(".hnf");
						path.Set(*nativeName);
						res.m_origSize = 0.0f;
					}
					else if (res.m_type == RESOURCETYPE_MODEL)
					{
						TString modelName(path.GetFullFilePath());
						if (bTargetPS3)
							modelName.Path_ReplaceExtension(".p3_mdl");
						if (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages))
						{
							if (bTargetXbox360)
								modelName.Path_ReplaceExtension(".x2_mdl");
							else if (!bTargetPS3)
								modelName.Path_ReplaceExtension(".pc_mdl");
						}
						path.Set(*modelName);
						res.m_origSize = 0.0f;
					}
					fileSize = StdFile::Length(path.GetFullFilePath());
					res.m_origSize = static_cast<float>(fileSize);
					res.m_fileSize = fileSize;
					res.m_unCompressedSize = fileSize;
					entry.origSize = static_cast<float>(fileSize);
					entry.fileSize = fileSize;
					entry.unCompressedSize = fileSize;
					if ((bAutoDownRes || bSkipFirstMip) && ShouldApplyDownRes(res))
					{
						TSYTImageHeader image;
						if (Report_LoadTextureHeader(res, image))
						{
							if (bSwapEndianness)
								image.SwapEndian();
							if (image.m_Dim == ST_TEXTUREDIMENSION_2D)
							{
								int downresSize = AdjustTextureSizeForDownresing(fileSize, image);
								if (downresSize > 0)
									fileSize = downresSize;
							}
						}
					}
				}
				if (fileSize > 0)
				{
					res.m_fileSize = fileSize;
					entry.fileSize = fileSize;
					filePos += fileSize;
					filePos += nMask;
					filePos &= ~nMask;
				}
				else
				{
					Warning(WARNING_Programming, TString("'%s' not found in asset tree, so it cannot be included in the pak file.", res.m_filename.ToCharPtr()).GetBufPtr());
					entry.filePos = 0;
					res.m_fileSize = -1;
					entry.fileSize = -1;
				}
			}
			if (bIsGlobalPak)
				res.m_streamGroup = -1;
			entry.streamGroup = static_cast<short>(res.m_streamGroup);
			entry.type = res.m_type;
			if (res.m_streamGroup != -1)
				entry.flags |= RESOURCEFLAG_STREAMING;
			archive.Serialize(entry.fileName, sizeof(entry.fileName));
			archive << entry.flags;
			archive << entry.origSize;
			unsigned int entryPos = archive.Pos();
			archive << entry.filePos;
			archive << entry.fileSize;
			archive << entry.streamGroup;
			archive << entry.type;
			archive << entry.unCompressedSize;
			res.m_pakFilePos = entry.filePos;
		}
		unsigned int tableEnd = archive.Pos();
		unsigned int padBytes = fileOffset - archive.Pos();
		unsigned char* pPad = new unsigned char[padBytes];
		archive.Serialize(pPad, padBytes);
		delete[] pPad;
		unsigned int endOffset = archive.Pos();
		unsigned int nEntryTableSize = sizeof(TPakFileHeader) + nFileCount * sizeof(TPakFileEntry);
		unsigned int paddedHeaderSize = paddedSize;



















































































































	}
	Log("\n=================\n=== Creating pack header done.");
	Log(TString("=== Adding files to packs %s.\n=================\n", filename));
	if (bSwapEndianness)
		archive.SetRequiresEndianSwap(false);
	for (int i = 0; i < nFileCount; ++i)
	{
		TResource_Base& res = *pakResources.At(i);
		if (bIsLevelPak && res.m_streamGroup >= 0 && res.m_type != RESOURCETYPE_MATERIAL)
			break;
		if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugLoadResource.IsEmpty())
		{
			TString strFilename("%s%s", res.m_filename.ToCharPtr(), QueryResourceTypeExtension(res.m_type));
			if (!StrICmp(*strFilename, *IStandard->base.pIF->pStaticParams->strDebugLoadResource))
				ASSERTMSG(0, "Writing debug resource to pak");
		}







		unsigned int currentPos = archive.Pos(); // Retail saves the position and then queries the archive again for the assertion.
		ASSERTMSG(fileOffset == res.m_pakFilePos || 0 == res.m_pakFilePos, "Error adding resource file.");
		ASSERTMSG(archive.Pos() == res.m_pakFilePos || 0 == res.m_pakFilePos, "Error adding resource file.");
		TString flags("\"");
		for (unsigned int j = 0; j < sizeof(s_pakFlagNames) / sizeof(s_pakFlagNames[0]); ++j)
		{
			if ((1 << j) & res.m_flags)
			{
				flags.Append(s_pakFlagNames[j]);
				flags.Append(", ");
			}
		}
		if (res.m_flags)
			flags.Remove(flags.Length() - 2, 2);
		flags.Append('"');
		TFileName fn;
		TString strInFile;
		if (!QueryPath(res.m_filename.ToCharPtr(), res.m_type, fn))
		{
			TString name(res.m_filename.ToCharPtr());
			name.Append(QueryResourceTypeExtension(res.m_type));
			name.ToLower();
			Warning(WARNING_Programming, TString("Precached file not found on disk: %s", *name));
		}
		else
		{
			strInFile = fn.GetFullFilePath();
			if (res.m_type == RESOURCETYPE_SKELETON_ANIM || res.m_type == RESOURCETYPE_SKELETON_MODEL)
				strInFile.Append(".hnf");
			else if (res.m_type == RESOURCETYPE_MODEL)
			{
				if (bTargetPS3)
					strInFile.Path_ReplaceExtension(".p3_mdl");
				if (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages))
				{
					if (bTargetXbox360)
						strInFile.Path_ReplaceExtension(".x2_mdl");
					else if (!bTargetPS3)
						strInFile.Path_ReplaceExtension(".pc_mdl");
				}
			}
		}
		TString strFile(fn.GetFile(KEEP_EXT));
		strFile.ToLower();
		FILE* pInFile = 0;
		if (res.m_fileSize > 0)
		{
			pInFile = fopen(*strInFile, "rb");
			if (!pInFile)
				Abort(TErrorString("Error opening file to include in pak: %s", *strInFile));
		}
		if (pInFile && res.m_type != RESOURCETYPE_STREAMED_WAVEBANK)
		{
			int fileBytes = -1;
			int nPaddedSize = -1;
			bool bDownRes = false;
			if ((bAutoDownRes || bSkipFirstMip) && ShouldApplyDownRes(res))
			{
				fseek(pInFile, 0, SEEK_END);
				fileBytes = ftell(pInFile);
				fseek(pInFile, 0, SEEK_SET);
				TSYTImageHeader image;
				fread(&image, sizeof(image), 1, pInFile);
				if (bSwapEndianness)
					image.SwapEndian();
				if (image.m_Dim == ST_TEXTUREDIMENSION_2D)
				{
					unsigned int downresSize = AdjustTextureSizeForDownresing(fileBytes, image);
					if (downresSize > 0)
					{
						int nSkipBytes = fileBytes - downresSize;
						if (bSwapEndianness)
							image.SwapEndian();
						fseek(pInFile, nSkipBytes, SEEK_CUR);
						nPaddedSize = (downresSize + nMask) & ~nMask;
						unsigned char* data = new unsigned char[nPaddedSize];
						MemCpy(data, &image, sizeof(image));
						fread(data + sizeof(image), 1, downresSize - sizeof(image), pInFile);
						archive.Serialize(data, nPaddedSize);
						delete[] data;
						bDownRes = true;
					}
				}
			}
			if (!bDownRes)
			{
				fseek(pInFile, 0, SEEK_SET);
				if (res.m_flags & RESOURCEFLAG_ALREADY_DOWNRESSED)
				{
					unsigned int sizes[2] = { 0, 0 };
					fread(sizes, 1, sizeof(sizes), pInFile);
					fileBytes = sizes[1];
				}
				else if (fileBytes <= 0)
				{
					fseek(pInFile, 0, SEEK_END);
					fileBytes = ftell(pInFile);
					fseek(pInFile, 0, SEEK_SET);
				}
				nPaddedSize = (fileBytes + nMask) & ~nMask;
				unsigned char* data = new unsigned char[nPaddedSize];
				fread(data, 1, fileBytes, pInFile);
				archive.Serialize(data, nPaddedSize);
				delete[] data;
			}
			FileData timeAndDate;
			StdFile::TimeAndDate(fn.GetFilePath(KEEP_EXT), &timeAndDate);
			text.Set("%d,0x%p,\"%s\",\"%s\",%i,%i,%i/%i/%i %i:%02i,%i,%s,%i\n", i, fileOffset, fn.GetFullPath(APPEND_SEPARATOR), *strFile, res.m_type, fileBytes,
				timeAndDate.write.Year, timeAndDate.write.Month, timeAndDate.write.Day, timeAndDate.write.Hour, timeAndDate.write.Minute, res.m_streamGroup, *flags, nPaddedSize);
			StdFile::Serialize(hPakFileList, text.Length(), (void*)text.GetBufPtr());
			Log(TString("[%04d]  %s", i, fn.GetFile(KEEP_EXT)).GetBufPtr());
			fileOffset += nPaddedSize;
		}
		else if (!(res.m_flags & RESOURCEFLAG_DISABLED))
		{
			if (res.m_type == RESOURCETYPE_STREAMED_WAVEBANK)
			{
				text.Set("%d,SKIPPING,\"%s\",\"%s\",%i,0,,%i,%s\n", i, fn.GetFullPath(APPEND_SEPARATOR), *strFile, res.m_type, res.m_streamGroup, *flags);
				StdFile::Serialize(hPakFileList, text.Length(), (void*)text.GetBufPtr());
				TString message("[%04d]  ", i);
				message.Append(res.m_filename.ToCharPtr());
				message.Append(QueryResourceTypeExtension(res.m_type));
				message.Append(" is being skipped.");
				Log(*message);
			}
			else
			{
				text.Set("%d,MISSING,\"%s\",\"%s\",%i,0,,%i,%s\n", i, fn.GetFullPath(APPEND_SEPARATOR), *strFile, res.m_type, res.m_streamGroup, *flags);
				StdFile::Serialize(hPakFileList, text.Length(), (void*)text.GetBufPtr());
				TString message("[%04d]  ", i);
				message.Append(res.m_filename.ToCharPtr());
				message.Append(QueryResourceTypeExtension(res.m_type));
				message.Append(" is missing! ");
				while (message.Length() < 45)
					message.Append("-");
				Log(*message);
			}
		}
		if (pInFile)
			fclose(pInFile);
	}
	unsigned int nPakSize = archive.Pos();
	if (!nPakSize)
		nPakSize = 1;
	unsigned int nPaddedSize = nPakSize + nPakSizeMask;
	nPaddedSize &= ~nPakSizeMask;
	unsigned int padBytes = nPaddedSize - nPakSize;
	unsigned char* padBuffer = new unsigned char[padBytes];
	archive.Serialize(padBuffer, padBytes);
	delete[] padBuffer;
	StdFile::Close(pPakFile);
	StdFile::Close(hPakFileList);
}





















































































































#include "TXMLPropertyArchiveHandler.hpp"
// LoadAssetTree placed on its PC assert lines below.
#include "../StdAssetManagement/PackageUtilities.h"
#undef FindResource

// In pak creation mode, writes the pak files, unless exitBeforePaks is set, and exits. Else does nothing.
void TResourceManager::HandlePakCreation() // FUNCTION: SHH 0x10f1a810
{
	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
	{
		TString strPakMode(IStandard->base.pIF->pStaticParams->createPakMode);
		strPakMode.ToLower();
		unsigned int platform = 0;
		if (IStandard->base.pIF->pStaticParams->exitBeforePaks)
			exit(0);
		if (strPakMode == "pc")
			platform = RESOURCEFLAG_PLATFORM_PC;
		else if (strPakMode == "x360")
			platform = RESOURCEFLAG_PLATFORM_XENON;
		else if (strPakMode == "ps3")
			platform = RESOURCEFLAG_PLATFORM_PS3;















		ASSERTMSG(IStandard->base.pIF->pStaticParams->soundEnabled, "You are creating a .PAK file but have sound disabled!  Please set sound=1 and re-run PAK creation.");

		if (platform && platform != m_platform)
		{
			m_platform = platform;
			m_pTree = (PackageSystem::TAssetTree*)LoadAssetTree(m_pTree, m_platform);
		}

		for (unsigned int i = 0; i < m_numResources; ++i)
		{
			TResource_Base* pRes = &m_resources[i];
			if (pRes->m_type == RESOURCETYPE_TEXTURE || (pRes->m_flags & RESOURCEFLAG_STREAMING))
			{
				TFileName fnFullPath;
				if (QueryPath(pRes->m_filename.ToCharPtr(), pRes->m_type, fnFullPath))
				{
					const TStdFileHandle* hFile = StdFile::Open(ReadAccess, fnFullPath.GetFullFilePath(), false);
					pRes->m_flags |= hFile->unk153 ? RESOURCEFLAG_NO_DOWNRES : 0;
					StdFile::Close(hFile);
					pRes->m_origSize = (float)StdFile::Length(fnFullPath.GetFullFilePath());
				}
				else if (pRes->m_flags & RESOURCEFLAG_STREAMING)
				{
					HandleMissingStreamingResource(pRes->m_filename, pRes->m_type, pRes->m_flags, pRes->m_streamGroup);
				}
			}
		}

		IStandard->base.pIF->pRes->WritePakFiles(IStandard->base.pIF->pStaticParams->strLevelName);
		exit(0);
	}
}













// Registers every file in a pak file's table as a resource; the data is loaded later. Entries that were missing
// when the pak was written are skipped. Streaming textures show a dummy texture for now. Aborts if the pak
// can't be opened.
bool TResourceManager::ReadPakFile(TFileName filename, EPakFileType pakType) // FUNCTION: SHH 0x10f1abd0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, TString("Pak_%s", filename.GetFullFilePath()).GetBufPtr());
	Log(TString("Reading pak file: %s", filename.GetFullFilePath()));
	unsigned int initialNumResources = m_numResources;
	const TStdFileHandle* pakHandle = StdFile::Open(ReadAccess, filename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(pakHandle))
		Abort(TErrorString("Unable to open pak file for reading: %s", filename.GetFullFilePath()));
	TArchiveReadFile archive(pakHandle, false);
	TPakFileHeader header;
	archive.Serialize(&header, sizeof(TPakFileHeader));












	ASSERTMSG(header.version == PAK_FILE_VERSION, TString("%s file version %d does not match current version (%d)!", filename.GetFilePath(KEEP_EXT), header.version, PAK_FILE_VERSION));
	unsigned int beginPos = archive.Pos();



	TTimerManager::PushTimer(__FILE__, __LINE__, "ResourcePakSerialize");
	TPakFileEntry* entryList = new TPakFileEntry[header.numFiles];
	archive.Serialize(entryList, header.numFiles * sizeof(TPakFileEntry));
	TTimerManager::PopTimer(__FILE__, __LINE__);
	unsigned int posAfter = archive.Pos();
	for (unsigned int i = 0; i < header.numFiles; ++i)
	{
		TPakFileEntry* entry = &entryList[i];
		if (entry->fileSize == (unsigned int)-1 && entry->origSize == 0.0)
			continue;
		if (entry->type == RESOURCETYPE_MATERIAL)
			entry->flags &= ~RESOURCEFLAG_STREAMING;
		TResource_Base* resItem = &m_resources[m_numResources];
		resItem->m_filename = TIDString(entry->fileName);
		resItem->m_type = entry->type;
		resItem->m_pData = 0;
		resItem->m_lockCount = 0;
		resItem->m_streamGroup = entry->streamGroup;
		resItem->m_flags = entry->flags & ~(RESOURCEFLAG_IN_MEMORY | 8);
		resItem->m_pStreamedData = 0;
		resItem->m_origSize = entry->origSize;
		resItem->m_pakFilePos = entry->filePos;
		resItem->m_fileSize = entry->fileSize;
		resItem->m_unCompressedSize = entry->unCompressedSize;
		if (resItem->GetType() == RESOURCETYPE_TEXTURE && resItem->m_streamGroup != -1)
			resItem->m_pData = IStandard->base.pIF->pStreamMgr->GetDummyStreamTexture();
		if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->strDebugLoadResource.IsEmpty())
		{
			TString strFilename("%s%s", resItem->m_filename.ToCharPtr(), QueryResourceTypeExtension(resItem->m_type));
			if (!StrICmp(strFilename.GetBufPtr(), IStandard->base.pIF->pStaticParams->strDebugLoadResource.GetBufPtr()))
			{

















				ASSERTMSG(0, "Read debug resource from pak header");
			}
		}
		unsigned int key = (unsigned int)(resItem->m_filename.ToUlong() + resItem->GetType() + (unsigned int)((resItem->m_streamGroup + 1) << RESOURCE_KEY_GROUP_SHIFT));
		m_resourceHash.Insert(key, &m_resources[m_numResources]);
		QueryPath(entry->fileName, entry->type, resItem->m_resourceManagerFilename);
		++m_numResources;
	}
	delete[] entryList;
	StdFile::Close(pakHandle);






	TTimerManager::PopTimer(__FILE__, __LINE__);
	return true;
}















// Does nothing; the resource listing is empty.
void TResourceManager::PrintResources() // FUNCTION: SHH 0x10f1b430
{
}









// Frees the resource's data right away instead of putting it in a queue. The resource itself still points to
// the freed data.
void TResourceManager::AddAssetForDelete(TResource_Base* pBase) // FUNCTION: SHH 0x10f1b440
{
	if (pBase && pBase->m_pData)
		m_callbackUnload[pBase->m_type](pBase->m_pData);
}



// Does nothing, because AddAssetForDelete() already frees the data itself.
void TResourceManager::DeleteDeferredAssets() // FUNCTION: SHH 0x10f1b470
{
}












// Marks a resource type as one whose files need their byte order swapped when they are read. Always returns
// true.
bool TResourceManager::FlagAssetForEndianSwap(unsigned int type) // FUNCTION: SHH 0x10f1b480
{
	m_assetRequiresEndianSwap[type] = true;
	return true;
}
// Returns true if files of this type need their byte order swapped when they are read.
bool TResourceManager::QueryAssetEndianSwap(unsigned int type) // FUNCTION: SHH 0x10f1b4a0
{
	return m_assetRequiresEndianSwap[type];
}
// Registers a resource type that is read as text and split into words by a TTextReader.
bool TResourceManager::RegisterAssetTypeAsStandardText(unsigned int type) // FUNCTION: SHH 0x10f1b4b0
{
	m_assetIsStandardText[type] = true;
	m_assetIsRawData[type] = false;
	return RegisterAssetType(type, false, _StdText_Load, 0, _StdText_Unload, 0, 0, 0);
}
// Registers a resource type that is loaded as one unchanged block of memory.
bool TResourceManager::RegisterAssetTypeAsRawData(unsigned int type) // FUNCTION: SHH 0x10f1b4f0
{
	m_assetIsStandardText[type] = false;
	m_assetIsRawData[type] = true;
	return RegisterAssetType(type, false, _RawData_Load, 0, _RawData_Unload, 0, 0, 0);
}
// Replaces the asset tree with the file list of a platform, in binary form if there is one, else from XML.
void* TResourceManager::LoadAssetTree(void* pData, unsigned int platform) // FUNCTION: SHH 0x10f1b530
{
	PackageSystem::TAssetTree* pTree = static_cast<PackageSystem::TAssetTree*>(pData);
	if (pTree)
		delete pTree;

	pTree = new PackageSystem::TAssetTree;
	if (pTree)
	{
		const char* pFilename = 0;
		const char* pFilenameBinary = 0;

		ASSERT(platform & RESOURCEFLAG_PLATFORM_ALL);

		ASSERT((platform & ~platform) == 0);
		switch (platform)
		{
		case RESOURCEFLAG_PLATFORM_PS3:
			pFilename = "assets_ps3.xml";
			pFilenameBinary = "assets_ps3_b.xml";
			break;
		case RESOURCEFLAG_PLATFORM_XENON:
			pFilename = "assets_xenon.xml";
			pFilenameBinary = "assets_xenon_b.xml";
			break;
		default:
			pFilename = "assets_pc.xml";
			pFilenameBinary = "assets_pc_b.xml";
			break;
		}
		const TStdFileHandle* hBinaryFile = StdFile::Open(ReadAccess, pFilenameBinary, false);
		if (!StdFile::GetError(hBinaryFile))
		{
			unsigned int fileSize = StdFile::Length(hBinaryFile);
			unsigned char* pFileBuffer = new unsigned char[fileSize];
			StdFile::Serialize(hBinaryFile, fileSize, pFileBuffer);
			StdFile::Close(hBinaryFile);
			hBinaryFile = StdFile::MemoryFileOpen(ReadAccess, pFileBuffer, fileSize);
			if (StdFile::GetError(hBinaryFile))
			{
				delete[] pFileBuffer;
				Abort("Failed to load binary Asset Tree");
			}
			TArchiveReadFile archiveBinary(hBinaryFile, false);
			pTree->SerializeBinary(archiveBinary);
			StdFile::MemoryFileClose(hBinaryFile);
			delete[] pFileBuffer;
		}
		else
		{
			if (!PackageSystem::Deserialize(pFilename, "AssetTree", *pTree, false))
				Abort(TErrorString("Please run Assetscan, you don't have file \"%s\", so the resource manager can't initialize!", pFilename));
		}
	}
	else
	{
		Abort("Unable to create asset tree for TResourceManager. Out of memory?");
	}
	return pTree;
}










































// Registers the functions that load, initialize, unload and describe a resource type. A later call for the same
// type replaces them. Returns false if the type number is out of range.
bool TResourceManager::RegisterAssetType(unsigned int type, bool canBeImmediatelyLoaded, void*(*_load)(TArchive&, int, const TFileName&, void*), void (*_init)(void*), void (*_unload)(void*), const char*(*_stat64i32)(void*, int, int, char*), void (*_dep)(TArchiveReadFile&, TArray<TFileDependency>&), void (*_mapUnload)(void*)) // FUNCTION: SHH 0x10f1b980
{
	if (!m_callbackSystemInitialized)
	{
		m_callbackSystemInitialized = true;
		MemSet(m_assetIsStandardText, 0, sizeof(m_assetIsStandardText));
		MemSet(m_assetIsRawData, 0, sizeof(m_assetIsRawData));
		MemSet(m_assetRequiresEndianSwap, 0, sizeof(m_assetRequiresEndianSwap));
		MemSet(m_callbackIsInitialized, 0, sizeof(m_callbackIsInitialized));
		MemSet(m_callbackCanBeImmediateApplied, 0, sizeof(m_callbackCanBeImmediateApplied));
		MemSet(m_callbackLoad, 0, sizeof(m_callbackLoad));
		MemSet(m_callbackInit, 0, sizeof(m_callbackInit));
		MemSet(m_callbackUnload, 0, sizeof(m_callbackUnload));
		MemSet(m_callbackStat, 0, sizeof(m_callbackStat));
		MemSet(m_callbackMapUnload, 0, sizeof(m_callbackMapUnload));
	}
	if (type >= RESOURCETYPE_COUNT)
		return false;

	m_callbackIsInitialized[type] = true;
	m_callbackCanBeImmediateApplied[type] = canBeImmediatelyLoaded;
	m_callbackLoad[type] = _load;
	m_callbackInit[type] = _init;
	m_callbackUnload[type] = _unload;
	m_callbackStat[type] = _stat64i32;
	m_callbackDep[type] = _dep;
	m_callbackMapUnload[type] = _mapUnload;
	return true;
}

// Returns the load, init and unload functions of a resource type, or false if it is not registered.
bool TResourceManager::QueryRegisterAssetType(unsigned int type, bool& canBeImmediatelyLoaded, void*(*& _load)(TArchive&, int, const TFileName&, void*), void (*& _init)(void*), void (*& _unload)(void*)) // FUNCTION: SHH 0x10f1bad0
{
	canBeImmediatelyLoaded = false;
	if (!m_callbackSystemInitialized || type >= RESOURCETYPE_COUNT || !m_callbackIsInitialized[type])
		return false;
	canBeImmediatelyLoaded = m_callbackCanBeImmediateApplied[type];
	_load = m_callbackLoad[type];
	_init = m_callbackInit[type];
	_unload = m_callbackUnload[type];
	return true;
}



















// Starts with no resources and loads the asset tree of the platform, which is PC by default. When the game runs
// from pak files, also registers everything in the global pak and loads its XML files.
TResourceManager::TResourceManager(TResourceManager::EResourceManagerMode eResourceManagerMode, unsigned int platform) // FUNCTION: SHH 0x10f1bb40
	: m_numResources(0), m_isPrecaching(true), m_bIsGlobalPreCachePhase(true), m_levelPakHandle(0)
	, m_refinementCategory(0), m_pTree(0), m_bGameReinitializing(true), m_pSlayEdStreamingCacheManager(0)
	, m_loadComplete(false), m_debugLock(false), m_eResourceManagerMode(eResourceManagerMode), m_unlocking(false)
	, m_fnQueryLooseAssetPath(0), m_pResPreLoadCallback(0), m_pResPostLoadCallback(0)
	, unk142844(0), unk142884(0), unk1428C4(0), unk142904(false), unk142905(false), unk142906(false)
	, m_suspendStreamingCount(1), m_numStreamGroups(0)
{
	Mem_PushCategory("Resource manager", MEMORYGROUP_PROGRAMMING);
	s_pResMgr = this;
	CreateCompressionBuffers();
	MemSet(m_pDefaultResource, 0, sizeof(m_pDefaultResource));
	MemSet(m_nStackSegment, 0, sizeof(m_nStackSegment));
	if (!platform)
		platform = RESOURCEFLAG_PLATFORM_PC;
	m_platform = platform;
	if (m_eResourceManagerMode != eToolDebug)
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "AssetTree");
		m_pTree = static_cast<PackageSystem::TAssetTree*>(LoadAssetTree(m_pTree, m_platform));
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
	MemSet(m_dLoadTime, 0, sizeof(m_dLoadTime));
	MemSet(m_dLoadCount, 0, sizeof(m_dLoadCount));
	MemSet(m_dLoadBytes, 0, sizeof(m_dLoadBytes));
	s_clocksStart = TTimerManager::GetClocks();
	m_resourceHash.SetDivisor(101);
	s_pIOSyncEvent = new TSynchronizationEvent(true, true);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
	{
		const TString& allFiles = IStandard->base.pIF->pStaticParams->strLooseAssetFiles;
		allFiles.GetDelimited(s_looseAssetOnlyFiles, ',', false);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr())
		{
			TString reportName("resmgrout-");
			reportName.Append(IStandard->base.pIF->pStaticParams->strLevelName);
			reportName.Append(".txt");
			m_debugOut = StdFile::Open(CreateAccess, reportName.GetBufPtr(), false);
		}
		else
			m_debugOut = StdFile::Open(CreateAccess, "resmgrout.txt", false);
		s_pAlignedReadBuffer = new unsigned char[PACKED_ASSET_PAD_BYTES];
		TFileName pakFile("Pak\\PC\\global.pak", LOWERCASE);
		ReadPakFile(pakFile, PakFileType_Global);
		m_globalPakHandle = StdFile::Open(ReadAccess, pakFile.GetFullFilePath(), false);
		m_isPrecaching = false;
		m_bIsGlobalPreCachePhase = false;
		RegisterAssetTypeAsRawData(RESOURCETYPE_XML);
		for (unsigned int i = 0; i < m_numResources; ++i)
		{
			TResource_Base* pResource = &m_resources[i];
			unsigned int flags = pResource->m_flags;
			if (pResource->m_lockCount || pResource->m_pData)
				continue;
			if (flags & RESOURCEFLAG_FORCE_LOOSE)
				continue;
			if (pResource->m_type != RESOURCETYPE_XML)
				continue;
			if (flags & 0x400)
				continue;
			if (!pResource->m_pakFilePos)
				continue;
			BeginStreamGroup(pResource->m_streamGroup);
			Lock(pResource, 0);
			EndStreamGroup();
		}
	}
	else
		m_debugOut = 0;
	Mem_PopCategory("Resource manager");
}


























































// Frees the asset tree and the read buffer. Loaded resources are not freed and the pak files are not closed.
TResourceManager::~TResourceManager() // FUNCTION: SHH 0x10f1c210
{
	DestroyCompressionBuffers();
	delete s_pIOSyncEvent;
	s_pIOSyncEvent = 0;

	if (s_pAlignedReadBuffer)
	{
		delete s_pAlignedReadBuffer;
		s_pAlignedReadBuffer = 0;
	}

	delete m_pTree;
}





































// Registers the files of a level's pak and keeps the pak open for loading. Does nothing when the game runs from
// loose files.
void TResourceManager::InitPackMode(const char* szMapName) // FUNCTION: SHH 0x10f1c3d0
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
	{
		TFileName mapName(szMapName);
		mapName.SetExt(".pak");
		unsigned int startNumResources = m_numResources; // unused in the PC build
		TString pakPath("Pak\\PC\\");
		mapName.SetPath(pakPath);
		ReadPakFile(mapName, PakFileType_Level);
		m_levelPakHandle = StdFile::Open(ReadAccess, mapName.GetFullFilePath(), false);
	}
}







// Reads the platform's asset list from disk again, so files that were added to this list since the start are
// found. Loaded resources stay as they are.
void TResourceManager::Reset() // FUNCTION: SHH 0x10f1c4e0
{

	ASSERTMSG(m_platform == RESOURCEFLAG_PLATFORM_PC, "You can only reset the Resource Manager on PC!");

	if (m_pTree)
		delete m_pTree;

	m_pTree = new PackageSystem::TAssetTree;
	ASSERT(m_pTree != NULL);
	if (m_pTree)
		m_pTree = (PackageSystem::TAssetTree*)LoadAssetTree(m_pTree, m_platform);
}




// Suspends (true) or resumes (false) streaming by changing a counter. Nothing reads the counter, so this has no
// effect.
void TResourceManager::SuspendStreamGroup(bool suspended) // FUNCTION: SHH 0x10f1c690
{
	if (suspended)
		--m_suspendStreamingCount;
	else
		++m_suspendStreamingCount;
	ASSERT(m_suspendStreamingCount <= 1);
}
// Makes a stream group current until EndStreamGroup(). Without streaming, the global group is used instead.
void TResourceManager::BeginStreamGroup(int idxGroup) // FUNCTION: SHH 0x10f1c710
{
	if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->enableStreaming)
		idxGroup = GlobalStreamingGroup;

	unsigned short iThreadContext = Threading_GetCurrentThreadIndex() != 0;





	ASSERTMSG(m_nStackSegment[iThreadContext] < MAX_SEGMENT_INIT_STACK, TString("No room on the begin-end segment stack!"));
	ASSERTMSG(GlobalStreamingGroup <= idxGroup, "Invalid stream group index specified.");
	ASSERTMSG(idxGroup < 100, "Invalid stream group index specified");
	m_dStackSegment[iThreadContext][m_nStackSegment[iThreadContext]] = idxGroup;
	m_nStackSegment[iThreadContext]++;
}
// Goes back to the stream group that was current before the last BeginStreamGroup().
void TResourceManager::EndStreamGroup() // FUNCTION: SHH 0x10f1c950
{
	unsigned short iThreadContext = Threading_GetCurrentThreadIndex() != 0;



	ASSERTMSG(m_nStackSegment[ iThreadContext ] > 0, TString("Nothing on the segment stack!"));
	m_nStackSegment[iThreadContext]--;
	m_dStackSegment[iThreadContext][m_nStackSegment[iThreadContext]] = -1;
}


// Starts the phase in which resources for the whole game are requested.
void TResourceManager::BeginGlobalPreCachePhase() // FUNCTION: SHH 0x10f1ca80
{
	m_bIsGlobalPreCachePhase = true;
	m_isPrecaching = true;
}


// Ends the global phase and remembers where the resources of the level start. Precaching itself goes on.
void TResourceManager::EndGlobalPreCachePhase() // FUNCTION: SHH 0x10f1caa0
{
	m_bIsGlobalPreCachePhase = false;
	s_iLevelResIndexBegin = m_numResources;
}


// Looks up a resource by file name, loads and locks it, and returns its data, or NULL. The flags are not used.
void* TResourceManager::Lock(const TFileName& filename, unsigned int type, unsigned int flags) // FUNCTION: SHH 0x10f1cad0
{
	TResource_Base* pResource = GetResource(filename, type);
	if (!pResource)
		return 0;
	Lock(pResource, 0);
	return pResource->m_pData;
}



// Looks up a resource by id string, loads and locks it, and returns its data, or NULL. The flags are not used.
void* TResourceManager::Lock(const TIDString& filename, unsigned int type, unsigned int flags) // FUNCTION: SHH 0x10f1cb70
{
	TResource_Base* pResource = GetResource(filename, type);
	if (!pResource)
		return 0;
	Lock(pResource, 0);
	return pResource->m_pData;
}


// Locks a text file by file name and returns its reader, or NULL. The parameters say how to split the text;
// they only matter if the file is not loaded yet.
TTextReader* TResourceManager::Lock_Ext(const TFileName& filename, unsigned int type, unsigned int flags, TTextReaderParams& params) // FUNCTION: SHH 0x10f1cbb0
{
	TResource_Base* pResource = GetResource(filename, type);
	if (!pResource)
		return 0;
	Lock(pResource, &params);
	return static_cast<TTextReader*>(pResource->m_pData);
}


// Locks a text file by id string and returns its reader, or NULL. The parameters say how to split the text;
// they only matter if the file is not loaded yet.
TTextReader* TResourceManager::Lock_Ext(const TIDString& filename, unsigned int type, unsigned int flags, TTextReaderParams& params) // FUNCTION: SHH 0x10f1cc50
{
	TResource_Base* pResource = GetResource(filename, type);
	if (!pResource)
		return 0;
	Lock(pResource, &params);
	return static_cast<TTextReader*>(pResource->m_pData);

}















// The memory group names of G_GetMemoryGroupName (StdMemory.h), expanded inline here as in the other report units.
static inline const char* GetBudgetMemoryGroupName(TMemoryGroup group)
{
	switch (group)
	{
	case MEMORYGROUP_ENVIRONMENT_ART: return "<EnvironmentArt>";
	case MEMORYGROUP_CHARACTER_ART: return "<CharacterArt>";
	case MEMORYGROUP_SCRIPT_ANIMATION: return "<Script/Animation>";
	case MEMORYGROUP_LEVEL_DESIGN: return "<LevelDesign>";
	case MEMORYGROUP_CINEMATIC: return "<Cinematic>";
	case MEMORYGROUP_FX_UI: return "<FX/UI>";
	case MEMORYGROUP_AUDIO: return "<Audio>";
	case MEMORYGROUP_PROGRAMMING: return "<Code>";
	case MEMORYGROUP_RENDERER_SYSTEM: return "<RendererSystem>";
	case MEMORYGROUP_FIXED_OVERHEAD: return "<FixedOverhead>";
	case MEMORYGROUP_UNCATEGORIZED: return "<Uncategorized>";
	default: return "?";
	}
}

void Mem_QueryRefinementCategory(short minIndex, short maxIndex, bool (*cbfn)(int, short, short)); // defined in StdMemory.cpp
// Removes one lock from the resource that owns this data. Always returns true, even if none owns it.
bool TResourceManager::Unlock(void* pData) // FUNCTION: SHH 0x10f1cca0
{
	m_unlocking = true;
	for (unsigned int i = 0; i < m_numResources; ++i)
	{
		if (m_resources[i].m_pData == pData)
		{
			bool unlocked = Unlock(&m_resources[i], false, false);
			m_unlocking = false;
			return unlocked;
		}
	}
	m_unlocking = false;
	return true;
}
// Opens a file and returns what the callback makes of it. Aborts if the file can't be opened.
void* TResourceManager::_Legacy_FileManualArchive(const TFileName& filename, void*(*callback)(const TFileName&, TArchive&)) // FUNCTION: SHH 0x10f1cd30
{
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, filename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(fileHandle))
		Abort(TErrorString("Can't manual archive file %s, as it can't be found on disk!", filename.GetFilePath(KEEP_EXT)));

	TArchiveReadFile archiveRead(fileHandle, false);
	void* pData = callback(filename, archiveRead);
	StdFile::Close(fileHandle);
	return pData;
}
// Finds assets of a type by name or, with '*' at the end, by the start of their path. Returns false if none.
bool TResourceManager::_Legacy_QueryResourceLocations(const TFileName& filenameOnly, unsigned int type, TArray<TFileName>& dFullPaths) // FUNCTION: SHH 0x10f1ce60
{
	dFullPaths.Clear();
	if (m_pTree)
	{
		m_pTree->QueryWildcards(filenameOnly.GetFilePath(REMOVE_EXT), type, dFullPaths);
		return dFullPaths.Length() > 0;
	}
	else
	{
		Abort("NYI");
		return false;
	}
}
// Stores a default resource for a type, for GetDefaultResource(). A type number out of range is ignored.
void TResourceManager::SetDefaultResource(unsigned int type, void* pData) // FUNCTION: SHH 0x10f1cf30
{
	if (type < 0 || type >= RESOURCETYPE_COUNT) return;
	m_pDefaultResource[type] = pData;
}
// Returns the resource that SetDefaultResource() stored for a type, or NULL if none is set.
void* TResourceManager::GetDefaultResource(unsigned int type) // FUNCTION: SHH 0x10f1cf60
{
	if (type < 0 || type >= RESOURCETYPE_COUNT) return 0;
	return m_pDefaultResource[type];
}
// Returns true once SetLoadComplete() has been called.
bool TResourceManager::IsLoadComplete() const // FUNCTION: SHH 0x10f1cf90
{
	return m_loadComplete;
}
// Ends loading: stops precaching, closes the debug file and, if enabled, logs memory use and load times.
void TResourceManager::SetLoadComplete() // FUNCTION: SHH 0x10f1cfb0
{
	m_isPrecaching = false;
	m_loadComplete = true;
	if (m_debugOut)
		StdFile::Close(m_debugOut);
	m_debugOut = 0;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logXML)
	{
		LogMemoryStats();
		LogStreamGroups(IStandard->base.pIF->pStaticParams->strLevelName);
		GenerateDummyLoadedFile();
	}

	if (IStandard->base.pIF->pStaticParams->logLoad)
	{
		float totalGameTime = TTimerManager::GetClocksDeltaAndConvertMs(s_clocksStart) * 0.001f;
		float assetTime = 0.0f;
		int totalBytes = 0;
		Log(TString("\n<*** Logging disk transfer load times ***>\n"));
		Log(TString("\tTp  Extension    Cnt  Second  Disk-Bytes"));
		Log(TString("\t--  ----------   ---  ------  ----------"));
		for (int i = 0; i < RESOURCETYPE_COUNT; ++i)
		{
			if (m_dLoadCount[i])
			{
				assetTime += m_dLoadTime[i];
				totalBytes += m_dLoadBytes[i];
				Log(TString("\t%2d  %-10s   %3d  %6.3f  %5d KB (%5d KB / sec)", i, m_pTree->QueryAssetExt(i), m_dLoadCount[i], m_dLoadTime[i], m_dLoadBytes[i] >> 10, (int)((float)(m_dLoadBytes[i] >> 10) / m_dLoadTime[i])));
			}
		}
		Log(TString("\n\tTotal asset load time      : %.3f seconds", assetTime));
		Log(TString("\tTotal game load time       : %.3f seconds", totalGameTime));
		Log(TString("\tTotal bytes read from disk : %d KB\n", totalBytes >> 10));
	}
}

// SetLoadComplete (0x10f1cfb0) defined below to preserve line numbers.
void TResourceManager::Tick(float& elapsedTime, unsigned int& flags) // FUNCTION: SHH 0x10f1d600
{
}
// Returns the stream group that is current on this thread, or -1 (global) without one or without streaming.
int TResourceManager::QueryStreamingGroup() // FUNCTION: SHH 0x10f1d610
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableStreaming)
	{
		unsigned short iThreadContext = Threading_GetCurrentThreadIndex() != 0;
		int iStackTop;
		if ((iStackTop = m_nStackSegment[iThreadContext] - 1) >= 0)
			return m_dStackSegment[iThreadContext][iStackTop];
	}

	return -1;
}
// Does nothing; object tracking is empty.
void TResourceManager::TrackObject(const char* className, int ID, const TIDString& instanceName, TRACKING_STAGE stage) // FUNCTION: SHH 0x10f1d690
{



}
// Calls a function for each asset of a type with the folder's path, the folder's name and the asset's name.
void TResourceManager::ForEachResourceOfType_DirAndNameOnly(unsigned int type, void (*callback)(const char*, const char*, const char*, void*), void* pAppData) // FUNCTION: SHH 0x10f1d6a0
{

	if (m_pTree)
	{
		TArray<const char*> dAll;
		m_pTree->QueryAll(dAll, type);
		for (int i = 0; i < dAll.Length(); ++i)
		{
			TFileName filename;
			QueryPath(dAll[i], type, filename);
			TString strRoot(filename.GetFilePath(KEEP_EXT));
			TString strDir;
			strRoot.Path_GetPath();
			if (strRoot.Length() > 0)
				strRoot.SetLength(strRoot.Length() - 1);
			strDir = strRoot;
			strDir.Path_GetName();
			callback(strRoot.GetBufPtr(), strDir.GetBufPtr(), dAll[i], pAppData);
		}
	}
	else
		Abort("NYI");
}
// Returns the number of registered resources, loaded or not.
int TResourceManager::GetNumResources() // FUNCTION: SHH 0x10f1d8a0
{

	return m_numResources;
}
// Returns the resource at an index in the table. The index is not checked.
TResource_Base* TResourceManager::GetResourceNum(int iResource) // FUNCTION: SHH 0x10f1d8c0
{

	return &m_resources[iResource];
}

// Finds an asset's full path in the asset tree, or else by the loose file lookup. Returns false if not found.
bool TResourceManager::QueryPath(const char* pResName, unsigned int type, TFileName& filename) // FUNCTION: SHH 0x10f1d8e0
{
	if (!m_pTree && !m_fnQueryLooseAssetPath)
		Abort("NYI");

	bool bFound = false;
	if (m_pTree)
		bFound = m_pTree->QueryAssetPath(pResName, type, filename);
	if (!bFound && m_fnQueryLooseAssetPath)
		bFound = m_fnQueryLooseAssetPath(pResName, type, &filename);
	return bFound;
}









// Same as above, but looks in the asset tree given as pData, and only there.
bool TResourceManager::QueryPath(const char* pResName, unsigned int type, TFileName& filename, void* pData) // FUNCTION: SHH 0x10f1d9e0
{
	ASSERT(pData != NULL);
	PackageSystem::TAssetTree* pTree = static_cast<PackageSystem::TAssetTree*>(pData);
	return pTree->QueryAssetPath(pResName, type, filename);
}



// Returns true if this address is the loaded data of a resource of the given type.
bool TResourceManager::QueryIsResourceAddress(const void* pData, unsigned int type) // FUNCTION: SHH 0x10f1da40
{
	for (unsigned int i = 0; i < m_numResources; ++i)
	{
		if (m_resources[i].m_pData == pData && m_resources[i].m_type == type)
			return true;
	}
	return false;
}


// Returns the file extension that belongs to a resource type. Aborts if there is no asset tree.
const char* TResourceManager::QueryResourceTypeExtension(unsigned int type) // FUNCTION: SHH 0x10f1dab0
{
	if (m_pTree)
		return m_pTree->QueryAssetExt(type);
	Abort("NYI");
	return 0;
}





// Same as above, but uses the asset tree given as pData.
const char* TResourceManager::QueryResourceTypeExtension(unsigned int type, void* pData) // FUNCTION: SHH 0x10f1db60
{
	ASSERT(pData != NULL);
	PackageSystem::TAssetTree* pTree = static_cast<PackageSystem::TAssetTree*>(pData);
	return pTree->QueryAssetExt(type);
}

// Finds the resource type that belongs to a file extension. Returns false if there is none.
bool TResourceManager::QueryTypeFromExtension(const char* pszExt, unsigned int& type) // FUNCTION: SHH 0x10f1dbb0
{
	if (m_pTree)
		return m_pTree->QueryTypeExt(pszExt, type);
	return false;
}


// Returns true if the asset tree, or else the function set by RegisterQueryLooseAssetPath(), knows this file.
bool TResourceManager::QueryResourceExists(const TFileName& fullName, unsigned int type) // FUNCTION: SHH 0x10f1dbf0
{
	if (!m_pTree && !m_fnQueryLooseAssetPath)
		Abort("NYI");
	bool bFound = false;
	if (m_pTree)
		bFound = m_pTree->QueryAssetExists(fullName.GetFile(REMOVE_EXT), type);
	if (!bFound && m_fnQueryLooseAssetPath)
		bFound = m_fnQueryLooseAssetPath(fullName.GetFile(REMOVE_EXT), type, 0);
	return bFound;
}







// Finds the file name of the resource that owns this data. Returns false if no resource of the type does.
bool TResourceManager::QueryResourceNameFromData(TFileName& output, void* pData, unsigned int type) // FUNCTION: SHH 0x10f1dcf0
{
	for (unsigned int i = 0; i < m_numResources; ++i)
	{
		if (m_resources[i].m_pData == pData && m_resources[i].m_type == type)
		{
			output = m_resources[i].m_resourceManagerFilename;
			return true;
		}
	}
	return false;
}




// Returns the file name, with path, that was stored when the resource was registered.
void TResourceManager::GetResourceFilename(TResource_Base* pResource, TFileName& outFilename) // FUNCTION: SHH 0x10f1dd80
{
	outFilename = pResource->m_resourceManagerFilename;
}

// Guesses the memory budget group from the folder names in a file path. Characters and weapons, or effects and
// interface, are recognized; all the rest counts as environment art.
TMemoryGroup TResourceManager::QueryMemoryCategoryFromResourcePath(const char* pPath) // FUNCTION: SHH 0x10f1dda0
{
	TMemoryGroup group = MEMORYGROUP_UNCATEGORIZED;
	if (StrStr(pPath, "chars") || StrStr(pPath, "weapons"))
		group = MEMORYGROUP_CHARACTER_ART;
	else if (StrStr(pPath, "effects") || StrStr(pPath, "interface") ||
		StrStr(pPath, "particlesynth") || StrStr(pPath, "renderdebug"))
		group = MEMORYGROUP_FX_UI;
	else
		group = MEMORYGROUP_ENVIRONMENT_ART;
	return group;
}









// Finds the memory group for a file's path. Returns true if it, or the category name, differs from the current
// memory category, which tells the caller to push a new one.
bool TResourceManager::QueryResourceMemCategory(const char* pPath, char* pCategoryName, TMemoryGroup& MemGroup) // FUNCTION: SHH 0x10f1de50
{
	MemGroup = MEMORYGROUP_UNCATEGORIZED;
	bool bFound = false;
	TMemoryCategory* pCategory = Mem_GetCurrentCategory();
	if (pCategory)
	{
		MemGroup = QueryMemoryCategoryFromResourcePath(pPath);
		if (pCategory->group != MemGroup || StrICmp(pCategoryName, pCategory->pName))
			bFound = true;
	}
	return bFound;
}







// Starts a section in which resources may be requested after the precache phase without an assert. Such
// sections can't be nested.
void TResourceManager::BeginDebugLock() // FUNCTION: SHH 0x10f1dec0
{
	ASSERT(!m_debugLock);
	m_debugLock = true;
}

// Ends the section started by BeginDebugLock().
void TResourceManager::EndDebugLock() // FUNCTION: SHH 0x10f1df10
{
	ASSERT(m_debugLock);
	m_debugLock = false;
}

// Sets the department that warnings about missing resources go to, until the matching Pop call.
void TResourceManager::Push_DepartmentWarningCategory(TWarningCategory category) // FUNCTION: SHH 0x10f1df60
{
	m_dWarningCategory.Add(category);
	ASSERT(m_dWarningCategory.Length() < 8);
}

// Goes back to the previous department for warnings about missing resources.
void TResourceManager::Pop_DepartmentWarningCategory() // FUNCTION: SHH 0x10f1dfc0
{
	m_dWarningCategory.Pop();
}

// Returns the department that missing resources are reported to, or the given default if none is set.
TWarningCategory TResourceManager::GetCurrentDeparthmentWarningCategory(TWarningCategory defaultCat) // FUNCTION: SHH 0x10f1dfe0
{
	if (m_dWarningCategory.Length())
		return m_dWarningCategory[m_dWarningCategory.Length() - 1];
	return defaultCat;
}

// Warns the current department that a resource could not be loaded, unless its flags ask for silence.
void TResourceManager::_MissingAsset(const TIDString& name, unsigned int type, unsigned int flags) // FUNCTION: SHH 0x10f1e030
{
	if (flags & RESOURCEFLAG_SILENT)
		return;
	TWarningCategory category = WARNING_Programming;
	if (m_dWarningCategory.Length())
		category = m_dWarningCategory[m_dWarningCategory.Length() - 1];
	Warning(category, TString("Couldn't load resource '%s' (extension=%s, type=%d)",
		name.ToCharPtr(), QueryResourceTypeExtension(type), type));
}


// Load function for text types. pExtendedData must hold the text reader's parameters.
void* TResourceManager::_StdText_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10f1e160
{
	ASSERTMSG(pExtendedData, TString("No extended data!  Unknown text processing method"));
	TTimerManager::PushTimer(__FILE__, __LINE__, "LockTextFile");
	TTextReader* pReader = new TTextReader(archive, archiveLength, *static_cast<TTextReaderParams*>(pExtendedData));
	TTimerManager::PopTimer(__FILE__, __LINE__);
	return pReader;
}

// Unload function for text types. The shared empty reader is never deleted.
void TResourceManager::_StdText_Unload(void* pData) // FUNCTION: SHH 0x10f1e2b0
{
	if (pData != &TTextReader::s_NullReader)
		delete static_cast<TTextReader*>(pData);
}


// Load function for raw types: reads the whole file into one block that starts with its size and a pointer to
// the data.
void* TResourceManager::_RawData_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10f1e2f0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "LockRawFile");

	Mem_PushCategory("ResourceRawData", MEMORYGROUP_PROGRAMMING);

	TRawResourceData* pData = static_cast<TRawResourceData*>(__Mem_Allocate(archiveLength + sizeof(TRawResourceData), 16, __FILE__, __LINE__));
	Mem_PopCategory("ResourceRawData");

	pData->size = archiveLength;
	pData->pBuffer = pData + 1;

	archive.Serialize(pData->pBuffer, archiveLength);



	TTimerManager::PopTimer(__FILE__, __LINE__);
	return pData;
}
// Unload function for raw types: frees the block.
void TResourceManager::_RawData_Unload(void* pData) // FUNCTION: SHH 0x10f1e390
{
	if (pData)
		Mem_Free(pData);
}
// Sets a function that looks up files which are not in the asset tree.
void TResourceManager::RegisterQueryLooseAssetPath(bool (*fnQueryLooseAssetPath)(const char*, unsigned int, TFileName*)) // FUNCTION: SHH 0x10f1e3b0
{
	m_fnQueryLooseAssetPath = fnQueryLooseAssetPath;
}
// Copies the memory budget of each memory group, in megabytes, for the memory report.
void TResourceManager::RegisterGameTitleMemoryBudget(float* pBudget) // FUNCTION: SHH 0x10f1e3d0
{
	MemCpy(s_gameTitleMemoryBudget, pBudget, sizeof(s_gameTitleMemoryBudget));
}









// Returns the memory budget of a group in megabytes.
static float QueryMemoryBudget(TMemoryGroup GroupIndex) // FUNCTION: SHH 0x10f22320 static QueryMemoryBudget
{
	ASSERT(GroupIndex < MEMORYGROUP_MAX);
	return s_gameTitleMemoryBudget[GroupIndex];
}
// Adds one memory block to the totals of the resource it was allocated for. Returns true to go on.
bool TResourceManager::QueryRefinementCallback(int size, short refinement, short category) // FUNCTION: SHH 0x10f1e3f0
{
	TResourceManager* pResMgr = IStandard->base.pIF->pRes;
	if (pResMgr->m_dRefinement.Length() <= pResMgr->m_refinementCategory)
	{
		int start = pResMgr->m_dRefinement.Length();
		pResMgr->m_dRefinement.SetLength(pResMgr->m_refinementCategory + 1, TMemoryRefinement());
		for (int i = start; i < pResMgr->m_dRefinement.Length(); ++i)
			MemSet(&pResMgr->m_dRefinement[i], 0, sizeof(TMemoryRefinement));
	}
	pResMgr->m_dRefinement[refinement].bytes += (size + 31) & ~15;
	pResMgr->m_dRefinement[refinement].category = category;
	++pResMgr->m_dRefinement[refinement].allocs;
	return true;
}
// Returns the name that the memory report prints for an asset subcategory.
char* GetAssetSubcategoryString(int subcategory) // FUNCTION: SHH 0x10f1e510
{
	switch (subcategory)
	{
	case 2:
		return "Character";
	case 3:
		return "Weapon";
	case 1:
		return "Level";
	case 4:
		return "Prop";
	case 5:
		return "FX";
	case 6:
		return "UI";
	default:
		return "Uncategorized elements";
	}
}
// Adds up the file sizes of the loaded textures that don't stream, for level, character and effects art.
void TResourceManager::ApproximateAggregateAssetTotals(TResourceManager::TApproximatedAggregates& approxAggregates) // FUNCTION: SHH 0x10f1e580
{
	for (unsigned int i = 0; i < m_numResources; ++i)
	{

		TResource_Base& res = m_resources[i];


		int category = m_dRefinement[res.m_refinementCategory].category;


		if (res.m_flags & RESOURCEFLAG_STREAMING)
			continue;



		if (!res.m_pData)
			continue;

		int numTextures = 0; // numTextures and nBytes are never read: the original kept them
		int nBytes = 0;
		switch (category)
		{
		case MEMORYGROUP_ENVIRONMENT_ART:
			if (res.GetType() == RESOURCETYPE_TEXTURE)
				approxAggregates.nGlobalEnvTextures += res.m_origSize;
			break;
		case MEMORYGROUP_CHARACTER_ART:
			if (res.GetType() == RESOURCETYPE_TEXTURE)
				approxAggregates.nGlobalCharTextures += res.m_origSize;
			break;
		case MEMORYGROUP_FX_UI:
			if (res.GetType() == RESOURCETYPE_TEXTURE)
				approxAggregates.nGlobalFXTextures += res.m_origSize;
			break;
		}
	}


	approxAggregates.nTotalApproxTextures = approxAggregates.nGlobalCharTextures + approxAggregates.nGlobalEnvTextures + approxAggregates.nGlobalFXTextures;

}

// Writes a memory report to a .csv file named after the level: usage by asset type, by asset and by memory
// group, next to each group's budget. If textures are reduced in size, the texture figures are estimates.
void TResourceManager::LogMemoryStats() // FUNCTION: SHH 0x10f1e6e0
{
	char platform[] = "PC";
	char build[] = "Release";
	char pWriteBuffer[1024] = { 0 };
	const char* pReportFilename = 0;
	unsigned long dummy;
	TString str_filename("memory_%s_%s_%s%s.csv", *IStandard->base.pIF->pStaticParams->strLevelName, platform, build, !Mem_IsInLevelHeap() ? "_p" : "");
	TFileName fn_filename(str_filename, LOWERCASE);
	pReportFilename = fn_filename.GetFullFilePath();
	Log(TString("Generating memory report: %s", pReportFilename));
	void* fp = INVALID_HANDLE_VALUE;
	fp = CreateFileA(pReportFilename, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
	if (fp == INVALID_HANDLE_VALUE)
	{
		Abort(TErrorString("Couldn't open file '%s' for status output", pReportFilename));
		return;
	}

	m_dRefinement.Clear();
	Mem_QueryRefinementCategory(1, 0x7fff, QueryRefinementCallback);
	static bool bAlreadyGenerated = false;
	bAlreadyGenerated = true;
	const float OneMB = 1024.0f * 1024.0f;

	int dBytes[RESOURCETYPE_COUNT];
	int dCount[RESOURCETYPE_COUNT];
	int dAllocs[RESOURCETYPE_COUNT];
	MemSet(dBytes, 0, sizeof(dBytes));
	MemSet(dCount, 0, sizeof(dCount));
	MemSet(dAllocs, 0, sizeof(dAllocs));
	int totalCount = 0;
	int totalBytes = 0;
	int totalAllocs = 0;
	int iTotalBucketBytes = 0;
	int dCategoryBytes[MEMORYGROUP_MAX][RESOURCETYPE_COUNT];
	int dCategoryTotal[MEMORYGROUP_MAX];
	float subcategoryTextureTotalBytes[7];
	float subcategoryModelTotalBytes[7];
	int subcategoryTextureTotalAllocs[7];
	int subcategoryModelTotalAllocs[7];
	int dCategoryBucketTotal[MEMORYGROUP_MAX];
	int dCategoryUntrackedBytes[MEMORYGROUP_MAX][5];
	MemSet(dCategoryBytes, 0, sizeof(dCategoryBytes));
	MemSet(dCategoryTotal, 0, sizeof(dCategoryTotal));
	MemSet(subcategoryTextureTotalBytes, 0, sizeof(subcategoryTextureTotalBytes));
	MemSet(subcategoryModelTotalBytes, 0, sizeof(subcategoryModelTotalBytes));
	MemSet(subcategoryTextureTotalAllocs, 0, sizeof(subcategoryTextureTotalAllocs));
	MemSet(subcategoryModelTotalAllocs, 0, sizeof(subcategoryModelTotalAllocs));
	MemSet(dCategoryBucketTotal, 0, sizeof(dCategoryBucketTotal));
	MemSet(dCategoryUntrackedBytes, 0, sizeof(dCategoryUntrackedBytes));

	TMemoryGroup MemGroup;
	for (int i = 0; i < m_numResources; i++)
	{
		TResource_Base& res = m_resources[i];
		dBytes[res.m_type] += m_dRefinement[res.m_refinementCategory].bytes;
		dAllocs[res.m_type] += m_dRefinement[res.m_refinementCategory].allocs;
		dCount[res.m_type]++;
		for (int j = 0; j < 5; j++)
		{
			m_dRefinement[res.m_refinementCategory].bytes += res.m_untrackedBytes[j];
			dCategoryUntrackedBytes[m_dRefinement[res.m_refinementCategory].category][j] += res.m_untrackedBytes[j];
		}
		totalBytes += m_dRefinement[res.m_refinementCategory].bytes;
		totalAllocs += m_dRefinement[res.m_refinementCategory].allocs;
		totalCount++;
		MemGroup = static_cast<TMemoryGroup>(m_dRefinement[res.m_refinementCategory].category);
		if (MemGroup < MEMORYGROUP_MAX)
		{
			dCategoryBytes[MemGroup][res.m_type] += m_dRefinement[res.m_refinementCategory].bytes;
			dCategoryTotal[MemGroup] += m_dRefinement[res.m_refinementCategory].bytes;
		}
	}

	{
		int iEntry = MEMORYGROUP_MAX;
		while (iEntry--)
		{
			dCategoryBucketTotal[iEntry] = IStandard->base.pIF->pStreamMgr->GetBucketAllocationsForCategory(static_cast<TMemoryGroup>(iEntry));
			dCategoryTotal[iEntry] += dCategoryBucketTotal[iEntry];
			iTotalBucketBytes += dCategoryBucketTotal[iEntry];
		}
	}

	bool bReportIsApproximated = false;
	MemReport Report;
	Mem_GetAllocationStats(Report);
	TResourceManager::TApproximatedAggregates approxAggregates;
	if (IStandard->base.pIF->pStaticParams->skipFirstTextureMIP < 4096 || IStandard->base.pIF->pDynamicParams->AutoDownResTextures)
	{
		sprintf(pWriteBuffer, "\n\n\n,,,======== WARNING ========\n\n,,\"skipFirstTextureMIP=%d, autoDownResTextures=%d\" so reported texture usage is approximated!!  Some sections are omitted from report.\n\n,,,======== WARNING ========\n\n\n\n", IStandard->base.pIF->pStaticParams->skipFirstTextureMIP, IStandard->base.pIF->pDynamicParams->AutoDownResTextures);
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		bReportIsApproximated = true;
		ApproximateAggregateAssetTotals(approxAggregates);
		dBytes[RESOURCETYPE_TEXTURE] = approxAggregates.nTotalApproxTextures;
		dCategoryTotal[MEMORYGROUP_ENVIRONMENT_ART] -= dCategoryBytes[MEMORYGROUP_ENVIRONMENT_ART][RESOURCETYPE_TEXTURE];
		dCategoryTotal[MEMORYGROUP_CHARACTER_ART] -= dCategoryBytes[MEMORYGROUP_CHARACTER_ART][RESOURCETYPE_TEXTURE];
		dCategoryTotal[MEMORYGROUP_FX_UI] -= dCategoryBytes[MEMORYGROUP_FX_UI][RESOURCETYPE_TEXTURE];
		dCategoryBytes[MEMORYGROUP_ENVIRONMENT_ART][RESOURCETYPE_TEXTURE] = approxAggregates.nGlobalEnvTextures;
		dCategoryBytes[MEMORYGROUP_CHARACTER_ART][RESOURCETYPE_TEXTURE] = approxAggregates.nGlobalCharTextures;
		dCategoryBytes[MEMORYGROUP_FX_UI][RESOURCETYPE_TEXTURE] = approxAggregates.nGlobalFXTextures;
		dCategoryTotal[MEMORYGROUP_ENVIRONMENT_ART] += approxAggregates.nGlobalEnvTextures;
		dCategoryTotal[MEMORYGROUP_CHARACTER_ART] += approxAggregates.nGlobalCharTextures;
		dCategoryTotal[MEMORYGROUP_FX_UI] += approxAggregates.nGlobalFXTextures;
		Report.GroupStats[MEMORYGROUP_ENVIRONMENT_ART].TotalBytes = dCategoryTotal[MEMORYGROUP_ENVIRONMENT_ART];
		Report.GroupStats[MEMORYGROUP_CHARACTER_ART].TotalBytes = dCategoryTotal[MEMORYGROUP_CHARACTER_ART];
		Report.GroupStats[MEMORYGROUP_FX_UI].TotalBytes = dCategoryTotal[MEMORYGROUP_FX_UI];
	}

	float TotalAssetMemory = 0.0f;
	for (int i = 0; i < RESOURCETYPE_COUNT; i++)
	{
		if (dCount[i])
		{
			if (bReportIsApproximated && i == RESOURCETYPE_TEXTURE)
				TotalAssetMemory += approxAggregates.nTotalApproxTextures;
			else
				TotalAssetMemory += dBytes[i];
		}
	}

	sprintf(pWriteBuffer, "\nAsset Allocations by type:\n\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	sprintf(pWriteBuffer, "Extension,Type,AssetCount,KB,MB,Allocs,AvgKB,");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	for (int i = 0; i < MEMORYGROUP_MAX; i++)
	{
		sprintf(pWriteBuffer, ",%s", GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(i)));
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	}
	sprintf(pWriteBuffer, "\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);

	if (bReportIsApproximated)
		totalBytes = 0;
	for (int i = 0; i < RESOURCETYPE_COUNT; i++)
	{
		if (dCount[i])
		{
			sprintf(pWriteBuffer, "%s (%s),< %d >,%d,%d,%d,%d,%d,", m_pTree->QueryAssetDesc(i), m_pTree->QueryAssetExt(i), i, dCount[i], dBytes[i] >> 10, dBytes[i] >> 20, dAllocs[i], dBytes[i] / dCount[i] / 1024);
			WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
			for (int j = 0; j < MEMORYGROUP_MAX; j++)
			{
				sprintf(pWriteBuffer, ",%.2f", dCategoryBytes[j][i] / (1024.0f * 1024.0f));
				WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
				if (bReportIsApproximated)
					totalBytes += dCategoryBytes[j][i];
			}
			sprintf(pWriteBuffer, "\n");
			WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		}
	}

	int iBucketCount = IStandard->base.pIF->pStreamMgr->GetNumStreamBuckets();
	if (iBucketCount > 0)
	{
		sprintf(pWriteBuffer, "Stream Buckets,,%d,%d,%d,%d,%d,", iBucketCount, iTotalBucketBytes >> 10, iTotalBucketBytes >> 20, iBucketCount, iBucketCount ? (iTotalBucketBytes / iBucketCount) >> 10 : 0);
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		for (int i = 0; i < MEMORYGROUP_MAX; i++)
		{
			sprintf(pWriteBuffer, ",%.2f", dCategoryBucketTotal[i] / (1024.0f * 1024.0f));
			WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		}
		sprintf(pWriteBuffer, "\n");
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	}

	sprintf(pWriteBuffer, "\nTOTAL,,%d,%.3f,%d,%d,,", totalCount, totalBytes / 1024.0f, totalBytes >> 20, totalAllocs);
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	for (int i = 0; i < MEMORYGROUP_MAX; i++)
	{
		sprintf(pWriteBuffer, ",%.2f", dCategoryTotal[i] / (1024.0f * 1024.0f));
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	}
	sprintf(pWriteBuffer, "\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);

	{
		int TotalBudget = 0;
		for (int j = 0; j < MEMORYGROUP_MAX; j++)
			TotalBudget += QueryMemoryBudget(static_cast<TMemoryGroup>(j));
		sprintf(pWriteBuffer, "\n");
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		sprintf(pWriteBuffer, "BUDGET,,,,%.2f,,,", static_cast<float>(TotalBudget));
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		for (int j = 0; j < MEMORYGROUP_MAX; j++)
		{
			sprintf(pWriteBuffer, ",%.2f", QueryMemoryBudget(static_cast<TMemoryGroup>(j)));
			WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		}
		sprintf(pWriteBuffer, "\n");
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	}

	sprintf(pWriteBuffer, "\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	for (int type = 0; type < RESOURCETYPE_COUNT; type++)
	{
		TArray<TResource_Base*> dInst;
		if (dCount[type])
		{
			dInst.Clear();
			for (int i = 0; i < m_numResources; i++)
			{
				if (m_resources[i].m_type != type)
					continue;
				TResource_Base* res = &m_resources[i];
				if (res->m_pData && !(res->m_flags & RESOURCEFLAG_DISABLED))
				{
					dInst.Add(res);
					m_dRefinement[res->m_refinementCategory].subcategory = 0;
					if (type == RESOURCETYPE_TEXTURE || type == RESOURCETYPE_MODEL)
					{
						TFileName path;
						QueryPath(res->m_filename.ToCharPtr(), res->m_type, path);
						short subcategory = 0;
						if (StrStr(path.GetPath(), "effects") || StrStr(path.GetPath(), "particlesynth") || StrStr(path.GetPath(), "renderdebug"))
							subcategory = 5;
						else if (StrStr(path.GetPath(), "interface"))
							subcategory = 6;
						else if (StrStr(path.GetPath(), "props"))
							subcategory = 4;
						else if (StrStr(path.GetPath(), "levels") || StrStr(path.GetPath(), "materials") || StrStr(path.GetPath(), "sharedmaps"))
							subcategory = 1;
						else if (StrStr(path.GetPath(), "weapons"))
							subcategory = 3;
						else if (StrStr(path.GetPath(), "chars"))
							subcategory = 2;
						m_dRefinement[res->m_refinementCategory].subcategory = subcategory;
					}
				}
			}
			if (dInst.Length() == 0)
				continue;

			for (int i = 0; i < dInst.Length() - 1; i++)
			{
				for (int j = i + 1; j < dInst.Length(); j++)
				{
					if (m_callbackStat[type])
					{
						if (m_dRefinement[dInst[i]->m_refinementCategory].subcategory == m_dRefinement[dInst[j]->m_refinementCategory].subcategory)
						{
							if (m_dRefinement[dInst[i]->m_refinementCategory].bytes < m_dRefinement[dInst[j]->m_refinementCategory].bytes)
							{
								TResource_Base* temp = dInst[j];
								dInst[j] = dInst[i];
								dInst[i] = temp;
							}
						}
						else if (m_dRefinement[dInst[i]->m_refinementCategory].subcategory > m_dRefinement[dInst[j]->m_refinementCategory].subcategory)
						{
							TResource_Base* temp = dInst[j];
							dInst[j] = dInst[i];
							dInst[i] = temp;
						}
					}
					else
					{
						if (StrCmp(GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(m_dRefinement[dInst[i]->m_refinementCategory].category)), GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(m_dRefinement[dInst[j]->m_refinementCategory].category))) > 0)
						{
							TResource_Base* temp = dInst[j];
							dInst[j] = dInst[i];
							dInst[i] = temp;
						}
						if (m_dRefinement[dInst[i]->m_refinementCategory].category == m_dRefinement[dInst[j]->m_refinementCategory].category)
						{
							if (m_dRefinement[dInst[i]->m_refinementCategory].bytes < m_dRefinement[dInst[j]->m_refinementCategory].bytes)
							{
								TResource_Base* temp = dInst[j];
								dInst[j] = dInst[i];
								dInst[i] = temp;
							}
						}
					}
				}
			}

			if (m_callbackStat[type])
			{
				sprintf(pWriteBuffer, "%s (%s),Name,Path,Group,Category,KB,Allocs", m_pTree->QueryAssetDesc(type), m_pTree->QueryAssetExt(type));
				WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
				char output[256];
				for (int j = 1; ; j++)
				{
					TResource_Base* res = dInst[0];
					const char* pDisplay = m_callbackStat[type](res->m_pData, m_dRefinement[res->m_refinementCategory].bytes, j, output);
					if (!pDisplay)
						break;
					sprintf(pWriteBuffer, ",%s", pDisplay);
					WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
				}
				sprintf(pWriteBuffer, "\n");
				WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);

				int subcategoryTotalBytes = 0;
				int subcategoryTotalAllocs = 0;
				int subcategoryLast = -1;
				for (int j = 0; j < dInst.Length(); j++)
				{
					TResource_Base& res = *dInst[j];
					short subcategory = m_dRefinement[res.m_refinementCategory].subcategory;
					if (m_dRefinement[res.m_refinementCategory].subcategory != subcategoryLast)
					{
						if (subcategoryTotalBytes > 0)
						{
							if (!bReportIsApproximated)
							{
								sprintf(pWriteBuffer, ",,,,,,,,,,,%.2f,MB total from %d %s %s\n", subcategoryTotalBytes / (1024.0f * 1024.0f), subcategoryTotalAllocs, GetAssetSubcategoryString(subcategoryLast), type == RESOURCETYPE_MODEL ? "models" : "textures");
								WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
								if (type == RESOURCETYPE_MODEL || type == RESOURCETYPE_TEXTURE)
								{
									if (type == RESOURCETYPE_TEXTURE)
									{
										subcategoryTextureTotalBytes[subcategoryLast] += subcategoryTotalBytes / (1024.0f * 1024.0f);
										subcategoryTextureTotalAllocs[subcategoryLast] += subcategoryTotalAllocs;
									}
									else
									{
										subcategoryModelTotalBytes[subcategoryLast] += subcategoryTotalBytes / (1024.0f * 1024.0f);
										subcategoryModelTotalAllocs[subcategoryLast] += subcategoryTotalAllocs;
									}
								}
							}
							else
							{
								sprintf(pWriteBuffer, "\n");
								WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
							}
						}
						subcategoryTotalBytes = subcategoryTotalAllocs = 0;
						subcategoryLast = subcategory;
					}
					TFileName path;
					QueryPath(res.m_filename.ToCharPtr(), res.m_type, path);
					if (res.m_streamGroup == -1 || res.m_type == RESOURCETYPE_MATERIAL)
					{
						if (res.GetType() == RESOURCETYPE_TEXTURE && (IStandard->base.pIF->pStaticParams->skipFirstTextureMIP < 4096 || IStandard->base.pIF->pDynamicParams->AutoDownResTextures))
						{
							if (res.m_pData || res.m_pStreamedData)
							{
								sprintf(pWriteBuffer, ",%s,%s,Global,%s,%d,%d", path.GetFile(), path.GetFilePath(), GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(m_dRefinement[res.m_refinementCategory].category)), static_cast<int>(res.m_origSize / 1024.0f), m_dRefinement[res.m_refinementCategory].allocs);
								WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
							}
						}
						else
						{
							sprintf(pWriteBuffer, ",%s,%s,Global,%s,%d,%d", path.GetFile(), path.GetFilePath(), GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(m_dRefinement[res.m_refinementCategory].category)), m_dRefinement[res.m_refinementCategory].bytes / 1024, m_dRefinement[res.m_refinementCategory].allocs);
							WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
						}
					}
					else
					{
						TString streamGroupInfo;
						int iBucketIndex = IStandard->base.pIF->pStreamMgr->GetStreamBucketIndexFromGroupIndex(res.m_streamGroup);
						if (IStandard->base.pIF->pStreamMgr->IsStreamGroupLargest(res.m_streamGroup))
							streamGroupInfo.Append("=Largest= ");
						if (iBucketIndex >= 0)
						{
							streamGroupInfo.Append(IStandard->base.pIF->pStreamMgr->GetStreamGroupNameFromIndex(res.m_streamGroup));
							streamGroupInfo.Append(TString("   (%.2f/%.2f)", IStandard->base.pIF->pStreamMgr->GetStreamGroupEstimatedSizeFromIndex(res.m_streamGroup) / (1024.0f * 1024.0f), IStandard->base.pIF->pStreamMgr->GetStreamBucketSizeFromIndex(IStandard->base.pIF->pStreamMgr->GetStreamBucketIndexFromGroupIndex(res.m_streamGroup)) / (1024.0f * 1024.0f)));
						}
						else
							streamGroupInfo.Append("   (Invalid Bucket)");
						sprintf(pWriteBuffer, ",%s,%s,%s,%s,%d,%d", path.GetFile(), path.GetFilePath(), *streamGroupInfo, GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(m_dRefinement[res.m_refinementCategory].category)), static_cast<int>(res.m_origSize / 1024.0f), m_dRefinement[res.m_refinementCategory].allocs);
						WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
					}
					bool bBypassLine = false;
					if ((res.m_flags & RESOURCEFLAG_STREAMING) && !res.m_pStreamedData)
					{
						TSYTImageHeader header;
						if (Report_LoadTextureHeader(res, header))
						{
							int t = header.m_DataType;
							char szCompression[64];
							if (t == 0)
								sprintf(szCompression, "Uncompressed");
							else
								sprintf(szCompression, "DXT%d", t);
							sprintf(pWriteBuffer, ",%d,%d,%d,%s", header.m_Width, header.m_Height, header.m_NumMipmap, szCompression);
							WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
							bBypassLine = true;
						}
					}
					if (!bBypassLine)
					{
						for (int k = 1; ; k++)
						{
							if (!m_callbackStat[type](res.m_pData, m_dRefinement[res.m_refinementCategory].bytes, k, output))
								break;
							sprintf(pWriteBuffer, ",%s", output);
							WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
						}
					}
					sprintf(pWriteBuffer, "\n");
					WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
					subcategoryTotalAllocs++;
					subcategoryTotalBytes += m_dRefinement[res.m_refinementCategory].bytes;
				}
				if (!bReportIsApproximated)
				{
					sprintf(pWriteBuffer, ",,,,,,,,,,,%.2f,MB total from %d %s\n", subcategoryTotalBytes / (1024.0f * 1024.0f), subcategoryTotalAllocs, GetAssetSubcategoryString(subcategoryLast));
					WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
				}
			}
			else
			{
				sprintf(pWriteBuffer, "%s (%s),Name,Path,Group,Category,KB,Allocs\n", m_pTree->QueryAssetDesc(type), m_pTree->QueryAssetExt(type));
				WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
				for (int j = 0; j < dInst.Length(); j++)
				{
					TResource_Base& res = *dInst[j];
					TFileName path;
					QueryPath(res.m_filename.ToCharPtr(), res.m_type, path);
					sprintf(pWriteBuffer, ",%s,%s,%s,%s,%d,%d\n", path.GetFile(), path.GetFilePath(), "Global", GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(m_dRefinement[res.m_refinementCategory].category)), m_dRefinement[res.m_refinementCategory].bytes / 1024, m_dRefinement[res.m_refinementCategory].allocs);
					WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
				}
			}
			sprintf(pWriteBuffer, "\n");
			WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		}
	}

	if (!bReportIsApproximated)
	{
		sprintf(pWriteBuffer, "\n\n\n\n,,Type:,Char models,Char textures,Weapon models,Weapon textures,Char Total,Prop models,Prop textures,Level models,Level textures,Level Total,FX,UI,Total\n");
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		// The original passes one more argument than the format reads: its Total leaves out UI, whose sum follows.
		sprintf(pWriteBuffer, ",,Count:,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
			subcategoryModelTotalAllocs[2], subcategoryTextureTotalAllocs[2], subcategoryModelTotalAllocs[3], subcategoryTextureTotalAllocs[3],
			subcategoryModelTotalAllocs[2] + subcategoryTextureTotalAllocs[2] + subcategoryModelTotalAllocs[3] + subcategoryTextureTotalAllocs[3],
			subcategoryModelTotalAllocs[4], subcategoryTextureTotalAllocs[4], subcategoryModelTotalAllocs[1], subcategoryTextureTotalAllocs[1],
			subcategoryModelTotalAllocs[4] + subcategoryTextureTotalAllocs[4] + subcategoryModelTotalAllocs[1] + subcategoryTextureTotalAllocs[1],
			subcategoryModelTotalAllocs[5] + subcategoryTextureTotalAllocs[5], subcategoryModelTotalAllocs[6] + subcategoryTextureTotalAllocs[6],
			subcategoryModelTotalAllocs[2] + subcategoryTextureTotalAllocs[2] + subcategoryModelTotalAllocs[3] + subcategoryTextureTotalAllocs[3] + subcategoryModelTotalAllocs[4] + subcategoryTextureTotalAllocs[4] + subcategoryModelTotalAllocs[1] + subcategoryTextureTotalAllocs[1] + subcategoryModelTotalAllocs[5] + subcategoryTextureTotalAllocs[5],
			subcategoryModelTotalAllocs[6] + subcategoryTextureTotalAllocs[6]);
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		sprintf(pWriteBuffer, ",,Size (MB):,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
			subcategoryModelTotalBytes[2], subcategoryTextureTotalBytes[2], subcategoryModelTotalBytes[3], subcategoryTextureTotalBytes[3],
			subcategoryModelTotalBytes[2] + subcategoryTextureTotalBytes[2] + subcategoryModelTotalBytes[3] + subcategoryTextureTotalBytes[3],
			subcategoryModelTotalBytes[4], subcategoryTextureTotalBytes[4], subcategoryModelTotalBytes[1], subcategoryTextureTotalBytes[1],
			subcategoryModelTotalBytes[4] + subcategoryTextureTotalBytes[4] + subcategoryModelTotalBytes[1] + subcategoryTextureTotalBytes[1],
			subcategoryModelTotalBytes[5] + subcategoryTextureTotalBytes[5], subcategoryModelTotalBytes[6] + subcategoryTextureTotalBytes[6],
			subcategoryModelTotalBytes[2] + subcategoryTextureTotalBytes[2] + subcategoryModelTotalBytes[3] + subcategoryTextureTotalBytes[3] + subcategoryModelTotalBytes[4] + subcategoryTextureTotalBytes[4] + subcategoryModelTotalBytes[1] + subcategoryTextureTotalBytes[1] + subcategoryModelTotalBytes[5] + subcategoryTextureTotalBytes[5] + subcategoryModelTotalBytes[6] + subcategoryTextureTotalBytes[6]);
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	}

	sprintf(pWriteBuffer, "\n\n\n\n\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	sprintf(pWriteBuffer, "\n\nMemory Allocation Breakdown by Memory Group and Category\n\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	sprintf(pWriteBuffer, "Group,Subcategory,Size(MB),Budget(MB),Allocs\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	for (int iGroup = 0; iGroup < MEMORYGROUP_MAX; iGroup++)
	{
		sprintf(pWriteBuffer, "\n%s,,%.2f,%.2f,%d\n", GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(iGroup)), Report.GroupStats[iGroup].TotalBytes / OneMB, QueryMemoryBudget(static_cast<TMemoryGroup>(iGroup)), Report.GroupStats[iGroup].TotalAllocs);
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		for (int iCategory = 0; iCategory < Report.NumCategories; iCategory++)
		{
			const TMemoryCategory* pCategory = Report.pCategory[iCategory];
			if (pCategory->current && pCategory->group == iGroup)
			{
				sprintf(pWriteBuffer, ",%s,%.2f,,%d\n", pCategory->pDisplayName[0] ? pCategory->pDisplayName : pCategory->pName, pCategory->current / OneMB, pCategory->countAllocs);
				WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
			}
		}
		for (int j = 0; j < 5; j++)
		{
			if (dCategoryUntrackedBytes[iGroup][j] > 0.0f)
			{
				sprintf(pWriteBuffer, ",Untracked (%s),%.2f,\n", GetUntrackedCategoryName(j), dCategoryUntrackedBytes[iGroup][j] / OneMB);
				WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
			}
		}
	}

	float fSumBytes = 0.0f;
	sprintf(pWriteBuffer, "\n\n\n\nOverall Summary\n\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	sprintf(pWriteBuffer, "Category,,Size(MB),Budget(MB),Allocs\n");
	WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
	for (int iGroup = 0; iGroup < MEMORYGROUP_MAX; iGroup++)
	{
		sprintf(pWriteBuffer, "%s,,%.2f,%.2f,%d\n", GetBudgetMemoryGroupName(static_cast<TMemoryGroup>(iGroup)), Report.GroupStats[iGroup].TotalBytes / OneMB, QueryMemoryBudget(static_cast<TMemoryGroup>(iGroup)), Report.GroupStats[iGroup].TotalAllocs);
		WriteFile(fp, pWriteBuffer, StrLen(pWriteBuffer), &dummy, 0);
		fSumBytes += Report.GroupStats[iGroup].TotalBytes;
	}

	CloseHandle(fp);
	fp = 0;
	m_dRefinement.Reset();
}










































































































































































































































































































// Does nothing; the file is not written.
void TResourceManager::GenerateDummyLoadedFile() const // FUNCTION: SHH 0x10f22360
{














}





// Frees what the old level loaded and forgets its resources, so only the global ones remain. Closes the level's
// pak file. Also clears the list of loose files, so later levels take every file from the paks.
void TResourceManager::OnMapUnload(const TString& prevMapName, const TString& newMapName) // FUNCTION: SHH 0x10f22370
{
	s_looseAssetOnlyFiles.Reset();
	s_bUnloadingMap = true;

	if (m_levelPakHandle)
	{
		StdFile::Close(m_levelPakHandle);
		m_levelPakHandle = 0;
	}

	unsigned int nResourcesRemoved = 0;
	unsigned int nLeakedResources = 0;
	for (unsigned int i = 0; i < m_numResources; ++i)
	{
		TResource_Base& res = m_resources[i];
		if (res.m_pData && !Mem_DataIsInGlobalHeap(res.m_pData))
		{
			if (!(res.m_flags & RESOURCEFLAG_STREAMING) && m_callbackUnload[res.GetType()])
				m_callbackUnload[res.GetType()](res.m_pData);
			res.m_lockCount = 0;
			res.m_pData = 0;
			++nLeakedResources;
		}

		if (res.m_flags & RESOURCEFLAG_GLOBALPAK)
		{
			res.m_flags &= ~(RESOURCEFLAG_DISABLED | RESOURCEFLAG_HAS_STREAMING_INSTANCES);
			if (res.m_pData && m_callbackMapUnload[res.GetType()])
				m_callbackMapUnload[res.GetType()](res.m_pData);
		}

		if (s_iLevelResIndexBegin <= i)
		{
			unsigned int key = (unsigned int)(res.m_filename.ToUlong() + res.GetType() + (unsigned int)((res.m_streamGroup + 1) << RESOURCE_KEY_GROUP_SHIFT));
			m_resourceHash.Remove(key);
			res = TResource_Base();
			++nResourcesRemoved;
		}
	}

	m_numResources = s_iLevelResIndexBegin;
	s_bUnloadingMap = false;
}




































































































// Compiler-generated in this object:
// Writes a .csv file that lists each stream bucket with its groups, their sizes and their assets.
void TResourceManager::LogStreamGroups(TString LevelName) // FUNCTION: SHH 0x10f22650
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStreamMgr && IStandard->base.pIF->pStaticParams->enableStreaming && IStandard->base.pIF->pStreamMgr->GetNumStreamGroups())
	{
		TString reportName("stream-groups-");
		reportName.Append(LevelName);
		reportName.Append(".csv");
		const TStdFileHandle* outFile = StdFile::Open(CreateAccess, reportName.GetBufPtr(), false);
		TString text;
		text.Set("Bucket,Group,Type,Path,Name,Size (KB)\n");
		StdFile::Serialize(outFile, text.Length(), (void*)text.GetBufPtr());

		int numBuckets = IStandard->base.pIF->pStreamMgr->GetNumStreamBuckets();
		for (int i = 0; i < numBuckets; ++i)
		{
			bool bShowSummary = true;
			float fBucketSize = IStandard->base.pIF->pStreamMgr->GetStreamBucketSizeFromIndex(i);
			if (fBucketSize > 0.0)
			{
				text.Set("\n\nBucket \"%s\"(%.2f MB)\n", IStandard->base.pIF->pStreamMgr->GetStreamBucketNameFromIndex(i), fBucketSize * 1.0 / (1024.0 * 1024.0));
				StdFile::Serialize(outFile, text.Length(), (void*)text.GetBufPtr());

				int numGroups = IStandard->base.pIF->pStreamMgr->GetNumStreamGroups();
				if (bShowSummary)
				{
					bShowSummary = false;
					for (int j = 0; j < numGroups; ++j)
					{
						int bucketIdx = IStandard->base.pIF->pStreamMgr->GetStreamBucketIndexFromGroupIndex(j);
						if (bucketIdx == i)
						{
							text.Set(",Group %d: \"%s\" (%.2f MB)\n", j, IStandard->base.pIF->pStreamMgr->GetStreamGroupNameFromIndex(j), IStandard->base.pIF->pStreamMgr->GetStreamGroupEstimatedSizeFromIndex(j) * 1.0 / (1024.0 * 1024.0));
							StdFile::Serialize(outFile, text.Length(), (void*)text.GetBufPtr());
						}
					}
				}

				for (int j = 0; j < numGroups; ++j)
				{
					int bucketIdx = IStandard->base.pIF->pStreamMgr->GetStreamBucketIndexFromGroupIndex(j);
					if (bucketIdx == i)
					{
						text.Set("\n\n,Group %d: \"%s\" (%.2f MB)\n\n", j, IStandard->base.pIF->pStreamMgr->GetStreamGroupNameFromIndex(j), IStandard->base.pIF->pStreamMgr->GetStreamGroupEstimatedSizeFromIndex(j) * 1.0 / (1024.0 * 1024.0));
						StdFile::Serialize(outFile, text.Length(), (void*)text.GetBufPtr());

						int index, count;
						IStandard->base.pIF->pStreamMgr->GetGroupOffsetAndCount(j, index, count);
						for (int k = index; k < count; ++k)
						{
							TResource_Base* pRes = IStandard->base.pIF->pStreamMgr->GetStreamingResourceByIndex(k);
							TFileName resFilename;
							IStandard->base.pIF->pRes->QueryPath(pRes->m_filename.ToCharPtr(), pRes->m_type, resFilename);
							TString filename(pRes->m_filename.ToCharPtr());
							filename.Append(IStandard->base.pIF->pRes->QueryResourceTypeExtension(pRes->m_type));
							filename.ToLower();
							TString text(",,%d,\"%s\",\"%s\",%d\n", pRes->m_type, resFilename.GetFullPath(APPEND_SEPARATOR), filename.GetBufPtr(), (int)(pRes->m_origSize / 1024.0));
							StdFile::Serialize(outFile, text.Length(), (void*)text.GetBufPtr());
						}
					}
				}
			}
		}
		StdFile::Close(outFile);
	}
}

// Returns 2048: assets in a pak file start at a multiple of this many bytes.
unsigned int TResourceManager::GetPackedAssetPadBytes() // FUNCTION: SHH 0x10f22be0
{
	return PACKED_ASSET_PAD_BYTES;
}

// Always returns 0, because there is no compression buffer.
unsigned int TResourceManager::GetCompressionBufferSize() // FUNCTION: SHH 0x10f22bf0
{
	return 0;
}

// Always returns 0, because there is no buffer for unpacking compressed data.
unsigned int TResourceManager::GetDecompressionBufferSize() // FUNCTION: SHH 0x10f22c00
{
	return 0;
}

// Always returns 0, because there is no temporary buffer.
unsigned int TResourceManager::GetTemporaryBufferSize() // FUNCTION: SHH 0x10f22c10
{
	return 0;
}

// Always returns false and leaves both outputs unchanged: there is no compression buffer.
bool TResourceManager::LockCompressionBuffer(unsigned char*& pBuffer, unsigned int& size) // FUNCTION: SHH 0x10f22c20
{
	return false;
}

// Always returns false and leaves both outputs unchanged: there is no buffer for unpacking.
bool TResourceManager::LockDecompressionBuffer(unsigned char*& pBuffer, unsigned int& size) // FUNCTION: SHH 0x10f22c30
{
	return false;
}

// Always returns false and leaves both outputs unchanged: there is no temporary buffer.
bool TResourceManager::LockTemporaryBuffer(unsigned char*& pBuffer, unsigned int& size) // FUNCTION: SHH 0x10f22c40
{
	return false;
}

// Does nothing; there is no compression buffer to release.
void TResourceManager::ReleaseCompressionBuffer() // FUNCTION: SHH 0x10f22c50
{
// FUNCTION: SHH 0x10f299f0 ?Clear@?$THash@PAUTResource_Base@@@@QAEXXZ
}

// Does nothing; there is no buffer for unpacking to release.
void TResourceManager::ReleaseDecompressionBuffer() // FUNCTION: SHH 0x10f22c60
{
// FUNCTION: SHH 0x10f29cd0 ?SetAllocLength@?$TArray@W4TWarningCategory@@@@QAEXH@Z
}

// Does nothing; there is no temporary buffer to release.
void TResourceManager::ReleaseTemporaryBuffer() // FUNCTION: SHH 0x10f22c70
{
// FUNCTION: SHH 0x10f29f40 ??$Serialize@UTAssetTree@PackageSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTAssetTree@PackageSystem@@AAUTArchive@@@Z // Open. The asset-tree XML specialization needs its PC serializer instantiation and caller.
}

// Creates no buffers; only opens and closes their memory category.
void TResourceManager::CreateCompressionBuffers() // FUNCTION: SHH 0x10f22c80
{
	Mem_PushCategory("Streaming Compression Buffers", MEMORYGROUP_FIXED_OVERHEAD);
	Mem_PopCategory("Streaming Compression Buffers");
}

// Does nothing, because no compression buffers are created.
void TResourceManager::DestroyCompressionBuffers() // FUNCTION: SHH 0x10f22cb0
{
// FUNCTION: SHH 0x10f2a280 ??$Serialize@UTAssetTree@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@AAUTArchive@@@Z // Open. The asset-tree XML specialization needs its PC serializer instantiation and caller.
}


























#include "XMLDataLoader.hpp"















// Template instances emitted by this object.

// FUNCTION: SHH 0x10f28520 ?Remove@?$TArray@PAUTResource_Base@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f27640 ??_GTResourceManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10f28a40 ??_G?$TArray@UTMemoryRefinement@TResourceManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f28a80 ??_G?$TArray@W4TWarningCategory@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f270b0 ?SwapEndian@TSYTImageHeader@@QAEXXZ
// FUNCTION: SHH 0x10f27680 ??1?$THash@PAUTResource_Base@@@@QAE@XZ
// FUNCTION: SHH 0x10f276d0 ?SetDivisor@?$THash@PAUTResource_Base@@@@QAEXI@Z
// FUNCTION: SHH 0x10f278b0 ?Insert@?$THash@PAUTResource_Base@@@@QAE_NIPAUTResource_Base@@@Z
// FUNCTION: SHH 0x10f27940 ?Find@?$THash@PAUTResource_Base@@@@QAEPAUTResource_Base@@I@Z
// FUNCTION: SHH 0x10f279d0 ?Remove@?$THash@PAUTResource_Base@@@@QAE_NI@Z
// FUNCTION: SHH 0x10f27a90 ??0?$TArray@UTMemoryRefinement@TResourceManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f27b10 ??1?$TArray@UTMemoryRefinement@TResourceManager@@@@UAE@XZ
// FUNCTION: SHH 0x10f27c20 ?Clear@?$TArray@UTMemoryRefinement@TResourceManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f27cc0 ?Reset@?$TArray@UTMemoryRefinement@TResourceManager@@@@QAEXXZ
// FUNCTION: SHH 0x10f27d90 ?OnHeapSwitch@?$TArray@UTMemoryRefinement@TResourceManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f27dd0 ?OnHeapReset@?$TArray@UTMemoryRefinement@TResourceManager@@@@UAEXXZ
// FUNCTION: SHH 0x10f27eb0 ?SetLength@?$TArray@UTMemoryRefinement@TResourceManager@@@@QAEXHABUTMemoryRefinement@TResourceManager@@@Z
// FUNCTION: SHH 0x10f27fc0 ??0?$TArray@W4TWarningCategory@@@@QAE@XZ
// FUNCTION: SHH 0x10f28040 ??1?$TArray@W4TWarningCategory@@@@UAE@XZ
// FUNCTION: SHH 0x10f28150 ?OnHeapSwitch@?$TArray@W4TWarningCategory@@@@UAEXXZ
// FUNCTION: SHH 0x10f28190 ?OnHeapReset@?$TArray@W4TWarningCategory@@@@UAEXXZ
// FUNCTION: SHH 0x10f28270 ?Add@?$TArray@W4TWarningCategory@@@@QAEHABW4TWarningCategory@@@Z
// FUNCTION: SHH 0x10f283c0 ?Pop@?$TArray@W4TWarningCategory@@@@QAE?AW4TWarningCategory@@XZ
// FUNCTION: SHH 0x10f28420 ?SetLength@?$TArray@PAUTResource_Base@@@@QAEXHABQAUTResource_Base@@@Z
// FUNCTION: SHH 0x10f28590 ??$Deserialize@UTAssetTree@PackageSystem@@@PackageSystem@@YA_NPBD0AAUTAssetTree@0@_N@Z // Open. The asset-tree XML specialization needs its PC serializer instantiation and caller.
// FUNCTION: SHH 0x10f28ac0 ??0iterator@?$THash@PAUTResource_Base@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x10f28b10 ??Eiterator@?$THash@PAUTResource_Base@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10f28b80 ??Eiterator@?$THash@PAUTResource_Base@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10f28c50 ?FindItem@?$THash@PAUTResource_Base@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x10f28d10 ?AllocNode@?$THash@PAUTResource_Base@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x10f28d90 ?FreeNode@?$THash@PAUTResource_Base@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x10f28e20 ?At@?$TArray@UTMemoryRefinement@TResourceManager@@@@QAEAAUTMemoryRefinement@TResourceManager@@H@Z
// FUNCTION: SHH 0x10f28f10 ?Erase@?$TArray@UTMemoryRefinement@TResourceManager@@@@QAEXPAUTMemoryRefinement@TResourceManager@@0@Z
// FUNCTION: SHH 0x10f29020 ?Expand@?$TArray@UTMemoryRefinement@TResourceManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f290c0 ?At@?$TArray@W4TWarningCategory@@@@QAEAAW4TWarningCategory@@H@Z
// FUNCTION: SHH 0x10f291b0 ?Erase@?$TArray@W4TWarningCategory@@@@QAEXPAW4TWarningCategory@@0@Z
// FUNCTION: SHH 0x10f292b0 ?Expand@?$TArray@W4TWarningCategory@@@@AAEXH@Z
// FUNCTION: SHH 0x10f29350 ?MoveToNewBuffer@?$TArray@W4TWarningCategory@@@@AAEXXZ
// FUNCTION: SHH 0x10f29420 ?At@?$TArray@UTResource_Base@@@@QAEAAUTResource_Base@@H@Z
// FUNCTION: SHH 0x10f29520 ??$XML_DeserializeBinary@UTAssetTree@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAssetTree@PackageSystem@@ABUTFileName@@@Z
// FUNCTION: SHH 0x10f297d0 ??$XML_DeserializeText@UTAssetTree@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAssetTree@PackageSystem@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // Open. The asset-tree XML specialization needs its PC serializer instantiation and caller.
// FUNCTION: SHH 0x10f298c0 ??$XML_SerializeBinary@UTAssetTree@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAssetTree@PackageSystem@@ABUTFileName@@@Z
// FUNCTION: SHH 0x10f29a90 ?SetAllocLength@?$TArray@UTMemoryRefinement@TResourceManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10f29ef0 ?Allocate@?$TArray@W4TWarningCategory@@@@CAPAW4TWarningCategory@@H@Z
// FUNCTION: SHH 0x10f2a050 ??$Deserialize@UTAssetTree@PackageSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTAssetTree@PackageSystem@@PBUTXMLPropNodeLink@@@Z // Open. The asset-tree XML specialization needs its PC serializer instantiation and caller.
// FUNCTION: SHH 0x10f2a230 ?Allocate@?$TArray@UTMemoryRefinement@TResourceManager@@@@CAPAUTMemoryRefinement@TResourceManager@@H@Z
