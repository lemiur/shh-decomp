#ifndef GMATTACHMENT_H
#define GMATTACHMENT_H

#include "../../Slayer/Standard/StdIDString.hpp"
#include "../../Slayer/Standard/StdMathMatrix.h"
#include "../../Slayer/Standard/StdMathQuat.h"

struct TGMAttachment
{
protected:
	TQuat m_offsetRot;
	TVector m_offsetPos;
	const TMatrix4* m_pmBase;
	TIDString m_name;
	float m_fScale;
	TIDString m_bone;
	void* m_hAnim;
	short m_BoneIndex;

public:
	bool m_bMayaTransform;
	bool m_bDelete;

	TGMAttachment(const TIDString& strName, const TIDString& strBone, const TMatrix4& mOffset, bool bMayaTransform);
	TGMAttachment(TGMAttachment* pAttachment, const TMatrix4* pmBase);
	TGMAttachment(const TIDString& strName, const TMatrix4& mOffset, const TMatrix4* pmBase, bool bMayaTransform);
	TGMAttachment(const TIDString& name, const TIDString& boneName, const TMatrix4& offset, const TMatrix4* pBase, bool mayaTransform);

	void SetOffsetPosition(const TVector& offset) { m_offsetPos = offset; }
	void SetOffsetRotation(const TQuat& offset) { m_offsetRot = offset; }
	void SetOffset(const TMatrix4& offset);
	void SetScale(float fScale) { m_fScale = fScale; }
	float GetScale() const { return m_fScale; }
	TMatrix4 GetOffsetInverse() const;
	TMatrix4 GetWorld() const;
	TMatrix4 GetModelTransform() const;
	TMatrix4 GetOffset() const;
	const TIDString& GetName() const { return m_name; }
	void SetupBone(void* hAnim, TIDString pBoneName);
	void SetupBone(void* hAnim);
};

#endif
