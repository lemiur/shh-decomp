#ifndef NM_FLAGS_H
#define NM_FLAGS_H

#include "../../../Standard/StdDynArray.h"
#include "../../../Standard/StdArchive.h"
#include "../../../Standard/StdIDString.hpp"

struct TArchive;

struct TNavFlags
{
	TArray<TIDString> m_dFlagName;

	int GetFlagIndex(const TIDString&);
	void Binary_Serialize(TArchive& archive);
};

inline void TNavFlags::Binary_Serialize(TArchive& archive)
{
	archive << m_dFlagName;
}

#endif
