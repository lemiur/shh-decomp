#ifndef GMMESHSPEC_H
#define GMMESHSPEC_H

#include "../../Slayer/Standard/StdFileName.h"
#include "../../Slayer/Standard/StdIDString.hpp"
struct TArchive;
struct TXMLPropertyFormatter;
struct TGMMeshSpec {
	TFileName m_file; /* +0x000 */
	const char* m_pOverridePath; /* +0x040 */
	TIDString m_baseMeshName; /* +0x044 */
	bool m_useMapDir; /* +0x050 */
	unsigned short m_meshIndex; /* +0x052 */
	const char* m_ragdollName; /* +0x054 */
	TGMMeshSpec(const TGMMeshSpec& copy); // gmmeshspec.h:31
	TGMMeshSpec() // FUNCTION: SHH 0x102b0950
	{
		m_useMapDir = false;
		m_pOverridePath = 0;
		m_meshIndex = 0;
		m_ragdollName = 0;
	}
	void GetResourceLockName(TFileName& name) const; // gmmesh.cpp:130
	bool AcceptFileRemap(TFileName& remap); // gmmeshspec.h:39
	bool operator==(const TGMMeshSpec& rhs) const; // gmmeshspec.h:46
	void Set(const TGMMeshSpec& copy); // gmmeshspec.h:50
	TGMMeshSpec& operator=(const TGMMeshSpec& copy) // gmmeshspec.h:58
	{
		if (this == &copy)
			return *this;

		Set(copy);
		return *this;
	}
	void XML_Serialize(TXMLPropertyFormatter& f); // gmmeshspec.h:66
}; // sizeof 0x58

TArchive& operator<<(TArchive& aArchive, TGMMeshSpec& aMeshSpec);

#endif
