#ifndef AITOOLS_H
#define AITOOLS_H

#include "AIEnumValues.h"
#include "AIBrain.h"
#include "AIStateBase.h"
#include "AIEnumStrings.h"
#include "../GScriptCore/ScriptCharacter.h"

struct TIDString;
struct TAI;
struct ICharacter;
struct IObject;
struct TMatrix4;
struct IAIHint;
struct TAIHintValidatorStruct;
struct TAIBrain;

struct TAITools
{
	static unsigned int GetStringHash(const char* pString); // aitools.cpp:64
	static EAIAggressionLevel GetAggressionIndex(const TIDString& aggrName); // aitools.cpp:2141
	static EAISenseType SenseTypeToEnum(const char* string); // aitools.cpp:369
	static const char* SenseTypeFromEnum(EAISenseType eSenseType); // aitools.cpp:386
	static EAIStimulusType StimulusNameToEnum(const char* string); // aitools.cpp:404
	static const char* StimulusNameFromEnum(EAIStimulusType eStimType); // aitools.cpp:417
	static EAIActionType ActionNameToEnum(const char* string); // aitools.cpp:139
	static const char* ActionNameFromEnum(EAIActionType eAction); // aitools.cpp:156
	static EAIGoalType GoalTypeNameToEnum(const char* string); // aitools.cpp:170
	static const char* GoalTypeNameFromEnum(EAIGoalType eGoal); // aitools.cpp:187
	static EAIAwareness AwarenessNameToEnum(const char* string); // aitools.cpp:202
	static const char* AwarenessNameFromEnum(EAIAwareness eAwareness); // aitools.cpp:219
	static EAISensorType SensorTypeNameToEnum(const char* string); // aitools.cpp:234
	static const char* SensorTypeNameFromEnum(EAISensorType eSensor); // aitools.cpp:252
	static EAIStance StanceNameToEnum(const char* string); // aitools.cpp:499
	static const char* StanceNameFromEnum(EAIStance eStance); // aitools.cpp:516
	static EAICharClass CharClassNameToEnum(const char* characterClassName); // aitools.cpp:531
	static const char* CharClassNameFromEnum(EAICharClass eCharClass); // aitools.cpp:548
	static EAINavStatus NavStatusNameToEnum(const char* string); // aitools.cpp:435
	static const char* NavStatusNameFromEnum(EAINavStatus eNavStatus); // aitools.cpp:452
	static EAINavMode NavModeNameToEnum(const char* string); // aitools.cpp:467
	static const char* NavModeNameFromEnum(EAINavMode eNavMode); // aitools.cpp:484
	static EAIHintType HintTypeNameToEnum(const char* string); // aitools.cpp:332
	static const char* HintTypeNameFromEnum(EAIHintType eHintType); // aitools.cpp:351
	static EAIStateStatus StateStatusNameToEnum(const char* string); // aitools.cpp:267
	static const char* StateStatusNameFromEnum(EAIStateStatus eStateStatus); // aitools.cpp:285
	static EAIState StateNameToEnum(const char* string); // aitools.cpp:300
	static const char* StateNameFromEnum(EAIState eState); // aitools.cpp:318
	static EAIActivityType ActivityNameToEnum(const char* string); // aitools.cpp:565
	static const char* ActivityNameFromEnum(EAIActivityType eActivity); // aitools.cpp:582
	static EAICoverFlag CoverFlagNameToEnum(const char* string); // aitools.cpp:597
	static const char* CoverFlagNameFromEnum(EAICoverFlag eCoverFlag); // aitools.cpp:612
	static EAIPathType PathTypeNameToEnum(const char* string); // aitools.cpp:624
	static const char* PathTypeNameFromEnum(EAIPathType ePathType); // aitools.cpp:637
	static EAIAttackQuadrant QuadrantNameToEnum(const char* string); // aitools.cpp:650
	static const char* QuadrantTypeFromEnum(EAIAttackQuadrant eQuadrant); // aitools.cpp:663
	static EAIMovementController MovementControllerNameToEnum(const char* string); // aitools.cpp:676
	static const char* MovementControllerNameFromEnum(EAIMovementController eController); // aitools.cpp:689
	static float GetElapsedTime(); // aitools.cpp:107
	static float GetLastDelta(); // aitools.cpp:122
	static int GetAIObjectID(TAI* pAI); // aitools.cpp:1212
	static const char* GetObjectName(unsigned int hObject); // aitools.cpp:1099
	static ICharacter* GetCharacterObject(unsigned int hObject); // aitools.cpp:1053
	static IObject* GetObject(unsigned int hObject); // aitools.cpp:1076
	static bool ObjectIsDead(unsigned int hObject); // aitools.cpp:712
	static bool CharacterIsDead(const ICharacter* pCharacter); // aitools.cpp:744
	static TAI* GetCharacterAI(unsigned int hObject); // aitools.cpp:759
	static bool GetObjectPosition(unsigned int hObject, TVector& vPosition); // aitools.cpp:1123
	static bool GetObjectChestPosition(unsigned int hObject, TVector& vPosition); // aitools.cpp:1141
	static bool GetObjectEyePosition(unsigned int hObject, TVector& vPosition); // aitools.cpp:1158
	static bool GetObjectRotation(unsigned int hObject, TMatrix4& mRotation); // aitools.cpp:1184
	static bool GetObjectExtents(unsigned int hObject, TArray<TVector>& dExtents, const TVector& vFromPos); // aitools.cpp:1725
	static unsigned int GetRayCastCounter() { return m_nRayCastCount; } // aitools.h:130
	static void SetRayCastCounter(int);
	static void IncrementRayCastCounter() { ++m_nRayCastCount; } // aitools.h:132
	static bool DistanceWithinThreshold(TAI* pAI, const TVector& vA, const TVector& vB, float fThreshold); // aitools.cpp:1510
	static TVector GetDistanceDelta(TAI* pAI, const TVector& vA, const TVector& vB); // aitools.cpp:1531
	static void FindHints(TAI* pAI, EAIHintType eHintType, TArray<IInstancePtr<IAIHint> >& dHints, TAIHintValidatorStruct* pValidator, float fMaxDist); // aitools.cpp:1365
	static bool CanMySquadSeeTarget(TAI* pAI, EAITargetType eType); // aitools.cpp:1835
	static ICharacter* GetClosestSquadMember(TAI* pAI, const TVector& direction, float angle, float range); // aitools.cpp:1850
	static bool CanMoveTo(TAI* pAI, const TVector& vLocation); // aitools.cpp:1971
	static bool CanMoveTo(TAI* pAI, const TVector& vLocation, float fBloat);
	static bool CanMoveToHint(TAI* pAI, IAIHint* pHint, float fRadius); // aitools.cpp:1926 (PC adds the radius)
	static bool CanMoveToTarget(TAI* pAI); // aitools.cpp:1997
	static bool CanAttackMelee(TAI* pAI); // aitools.cpp:2031
	static bool AllowCover(TAI* pAI); // aitools.cpp:2017
	static bool DestinationTooRisky(TAI* pAI, const TVector& vToPos); // aitools.cpp:2043
	static bool TargetVisibleFrom(TAI* pAI, const TVector* pvFromPos, const TVector* pvTargetPos, const TVector* pvContactPos, unsigned int hOverrideTarget); // aitools.cpp:2076
	static EAIAttackQuadrant GetNearestQuadrant(unsigned int source, unsigned int target); // aitools.cpp:810
	static EAIAttackQuadrant GetNearestQuadrant(const TVector& facing, unsigned int target); // aitools.cpp:882
	static EAIAttackQuadrant GetOccupiedQuadrant(unsigned int source, unsigned int target); // aitools.cpp:950
	static TVector GetQuadrantFacing(unsigned int target, EAIAttackQuadrant quadrant); // aitools.cpp:968
	static int GetNumActions(); // aitools.cpp:1461
	static int GetNumSensors(); // aitools.cpp:1466
	static int GetNumGoals(); // aitools.cpp:1471
	static int GetNumCharacterClasses(); // aitools.cpp:1476
	static int GetNumStates(); // aitools.cpp:1481
	static int GetNumActivities(); // aitools.cpp:1486
	static int GetNumWorldStateProps(); // aitools.cpp:1491
	static bool ShouldAttack(TAI* pAI, unsigned int hObject, bool bCheckCinematic); // aitools.cpp:1245
	static bool ClaimHint(unsigned int hHint, TAI* pAI); // aitools.cpp:1563
	static void ScriptSendActionMsg(TAI* pAI, EAIActionType eActionType, EAIScriptEvent eEvent, float fTimeInAction, float fElapsedFrame, TAIBrain& brain, bool bInterrupted); // aitools.cpp:1578
	static void HandleAIInCombat(TAI* pAI); // aitools.cpp:1583
	static void HandleDeadAI(TAI* pAI, bool bCharacterDeleted); // aitools.cpp:1594
	static bool CheckGuardLogic(TAI* pAI); // aitools.cpp:1665
	static bool CheckBlowbackLogic(TAI* pAI); // aitools.cpp:1680
	static TVector ClosestPointOnLineToPosition(const TVector& vStart, const TVector& vEnd, const TVector& vPos); // aitools.cpp:1695
	static void OfferDialog(TAI* pAI, char* dialogType); // aitools.cpp:1917
	static ICharacter* FastCharacterCast(unsigned int hObject); // aitools.cpp:778
	static ICharacter* FastCharacterCast(IObject* pObject); // aitools.cpp:784
	static void ApplyVerticalDisregardToPoint(TAI* pAI, TVector& vPos); // aitools.cpp:795
protected:
	static unsigned int m_nRayCastCount;
	static unsigned int m_nNumWorldStateProps;
}; // sizeof 0x1

struct TPlane;

struct TBezierCurve
{
	TBezierCurve() {}
	TBezierCurve(const TVector& vStart, const TVector& vEnd, const TVector& vTan1, const TVector& vTan2) { Initialize(vStart, vEnd, vTan1, vTan2); } // aitools.h:219
	void Initialize(const TVector& vStart, const TVector& vEnd, const TVector& vTan1, const TVector& vTan2); // aitools.cpp:2169
	void GetPointAtT(float t, TVector& vPoint) const; // aitools.cpp:2187
	float GetClosestT(const TVector& vP, float* pfDistSq, const TPlane* pProjectionPlane, float fStartAtT, unsigned int nSamples) const; // aitools.cpp:2219
	const TVector& GetStartPoint() const { return m_aEndPoints[0]; }
	const TVector& GetEndPoint() const { return m_aEndPoints[1]; }
	const TVector& GetFirstTangentPoint() const { return m_aTanPoints[0]; }
	const TVector& GetSecondTangentPoint() const { return m_aTanPoints[1]; }
protected:
	TVector m_aEndPoints[2]; /* +0x000 */ // check alignment
	TVector m_aTanPoints[2]; /* +0x020 */ // check alignment
}; // sizeof 0x40

#endif
