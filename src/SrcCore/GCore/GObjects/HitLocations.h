#ifndef HITLOCATIONS_H
#define HITLOCATIONS_H

struct TIDString;
struct TString;
template <class T, int N> struct THashString;

struct THitLocations
{
	static unsigned int NameToFlag(const TIDString& name);
	static unsigned int NameToFlag(const char* pName);
	static const char* FlagToName(unsigned int location);
	static TString FlagToNames(unsigned int location);
	static bool MatchTableFlags(unsigned int hitFlags, unsigned int tableFlags);

	struct THitLocationMember
	{
		char* pDesc;
		unsigned int flags;
	};

private:
	static THitLocationMember m_hitLocationCombo[];
	static THitLocationMember m_hitLocationMember[];
	static unsigned int m_hitLocationGroups[];
};

extern THashString<unsigned int, 77>* g_hLocation;

#endif
