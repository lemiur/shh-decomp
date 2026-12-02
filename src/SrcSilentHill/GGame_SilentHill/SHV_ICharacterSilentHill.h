#ifndef SHV_ICHARACTERSILENTHILL_H
#define SHV_ICHARACTERSILENTHILL_H

#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GHavokPhysics/HavokIKFoot.h"
#include "../../SrcCore/GHavokPhysics/HavokIKTwoJoint.h"

struct ICharacterSilentHill;

struct TCharacterBoneInfoSilentHill : public TCharacterBoneInfo
{
	TCharacterBoneInfoSilentHill();
	virtual ~TCharacterBoneInfoSilentHill();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);

	TIDString m_leftShoulderJoint;
	TIDString m_leftElbowJoint;
	TIDString m_leftHandBone;
	TIDString m_leftArmIKBone;
	TIDString m_rightShoulderJoint;
	TIDString m_rightElbowJoint;
	TIDString m_rightHandBone;
	TIDString m_rightArmIKBone;
};

struct THeldItemIK : public HavokAnimationAPI::THavokIKTwoJoint
{
	ICharacterSilentHill* m_pCharacter;
	HavokAnimationAPI::TTwoJointIKData m_RightArmTwoJointIKData;
	bool m_LeftArmEnabled;
	bool m_RightArmEnabled;
	short m_idLeftArmIK;
	short m_idRightArmIK;

	THeldItemIK(void* skelInst, ICharacterSilentHill* pCharacter);
	void Init();
	virtual void Update(float Elapsed);
};

struct TFootIK : public HavokAnimationAPI::THavokIKFoot
{
	ICharacterSilentHill* m_pCharacter;

	TFootIK(void* skelInst, ICharacterSilentHill* pCharacter);
	void Init();
};

#endif
