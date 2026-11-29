#ifndef STDSYSTEMTIME_H
#define STDSYSTEMTIME_H

struct TString;

struct TSystemTime
{
	unsigned int systime;

	TSystemTime();
	TSystemTime(const TSystemTime&);
	unsigned int GetTime();
	void Get();
	void ToString(TString& dst);
};

#endif
