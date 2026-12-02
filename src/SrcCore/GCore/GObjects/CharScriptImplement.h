#ifndef CHARSCRIPTIMPLEMENT_H
#define CHARSCRIPTIMPLEMENT_H

#include "../../GScriptCore/Scripting.h"

struct ICharacter;
struct TIDString;
struct TRegisterCapsule;
struct TCapsuleRef {
	TCapsuleRef(ICharacter* pCharacter, const TIDString& name); // charscriptimplement.cpp:47
	TCapsuleRef(ICharacter* pCharacter, const TCapsuleRef& copy); // charscriptimplement.cpp:54
	TCapsuleRef(TRegisterCapsule* pCapsule); // charscriptimplement.cpp:61
	TRegisterCapsule* GetCapsule(); // charscriptimplement.h:85
	int GetCapsuleIndex() const; // charscriptimplement.h:87
private:
	TRegisterCapsule* Find(ICharacter* pCharacter, const TIDString& name); // charscriptimplement.cpp:67
	int m_index; /* +0x000 */
	TRegisterCapsule* m_pCapsule; /* +0x004 */
}; // sizeof 0x8















































































































enum TCBoneGroup
{
	CBG_DUMMY = 0,
	CBG_UPPERBODY = 1,
	CBG_LOWERBODY = 2,
	CBG_LEFTARM = 3,
	CBG_RIGHTARM = 4,
	CBG_LEFTHAND = 5,
	CBG_RIGHTHAND = 6,
	CBG_FULLBODY = 7,
	CBG_FULLBODY_FACE = 8,
	CBG_UPPERBODY_FACE = 9,
	CBG_EYEBALLS = 10,
	CBG_EYEBROWS = 11,
	CBG_EYES = 12,
	CBG_MOUTH = 13,
	CBG_HEAD = 14,
	CBG_EYEBALLS_BLENDSHAPES = 15,
	CBG_EYEBROWS_BLENDSHAPES = 16,
	CBG_EYES_BLENDSHAPES = 17,
	CBG_MOUTH_BLENDSHAPES = 18,
	CBG_BOTHARMS = 19,
	CBG_ENTIREBODY = 20,
	CBG_UPPERBODY_REACTIONS = 21,
	CBG_AUX1 = 22,
	CBG_AUX2 = 23,
	CBG_AUX3 = 24,
	CBG_AUX4 = 25,
	CBG_AUX5 = 26,
	CBG_AUX6 = 27,
	CBG_AUX7 = 28,
	CBG_AUX8 = 29,
	CBG_AUX9 = 30,
	CBG_AUX10 = 31,
	CBG_PSD_DRIVERS = 32,
	CBG_MAX = 33
};

struct TRule_LayerRuleData
{
	TRule_LayerRuleData();
	TRule_LayerRuleData(const char* pAnimName, const TCBoneGroup& bones, float speed, int startFrame, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory) // STUB: SHH 0x105b2010 // Open. The PDB inline constructor is reconstructed. The unfinished LayerRule caller prevents VC8 from emitting its retail copy.
	{
		m_pAnimName = pAnimName;
		m_bones = bones;
		m_speed = speed;
		m_startFrame = startFrame;
		m_requiredCategory = requiredCategory;
		m_preventCategory = preventCategory;
	}

	const char* m_pAnimName;
	TBitField<96> m_requiredCategory;
	TBitField<96> m_preventCategory;
	TCBoneGroup m_bones;
	bool m_bStatus;
	float m_speed;
	int m_startFrame;
};

struct TRule_LayerRule
{
	TRule_LayerRule();
	TRule_LayerRule(int id)
	{
		m_bStatus = false;
		m_id = id;
		m_animSlot = -1;
	}

	int m_id;
	bool m_bStatus;
	int m_animSlot;
	TArray<TRule_LayerRuleData> m_dData;
};

#endif
