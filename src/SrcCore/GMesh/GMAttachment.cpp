#include "GMAttachment.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"

















TGMAttachment::TGMAttachment(const TIDString& strName, const TIDString& strBone, const TMatrix4& mOffset, bool bMayaTransform) // FUNCTION: SHH 0x10bfde20
	: m_pmBase(0), m_name(strName), m_fScale(1.0f), m_bone(strBone),
	  m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(bMayaTransform), m_bDelete(false)

{
	SetOffset(mOffset);
}









TGMAttachment::TGMAttachment(TGMAttachment* pAttachment, const TMatrix4* pmBase) // FUNCTION: SHH 0x10bfdf20
	: m_offsetRot(pAttachment->m_offsetRot), m_offsetPos(pAttachment->m_offsetPos), m_pmBase(pmBase), m_name(pAttachment->m_name), m_fScale(1.0f),
	  m_bone(pAttachment->m_bone), m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(pAttachment->m_bMayaTransform), m_bDelete(false)
{
}






TGMAttachment::TGMAttachment(const TIDString& strName, const TMatrix4& mOffset, const TMatrix4* pmBase, bool bMayaTransform) // FUNCTION: SHH 0x10bfe010
	: m_pmBase(pmBase), m_name(strName), m_fScale(1.0f),
	  m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(bMayaTransform), m_bDelete(false)
{
	SetOffset(mOffset);
}







TGMAttachment::TGMAttachment(const TIDString& name, const TIDString& boneName, const TMatrix4& offset, const TMatrix4* pBase, bool mayaTransform) // FUNCTION: SHH 0x10bfe100
	: m_pmBase(pBase), m_name(name), m_fScale(1.0f), m_bone(boneName),
	  m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(mayaTransform), m_bDelete(false)
{
	SetOffset(offset);
}

TMatrix4 TGMAttachment::GetWorld() const // FUNCTION: SHH 0x10bfe200
{


	if (m_hAnim && m_BoneIndex != -1)
	{
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_hAnim, m_BoneIndex, M);
		const_cast<TMatrix4*>(m_pmBase)->Set(M);
	}

	if (m_pmBase)
	{
		TMatrix4 tmScaledOffset = GetOffset();
		tmScaledOffset.rl *= m_fScale;

		TMatrix4 tmReturn = tmScaledOffset * *m_pmBase;

		if (m_bMayaTransform)
		{





			tmReturn.rx = -tmReturn.rx;
		}
		return tmReturn;
	}
	else
	{

		return GetOffset();
	}
}

TMatrix4 TGMAttachment::GetModelTransform() const // FUNCTION: SHH 0x10bfe450
{
	if (m_hAnim && m_BoneIndex != -1)
	{
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(m_hAnim, m_BoneIndex, M);
		const_cast<TMatrix4*>(m_pmBase)->Set(M);
	}

	if (m_pmBase)
	{
		TMatrix4 tmScaledOffset = GetOffset();
		tmScaledOffset.rl *= m_fScale;

		TMatrix4 tmReturn = tmScaledOffset * *m_pmBase;
		return tmReturn;
	}


	return GetOffset();
}

void TGMAttachment::SetOffset(const TMatrix4& offset) // FUNCTION: SHH 0x10bfe610
{
	m_offsetRot = MQuatFromMatrix(offset);
	m_offsetPos = offset.GetTranslation();
}
TMatrix4 TGMAttachment::GetOffset() const // FUNCTION: SHH 0x10bfe680
{
	TMatrix4 offset;
	m_offsetRot.MakeMatrix(offset);
	offset.rl = m_offsetPos;
	return offset;
}


TMatrix4 TGMAttachment::GetOffsetInverse() const // FUNCTION: SHH 0x10bfe6e0
{
	TMatrix4 inverse;
	TMatrix4 mForward = GetOffset();
	Matrix4Inverse(&inverse, &mForward);
	return inverse;
}


void TGMAttachment::SetupBone(void* hAnim, TIDString pBoneName) // FUNCTION: SHH 0x10bfe730
{
	if (pBoneName.IsEmpty())
		pBoneName = m_bone;
	else
		m_bone = pBoneName;


	m_hAnim = hAnim;

	if (m_hAnim)
		m_BoneIndex = (short)TAnimationAPI::Skel_GetBoneIndex(m_hAnim, pBoneName);


	if (m_BoneIndex != -1)
	{
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_hAnim, m_BoneIndex, M);
		const_cast<TMatrix4*>(m_pmBase)->Set(M);
	}
}
void TGMAttachment::SetupBone(void* hAnim) // FUNCTION: SHH 0x10bfe8c0
{
	SetupBone(hAnim, m_bone);
}
