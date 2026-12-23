#ifndef AIMOVEMENT_H
#define AIMOVEMENT_H
#include "VariableOperationNames.h"
#include "AIDebug.h"
#include "AITools.h"
#include "StdDynArray.h"

enum EAIMovementState
{
	MOVESTATE_Unset = 0,
	MOVESTATE_Set = 1,
	MOVESTATE_Done = 2,
};

struct TNM_PathNode;
struct TNMEdge;
struct TAIMovementControllerBase;
struct TString;

struct TAIMovement : public TAIObjectBase
{
	TAIMovement();
	virtual ~TAIMovement();
	bool Initialize(TAI* pAI);
	void Terminate();
	void Load();
	void Save();
	void ClearMovement();
	bool IsAtDest(const TVector& vDest, float fUnitsThreshold);
	void UpdateMovementStatus();
	void CalculateMovement();
	void CalculateDirectionAverage(TVector& vDir);
	virtual void RenderDebug(TAI* pAI) const;
	virtual void DebugText(TArray<TString>& text, TAI* pAI) const;
	const TVector& GetActualFaceDir() { return m_vFaceDir; }
	const TVector& GetMovementDest() { return m_vDest; }
	void SetMovementDest(const TVector& vDest, bool bAllowSplines);
	const TBezierCurve& GetMovementSpline() { return m_movementSpline; }
	bool IsUnset() const { return m_eState == MOVESTATE_Unset; }
	bool IsSet() const { return m_eState == MOVESTATE_Set; }
	bool IsDone() const { return m_eState == MOVESTATE_Done; }
	bool IsInvalidated() const { return m_bInvalidateMovement; }
	bool IsUsingSpline() { return m_bUsingSpline; }
	bool IsOverriden() const { return m_bIsOverriden; }
	bool IsBypassed() const { return m_bIsDestBypassed; }
	void InvalidateMovement();
	virtual void NotifyDatabaseRefreshed();
	bool IsMoving();
	TAIMovementControllerBase* GetMovementController(EAIMovementController eController);

protected:
	void SetupControllers();
	void SetMovementDone();
	bool ConductMovement();
	bool ConductFacing();
	bool FacePos(const TVector& vTargetPos);
	bool FaceDir(const TVector& vDir);
	bool FaceObject(unsigned int hObj);
	bool FaceHintFacing(unsigned int hHint);
	bool GetObjectPosition(unsigned int hObject, TVector& vPos);
	void HandleSpecialInteraction();
	void CalculateStickInput_Standard();
	void CalculateStickInput_Spline();
	void UpdateConstants();
	void GenerateSpline();
	TNMFaceLocater GetSharedFace(TNM_PathNode* pNode1, TNM_PathNode* pNode2);
	static bool FaceUtils_IntersectFaceEdges(const TVector& vStart, const TVector& vEnd, TNMFaceLocater face, TNMEdge* pEdge, TVector& vIntersect);
	void DeleteMovementControllers();

	TAI* m_pAI; /* +0x004 */
	EAIMovementState m_eState; /* +0x008 */
	TVector m_vDest; /* +0x010 */
	TBezierCurve m_movementSpline; /* +0x020 */
	TVector m_vFaceDir; /* +0x060 */
	bool m_bTrackNodePassing; /* +0x070 */
	float m_fPrevDelta; /* +0x074 */
	TVector m_aDirectionCache[4]; /* +0x080 */
	bool m_bIsOverriden; /* +0x0C0 */
	bool m_bIsDestBypassed; /* +0x0C1 */
	bool m_bInvalidateMovement; /* +0x0C2 */
	bool m_bUsingSpline; /* +0x0C3 */
	float m_fSpline_DotCompareForTBoost; /* +0x0C4 */
	float m_fSpline_TBoostBySampleFactor; /* +0x0C8 */
	float m_fSpline_SampleSizeInchesPerFoot; /* +0x0CC */
	float m_fSpline_TanOffsetPerFootPerSecond; /* +0x0D0 */
	float m_fSpline_EndTangentLengthFraction; /* +0x0D4 */
	float m_fSpline_StartTangentLengthFraction; /* +0x0D8 */
	float m_fSpline_MaxTangentDistance; /* +0x0DC */
	float m_fStuckTime; /* +0x0E0 */
	unsigned int m_nFramesAboveSplineMax; /* +0x0E4 */
	TArray<TAIMovementControllerBase*> m_dPostControllers; /* +0x0E8 */
	TArray<TAIMovementControllerBase*> m_dBypassControllers; /* +0x108 */
}; // sizeof 0x130

// The movement urgency names (defined in AIMovement.cpp; the PC build only).
extern const char* s_urgencyValues[];

#endif
