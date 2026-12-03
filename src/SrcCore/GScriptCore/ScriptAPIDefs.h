#ifndef SCRIPTAPIDEFS_H
#define SCRIPTAPIDEFS_H

#include "StdIDString.hpp"
#include "StdMathVector.h"

struct TAttachmentInfo
{
	enum EAttachType
	{
		AT_None = 0,
		AT_Root = 1,
		AT_Bone = 2,
		AT_Att = 3
	};

	TAttachmentInfo(int nObjID, float fOffsetX, float fOffsetY, float fOffsetZ);
	TAttachmentInfo(int nObjID, const TIDString& strBoneName, float fOffsetX, float fOffsetY, float fOffsetZ);
	TAttachmentInfo(int nObjID, const TIDString& strBoneName);

	void Reset() // STUB: SHH 0x104be290 // The inline body still needs a caller that emits the retail out-of-line copy.
	{
		m_eType = AT_None;
		m_szBoneName = TIDString();
		m_nObjectID = 0;
		m_vOffset.Set(0.0f, 0.0f, 0.0f);
	}

	void SetBoneName(const TIDString& strBoneName);
	EAttachType GetType() const { return m_eType; }
	TVector GetOffset() const { return m_vOffset; }
	int GetObjectID() const { return m_nObjectID; }
	const TIDString& GetBoneName() const { return m_szBoneName; }

protected:
	EAttachType m_eType;
	int m_nObjectID;
	TIDString m_szBoneName;
	TVector m_vOffset;
};

#endif
