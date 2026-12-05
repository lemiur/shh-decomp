#ifndef TXACTINFOREADER_H
#define TXACTINFOREADER_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdString.h"
#import <msxml3.dll>

struct TFileName;

struct TXactInfoReader
{
private:
	TXactInfoReader();
	void CollectNodeAttributes(const TString& nodeName, const TString& attrName, TArray<TString>& outValues) const;
public:
	~TXactInfoReader();
	void GetSounds(const TString& soundBank, const TString& cue, TArray<TString>& outSounds) const;
	void GetCues(const TString& soundBank, TArray<TString>& outCues) const;
	void GetCategories(TArray<TString>& outCategories) const;
	void GetCategory(TString& soundBank, TString& cue, TString& outCategory);
	void GetParentCategory(TString& category);
	void GetSoundBanks(TArray<TString>& outSoundBanks) const;
	static TXactInfoReader* CreateXactInfoReader(const TFileName& filename);

private:
	TString m_name;
	MSXML2::IXMLDOMDocument2Ptr m_pDoc;
};

#endif
