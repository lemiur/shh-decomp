#ifndef SHV_AIMOVEMENTCONTROLLERFORMATIONBASE_H
#define SHV_AIMOVEMENTCONTROLLERFORMATIONBASE_H
#include "SHV_CharClassNames.h"
#include "../../SrcCore/GCore/AIMovementControllerBase.h"
#include "StdMathMatrix.h"

struct TAISquad;

struct TAIMovementControllerFormationBase : public TAIMovementControllerBase
{
	typedef TAIMovementControllerBase Parent;

	enum ESectorPosition
	{
		Corner_TopLeft = 0,
		Corner_TopRight = 1,
		Corner_BottomLeft = 2,
		Corner_BottomRight = 3,
		Center = 4,
		Center_Top = 5,
		Center_Bottom = 6,
	};





































	struct TFormationSector
	{
		unsigned int m_hOccupant;
		TVector m_vOccupantSelPos;
		TVector m_vCenter;
		float m_fSectorWidth;
		float m_fSectorLength;
		unsigned int m_flags;



		TFormationSector() { m_hOccupant = 0; m_flags = 3; }
		bool IsSet(unsigned int flag) { return (m_flags & flag) > 0; }
	};

	TAIMovementControllerFormationBase();
	virtual ~TAIMovementControllerFormationBase();
	virtual bool Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement);
	virtual unsigned int Evaluate(bool bControllersBypassed);
	virtual void NotifyDatabaseRefreshed();
	virtual void NotifyBypassed();
	virtual void DefineFormation() = 0;









	bool IsActive() { return m_bIsActive; }


	unsigned int GetFormationLeader() const { return m_hFormationLeader; }
	bool GetOccupiedSector(unsigned int hAI, short& iSector) const;
	bool GetOccupiedSector(TAI* pAI, short& iSector) const;




	bool IsPausingForStragglers() const { return m_bIsActive && m_bPausingForStragglers; }
	bool IsStraggler(unsigned int hAI) const;




	const TArray<unsigned int>& GetParticipants() { return m_dCharactersInFormation; }
	TArray<TFormationSector>& GetConfiguration() { return m_dFormationSectors; }
	virtual void RenderDebug(TAI* pAI) const;
	virtual void DebugText(TArray<TString>& text, TAI* pAI) const;

	const TIDString& GetConditionScript() const { return m_conditionScript; }
	const TIDString& GetConditionScriptArg() const { return m_conditionScriptArg; }
	static bool IsInFormation(TAI* pAI, EAIMovementController eController);
	static TAIMovementControllerFormationBase* GetActiveControllerForSquad(EAIMovementController eController, TAISquad* pSquad, TAI* pIgnoreAI);

protected:
	void Reset();
	void ResetConfiguration();
	unsigned int EvaluateAsFollower(TAISquad* pSquad, TAIMovementControllerFormationBase* pController);
	unsigned int EvaluateAsLeader(TAISquad* pSquad);
	virtual bool VerifyBestLeader(TAI* pAI);
	virtual bool IsValidParticipant(TAI* pAI, const TVector& vLeaderDest);
	TVector GetSectorWorldPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const;
	TVector GetSectorLocalPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const;
	TVector FormationLocalToWorld(unsigned int hRelativeTo, const TVector& vLocal) const;
	bool SectorIsBehindMember(unsigned int hLeader, short iSectorIndex, TAI* pAI);

























	const TMatrix4& GetFormationAlignmentMatrix(unsigned int hRelativeTo) const { return m_formationMtx; }
	virtual void UpdateFormationMatrix(unsigned int hRelativeTo, bool bInterp);
	static int FormationSectorSort_DotToAlignment(const unsigned short* pSectorIdx1, const unsigned short* pSectorIdx2);
	static int ParticipantSort_DotToAlignment(TAI* const* ppParticipant1, TAI* const* ppParticipant2);
	static int ParticipantSort_NearestToPoint(TAI* const* ppParticipant1, TAI* const* ppParticipant2);

	TArray<TFormationSector> m_dFormationSectors;
	TArray<unsigned short> m_dSortedSectorIndices;
	bool m_bIsActive;
	unsigned int m_hFormationLeader;
	TArray<unsigned int> m_dCharactersInFormation;
	TArray<unsigned int> m_dStragglers;
	bool m_bPausingForStragglers;
	float m_fPausingForStragglersTime;
	TMatrix4 m_formationMtx;
	bool m_bWaitForStragglers;
	TIDString m_conditionScript;
	TIDString m_conditionScriptArg;

	struct TSortRef_DotToAlignment
	{
		TAIMovementControllerFormationBase* pFormationInstance;
	};

	struct TSortRef_NearestToPoint
	{
		TVector vPointWorld;
		TVector vShiftDelta;
		TAIMovementControllerFormationBase* pFormationInstance;
	};

	static TSortRef_DotToAlignment s_sortRef_DotToAlignment;
	static TSortRef_NearestToPoint s_sortRef_NearestToPoint;
};

#endif
