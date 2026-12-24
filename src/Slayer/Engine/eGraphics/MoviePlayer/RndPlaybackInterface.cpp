#include "RenderAPI.h"
#include "RndMoviePlayer.h"
#include "Geometry/RndImm.h"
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
TSList<TRndPlaybackInterface*>* TRndPlaybackInterface::m_pDataToBeDeleted = 0;
TRndPlaybackInterface* TRndPlaybackInterface::m_pFullscreenMovieInterface = 0;
TRndImmGeometry* TRndPlaybackInterface::m_pFullscreenMovieQuad = 0;
TRndMaterial_MoviePlayback* TRndPlaybackInterface::m_pFullscreenMovieMaterial = 0;
unsigned int TRndPlaybackInterface::m_globalPlaybackInterfaceFlags = 0;
TResource<TRndMaterial> TRndPlaybackInterface::m_pFullscreenMovieMaterialResource;
#include "../../../StdGlobal/EGInterface.h"



// Starts without movie data.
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
void* TRndMovieFile::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x1117a340
{
	TMemoryGroup group;
	bool bHeapPushed = false; // R36: Retail sets this flag for FX/UI resources and never reads it.
	const bool bPushNewGroup = IStandard->base.pIF->Res()->QueryResourceMemCategory(filename.GetPath(), "Movies", group);
	if (bPushNewGroup) Mem_PushCategory("Movies", group);
	switch (group) { case MEMORYGROUP_FX_UI: bHeapPushed = true; break; }
	TRndMovieFile* movieFile = pool_new<TRndMovieFile>();
	movieFile->LoadFromArchive(static_cast<TArchiveReadFile&>(archive), archiveLength);
	if (bPushNewGroup) Mem_PopCategory("Movies");
	return movieFile;
}
void TRndMovieFile::Resource_Unload(void* pData) // FUNCTION: SHH 0x1117a3e0
{
	if (pData)
	{
		delete static_cast<TRndMovieFile*>(pData);
	}
}
void TRndPlaybackInterface::CreateMoviePlaybackQuadAndMaterial() // FUNCTION: SHH 0x1117a430
{
	if (!m_pFullscreenMovieMaterial)
	{
		m_pFullscreenMovieMaterial = new TRndMaterial_MoviePlayback;
		m_pFullscreenMovieMaterialResource.Allocate(m_pFullscreenMovieMaterial, RESOURCETYPE_MATERIAL);
		m_pFullscreenMovieMaterial->m_zWrite = false;
	}
	if (!m_pFullscreenMovieQuad)
	{
		m_pFullscreenMovieQuad = TRndImmGeometry::Create(1, 4, 0, 2, static_cast<eRndCoordSystem>(0));
		if (m_pFullscreenMovieQuad)
		{
			TRndImmStream& vtx = m_pFullscreenMovieQuad->GetStream(IMMSTREAM_VERTEX);
			if (vtx.Lock(0, -1))
			{
				vtx.SetPosition(TVector(-1.0f, 1.0f, 0.0f)); vtx.SetUV(0.0f, 0.0f); vtx.Next();
				vtx.SetPosition(TVector(-1.0f, -1.0f, 0.0f)); vtx.SetUV(0.0f, 1.0f); vtx.Next();
				vtx.SetPosition(TVector(1.0f, 1.0f, 0.0f)); vtx.SetUV(1.0f, 0.0f); vtx.Next();
				vtx.SetPosition(TVector(1.0f, -1.0f, 0.0f)); vtx.SetUV(1.0f, 1.0f); vtx.Next();
				vtx.Unlock();
			}
			m_pFullscreenMovieQuad->SynchronizeForMultiThreading();
			m_pFullscreenMovieQuad->SetMaterial(m_pFullscreenMovieMaterialResource);
			m_pFullscreenMovieQuad->m_stateFlags += 0x20000000;
			m_pFullscreenMovieQuad->DisableFrustumCulling();
			m_pFullscreenMovieQuad->DisableSectorable();
		}
	}
























}


// Deletes the material that full-screen movies are drawn with and queues their quad for deletion.
void TRndPlaybackInterface::DeleteMoviePlaybackQuadAndMaterial() // FUNCTION: SHH 0x1117a7a0
{
	if (m_pFullscreenMovieMaterial)
	{
		delete m_pFullscreenMovieMaterial;
		m_pFullscreenMovieMaterial = 0;
		m_pFullscreenMovieMaterialResource.SetPtr(0);
		m_pFullscreenMovieMaterialResource.Free(true);
	}

	if (m_pFullscreenMovieQuad)
	{
		m_pFullscreenMovieQuad->MarkForDeletion();
		m_pFullscreenMovieQuad = 0;
	}

}

// Starts as a silent movie that is not full screen, fully opaque, untinted and at normal contrast. Alpha
// blending is off.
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


// Creates the lists that track movies, and the quad and material for full-screen movies.
void TRndPlaybackInterface::Init() // FUNCTION: SHH 0x1117a920
{
	m_pDataHash = new THash<TRndPlaybackInterface*>;
	m_pDataHash->SetDivisor(1001);
	m_pDataToBeAdded = new TSList<TRndPlaybackInterface*>;
	m_pDataToBeDeleted = new TSList<TRndPlaybackInterface*>;
	CreateMoviePlaybackQuadAndMaterial();
	m_globalPlaybackInterfaceFlags = 0;


}


// Deletes every loaded movie, then the tracking lists and the full-screen quad and material.
void TRndPlaybackInterface::Shutdown() // FUNCTION: SHH 0x1117aa60
{
	if (m_pDataHash)
	{
		for (THash<TRndPlaybackInterface*>::iterator iter = m_pDataHash->begin(); iter != m_pDataHash->end(); ++iter)
		{
			TRndPlaybackInterface* pData = iter.second();
			delete pData;
		}
		m_pDataHash->Clear();
		delete m_pDataHash;
		m_pDataHash = 0;
	}
	if (m_pDataToBeAdded)
	{
		m_pDataToBeAdded->Clear();
		delete m_pDataToBeAdded;
		m_pDataToBeAdded = 0;
	}
	if (m_pDataToBeDeleted)
	{
		m_pDataToBeDeleted->Clear();
		delete m_pDataToBeDeleted;
		m_pDataToBeDeleted = 0;
	}
	m_pFullscreenMovieInterface = 0;
	DeleteMoviePlaybackQuadAndMaterial();
	m_globalPlaybackInterfaceFlags = 0;



}


// Returns the key under which a movie is stored in the hash table: its address without the two low bits.
static inline unsigned int GetHashKey(const TRndPlaybackInterface* pPlayerInterface)
{
	return reinterpret_cast<unsigned int>(pPlayerInterface) >> 2;
}


// Returns the movie that currently fills the screen, or null if there is none.
TRndPlaybackInterface* TRndPlaybackInterface::GetFullscreenPlaybackInterface() // FUNCTION: SHH 0x1117ac90
{
	return m_pFullscreenMovieInterface;
}


// Returns the quad that covers the whole screen and shows the full-screen movie.
TRndImmGeometry* TRndPlaybackInterface::GetFullscreenQuadGeometry() // FUNCTION: SHH 0x1117aca0
{
	return m_pFullscreenMovieQuad;
}

// Creates a movie player and queues it to be opened at the next synchronisation. Only one full-screen movie can
// exist: asserts if there is one already, and the new movie is then not full screen.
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

// Checks that a movie file in memory is not null and that its size is a multiple of 4. The data needs no
// conversion.
void TRndPlaybackInterface::PrepareMemoryFileMovie(void* pMemoryFile, unsigned int fileSize) // FUNCTION: SHH 0x1117ae00
{
	ASSERT(pMemoryFile != NULL);
	ASSERT(( fileSize % 4 ) == 0);










}

// Creates a movie from a file. Its size, length and frame rate are known on return, but it is only opened at
// the next synchronisation. Release it with Free.
TRndPlaybackInterface* TRndPlaybackInterface::LoadMovie(const char* pMovieFilename, bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117ae70
{
	TRndMoviePlayer* pMoviePlayer = CreateMovieInterfacePrivate(bLoadFullScreenMovie, bPlayBehindUI);
	pMoviePlayer->SetFilenameToOpen(pMovieFilename);
	pMoviePlayer->OpenPreview();
	return pMoviePlayer;






}

// Creates a movie from a file that is already in memory. The movie doesn't copy the memory, so it must stay
// valid until the synchronisation after Free, which is when the movie is really closed.
TRndPlaybackInterface* TRndPlaybackInterface::LoadMovieFromMemoryFile(const void* pMemoryFile, bool bLoadFullScreenMovie, bool bPlayBehindUI) // FUNCTION: SHH 0x1117aeb0
{
	TRndMoviePlayer* pMoviePlayer = CreateMovieInterfacePrivate(bLoadFullScreenMovie, bPlayBehindUI);
	pMoviePlayer->SetMemoryFileToOpen(pMemoryFile);
	pMoviePlayer->OpenPreview();
	return pMoviePlayer;






}


// Queues a movie for deletion at the next synchronisation. The movie must have been opened by an earlier one.
void TRndPlaybackInterface::Free(TRndPlaybackInterface* pPlaybackInterfaceToFree) // FUNCTION: SHH 0x1117aef0
{
	unsigned int hashKey = GetHashKey(pPlaybackInterfaceToFree);

	ASSERT(m_pDataHash->Contains( hashKey ));
	TRndPlaybackInterface* pPlaybackInterface = m_pDataHash->Find(hashKey);
	m_pDataToBeDeleted->PushBack(pPlaybackInterface);

}

// Deletes a movie at once and takes it out of the hash table. If it was the full-screen movie, that place
// becomes free.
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

// Deletes all movies that have been opened, and forgets those that were still waiting to be opened.
void TRndPlaybackInterface::OnMapUnload() // FUNCTION: SHH 0x1117aff0
{
	DeleteDeferredData();

	TArray<TRndPlaybackInterface*> dItems;
	m_pDataHash->Accumulate(dItems);
	m_pDataHash->Clear();
	for (unsigned int i = 0, n = dItems.Length(); i < n; ++i)
	{
		TRndPlaybackInterface* pInterface = dItems[i];
		FreePrivate(pInterface);
	}

	DeleteDeferredData();
	m_pDataToBeDeleted->Clear();
	m_pDataToBeAdded->Clear();
	dItems.Reset();
	m_globalPlaybackInterfaceFlags = 0;



}

// Opens the movies created since the last synchronisation and adds them to the hash table.
void TRndPlaybackInterface::AddDeferredData() // FUNCTION: SHH 0x1117b0d0
{
	for (TSList<TRndPlaybackInterface*>::iterator it = m_pDataToBeAdded->begin(); it != m_pDataToBeAdded->end(); ++it)
	{
		TRndPlaybackInterface* pPlaybackInterface = *it;
		pPlaybackInterface->Open();
		m_pDataHash->Insert(GetHashKey(pPlaybackInterface), pPlaybackInterface);
	}
	m_pDataToBeAdded->Clear();








}


// Deletes the movies that Free has queued.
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


// Plays or pauses all movies at the next synchronisation. Movies created after that are not affected.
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

// Opens new movies, deletes freed ones, and carries out a pending request to play or pause all of them. Called
// when the game and render data are synchronised.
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
// FUNCTION: SHH 0x1117b740 ??_G?$THash@PAUTRndPlaybackInterface@@@@QAEPAXI@Z
// FUNCTION: SHH 0x1117c370 ??_G?$TArray@PAUTRndPlaybackInterface@@@@UAEPAXI@Z
// Does nothing here; the movie player overrides it to draw a full-screen movie.
inline void TRndPlaybackInterface::RenderIntoBackBuffer() // FUNCTION: SHH 0x1117b6f0
{
}


// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x1117b7b0 ??Eiterator@?$THash@PAUTRndPlaybackInterface@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1117b880 ??Eiterator@?$THash@PAUTRndPlaybackInterface@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1117b8f0 ??$pool_new@UTRndMovieFile@@@@YAPAUTRndMovieFile@@XZ
// FUNCTION: SHH 0x1117b990 ?SetDivisor@?$THash@PAUTRndPlaybackInterface@@@@QAEXI@Z
// FUNCTION: SHH 0x1117bb70 ?Insert@?$THash@PAUTRndPlaybackInterface@@@@QAE_NIPAUTRndPlaybackInterface@@@Z
// FUNCTION: SHH 0x1117bc00 ?Contains@?$THash@PAUTRndPlaybackInterface@@@@QAE_NI@Z
// FUNCTION: SHH 0x1117bc80 ??0iterator@?$THash@PAUTRndPlaybackInterface@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x1117bcd0 ?Find@?$THash@PAUTRndPlaybackInterface@@@@QAEPAUTRndPlaybackInterface@@I@Z
// FUNCTION: SHH 0x1117bd60 ?Remove@?$THash@PAUTRndPlaybackInterface@@@@QAE_NI@Z
// FUNCTION: SHH 0x1117be20 ?Clear@?$THash@PAUTRndPlaybackInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1117bec0 ?Accumulate@?$THash@PAUTRndPlaybackInterface@@@@QBEHAAU?$TArray@PAUTRndPlaybackInterface@@@@@Z
// FUNCTION: SHH 0x1117bf50 ?Clear@?$TSList@PAUTRndPlaybackInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1117bfc0 ?PushBack@?$TSList@PAUTRndPlaybackInterface@@@@QAEXABQAUTRndPlaybackInterface@@@Z
// FUNCTION: SHH 0x1117c050 ??0?$TArray@PAUTRndPlaybackInterface@@@@QAE@XZ
// FUNCTION: SHH 0x1117c0d0 ??1?$TArray@PAUTRndPlaybackInterface@@@@UAE@XZ
// FUNCTION: SHH 0x1117c1c0 ?Reset@?$TArray@PAUTRndPlaybackInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1117c270 ?OnHeapSwitch@?$TArray@PAUTRndPlaybackInterface@@@@UAEXXZ
// FUNCTION: SHH 0x1117c2b0 ?OnHeapReset@?$TArray@PAUTRndPlaybackInterface@@@@UAEXXZ
// FUNCTION: SHH 0x1117c3b0 ?FindItem@?$THash@PAUTRndPlaybackInterface@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1117c470 ?AllocNode@?$THash@PAUTRndPlaybackInterface@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1117c4f0 ?FreeNode@?$THash@PAUTRndPlaybackInterface@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x1117c580 ?At@?$TArray@PAUTRndPlaybackInterface@@@@QAEAAPAUTRndPlaybackInterface@@H@Z
// FUNCTION: SHH 0x1117c670 ?Add@?$TArray@PAUTRndPlaybackInterface@@@@QAEHABQAUTRndPlaybackInterface@@@Z
// FUNCTION: SHH 0x1117c7d0 ?Expand@?$TArray@PAUTRndPlaybackInterface@@@@AAEXH@Z
// FUNCTION: SHH 0x1117c870 ?MoveToNewBuffer@?$TArray@PAUTRndPlaybackInterface@@@@AAEXXZ
// FUNCTION: SHH 0x1117c920 ?SetAllocLength@?$TArray@PAUTRndPlaybackInterface@@@@QAEXH@Z
// FUNCTION: SHH 0x1117cad0 ?Allocate@?$TArray@PAUTRndPlaybackInterface@@@@CAPAPAUTRndPlaybackInterface@@H@Z
// FUNCTION: SHH 0x1117cb20 ?Erase@?$TArray@PAUTRndPlaybackInterface@@@@QAEXPAPAUTRndPlaybackInterface@@0@Z
