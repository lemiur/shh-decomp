#ifndef STDLOADFILEPARSER_H
#define STDLOADFILEPARSER_H

struct TString;

class TLoadFileParser
{
public:
	TLoadFileParser();
	virtual ~TLoadFileParser();
	virtual void Parse(const TString& name);
	virtual void OnMemoryImages() = 0;
	virtual void OnResource(const char*, const char*, int, unsigned int, bool) = 0;
};

#endif
