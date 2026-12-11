#ifndef GMMESHSPEC_H
#define GMMESHSPEC_H

#include "../../Slayer/Standard/StdFileName.h"
#include "../../Slayer/Standard/StdIDString.hpp"
#include "../../Slayer/Standard/StdString.h"
#include "../../Slayer/Standard/StdArchive.h"
struct TArchive;
struct TXMLPropertyFormatter;
struct TGMMeshSpec {
	TFileName m_file; /* +0x000 */
	const char* m_pOverridePath; /* +0x040 */
	TIDString m_baseMeshName; /* +0x044 */
	bool m_useMapDir; /* +0x050 */
	unsigned short m_meshIndex; /* +0x052 */
	const char* m_ragdollName; /* +0x054 */
	TGMMeshSpec(const TGMMeshSpec& copy) { Set(copy); } // gmmeshspec.h:31 // FUNCTION: SHH 0x102fc0c0
	TGMMeshSpec() // FUNCTION: SHH 0x102b0950
	{
		m_useMapDir = false;
		m_pOverridePath = 0;
		m_meshIndex = 0;
		m_ragdollName = 0;
	}
	void GetResourceLockName(TFileName& name) const; // gmmesh.cpp:130
	bool AcceptFileRemap(TFileName& remap) { m_file.Set(remap); return true; } // gmmeshspec.h:39
	bool operator==(const TGMMeshSpec& rhs) const; // gmmeshspec.h:46
	void Set(const TGMMeshSpec& copy) // FUNCTION: SHH 0x102fc160
	{
		m_file.Set(copy.m_file);
		m_pOverridePath = copy.m_pOverridePath;
		m_baseMeshName = copy.m_baseMeshName;
		m_useMapDir = copy.m_useMapDir;
		m_ragdollName = copy.m_ragdollName;
	}
	TGMMeshSpec& operator=(const TGMMeshSpec& copy) // gmmeshspec.h:58
	{
		if (this == &copy)
			return *this;

		Set(copy);
		return *this;
	}
	void XML_Serialize(TXMLPropertyFormatter& f); // gmmeshspec.h:66
}; // sizeof 0x58

// gmmeshspec.h:46
inline bool TGMMeshSpec::operator==(const TGMMeshSpec& rhs) const // FUNCTION: SHH 0x1050b310
{
	return m_file.Compare(rhs.m_file, COMPARE_ALL) && m_baseMeshName == rhs.m_baseMeshName;
}

// gmmeshspec.h:84
inline TArchive& operator<<(TArchive& aArchive, TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x1031a950
{
	if (aArchive.IsReading())
	{
		TString fileName;
		aArchive << fileName;
		aMeshSpec.m_file.SetFile(fileName);
		if (aArchive.version >= 0x42015)
		{
			TString pathName;
			aArchive << pathName;
			aMeshSpec.m_file.SetPath(pathName);
		}
	}
	else
	{
		TString fileName(aMeshSpec.m_file.GetFile(REMOVE_EXT));
		aArchive << fileName;
		TString pathName(aMeshSpec.m_file.GetPath());
		aArchive << pathName;
	}
	return aArchive;
}

#endif
