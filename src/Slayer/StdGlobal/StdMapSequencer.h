#ifndef STDMAPSEQUENCER_H
#define STDMAPSEQUENCER_H

#include "../Standard/StdString.h"
#include "../Standard/StdIDString.hpp"
#include "../Standard/StdDynArray.h"

struct TTextReader;

struct TMapSequencer
{
	struct TEntry
	{
		TString mapName;
		TString mapParams;
		TIDString description;
		TString objective;
		int spawnIndex;
		int meshIndex;
		bool standard;
		bool special;
		bool shell;
	};

	TArray<TEntry> dEntry;
	TMapSequencer(TTextReader* pData);
	~TMapSequencer();
	int GetIndexOfCurrentMap();
	bool SetCurrentMap(const TString& name, int spawnIndex);
	int GetIndexOfFirstMap();
	int GetIndexOfMap(const TString& mapToFind);
	bool InShellMode();
	int IndexNext(bool debugNextmap);

protected:
	const char* Next();
	void UnNext();
	int curMapIdx;
	int scanIdx;
	bool done;
	bool hasMapName;
	TTextReader* pReader;
};

#endif
