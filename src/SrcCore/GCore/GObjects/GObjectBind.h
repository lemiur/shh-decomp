#ifndef GOBJECTBIND_H
#define GOBJECTBIND_H

#include "../../../Slayer/Standard/StdMathVector.h"

struct TIDString;
struct TGMMesh;
struct TAttachmentInfo;
struct TMatrix4;
struct IObject;
struct TGMAttachment;

struct TGObjectBind {
	TGObjectBind(); // gobjectbind.cpp:25
	TGObjectBind(const TVector& position); // gobjectbind.cpp:31
	TGObjectBind(int objectID, const TVector& offset); // gobjectbind.cpp:39
	TGObjectBind(int objectID, const TIDString& boneName, const TVector& boneOffset); // gobjectbind.cpp:54
	TGObjectBind(int objectID, short bone, const TVector& boneOffset); // gobjectbind.cpp:91
	TGObjectBind(const TGMMesh* pMesh, const TIDString& boneName, const TVector& boneOffset); // gobjectbind.cpp:113
	TGObjectBind(const TGMMesh* pMesh, short bone, const TVector& boneOffset); // gobjectbind.cpp:142
	TGObjectBind(int objectID, const TIDString& attachmentName); // gobjectbind.cpp:157
	TGObjectBind(const TAttachmentInfo& scriptInfo); // gobjectbind.cpp:177
	TGObjectBind(const TGObjectBind& copy); // gobjectbind.cpp:195
	TGObjectBind& operator=(const TGObjectBind& copy); // gobjectbind.cpp:202
	void Copy(const TGObjectBind& copy); // gobjectbind.cpp:210
	bool GetBindPosition(TVector& output) const; // gobjectbind.cpp:238
	bool GetBindPosition(TMatrix4& output) const; // gobjectbind.cpp:273
	static bool GetBindPosition(const TAttachmentInfo& scriptInfo, TVector& output); // gobjectbind.cpp:295
	static bool GetBindPosition(const TAttachmentInfo& scriptInfo, TMatrix4& output); // gobjectbind.cpp:303
	static bool HasAttachment(int objectId, const TIDString& attachmentName); // gobjectbind.cpp:220
	static bool HasBone(int objectId, const TIDString& boneName); // gobjectbind.cpp:227
	enum EBindType {
		BT_None = 0,
		BT_Absolute = 1,
		BT_Object = 2,
		BT_Bone = 3,
		BT_Attachment = 4,
	}; // sizeof 0x4
	TGObjectBind::EBindType GetType() const; // gobjectbind.cpp:361
	int GetObjectID() const; // gobjectbind.cpp:363
	short GetBoneIndex() const; // gobjectbind.cpp:365
	const TVector& GetOffset() const; // gobjectbind.cpp:371
	const IObject* GetObject() const;
	const TGMMesh* GetMesh() const; // gobjectbind.cpp:367
	const TGMAttachment* GetAttachment() const; // gobjectbind.cpp:369
	void SetOffset(const TVector& offset); // gobjectbind.cpp:378
protected:
	bool GetAbsolutePos(TMatrix4& output) const; // gobjectbind.cpp:311
	bool GetObjectPos(TMatrix4& output) const; // gobjectbind.cpp:319
	bool GetBonePos(TMatrix4& output) const; // gobjectbind.cpp:333
	bool GetAttachmentPos(TMatrix4& output) const; // gobjectbind.cpp:351
	TGObjectBind::EBindType m_bindType; /* +0x000 */
	int m_objectID; /* +0x004 */
	const TGMMesh* m_pMesh; /* +0x008 */
	short m_boneIndex; /* +0x00C */
	TVector m_offset; /* +0x010 */
	TGMAttachment* m_pAttachment; /* +0x020 */
}; // sizeof 0x30

#endif
