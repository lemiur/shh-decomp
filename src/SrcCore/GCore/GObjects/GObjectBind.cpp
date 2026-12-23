#include "GObjectBind.h"
#include "GO.h"
#include "IObject.h"
#include "../../GMesh/GMMesh.h"
#include "SceneBoneAnimAPI.h"
#include "StdMathMatrix.h"
#include "StdSimple.h"
#include "../../GMesh/GMAttachment.h"
#include "../../GScriptCore/ScriptAPIDefs.h"
#include "./PC/StdMathMatrix_pc.hpp"












// Starts bound to nothing.
TGObjectBind::TGObjectBind() // FUNCTION: SHH 0x1030ede0
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{}


// Binds to a fixed point in the world.
TGObjectBind::TGObjectBind(const TVector& position) // FUNCTION: SHH 0x1030ee60
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	m_offset = position; m_bindType = BT_Absolute;
}


// Binds to an object, with an offset in the object's own space. Stays unbound if the object does not exist.
TGObjectBind::TGObjectBind(int objectID, const TVector& offset) // FUNCTION: SHH 0x1030ef10
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	IObject* pObject = TGO::GetObject(objectID, false);
	if (pObject)
	{
		m_objectID = objectID;
		m_offset = offset;
		m_bindType = BT_Object;
	}
	else Warning(WARNING_Programming, TString("[TGObjectBind] Invalid object ID '%d'!", objectID));
}

// Binds to a named bone of an object, with an offset in bone space. Stays unbound, with a warning, if the
// object, its skeleton or the bone is missing.
TGObjectBind::TGObjectBind(int objectID, const TIDString& boneName, const TVector& boneOffset) // FUNCTION: SHH 0x1030f090
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	m_boneIndex = 0;
	IObject* pObject = TGO::GetObject(objectID, false);
	if (pObject)
	{
		m_pMesh = pObject->Mesh();
		if (m_pMesh && m_pMesh->GetSkelInst())
		{
			m_boneIndex = TAnimationAPI::Skel_GetBoneIndex(m_pMesh->GetSkelInst(), boneName);
			if (m_boneIndex != -1)
			{
				m_objectID = objectID;
				m_offset = boneOffset;
				m_bindType = BT_Bone;
			}
			else
			{
				Warning(WARNING_Programming, TString("[TGObjectBind] Bone name '%s' not found on object!", boneName.ToCharPtr()));
				m_boneIndex = 0;
			}
		}
		else
		{
			Warning(WARNING_Programming, TString("[TGObjectBind] No bone anim mesh found on object '%s'!", pObject->GetScriptName()));
		}
	}
	else
	{
		Warning(WARNING_Programming, TString("[TGObjectBind] Invalid object ID '%d'!", objectID));
	}
}
// Binds to a bone of an object by its index. The index itself is not checked.
TGObjectBind::TGObjectBind(int objectID, short bone, const TVector& boneOffset) // FUNCTION: SHH 0x1030f3e0
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	IObject* pObject = TGO::GetObject(objectID, false);
	if (pObject)
	{
		m_pMesh = pObject->Mesh();
		if (m_pMesh && m_pMesh->GetSkelInst())
		{
			m_boneIndex = bone;
			m_objectID = objectID;
			m_offset = boneOffset;
			m_bindType = BT_Bone;
		}
		else
		{
			Warning(WARNING_Programming, TString("[TGObjectBind] No bone anim mesh found on object '%s'!", pObject->GetScriptName()));
		}
	}
	else
	{
		Warning(WARNING_Programming, TString("[TGObjectBind] Invalid object ID '%d'!", objectID));
	}
}
// Binds to a named bone of a mesh. Broken: searches for the bone through m_pMesh, which is still null.
TGObjectBind::TGObjectBind(const TGMMesh* pMesh, const TIDString& boneName, const TVector& boneOffset) // FUNCTION: SHH 0x1030f650
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	if (pMesh && pMesh->GetSkelInst())
	{
		m_boneIndex = TAnimationAPI::Skel_GetBoneIndex(m_pMesh->GetSkelInst(), boneName); // original quirk: uses m_pMesh before assignment
		if (m_boneIndex != -1)
		{
			m_pMesh = pMesh;
			m_offset = boneOffset;
			m_bindType = BT_Bone;
		}
		else
		{
			Warning(WARNING_Programming, TString("[TGObjectBind] Bone name '%s' not found on object!", boneName.ToCharPtr()));
			m_boneIndex = 0;
		}
	}
	else
	{
		Warning(WARNING_Programming, "[TGObjectBind] No bone anim mesh found!");
	}
}
// Binds to a bone of a mesh by its index. The index itself is not checked.
TGObjectBind::TGObjectBind(const TGMMesh* pMesh, short bone, const TVector& boneOffset) // FUNCTION: SHH 0x1030f880
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	if (pMesh && pMesh->GetSkelInst())
	{
		m_pMesh = pMesh;
		m_boneIndex = bone;
		m_offset = boneOffset;
		m_bindType = BT_Bone;
	}
	else
	{
		Warning(WARNING_Programming, "[TGObjectBind] No bone anim mesh found!");
	}
}
// Binds to a named attachment point of an object; stays unbound if there is none.
TGObjectBind::TGObjectBind(int objectID, const TIDString& attachmentName) // FUNCTION: SHH 0x1030f9d0
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	IObject* pObject = TGO::GetObject(objectID, false);
	if (pObject)
	{
		m_pAttachment = pObject->Attachment_Get(attachmentName, false);
		if (m_pAttachment)
		{
			m_objectID = objectID;
			m_bindType = BT_Attachment;
		}
		else
		{
			Warning(WARNING_Programming, TString("[TGObjectBind] Attachment point '%s' not found on object!", attachmentName.ToCharPtr()));
		}
	}
	else
	{
		Warning(WARNING_Programming, TString("[TGObjectBind] Invalid object ID '%d'!", objectID));
	}
}
// Binds to the object, bone or attachment point that a script asks for.
TGObjectBind::TGObjectBind(const TAttachmentInfo& scriptInfo) // FUNCTION: SHH 0x1030fc00
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	switch (scriptInfo.GetType())
	{
	case TAttachmentInfo::AT_Root:
		Copy(TGObjectBind(scriptInfo.GetObjectID(), scriptInfo.GetOffset()));
		break;
	case TAttachmentInfo::AT_Bone:
		Copy(TGObjectBind(scriptInfo.GetObjectID(), scriptInfo.GetBoneName(), scriptInfo.GetOffset()));
		break;
	case TAttachmentInfo::AT_Att:
		Copy(TGObjectBind(scriptInfo.GetObjectID(), scriptInfo.GetBoneName()));
		break;
	}
}


// Starts as a copy of another binding.
TGObjectBind::TGObjectBind(const TGObjectBind& copy) // FUNCTION: SHH 0x1030fe30
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{ *this = copy;
}


// Replaces this binding with a copy of another one.
TGObjectBind& TGObjectBind::operator=(const TGObjectBind& copy) // FUNCTION: SHH 0x1030fec0
{
	Copy(copy);
	return *this;
}


// Copies every field of the other binding. The mesh and attachment pointers are shared, not owned.
void TGObjectBind::Copy(const TGObjectBind& copy) // FUNCTION: SHH 0x1030fee0
{
	m_bindType = copy.m_bindType;
	m_objectID = copy.m_objectID;
	m_boneIndex = copy.m_boneIndex;
	m_pMesh = copy.m_pMesh;
	m_pAttachment = copy.m_pAttachment;
	m_offset = copy.m_offset;
}
// Returns true if the object exists and has an attachment point with this name.
bool TGObjectBind::HasAttachment(int objectId, const TIDString& attachmentName) // FUNCTION: SHH 0x1030ff50
{
	IObject* pObject = TGO::GetObject(objectId, false);
	if (pObject)
		return pObject->Attachment_Get(attachmentName, false) != 0;
	return false;
}
bool TGObjectBind::HasBone(int objectId, const TIDString& boneName) // FUNCTION: SHH 0x1030ff90
{
	if (IObject* pObject = TGO::GetObject(objectId, false))
	{
		const TGMMesh* pMesh = pObject->Mesh();
		if (pMesh && pMesh->GetSkelInst())
			return TAnimationAPI::Skel_GetBoneIndex(pMesh->GetSkelInst(), boneName) != -1;
	}
	return false;
}
// Gets the world position of the bound point. Returns false if it is unbound or the object is gone.
bool TGObjectBind::GetBindPosition(TVector& output) const // FUNCTION: SHH 0x10310010
{
	bool bResult = false;
	TMatrix4 matrix(true);
	if (m_objectID)
	{
		IObject* pObject = TGO::GetObject(m_objectID, false);
		if (!pObject)
			return false;
		if (pObject->WaitingForDeletion())
			return false;
	}
	switch (m_bindType)
	{
	case BT_Absolute:
		matrix.GetTranslation() = m_offset;
		bResult = true;
		break;
	case BT_Object:
		bResult = GetObjectPos(matrix);
		break;
	case BT_Bone:
		bResult = GetBonePos(matrix);
		break;
	case BT_Attachment:
		bResult = GetAttachmentPos(matrix);
		break;
	}
	output = matrix.rl;
	return bResult;
}


// Gets the world transform of the bound point. Returns false if it is unbound, or if the object is gone or
// about to be deleted. For a fixed point only the translation is filled in.
bool TGObjectBind::GetBindPosition(TMatrix4& output) const // FUNCTION: SHH 0x103101b0
{
	if (m_objectID)
	{
		IObject* pObject = TGO::GetObject(m_objectID, false);
		if (!pObject)
			return false;
		if (pObject->WaitingForDeletion())
			return false;
	}
	switch (m_bindType)
	{
	case BT_Absolute:
		output.GetTranslation() = m_offset;
		return true;
	case BT_Object: return GetObjectPos(output);
	case BT_Bone: return GetBonePos(output);
	case BT_Attachment: return GetAttachmentPos(output);
	}
	return false;
}
// Gets the world position of the place that a script asks for, without keeping a binding.
bool TGObjectBind::GetBindPosition(const TAttachmentInfo& scriptInfo, TVector& output) // FUNCTION: SHH 0x103102d0
{
	TGObjectBind bind(scriptInfo);
	return bind.GetBindPosition(output);
}


// Gets the world transform of the place that a script asks for, without keeping a binding.
bool TGObjectBind::GetBindPosition(const TAttachmentInfo& scriptInfo, TMatrix4& output) // FUNCTION: SHH 0x10310300
{
	TGObjectBind bind(scriptInfo);
	return bind.GetBindPosition(output);
}










// Gives the object's world transform, moved by the offset in object space. Returns false if the object is gone.
inline bool TGObjectBind::GetObjectPos(TMatrix4& output) const // FUNCTION: SHH 0x103109a0
{
	const IObject* pObject = TGO::GetObject(m_objectID, false);
	if (pObject)
	{
		output = pObject->Mtx_GetWorld();
		Matrix4Transform(&output.GetTranslation(), &pObject->Mtx_GetWorld(), &m_offset);
		return true;
	}
	return false;
}


// Gives the bone's world transform, moved by the offset in bone space. Returns false without a skeleton.
inline bool TGObjectBind::GetBonePos(TMatrix4& output) const // FUNCTION: SHH 0x10310a20
{
	if (m_pMesh && m_pMesh->GetSkelInst())
	{
		TMatrix4 BoneMatrix;


		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), m_boneIndex, BoneMatrix);
		output = BoneMatrix;

		Matrix4Transform(&output.GetTranslation(), &BoneMatrix, &m_offset); return true;
	}

	return false;
}


// Gives the world transform of the attachment point. The offset is not used.
inline bool TGObjectBind::GetAttachmentPos(TMatrix4& output) const
{
	if (m_pAttachment)
	{
		output = m_pAttachment->GetWorld();
		return true;
	}
	return false;
}
// Returns what this is bound to: nothing, a fixed point, an object, a bone or an attachment point.
TGObjectBind::EBindType TGObjectBind::GetType() const // FUNCTION: SHH 0x10310330
{ return m_bindType; }
int TGObjectBind::GetObjectID() const // FUNCTION: SHH 0x10310340
{ return m_objectID; }
short TGObjectBind::GetBoneIndex() const // FUNCTION: SHH 0x10310360
{ return m_boneIndex; }
const TGMMesh* TGObjectBind::GetMesh() const // FUNCTION: SHH 0x10310380
{ return m_pMesh; }
const TGMAttachment* TGObjectBind::GetAttachment() const // FUNCTION: SHH 0x103103a0
{ return m_pAttachment; }
const TVector& TGObjectBind::GetOffset() const // FUNCTION: SHH 0x103103c0
{ return m_offset; }



// Changes the offset from the bound object or bone. For a fixed point this is the position itself; attachment
// points ignore it.
void TGObjectBind::SetOffset(const TVector& offset) // FUNCTION: SHH 0x103103e0
{
	m_offset = offset;
}
