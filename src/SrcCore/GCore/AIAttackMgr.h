#ifndef AIATTACKMGR_H
#define AIATTACKMGR_H
#include "VariableOperationNames.h"
#include "StdMap.h"

struct ICharacter;
struct TAI;
struct TAITrans;
struct TAttackInfo;
struct TIDString;
struct TString;
namespace scripting { struct TSequence; }

struct TAIAttackMgr
{
	TAIAttackMgr();
	~TAIAttackMgr();
	bool Initialize(TAI* pAI);
	void Update();
	void FailBlock();
	bool ShouldFailNextBlock();
	bool IsBlocking();
	bool AllowedToBlockOrAttack();
	bool CanSelectBlock();
	bool ChoosingCounter();
	bool HasPlannedAttack();
	const scripting::TSequence* GetSelectedAttack() { return m_pSelectedAttack; } // aiattackmgr.h:66
	const scripting::TSequence* GetPlannedAttack() { return m_pPlannedAttack; } // aiattackmgr.h:67
	const scripting::TSequence* GetCurrentAttack() { return m_pCurrentAttack; }
	float GetAttackRangeMin() { return m_fPendingAttackRangeMin; } // aiattackmgr.h:69
	float GetAttackRangeMax() { return m_fPendingAttackRangeMax; } // aiattackmgr.h:70
	bool IsDoingHelplessAttack() { return m_bDoingHelplessAttack; } // aiattackmgr.h:71
	bool IsFullyCommitted();
	bool IsEnemySequence(unsigned int seq);
	bool IsEnemySequence(unsigned int seq, unsigned int seq2);
	bool IsEnemySequence(unsigned int seq, unsigned int seq2, unsigned int seq3);
	bool IsMySequence(unsigned int seq);
	bool IsMySequence(unsigned int seq, unsigned int seq2);
	bool IsMySequence(unsigned int seq, unsigned int seq2, unsigned int seq3);
	scripting::TSequence* GetAttackSequence(short index, short& outIndex);
	bool TestConfidence(TIDString, short, short);
	void ClearBlock();
	void ResetAutoBlockVars();
	void ClearAttack();

protected:
	bool AttackAllowed();
	void CancelPlannedAttack();
	bool EnemyIsHelpless();
	void ChooseBlockOrAttack();
	void AcceptTrans(int iTrans);
	void InformTransAccepted(const TAITrans& trans);
	void UpdateCurrentAttack(float fElapsed);
	bool UpdateAttack(float fElapsed);
	bool UpdateBlock(float fElapsed);
	bool UpdateBranch(float fElapsed);
	void UpdateBranchSequence(float fElapsed);
	void UpdateCounterStatus(float fElapsed);
	bool PrepareWeapon(const TString& weaponName);
	bool SelectBlock();
	void ClearCounterStatus();
	void SelectAttack();
	bool IsAttackValid(scripting::TSequence* pSequence);
	float GetBiasAdjustments(scripting::TSequence* pAttack);
	ICharacter* GetCurrentEnemy();
	ICharacter* GetPreviousEnemy();
	bool IsEnemyInRange(float fRange);
	void SetStalkAndGetAttackRange();
	const TArray<TAITrans>& GetTransList();
	bool GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info);
	bool ValidateTrans(const TAITrans& trans);
	bool IsRangeOK(const TAITrans& trans, const TAttackInfo& attackInfo);
	bool IsEnemyDown();
	bool DoGrabs(bool bLog);

	TAI* m_pAI;
	ICharacter* m_pCharacter;
	scripting::TSequence* m_pPlannedAttack;
	scripting::TSequence* m_pBranchSequence;
	scripting::TSequence* m_pLastEnemySequence;
	scripting::TSequence* m_pCounterSequence;
	scripting::TSequence* m_pSelectedAttack;
	scripting::TSequence* m_pCurrentAttack;
	bool m_bDoingHelplessAttack;
	bool m_bFailBlock;
	bool m_bAttackIsInRange;
	int m_lastEnemyAttackSpeed;
	int m_lastEnemyAttackFlags;
	bool m_bPlanningCounter;
	bool m_bCurrentlyCountering;
	bool m_bSetBranchSequence;
	unsigned int m_hCounterCharacter;
	float m_fPendingAttackRangeMin;
	float m_fPendingAttackRangeMax;
	float m_fThrowWaitTime;
	float m_fBlockChargeTime;
	float m_fBlockChargedTime;
	bool m_bCanAttackHelpless;
	bool m_bPlanningBlock;
	bool m_bEnemyWasAttacking;
	TMap<short, float> m_dMoveDelayMap;

	struct TDecisionGroup
	{
		TDecisionGroup() : m_nItems(0) {}
		~TDecisionGroup();
		void AddGroupItem(const TAITrans* pTrans, float bias);
		scripting::TSequence* Select(float enemyRange, bool bRetreatMovesEqualRank);

		TArray<const TAITrans*> m_dpTrans;
		TArray<float> m_dBias;
		int m_nItems;
		static TArray<int> s_dApproach;
		static TArray<int> s_dRetreat;
	};
};

#endif
