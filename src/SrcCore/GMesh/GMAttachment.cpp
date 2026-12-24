#include "GMAttachment.h"
#include "SceneBoneAnimAPI.h"
#include <exception>














// Creates an attachment point for a named bone, but without a base matrix, so GetWorld() returns only the
// offset. bMayaTransform has an effect only in a copy that is given a base matrix.
TGMAttachment::TGMAttachment(const TIDString& strName, const TIDString& strBone, const TMatrix4& mOffset, bool bMayaTransform) // FUNCTION: SHH 0x10bfde20
	: m_pmBase(0), m_name(strName), m_fScale(1.0f), m_bone(strBone),
	  m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(bMayaTransform), m_bDelete(false)

{
	SetOffset(mOffset);
}







// Copies the name, bone and offset of another attachment point for use with a different base matrix. The copy
// has scale 1 and no skeleton yet.
TGMAttachment::TGMAttachment(TGMAttachment* pAttachment, const TMatrix4* pmBase) // FUNCTION: SHH 0x10bfdf20
	: m_offsetRot(pAttachment->m_offsetRot), m_offsetPos(pAttachment->m_offsetPos), m_pmBase(pmBase), m_name(pAttachment->m_name), m_fScale(1.0f),
	  m_bone(pAttachment->m_bone), m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(pAttachment->m_bMayaTransform), m_bDelete(false)
{
}




// Creates an attachment point at a fixed offset from a base matrix, without a bone. The matrix is not copied
// and must outlive the attachment point.
TGMAttachment::TGMAttachment(const TIDString& strName, const TMatrix4& mOffset, const TMatrix4* pmBase, bool bMayaTransform) // FUNCTION: SHH 0x10bfe010
	: m_pmBase(pmBase), m_name(strName), m_fScale(1.0f),
	  m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(bMayaTransform), m_bDelete(false)
{
	SetOffset(mOffset);
}





// Creates an attachment point at an offset from a named bone. Until SetupBone() has found the bone, the offset
// is relative to the base matrix.
TGMAttachment::TGMAttachment(const TIDString& name, const TIDString& boneName, const TMatrix4& offset, const TMatrix4* pBase, bool mayaTransform) // FUNCTION: SHH 0x10bfe100
	: m_pmBase(pBase), m_name(name), m_fScale(1.0f), m_bone(boneName),
	  m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(mayaTransform), m_bDelete(false)
{
	SetOffset(offset);
}
// Returns the world transform of the point. If it has a bone, this overwrites the base matrix with the bone's.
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
// Same as GetWorld(), but uses the bone's transform in model space and never mirrors the X axis.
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
// Stores the offset as a rotation and a position. Any scale in the matrix is lost.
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

// Returns the transform from the attachment point back to its base, without the scale factor.
TMatrix4 TGMAttachment::GetOffsetInverse() const // FUNCTION: SHH 0x10bfe6e0
{
	TMatrix4 inverse;
	TMatrix4 mForward = GetOffset();
	Matrix4Inverse(&inverse, &mForward);
	return inverse;
}

// Finds the bone in a skeleton and copies its transform to the base matrix. No name keeps the old bone.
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
