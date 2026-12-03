#ifndef AIWORLDSTATE_H
#define AIWORLDSTATE_H

#include "AIDebug.h"
#include "StdDynArray.h"
#include "../GScriptCore/Scripting.h"

struct TAI;
struct TString;

enum EAIWorldStatePropKey
{
	WSK_INVALID = -1,
	WSK_AtNode = 0,
	WSK_AtNodeType = 1,
	WSK_UsingNode = 2,
	WSK_AtTargetPos = 3,
	WSK_DisturbanceExists = 4,
	WSK_Idling = 5,
	WSK_ReactedToWorldStateEvent = 6,
	WSK_SurveyedArea = 7,
	WSK_TargetIsAimingAtMe = 8,
	WSK_TargetIsLookingAtMe = 9,
	WSK_TargetIsDead = 10,
	WSK_TargetIsSuppressed = 11,
	WSK_WeaponArmed = 12,
	WSK_WeaponLoaded = 13,
	WSK_TargetFound = 14,
	WSK_AtObjectPos = 15,
	WSK_ObjectUsed = 16,
	WSK_ObjectDestroyed = 17,
	WSK_CoverStatus = 18,
	WSK_AmbushedEnemy = 19,
	WSK_MAX_CORE = 20,
}; // sizeof 0x4

enum EAIWorldStatePropType
{
	WST_INVALID = -1,
	WST_Unset = 0,
	WST_Variable = 1,
	WST_HObject = 2,
	WST_Int = 3,
	WST_Bool = 3,
	WST_EnumNodeType = 4,
	WST_LinkID = 5,
	WST_WorldStateEvent = 6,
	WST_EnumCoverStatus = 7,
	WST_MAX_CORE = 8,
}; // sizeof 0x4

enum EAICoverStatus
{
	WS_CS_None = 0,
	WS_CS_Covered = 1,
	WS_CS_Uncovered = 2,
};

enum EAINodeType
{
	NODETYPE_INVALID = -1,
	NODETYPE_Entity = 0,
	NODETYPE_Waypoint = 1,
	NODETYPE_Hint = 2,
	NODETYPE_Count = 3,
}; // sizeof 0x4

enum EAISequenceProp
{
	SEQPROP_INVALID = -1,
}; // sizeof 0x4

enum EAIWorldStateEvent
{
	WSE_INVALID = -1,
	WSE_Block = 0,
	WSE_BlockedPath = 1,
	WSE_Damage = 2,
	WSE_Defeated = 3,
	WSE_Surprised = 4,
	WSE_EnemyInPlaceForSurpriseAttack = 5,
	WSE_WeaponBroke = 6,
	WSE_Stunned = 7,
	WSE_TargetWeaponDrawn = 8,
	WSE_FriendlyInWay = 9,
	WSE_MoveOrder = 10,
	WSE_MAX_CORE = 11,
}; // sizeof 0x4

struct TAIWorldStateProperty : public TAIObjectBase
{
	TAIWorldStateProperty();
	TAIWorldStateProperty& operator=(const TAIWorldStateProperty& otherProp);
	EAIWorldStatePropKey m_eWSKey; /* +0x004 */
	EAIWorldStatePropType m_eWSType; /* +0x008 */
	unsigned int m_hSubject; /* +0x00C */
	union
	{
		EAIWorldStatePropKey m_eVariableWSKey; /* +0x010 */
		unsigned int m_hWSValue; /* +0x010 */
		int m_nWSValue; /* +0x010 */
		bool m_bWSValue; /* +0x010 */
		EAINodeType m_eNodeType; /* +0x010 */
		EAISequenceProp m_eSeqProp; /* +0x010 */
		int m_nNavMeshLinkID; /* +0x010 */
		EAIWorldStateEvent m_eWSEvent; /* +0x010 */
	};
	virtual void RenderDebug(TAI* pAI) const;
	virtual void DebugText(TString& text, TAI* pAI) const;
}; // sizeof 0x14

struct TAIWorldState : public TAIObjectBase
{
	TAIWorldState();
	virtual ~TAIWorldState();
	void Save();
	void Load();
	void ResetWS() { m_maskPropsSet.Clear(); }
	void SetWSProp(TAIWorldStateProperty* pProp);
	void SetWSProp(EAIWorldStatePropKey eKey, TAIWorldStateProperty* pProp);
	void SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, int nValue);
	void SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, unsigned int hObject);
	void SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, bool bValue);
	void ClearWSProp(EAIWorldStatePropKey ePropKey, unsigned int hSubject);
	TAIWorldStateProperty* GetWSProp(EAIWorldStatePropKey eKey, unsigned int __formal);
	TAIWorldStateProperty* GetWSProp(unsigned int iProp);
	TAIWorldStateProperty* DereferenceWSProp(EAIWorldStatePropKey eKey);
	unsigned int GetNumWSProps() const;
	bool HasWSProp(EAIWorldStatePropKey eKey, unsigned int __formal);
	void CopyWorldState(TAIWorldState& worldState);
	unsigned int GetNumWorldStateDifferences(const TAIWorldState& worldStateB);
	unsigned int GetNumUnsatisfiedWorldStateProps(const TAIWorldState& worldStateB);
	TBitField<128>* GetWSPropSetFlags() { return &m_maskPropsSet; }
protected:
	void AddWSProp(TAIWorldStateProperty& prop);
	TArray<TAIWorldStateProperty> m_WSProps; /* +0x004 */
	TBitField<128> m_maskPropsSet; /* +0x024 */
public:
	virtual void RenderDebug();
	virtual void DebugText(TString& text);
}; // sizeof 0x34

const char* const GetAIWorldStatePropertyName(EAIWorldStatePropKey eKey);

#endif
