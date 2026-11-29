#include "RndMoviePlayer.h"
#include "../Geometry/RndIMM.h"
#include "../material/RndMaterial_MoviePlayback.h"
#include "StdAssert.h"
#include "StdFile.h"
#include "StdHash.h"
#include "StdList.h"
#include "StdMem_Track.h"
#include "StdTrivialMemoryPool.h"
#include "StdDynArray.hpp"
struct TRndMovieFile
{
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Unload(void* pData);
	TRndMovieFile();
	~TRndMovieFile();
	void LoadFromArchive(TArchiveReadFile& archive, int archiveLength);
	void* m_pMovieFileData;
	int m_movieFileSize;
};

enum { PLAY_ALL_MOVIES = 1, PAUSE_ALL_MOVIES = 2 };

THash<TRndPlaybackInterface*>* TRndPlaybackInterface::m_pDataHash;
TSList<TRndPlaybackInterface*>* TRndPlaybackInterface::m_pDataToBeAdded;
TSList<TRndPlaybackInterface*>* TRndPlaybackInterface::m_pDataToBeDeleted;
TRndPlaybackInterface* TRndPlaybackInterface::m_pFullscreenMovieInterface;
TRndImmGeometry* TRndPlaybackInterface::m_pFullscreenMovieQuad;
TRndMaterial_MoviePlayback* TRndPlaybackInterface::m_pFullscreenMovieMaterial;
unsigned int TRndPlaybackInterface::m_globalPlaybackInterfaceFlags;
TResource<TRndMaterial> TRndPlaybackInterface::m_pFullscreenMovieMaterialResource;






TRndMovieFile::TRndMovieFile() // FUNCTION: SHH 0x1117a280
{
	m_pMovieFileData = 0;
	m_movieFileSize = 0;
}
TRndMovieFile::~TRndMovieFile() // FUNCTION: SHH 0x1117a2b0
{
	if (m_pMovieFileData)
	{
		void* pMovieFileData = m_pMovieFileData;
		Mem_Free(pMovieFileData);
	}
}
void TRndMovieFile::LoadFromArchive(TArchiveReadFile& archive, int archiveLength) // FUNCTION: SHH 0x1117a2e0
{
	m_movieFileSize = archiveLength;
	void* pMovieFileData = operator new(m_movieFileSize);
	m_pMovieFileData = pMovieFileData;
	archive.Serialize(m_pMovieFileData, m_movieFileSize);
}
void* TRndMovieFile::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // STUB: SHH 0x1117a340 // The movie-file load path needs the canonical pool_new helper and resource category query.
{







	return 0;
}
void TRndMovieFile::Resource_Unload(void* pData) // FUNCTION: SHH 0x1117a3e0
{
	if (pData)
	{
		delete static_cast<TRndMovieFile*>(pData);
	}
}
void TRndPlaybackInterface::CreateMoviePlaybackQuadAndMaterial() // STUB: SHH 0x1117a430 // Fullscreen quad creation needs the immediate-mode stream allocation and lock interfaces.
{


















































}



void TRndPlaybackInterface::DeleteMoviePlaybackQuadAndMaterial() // STUB: SHH 0x1117a7a0 // Fullscreen cleanup needs the resource invalidation operation and quad teardown.
{














}



TRndPlaybackInterface::TRndPlaybackInterface() // FUNCTION: SHH 0x1117a830
{
	m_bIsFullScreen = false;
	m_bPlayBehindUI = false;
	m_bSoundEnabled = false;
	m_tintAmount = 0.0f;
	m_brightness = 0.0f;
	m_contrast = 1.0f;
	m_tintColor = TRGBA(0.0f, 0.0f, 0.0f, 0.0f);
	m_alpha = 1.0f;
	m_enableAlphaBlend = false;
}
TRndPlaybackInterface::~TRndPlaybackInterface() // FUNCTION: SHH 0x1117a900
{
}



void TRndPlaybackInterface::Init() // FUNCTION: SHH 0x1117a920
{
	m_pDataHash = new THash<TRndPlaybackInterface*>;
	m_pDataHash->SetDivisor(1001);
	m_pDataToBeAdded = new TSList<TRndPlaybackInterface*>;
	m_pDataToBeDeleted = new TSList<TRndPlaybackInterface*>;
	CreateMoviePlaybackQuadAndMaterial();
	m_globalPlaybackInterfaceFlags = 0;


}



void TRndPlaybackInterface::Shutdown() // STUB: SHH 0x1117aa60 // Playback shutdown still needs the hash traversal and deferred-list ownership cleanup.
{






























}



static inline unsigned int GetHashKey(const TRndPlaybackInterface* pPlayerInterface)
{
	return reinterpret_cast<unsigned int>(pPlayerInterface) >> 2;
}



TRndPlaybackInterface* TRndPlaybackInterface::GetFullscreenPlaybackInterface() // FUNCTION: SHH 0x1117ac90
{
	return m_pFullscreenMovieInterface;
}



TRndImmGeometry* TRndPlaybackInterface::GetFullscreenQuadGeometry() // FUNCTION: SHH 0x1117aca0
{
	return m_pFullscreenMovieQuad;
}



TRndMoviePlayer* TRndPlaybackInterface::CreateMovieInterfacePrivate(bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117acb0
{
	TRndMoviePlayer* pMoviePlayer = new TRndMoviePlayer;
	if (bLoadFullScreenMovie)
	{



		ASSERTMSG(m_pFullscreenMovieInterface == NULL, "You must unload previous fullscreen movie before loading a new one!");

		if (m_pFullscreenMovieInterface == NULL)
		{
			m_pFullscreenMovieInterface = pMoviePlayer;
			m_pFullscreenMovieInterface->m_bPlayBehindUI = bPlayBehindUI;
			m_pFullscreenMovieInterface->m_bIsFullScreen = true;
			m_pFullscreenMovieMaterial->SetMoviePlayer(pMoviePlayer);
		}
	}
	m_pDataToBeAdded->PushBack(pMoviePlayer);
	return pMoviePlayer;





}



void TRndPlaybackInterface::PrepareMemoryFileMovie(void* pMemoryFile, unsigned int fileSize) // FUNCTION: SHH 0x1117ae00
{
	ASSERT(pMemoryFile != NULL);
	ASSERT(( fileSize % 4 ) == 0);










}



TRndPlaybackInterface* TRndPlaybackInterface::LoadMovie(const char* pMovieFilename, bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117ae70
{
	TRndMoviePlayer* pMoviePlayer = CreateMovieInterfacePrivate(bLoadFullScreenMovie, bPlayBehindUI);
	pMoviePlayer->SetFilenameToOpen(pMovieFilename);
	pMoviePlayer->OpenPreview();
	return pMoviePlayer;






}



TRndPlaybackInterface* TRndPlaybackInterface::LoadMovieFromMemoryFile(const void* pMemoryFile, bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117aeb0
{
	TRndMoviePlayer* pMoviePlayer = CreateMovieInterfacePrivate(bLoadFullScreenMovie, bPlayBehindUI);
	pMoviePlayer->SetMemoryFileToOpen(pMemoryFile);
	pMoviePlayer->OpenPreview();
	return pMoviePlayer;






}



void TRndPlaybackInterface::Free(TRndPlaybackInterface* pPlaybackInterfaceToFree) // STUB: SHH 0x1117aef0 // The deferred enqueue has the expected instructions and a different caller frame size.
{
	unsigned int hashKey = GetHashKey(pPlaybackInterfaceToFree);

	ASSERT(m_pDataHash->Contains( hashKey ));
	TRndPlaybackInterface* pPlaybackInterface = m_pDataHash->Find(hashKey);
	m_pDataToBeDeleted->PushBack(pPlaybackInterface);

}



void TRndPlaybackInterface::FreePrivate(TRndPlaybackInterface* pPlaybackInterfaceToFree) // FUNCTION: SHH 0x1117af70
{

	unsigned int hashKey = GetHashKey(pPlaybackInterfaceToFree);
	m_pDataHash->Remove(hashKey);
	if (pPlaybackInterfaceToFree == m_pFullscreenMovieInterface)
	{
		m_pFullscreenMovieInterface = 0;
		m_pFullscreenMovieMaterial->SetMoviePlayer(0);
	}
	delete pPlaybackInterfaceToFree;







}


void TRndPlaybackInterface::OnMapUnload() // STUB: SHH 0x1117aff0 // Map unload needs the array traversal local layout and its cleanup frame to agree.
{
	DeleteDeferredData();

	TArray<TRndPlaybackInterface*> players;
	m_pDataHash->Accumulate(players);
	m_pDataHash->Clear();
	for (int i = 0, numPlayers = players.Length(); i < numPlayers; ++i)
	{
		TRndPlaybackInterface* pPlayer = players[i];
		FreePrivate(pPlayer);
	}

	DeleteDeferredData();
	m_pDataToBeDeleted->Clear();
	m_pDataToBeAdded->Clear();
	players.Reset();
	m_globalPlaybackInterfaceFlags = 0;



}


void TRndPlaybackInterface::AddDeferredData() // STUB: SHH 0x1117b0d0 // Opening and inserting pending players agrees structurally and iterator expansion leaves a larger frame.
{
	for (TSList<TRndPlaybackInterface*>::iterator it = m_pDataToBeAdded->begin(); it != m_pDataToBeAdded->end(); ++it)
	{
		TRndPlaybackInterface* pPlaybackInterface = *it;
		pPlaybackInterface->Open();
		m_pDataHash->Insert(GetHashKey(pPlaybackInterface), pPlaybackInterface);
	}
	m_pDataToBeAdded->Clear();








}



void TRndPlaybackInterface::DeleteDeferredData() // FUNCTION: SHH 0x1117b160
{
	for (TSList<TRndPlaybackInterface*>::iterator it = m_pDataToBeDeleted->begin(); it != m_pDataToBeAdded->end(); ++it)
	{
		TRndPlaybackInterface* pPlaybackInterface = *it;
		FreePrivate(pPlaybackInterface);
		pPlaybackInterface = 0; // NOTE: The original clears the local after freeing the player.
	}
	m_pDataToBeDeleted->Clear();





}



void TRndPlaybackInterface::SetEnabledPlaybackForAllMovies(bool enable) // FUNCTION: SHH 0x1117b1e0
{
	if (enable)
	{
		m_globalPlaybackInterfaceFlags |= PLAY_ALL_MOVIES;
		m_globalPlaybackInterfaceFlags &= ~PAUSE_ALL_MOVIES;
	}
	else
	{
		m_globalPlaybackInterfaceFlags |= PAUSE_ALL_MOVIES;
		m_globalPlaybackInterfaceFlags &= ~PLAY_ALL_MOVIES;
	}
}



void TRndPlaybackInterface::SynchronizeForMultithreading() // FUNCTION: SHH 0x1117b230
{
	AddDeferredData();
	DeleteDeferredData();
	for (TSList<TRndMoviePlayer*>::iterator it = TRndMoviePlayer::m_pMoviePlayerList->begin(); it != TRndMoviePlayer::m_pMoviePlayerList->end(); ++it)
	{
		TRndMoviePlayer* pMoviePlayer = *it;
		if (m_globalPlaybackInterfaceFlags & PLAY_ALL_MOVIES)
		{
			pMoviePlayer->Play();
		}
		if (m_globalPlaybackInterfaceFlags & PAUSE_ALL_MOVIES)
		{
			pMoviePlayer->Pause();
		}
	}
	m_globalPlaybackInterfaceFlags = 0;







}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1117b700 ??_ETRndPlaybackInterface@@MAEPAXI@Z
// STUB: SHH 0x1117b740 ??_G?$THash@PAUTRndPlaybackInterface@@@@QAEPAXI@Z // The hash deleting destructor is emitted by the unrecovered Shutdown cleanup.
// FUNCTION: SHH 0x1117c370 ??_G?$TArray@PAUTRndPlaybackInterface@@@@UAEPAXI@Z

void TRndPlaybackInterface::RenderIntoBackBuffer() // FUNCTION: SHH 0x1117b6f0
{
}


// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x1117b7b0 ??Eiterator@?$THash@PAUTRndPlaybackInterface@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1117b880 ??Eiterator@?$THash@PAUTRndPlaybackInterface@@@@QAE?AU01@H@Z
// STUB: SHH 0x1117b8f0 ??$pool_new@UTRndMovieFile@@@@YAPAUTRndMovieFile@@XZ // The canonical pool_new template belongs with the trivial memory pool helpers.
// FUNCTION: SHH 0x1117b990 ?SetDivisor@?$THash@PAUTRndPlaybackInterface@@@@QAEXI@Z
// STUB: SHH 0x1117bb70 ?Insert@?$THash@PAUTRndPlaybackInterface@@@@QAE_NIPAUTRndPlaybackInterface@@@Z // The shared THash code emits this instance with different locals, call boundaries or unwind data.
// STUB: SHH 0x1117bc00 ?Contains@?$THash@PAUTRndPlaybackInterface@@@@QAE_NI@Z // The shared THash code emits this instance with different locals, call boundaries or unwind data.
// FUNCTION: SHH 0x1117bc80 ??0iterator@?$THash@PAUTRndPlaybackInterface@@@@QAE@PBU1@@Z
// STUB: SHH 0x1117bcd0 ?Find@?$THash@PAUTRndPlaybackInterface@@@@QAEPAUTRndPlaybackInterface@@I@Z // The shared THash code emits this instance with different locals, call boundaries or unwind data.
// FUNCTION: SHH 0x1117bd60 ?Remove@?$THash@PAUTRndPlaybackInterface@@@@QAE_NI@Z
// FUNCTION: SHH 0x1117be20 ?Clear@?$THash@PAUTRndPlaybackInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1117bec0 ?Accumulate@?$THash@PAUTRndPlaybackInterface@@@@QBEHAAU?$TArray@PAUTRndPlaybackInterface@@@@@Z
// FUNCTION: SHH 0x1117bf50 ?Clear@?$TSList@PAUTRndPlaybackInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1117bfc0 ?PushBack@?$TSList@PAUTRndPlaybackInterface@@@@QAEXABQAUTRndPlaybackInterface@@@Z
// FUNCTION: SHH 0x1117c050 ??0?$TArray@PAUTRndPlaybackInterface@@@@QAE@XZ
// STUB: SHH 0x1117c0d0 ??1?$TArray@PAUTRndPlaybackInterface@@@@UAE@XZ // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x1117c1c0 ?Reset@?$TArray@PAUTRndPlaybackInterface@@@@QAEXXZ // The shared TArray body compiles with different locals or unwind data for this instance.
// FUNCTION: SHH 0x1117c270 ?OnHeapSwitch@?$TArray@PAUTRndPlaybackInterface@@@@UAEXXZ
// STUB: SHH 0x1117c2b0 ?OnHeapReset@?$TArray@PAUTRndPlaybackInterface@@@@UAEXXZ // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x1117c3b0 ?FindItem@?$THash@PAUTRndPlaybackInterface@@@@QBE?AUiterator@1@I@Z // The shared THash code emits this instance with different locals, call boundaries or unwind data.
// STUB: SHH 0x1117c470 ?AllocNode@?$THash@PAUTRndPlaybackInterface@@@@IAEPAUTHashNode@1@XZ // The shared THash code emits this instance with different locals, call boundaries or unwind data.
// FUNCTION: SHH 0x1117c4f0 ?FreeNode@?$THash@PAUTRndPlaybackInterface@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x1117c580 ?At@?$TArray@PAUTRndPlaybackInterface@@@@QAEAAPAUTRndPlaybackInterface@@H@Z
// STUB: SHH 0x1117c670 ?Add@?$TArray@PAUTRndPlaybackInterface@@@@QAEHABQAUTRndPlaybackInterface@@@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// FUNCTION: SHH 0x1117c7d0 ?Expand@?$TArray@PAUTRndPlaybackInterface@@@@AAEXH@Z
// FUNCTION: SHH 0x1117c870 ?MoveToNewBuffer@?$TArray@PAUTRndPlaybackInterface@@@@AAEXXZ
// STUB: SHH 0x1117c920 ?SetAllocLength@?$TArray@PAUTRndPlaybackInterface@@@@QAEXH@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x1117cad0 ?Allocate@?$TArray@PAUTRndPlaybackInterface@@@@CAPAPAUTRndPlaybackInterface@@H@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// FUNCTION: SHH 0x1117cb20 ?Erase@?$TArray@PAUTRndPlaybackInterface@@@@QAEXPAPAUTRndPlaybackInterface@@0@Z
