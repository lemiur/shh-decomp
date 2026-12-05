#ifndef AISTIMULUSMGR_H
#define AISTIMULUSMGR_H

#include "AIEnumValues.h"
#include "AIDebug.h"
#include "StdDynArray.h"
#include "StdMathVector.h"
#include "StdPool.h"

struct TAI;
struct TString;
struct TAIDB_StimulusRecord;

enum EAIDamageType
{
	DAMAGETYPE_INVALID = -1,
	DAMAGETYPE_Bullet = 0,
	DAMAGETYPE_Character = 1,
}; // sizeof 0x4

enum EAIDangerType
{
	DANGERTYPE_INVALID = -1,
	DANGERTYPE_Bullet = 0,
	DANGERTYPE_TargetWeaponDrawn = 1,
	DANGERTYPE_EnemyCharacter = 2,
	DANGERTYPE_MAX_CORE = 3,
}; // sizeof 0x4

struct TAIStimulusRecordCreateStruct
{
	TAIStimulusRecordCreateStruct(EAIStimulusType eType, const TVector& vPos, unsigned int hSource) // FUNCTION: SHH 0x1021c370
		: m_vStimulusPos(vPos), m_eStimulusType(eType), m_hStimulusSource(hSource),
		  m_hStimulusTarget(0), m_fAlarmScalar(1.0f), m_fRadiusScalar(1.0f), m_fDurationScalar(1.0f),
		  m_dwDynamicPosFlags(0), m_dwDetectionFlags(0), m_vOffset(0.0f, 0.0f, 0.0f),
		  m_eDamageType(DAMAGETYPE_INVALID), m_fDamageAmount(0.0f),
		  m_vDamageDir(0.0f, 0.0f, 0.0f), m_eDangerType(DANGERTYPE_INVALID)
	{
	}
	TAIStimulusRecordCreateStruct() {}
	virtual void Save();
	virtual void Load();
	TVector m_vStimulusPos; /* +0x010 */
	TVector m_vStimulusPos2; /* +0x020 */
	EAIStimulusType m_eStimulusType; /* +0x030 */
	unsigned int m_hStimulusSource; /* +0x034 */
	unsigned int m_hStimulusTarget; /* +0x038 */
	float m_fAlarmScalar; /* +0x03C */
	float m_fRadiusScalar; /* +0x040 */
	float m_fDurationScalar; /* +0x044 */
	unsigned int m_dwDynamicPosFlags; /* +0x048 */
	unsigned int m_dwDetectionFlags; /* +0x04C */
	TVector m_vOffset; /* +0x050 */
	EAIDamageType m_eDamageType; /* +0x060 */
	float m_fDamageAmount; /* +0x064 */
	TVector m_vDamageDir; /* +0x070 */
	EAIDangerType m_eDangerType; /* +0x080 */
}; // sizeof 0x90

struct TAIStimulusRecord : public TAIObjectBase
{
	TAIStimulusRecord();
	virtual ~TAIStimulusRecord();
	enum EAIDynamicPosFlag
	{
		DYNAMICPOS_Clear = 0,
		DYNAMICPOS_TrackSource = 1,
		DYNAMICPOS_TrackTarget = 2,
		DYNAMICPOS_HasOffset = 4,
	}; // sizeof 0x4
	enum EAIDetectionFlags
	{
		DETECTIONFLAG_None = 0,
		DETECTIONFLAG_LOS = 1,
	}; // sizeof 0x4
	TVector m_vStimulusPos; /* +0x010 */
	TVector m_vStimulusDir; /* +0x020 */
	TVector m_vStimulusPos2; /* +0x030 */
	TVector m_vDynamicSourceOffset; /* +0x040 */
	TVector m_vDamageDir; /* +0x050 */
	unsigned int m_dwDynamicPosFlags; /* +0x060 */
	unsigned int m_dwDetectionFlags; /* +0x064 */
	TAIStimulusRecord* m_pStimulusRecordNext; /* +0x068 */
	EAIStimulusType m_eStimulusType; /* +0x06C */
	unsigned int m_stimulusID; /* +0x070 */
	TAIDB_StimulusRecord* m_pAIDB_Stimulus; /* +0x074 */
	unsigned int m_hStimulusSource; /* +0x078 */
	unsigned int m_hStimulusTarget; /* +0x07C */
	unsigned int m_nStimulusAlarmLevel; /* +0x080 */
	float m_fDistance; /* +0x084 */
	float m_fTimeStamp; /* +0x088 */
	float m_fExpirationTime; /* +0x08C */
	TArray<unsigned int> m_dCurResponders; /* +0x090 */
	EAIDamageType m_eDamageType; /* +0x0B0 */
	float m_fDamageAmount; /* +0x0B4 */
	bool IsAIResponding(unsigned int hObject) const;
	void ClearResponder(unsigned int hObject);
	void Save();
	void Load();
}; // sizeof 0xC0

struct TAIStimulusMgr : public TAIObjectBase
{
protected:
	TAIStimulusMgr();
	virtual ~TAIStimulusMgr();
	void InitStimulusMgr();
	void TermStimulusMgr();
	void ClearStimuli();

public:
	virtual void Save();
	virtual void Load();
	void AddSensingObject(TAI* pSensing);
	void RemoveSensingObject(TAI* pSensing);
	unsigned int RegisterStimulus(const TAIStimulusRecordCreateStruct& desc);
	void InsertStimulusRecord(TAIStimulusRecord* pStimulusRecord);
	void RemoveStimulus(unsigned int stimulusID);
	unsigned int GetNextStimulusID();
	bool StimulusExists(unsigned int stimulusID);
	unsigned int GetStimulusRecordCount() const;
	TAIStimulusRecord* GetStimulusRecord(unsigned int stimulusID);
	TAIStimulusRecord* GetStimulusRecord(EAIStimulusType eStimType, unsigned int hStimulusTarget);
	unsigned int GetNumResponders(unsigned int stimulusID);
	void ClearResponder(unsigned int stimulusID, unsigned int hResponder);
	void IgnoreStimulusByTarget(unsigned int hAI, EAIStimulusType eStimType, unsigned int hStimulusTarget);
	unsigned int GetNextStimulusResponseIndex() { return m_iNextStimulationResponseIndex++; }
	void Update();
	TAIStimulusRecord* AllocateStimulusRecord();
	void DebugText(TString& text, TAI* pAI) const;
	virtual void RenderDebug(TAI* pAI) const;

protected:
	void UpdateSensingList();
	bool CanSense(TAI* pSensing, TAIStimulusRecord* pRecord);
	virtual void NotifyDatabaseRefreshed();

private:
	TAIStimulusRecord* m_pStimuliListHead; /* +0x004 */
	unsigned int m_nCycle; /* +0x008 */
	unsigned int m_nNextStimulusID; /* +0x00C */
	unsigned int m_iNextStimulationResponseIndex; /* +0x010 */
	bool m_bRenderStimulus; /* +0x014 */
	unsigned int m_nNumStimuli; /* +0x018 */
	bool m_bStimulusCriticalSection; /* +0x01C */
	TArray<TAI*> m_dSensing; /* +0x020 */
	TSimplePool<TAIStimulusRecord> m_dStimulusPool; /* +0x040 */
	friend struct TAIMgr;
}; // sizeof 0x60

struct IObject;

struct TEventParams_HearNoise {
	IObject* m_noiseMaker; /* +0x000 */
	TVector m_location; /* +0x010 */
	float m_volume; /* +0x020 */
	EAIStimulusType m_eStimType; /* +0x024 */
}; // sizeof 0x30
#endif
