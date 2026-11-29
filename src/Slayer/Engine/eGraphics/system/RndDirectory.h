#ifndef RNDDIRECTORY_H
#define RNDDIRECTORY_H

struct TString;

struct TRndDirectory
{
	TRndDirectory();
	virtual ~TRndDirectory();
	static bool GetPathOfFilename(TString& returnedPath, const TString& filenameWithoutPath);
};

#endif
