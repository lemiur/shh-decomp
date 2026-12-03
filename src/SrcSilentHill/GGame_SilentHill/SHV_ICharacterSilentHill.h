#ifndef SHV_ICHARACTERSILENTHILL_H
#define SHV_ICHARACTERSILENTHILL_H

#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GHavokPhysics/HavokIKFoot.h"
#include "../../SrcCore/GHavokPhysics/HavokIKTwoJoint.h"
#include "SHV_TLookAtTargetTracker.h"
#include "SHV_AISilentHill.h"
#include "SHV_AIAttributesSHV.h"

struct ICharacterSilentHill;
struct IDialogueTree;
struct THeldItemIK;
struct TFootIK;
struct TSwarmAttachmentManager;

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

struct ICharacterSilentHill : public ICharacter
{
	INSTANCE_DECLARE(ICharacterSilentHill, ICharacter, false)
	virtual void DefineControllers();
	ICharacterSilentHill();
	virtual ~ICharacterSilentHill();
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void UnGhost();
	virtual void Script_Setup();
	virtual void InitPhysics();
	virtual void Tick(const TGTickParams& params);
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	virtual void Render_Debug(const TDebugDrawOptions& options);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin);
	virtual void ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t);
	virtual bool CanPlayAmbientDialogue();
	virtual TVector GetAimAtPosition();
	bool CalcIndirectTargetPos(IObject* relative, short bone1, short bone2);
	void SetIndirectTargetPos(const TVector& pos) { m_indirectTargetPos = pos; }
	virtual void InformEnteringSequence(const scripting::TSequence* pSequence, int tweenTicks, int skipTicks, int slot);
	virtual bool Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence);
	virtual unsigned int Reaction_QueryHitLocation(ICharacter* attacker, const TVector& defenderLocalHitPos, const TVector& defenderLocalHitVelocity, const TRegisterCapsule* pCapsule);
	int DetermineHitOrientation(const TVector& n);
	virtual void Respawn(TEventParams_Die& params);
	virtual bool DestroyDeadInstances();
	bool Movement_DropForCeilingCharacters(TVector& Movement);
	virtual void Event_CineStart(IStreamedCinematicManager* cine);
	virtual void Event_CineEnd();
	virtual void Event_IMSBegin(IInteractiveMesh* pInteractiveMesh);
	virtual void Event_IMSEnd();
	virtual void Event_KilledEnemy(ICharacter* pEnemy);
	virtual void Event_InitiateDeath(TEventParams_InitiateDeath& params);
	virtual void Teleport(const TMatrix4& matrix, bool affectRotation, bool affectCamera, bool bClearSequence, bool onGround, bool removeController, bool bNotifyAI);
	virtual TCharacterInventory* SpawnInventory();
	virtual IPickup* LoadInventoryItem(int EntityId, unsigned int state, bool bDrop, bool isWeapon);
	virtual bool LinkWeaponUpgrade(int sourceID, int upgradeID);
	virtual void Health_Change(float delta, bool overrideGodMode, IObject* pAttacker);
	virtual void Health_InitialSetup(float health, float Max);
	bool Dialogue_IsConversationEnabled() const { return m_bDialogue_ConversationEnabled; }
	IDialogueTree* Dialogue_GetLinkedTree() const { return m_pDialogue_LinkedTree.GetPtr(); }

	bool m_bTwoHandWeaponIKEnabled;
	TLookAtTargetTracker m_LookAtTracker;
	bool m_IsRagdollActive;
	bool m_RagdollStarted;
	short m_lastTweenTicks;
	short m_lastSkipTicks;
	TAISilentHill m_AI;
	TAIAttributesSHV m_AIAttributesSilentHill;
	TVector m_weaponTargetHeadFollow;
	TVector m_weaponTargetBodyFollow;
	TVector m_indirectTargetPos;
	float m_additionalHeadCountdown;
	float m_additionalHeadYawDeg;
	float m_additionalHeadPitchDeg;
	TVector m_rangedTranslationVec;
	float m_hitAngleFront;
	float m_hitAngleBack;
	bool m_bScriptStartWeaponArmed;
	THeldItemIK* m_pHeldItemIK;
	TFootIK* m_pFootIK;

	virtual void EnableFootIK(bool bEnable);
	TSwarmAttachmentManager* GetSwarmAttachmentManager();

protected:
	TSwarmAttachmentManager* m_pSwarmAttachmentManager;
	void UpdateAccuracy();
	void CalcWeaponTargetHomeIn(TVector& output, float minSpeed, float maxSpeed, float maxSpeedAtDist);
	virtual TCharacterBoneInfo* CreateBoneInfo() { return new TCharacterBoneInfoSilentHill; }

private:
	bool m_bDialogue_ConversationEnabled;
	IInstancePtr<IDialogueTree> m_pDialogue_LinkedTree;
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
