#include "GObjectBind.h"
#include "GO.h"
#include "IObject.h"




















TGObjectBind::TGObjectBind() // FUNCTION: SHH 0x1030ede0
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{}



TGObjectBind::TGObjectBind(const TVector& position) // FUNCTION: SHH 0x1030ee60
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{
	m_offset = position; m_bindType = BT_Absolute;
}



// TGObjectBind::TGObjectBind(int objectID, const TVector& offset) // STUB: SHH 0x1030ef10 // Needs the invalid-object assertion path.
// {









// }



// TGObjectBind::TGObjectBind(int objectID, const TIDString& boneName, const TVector& boneOffset) // STUB: SHH 0x1030f090 // Needs bone-name lookup and failure handling.
// {































// }



// TGObjectBind::TGObjectBind(int objectID, short bone, const TVector& boneOffset) // STUB: SHH 0x1030f3e0 // Needs bone-index validation and failure handling.
// {
















// }



// TGObjectBind::TGObjectBind(const TGMMesh* pMesh, const TIDString& boneName, const TVector& boneOffset) // STUB: SHH 0x1030f650 // Needs mesh-specific bone-name lookup and failure handling.
// {























// }



// TGObjectBind::TGObjectBind(const TGMMesh* pMesh, short bone, const TVector& boneOffset) // STUB: SHH 0x1030f880 // Needs mesh-specific bone-index validation and failure handling.
// {









// }



// TGObjectBind::TGObjectBind(int objectID, const TIDString& attachmentName) // STUB: SHH 0x1030f9d0 // Needs attachment-name lookup and failure handling.
// {














// }



// TGObjectBind::TGObjectBind(const TAttachmentInfo& scriptInfo) // STUB: SHH 0x1030fc00 // Needs to reconstruct script attachment resolution.
// {












// }



TGObjectBind::TGObjectBind(const TGObjectBind& copy) // FUNCTION: SHH 0x1030fe30
	: m_bindType(BT_None), m_objectID(0), m_pMesh(0), m_boneIndex(-1), m_offset(0.0f, 0.0f, 0.0f), m_pAttachment(0)
{ *this = copy;
}



TGObjectBind& TGObjectBind::operator=(const TGObjectBind& copy) // FUNCTION: SHH 0x1030fec0
{
	Copy(copy);
	return *this;
}



void TGObjectBind::Copy(const TGObjectBind& copy) // FUNCTION: SHH 0x1030fee0
{
	m_bindType = copy.m_bindType;
	m_objectID = copy.m_objectID;
	m_boneIndex = copy.m_boneIndex;
	m_pMesh = copy.m_pMesh;
	m_pAttachment = copy.m_pAttachment;
	m_offset = copy.m_offset;
}

bool TGObjectBind::HasAttachment(int objectId, const TIDString& attachmentName) // FUNCTION: SHH 0x1030ff50
{
	IObject* pObject = TGO::GetObject(objectId, false);
	if (pObject)
		return pObject->Attachment_Get(attachmentName, false) != 0;
	return false;
}
// bool TGObjectBind::HasBone(int objectId, const TIDString& boneName) // STUB: SHH 0x1030ff90 // Needs the object and bone lookup predicate.
// {





// }



// bool TGObjectBind::GetBindPosition(TVector& output) const // STUB: SHH 0x10310010 // Needs the bind-type dispatch and transform operations.
// {





























// }



// bool TGObjectBind::GetBindPosition(TMatrix4& output) const // STUB: SHH 0x103101b0 // Needs the bind-type dispatch and matrix operations.
// {
















// }



bool TGObjectBind::GetBindPosition(const TAttachmentInfo& scriptInfo, TVector& output) // FUNCTION: SHH 0x103102d0
{
	TGObjectBind bind(scriptInfo);
	return bind.GetBindPosition(output);
}



bool TGObjectBind::GetBindPosition(const TAttachmentInfo& scriptInfo, TMatrix4& output) // FUNCTION: SHH 0x10310300
{
	TGObjectBind bind(scriptInfo);
	return bind.GetBindPosition(output);
}











// bool TGObjectBind::GetObjectPos(TMatrix4& output) const // STUB: SHH 0x103109a0 // Needs the object world-transform helper.
// {








// }



// bool TGObjectBind::GetBonePos(TMatrix4& output) const // STUB: SHH 0x10310a20 // Needs the bone world-transform helper.
// {












// }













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





void TGObjectBind::SetOffset(const TVector& offset) // FUNCTION: SHH 0x103103e0
{
	m_offset = offset;
}
