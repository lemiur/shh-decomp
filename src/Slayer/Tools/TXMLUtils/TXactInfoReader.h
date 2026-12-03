#ifndef TXACTINFOREADER_H
#define TXACTINFOREADER_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdString.h"

struct TFileName;

struct TXactInfoReader
{
private:
	TXactInfoReader();
public:
	~TXactInfoReader();
	void CollectNodeAttributes(const TString& nodeName, const TString& attrName, TArray<TString>& outValues) const;
	void GetSounds(const TString& soundBank, const TString& cue, TArray<TString>& outSounds) const;
	void GetCues(const TString& soundBank, TArray<TString>& outCues) const;
	void GetCategories(TArray<TString>& outCategories) const;
	void GetCategory(TString& soundBank, TString& cue, TString& outCategory);
	void GetParentCategory(TString& category);
	void GetSoundBanks(TArray<TString>& outSoundBanks) const;
	static TXactInfoReader* CreateXactInfoReader(const TFileName& filename);
};

#endif
