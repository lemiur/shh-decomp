#ifndef STDGLOBALMOVIESUBTITLES_H
#define STDGLOBALMOVIESUBTITLES_H

#include "../Standard/StdHashString.h"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdStringTable.h"

struct TMovieSubtitleManager
{
	struct TLineEntry
	{
		float m_startTime;
		float m_duration;
		unsigned short m_speaker;
		TIDString m_stringID;
		bool m_bHasSpeaker;
	};

	struct TSpeakerLineEntry
	{
		unsigned short m_speaker;
	};

	bool Query(const char* pMovieName, TArray<TLineEntry>& dEntry);
	const char* String(unsigned short idx);
	static void PreCache();
	static TMovieSubtitleManager* Create();

	struct TMovieData
	{
		TArray<TLineEntry> m_dEntry;
	};

	struct TMovieSpeakerData
	{
		TArray<TSpeakerLineEntry> m_dEntry;
	};

protected:
	THashString<TMovieSpeakerData*, 37> m_hMovieSpeakers;
	THashString<TMovieData*, 37> m_hMovie;
	TStrTable m_stringTable;
};

#endif
