#ifndef ICOVERHINT_H
#define ICOVERHINT_H

#include "IAIHint.h"

struct TBoundBox;
enum EAIWallType { WALLTYPE_INVALID = -1, WALLTYPE_High = 0, WALLTYPE_Low = 1 };
struct TAICoverWallInfo { EAIWallType eWallType; bool bAtLeftEdge; bool bAtRightEdge; bool bAllowMoveRight; bool bAllowMoveLeft; };

struct ICoverHint : public IAIHint
{
	INSTANCE_DECLARE(ICoverHint, IAIHint, true) // FUNCTION: SHH 0x106c3fa0 // FUNCTION: SHH 0x106c3fd0 // FUNCTION: SHH 0x106c4000 // FUNCTION: SHH 0x106c4020 // The RTTI and editor-type methods await byte and vtable checks.
	ICoverHint();
	virtual ~ICoverHint();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void HandleArrival(TAI* pAI);
	virtual void HandleDeparture(TAI* pAI);
	virtual void HandleUseComplete(TAI* pAI);
	virtual bool IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness);
	virtual bool GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response);
	virtual bool GetAllowsStanding() { return (m_coverFlags & COVERFLAG_Standing) > 0; }
	virtual bool GetAllowAsFlank() { return m_bAllowAsFlank; }
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void RenderDebug();
	virtual void XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t);
	void GetRenderBox(TBoundBox& box);
	float GetFOV();
	void SetFOV(float fFOV);
	float GetWidth() { return m_fWidth; }

protected:
	void CalculateCoverFlags();
	void GetFavoredDirection(TAI* pAI, const THintUsageRequest* pRequest, const THintUsageResponse* pResponse, bool& bFavorLeft, bool& bFavorRight, bool& bFavorCenter);

	float m_fAfterUseAvoidForTime; /* +0x390 */
	float m_fSafetyRadius; /* +0x394 */
	float m_fFOV; /* +0x398 */
	unsigned int m_coverFlags; /* +0x39C */
	bool m_bAllowStanding; /* +0x3A0 */
	float m_fLastVisTestTime; /* +0x3A4 */
	unsigned int m_hLastVisTestCharacter; /* +0x3A8 */
	bool m_bLastVisTestResult; /* +0x3AC */
	float m_fWidth; /* +0x3B0 */
	bool m_bAllowAsFlank; /* +0x3B4 */
}; // sizeof 0x3C0 (X360: 0x3B0)

#endif
