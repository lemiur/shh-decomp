#include "StdGlobalMovieSubtitles.h"
#include "EGInterface.h"
#include "StdGlobalResource.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdSimple.h"

bool TMovieSubtitleManager::Query(const char* pMovieName, TArray<TMovieSubtitleManager::TLineEntry>& dEntry) // FUNCTION: SHH 0x10f091d0
{
	TMovieData* pDst;
	if (!m_hMovie.Find(pDst, pMovieName))
		return false;

	dEntry = pDst->m_dEntry;
	return true;
}


const char* TMovieSubtitleManager::String(unsigned short idx) // FUNCTION: SHH 0x10f09210
{
	return m_stringTable[idx];
}



void TMovieSubtitleManager::PreCache() // STUB: SHH 0x10f09270 // The PC TFileName temporary is two bytes away from its retail stack offset.
{
	const TFileName filename("cinematic_dialog.csv", LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(filename, RESOURCETYPE_CSVFILE, 0);

}


TMovieSubtitleManager* TMovieSubtitleManager::Create() // STUB: SHH 0x10f092d0 // The resource acquisition, CSV parsing, and cleanup scopes still differ.
{
	TTextReaderParams textParams(",", "\"", " 	", "#");
	textParams.strSeparators = ",";
	textParams.bReturnSeparators = false;
	textParams.bReturnDelimiters = false;
	textParams.bReturnBlankEntries = true;

	TResource<TTextReader> pReader(IStandard->base.pIF->Res()->GetResource(
		TIDString(TFileName(TString("%s\\%s", "GameInfo", "cinematic_dialog.csv"), LOWERCASE).GetFile(KEEP_EXT)),
		RESOURCETYPE_CSVFILE));
	IStandard->base.pIF->Res()->Lock(pReader.m_pResBase, &textParams);
	if (!pReader.IsPtrValid())
		return 0;

	TMovieSubtitleManager* pManager = new TMovieSubtitleManager;
	for (unsigned int i = 1; i < pReader->nLines; ++i)
	{
		if (!pReader->dLine[i].indexStringCount)
			continue;

		ASSERTMSG(pReader->dLine[i].indexStringCount >= 5, TErrorString(
			"Line %d in your cinematic_dialog.csv file contains fewer than 5 entries!", i));
		const char* pMovieName = pReader->GetLineString(i, 0);
		TMovieData* pData;
		if (!pManager->m_hMovie.Find(pData, pMovieName))
		{
			pData = new TMovieData;
			pManager->m_hMovie.Insert(pMovieName, pData);
		}

		TLineEntry entry;
		entry.m_startTime = TOpCharArray::ToFloat(pReader->GetLineString(i, 1));
		entry.m_duration = TOpCharArray::ToFloat(pReader->GetLineString(i, 2));
		entry.m_bHasSpeaker = StrLen(pReader->GetLineString(i, 3)) >= 2;
		entry.m_speaker = static_cast<unsigned short>(-1);
		if (entry.m_bHasSpeaker)
		{
			const char* pSpeaker = pReader->GetLineString(i, 3);
			for (int j = 0; j < pManager->m_stringTable.StringCount(); ++j)
			{
				if (StrCmp(pManager->m_stringTable[static_cast<unsigned short>(j)], pSpeaker) == 0)
				{
					entry.m_speaker = static_cast<unsigned short>(j);
					break;
				}
			}
			if (entry.m_speaker == static_cast<unsigned short>(-1))
				entry.m_speaker = pManager->m_stringTable.Insert(pReader->GetLineString(i, 3), false);
		}
		entry.m_stringID = TIDString(pReader->GetLineString(i, 4));

		bool inserted = false;
		for (int j = 0; j < pData->m_dEntry.Length(); ++j)
		{
			if (pData->m_dEntry[j].m_startTime > entry.m_startTime)
			{
				pData->m_dEntry.InsertAtIndex(j, entry);
				inserted = true;
				break;
			}
		}
		if (!inserted)
			pData->m_dEntry.Add(entry);
	}

	IStandard->base.pIF->Res()->Unlock(pReader.m_pResBase, false, false);
	return pManager;


}


// Compiler-generated in this object:
// STUB: SHH 0x10f09b00 ??0TMovieSubtitleManager@@QAE@XZ // The inlined hash constructors reserve different exception-frame temporaries.
// FUNCTION: SHH 0x10f09c50 ??1TLineEntry@TMovieSubtitleManager@@QAE@XZ
// FUNCTION: SHH 0x10f0a070 ??_G?$THashString@PAUTMovieSpeakerData@TMovieSubtitleManager@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f0a0b0 ??_G?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f0b0c0 ??4TLineEntry@TMovieSubtitleManager@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f09c70 ??1?$THashString@PAUTMovieSpeakerData@TMovieSubtitleManager@@$0CF@@@UAE@XZ
// FUNCTION: SHH 0x10f09d30 ??1?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@UAE@XZ
// FUNCTION: SHH 0x10f09df0 ?Find@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QBE_NAAPAUTMovieData@TMovieSubtitleManager@@PBD@Z
// STUB: SHH 0x10f09eb0 ?Insert@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QAEXPBDPAUTMovieData@TMovieSubtitleManager@@@Z // Bucket insertion still differs in node allocation and link update order.
// FUNCTION: SHH 0x10f0a0f0 ?Clear@?$THashString@PAUTMovieSpeakerData@TMovieSubtitleManager@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10f0a240 ?HashKey@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10f0a310 ?Clear@?$THashString@PAUTMovieData@TMovieSubtitleManager@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10f0a460 ??1?$THashAllocator@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@QAE@XZ
// FUNCTION: SHH 0x10f0a4c0 ??1?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@QAE@XZ
// STUB: SHH 0x10f0a520 ?Allocate@?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@QAEPAU?$THashNode@PAUTMovieData@TMovieSubtitleManager@@@@XZ // The assertion location and debug-fill check still differ.
// FUNCTION: SHH 0x10f0a5e0 ?Free@?$THashAllocator@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@QAEPAU?$THashNode@PAUTMovieSpeakerData@TMovieSubtitleManager@@@@PAU2@@Z
// FUNCTION: SHH 0x10f0a660 ?Free@?$THashAllocator@PAUTMovieData@TMovieSubtitleManager@@@@QAEPAU?$THashNode@PAUTMovieData@TMovieSubtitleManager@@@@PAU2@@Z
// STUB: SHH 0x10f0a6e0 ??4?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEAAU0@ABU0@@Z // The current caller and inline paths do not emit this template instance out of line.
// STUB: SHH 0x10f0a7c0 ?Add@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEHABUTLineEntry@TMovieSubtitleManager@@@Z // Line-entry insertion expands a different element-copy sequence.
// STUB: SHH 0x10f0a950 ?InsertAtIndex@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXHABUTLineEntry@TMovieSubtitleManager@@@Z // The current caller and inline paths do not emit this template instance out of line.
// STUB: SHH 0x10f0aa50 ?Reset@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXXZ // The current caller and inline paths do not emit this template instance out of line.
// STUB: SHH 0x10f0ab10 ?Add@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXABU1@@Z // The current caller and inline paths do not emit this template instance out of line.
// STUB: SHH 0x10f0aba0 ?Insert@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEPAUTLineEntry@TMovieSubtitleManager@@PAU23@ABU23@@Z // The current caller and inline paths do not emit this template instance out of line.
// FUNCTION: SHH 0x10f0ae50 ?Erase@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXPAUTLineEntry@TMovieSubtitleManager@@0@Z
// FUNCTION: SHH 0x10f0af40 ?Expand@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f0afe0 ?MoveToNewBuffer@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@AAEXXZ
// STUB: SHH 0x10f0b130 ?SetAllocLength@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXH@Z // Line-entry array resizing expands a different allocation and move sequence.
// STUB: SHH 0x10f0b300 ?Allocate@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@CAPAUTLineEntry@TMovieSubtitleManager@@H@Z // Line-entry allocation uses a different raw-storage temporary.
// STUB: SHH 0x10f0b350 ??$Add@PBUTLineEntry@TMovieSubtitleManager@@@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXPBUTLineEntry@TMovieSubtitleManager@@0@Z // The current caller and inline paths do not emit this template instance out of line.
// STUB: SHH 0x10f0b390 ??$MoveBackwards@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00@Z // The current caller and inline paths do not emit this template instance out of line.
// FUNCTION: SHH 0x10f0b440 ??$Move@PAUTLineEntry@TMovieSubtitleManager@@PAU12@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@00@Z
