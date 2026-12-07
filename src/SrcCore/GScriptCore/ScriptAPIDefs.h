#ifndef SCRIPTAPIDEFS_H
#define SCRIPTAPIDEFS_H

#include "StdIDString.hpp"
#include "StdMathVector.h"

struct TXYZ
{
	float x;
	float y;
	float z;
	TXYZ(const TVector& v) : x(v.x), y(v.y), z(v.z) {}
	TXYZ(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
	TXYZ() {}
	void Set(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
};

struct TAttachmentInfo
{
	enum EAttachType
	{
		AT_None = 0,
		AT_Root = 1,
		AT_Bone = 2,
		AT_Att = 3,
	};

	TAttachmentInfo(int objectID, const TIDString& boneName)
	{
		Reset();
		m_nObjectID = objectID;
		m_szBoneName = boneName;
		m_vOffset.Set(0.0f, 0.0f, 0.0f);
		m_eType = AT_Bone;
	}
	TAttachmentInfo(int objectID, const TIDString& boneName, float ox, float oy, float oz)
	{
		Reset();
		m_nObjectID = objectID;
		m_szBoneName = boneName;
		m_vOffset.Set(ox, oy, oz);
		m_eType = AT_Bone;
	}
	TAttachmentInfo(int objectID, float ox, float oy, float oz)
	{
		Reset();
		m_nObjectID = objectID;
		m_vOffset.Set(ox, oy, oz);
		m_eType = AT_Root;
	}
	void Reset() { m_eType = AT_None; m_szBoneName = TIDString(); m_nObjectID = 0; m_vOffset.Zero(); } // FUNCTION: SHH 0x104be290
	void SetBoneName(const TIDString& boneName);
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

struct TGMAttachment;

#include "ProjectileMacro.h"

struct TScriptData_FormationSector
{
	unsigned int m_nPositionID;
	TVector m_vCenter;
	float m_fWidth;
	float m_fLength;
	TIDString m_formationName;
	unsigned int m_flags;
	bool m_continue;

	void Continue() { m_continue = true; }
};

struct TScriptData_FormationAllowQuery
{
	TIDString m_formationName;
	bool m_allow;
};

struct TScriptData_ValidCeilingInfo
{
	float fMaxCeilingHeight;
	float fMinCeilingHeight;
};

struct TSackData
{
	float health;
	float damage;
	int facing;
};

struct TBossBreakableData
{
	float health;
	float damage;
};

#include "../../SrcSilentHill/GScript_SilentHill/SHV_ScriptMessage.h"

enum CORE_SCRIPT_MESSAGES
{
	SCRIPT_MESSAGE_SET_FOV = 0,
	CORE_SCRIPT_MESSAGES_MAX = 1,
};

struct TDualFloatMessage : public TScriptMessage
{
	float m_Value1;
	float m_Value2;

	TDualFloatMessage(int MessageId, float Value1, float Value2)
		: TScriptMessage(MessageId, sizeof(TDualFloatMessage)), m_Value1(Value1), m_Value2(Value2)
	{
	}
};

struct TAttackCollision;
struct TVariableDefinition;

struct TScriptData_VarChange
{
	const TVariableDefinition* pOldVar;
	const TVariableDefinition* pNewVar;
};

struct TScriptData_Damage
{
	int m_attackerID;
	int m_defenderID;
	bool m_willKill;
	float m_defenderCurrentHealth;
	float m_damage;
	int m_hitLocation;
	const TAttackCollision* m_pAttackCollision;
};

#endif
