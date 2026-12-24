#include "ICoverHint.h"
#include "InstanceManager.h"
#include "StdMathBound.h"
#include "AI.h"
#include "AIWorldState.h"
#include "AIEnumStrings.h"
#include "AIHintDefines.h"
#include "AIBrain.h"
#include "GObjects/TInstRenderData.h"
#include "GObjects/GO.h"
#include "ICharacter.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include <float.h>
#include "./PC/StdMathMatrix_pc.hpp"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "AITarget.h"
#include "StdTimer.h"
#include "VariableOperationNames.h"
















INSTANCE_IMPLEMENT(ICoverHint, IAIHint) // FUNCTION: SHH 0x106c15e0 // FUNCTION: SHH 0x106c15f0 // FUNCTION: SHH 0x106c1600 // FUNCTION: SHH 0x106c1610 // FUNCTION: SHH 0x106c1620 // Script registration and instance size await matching.



















// Starts as a cover point 45 units wide, behind which a character fires over the top. It is refused if the
// target is within 144 units or outside a field of view of 120 degrees. Characters run to it.
ICoverHint::ICoverHint() // FUNCTION: SHH 0x106c1660 // Default values and derived layout await byte verification.
	: m_fAfterUseAvoidForTime(0.0f), m_fSafetyRadius(144.0f), m_fFOV(120.0f),
	  m_coverFlags(COVERFLAG_Over), m_bAllowStanding(false), m_fLastVisTestTime(0.0f),
	  m_hLastVisTestCharacter(0), m_bLastVisTestResult(false), m_fWidth(45.0f), m_bAllowAsFlank(true)
{
	m_eHintType = HINTTYPE_CoverPoint;
	m_eUrgency = MOVEURGENCY_Run;
	m_fOffset = 12.0f;
	m_bObeyFacing = true;

	if (m_bAllowStanding)
		m_coverFlags |= COVERFLAG_Standing;
}
// Nothing to release beyond the members.
ICoverHint::~ICoverHint() // FUNCTION: SHH 0x106c1770 // The derived vtable and base destructor call await matching.
{
}
// Does only what every AI hint does.
bool ICoverHint::Init() // FUNCTION: SHH 0x106c1790 // The base Init call awaits matching.
{
	return IAIHint::Init();
}
// Works out the cover flags if they are set to automatic. A hint without any flags is not used as cover.
void ICoverHint::InitInLevel() // FUNCTION: SHH 0x106c17b0
{
	Parent::InitInLevel();



	if (m_coverFlags & COVERFLAG_AutoDetermineFlags)
		CalculateCoverFlags();





	if (!m_coverFlags)
	{
		m_bUseAutonomously = false;

		Warning(WARNING_LevelDesign, TString("Cover point %d has no cover flags specified, and will not be considered for cover.", GetID()));
	}
}

// Also records that the AI has reached the cover but is not covered yet.
void ICoverHint::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106c18c0
{
	Parent::HandleArrival(pAI);



	pAI->GetWorldState()->SetWSProp(WSK_CoverStatus, TAITools::GetAIObjectID(pAI), WST_EnumCoverStatus, WS_CS_Uncovered);
}
// Also records that the AI is no longer covered.
void ICoverHint::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106c1900
{
	Parent::HandleDeparture(pAI);



	pAI->GetWorldState()->SetWSProp(WSK_CoverStatus, TAITools::GetAIObjectID(pAI), WST_EnumCoverStatus, WS_CS_None);
	pAI->GetWorldState()->SetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(pAI), WST_HObject, 0);
}
// Also records that the AI is covered now.
void ICoverHint::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106c1970
{
	Parent::HandleUseComplete(pAI);



	pAI->GetWorldState()->SetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(pAI), WST_HObject, id);
	pAI->GetWorldState()->SetWSProp(WSK_CoverStatus, TAITools::GetAIObjectID(pAI), WST_EnumCoverStatus, WS_CS_Covered);
}
void ICoverHint::Prop_Serialize() // FUNCTION: SHH 0x106c19e0
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("SafetyRadius", m_fSafetyRadius, 0, 0.0f, FLT_MAX)->SetHelpText("If any threat is within this radius, AI won't consider it usable.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("FieldOfView", m_fFOV, 0, 0.0f, FLT_MAX)->SetHelpText("AI's won't consider this cover hint if the enemy is outside this field-of-view (relative to the Hint).  Note that the target must also be within the AI character's field-of-fiew relative to this hint.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Width", m_fWidth, 0, -1e38f, 1e38f)->SetHelpText("Width of the cover area.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Allow Standing", m_bAllowStanding, 2)->SetHelpText("If TRUE, AIs will use this as standing cover.");
	GetClassScriptDef()->Prop_AddBool("Allow As Flanking Point", m_bAllowAsFlank, 0)->SetHelpText("If TRUE, AIs will consider this hint when evaluating flanking positions.");


















	GetClassScriptDef()->Prop_AddFlg_Begin_("Cover Flags", m_coverFlags, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
	for (unsigned short i = 0; s_coverFlagNames[i] != 0; i++)
	{
		if (!StrIStr(s_coverFlagNames[i], "move"))
			GetClassScriptDef()->Prop_AddFlgBit(s_coverFlagNames[i], m_coverFlags, 0, 1 << i)->SetHelpText(s_coverFlagDescriptions[i]);
	}
	GetClassScriptDef()->Prop_AddFlg_End();
}







// Does nothing.
void ICoverHint::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // FUNCTION: SHH 0x106c1c20 // Retail's empty override awaits matching.
{








}









// Checks whether the AI can take cover here from its target, and fills in where and on which side. The hint
// must offer all the cover flags in the request. Strict checking also needs a clear line from the cover to the
// target; the same character gets that result again for 2 seconds. If a script sent the AI here, only the basic
// checks of a hint apply.
bool ICoverHint::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106c1c30
{
	if (!pAI)
		return false;



	if (!m_coverFlags)

		return false;




	if (!Parent::IsTacticallyValid(pAI, pRequest, pResponse, eStrictness))

		return false;




	if (!IsEnabled())

		return false;




	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindFactHintTask(pAI, id);




	if (pFact && (pFact->GetFactFlags() & 1))
	{
		if (pResponse)
		{
			pResponse->m_coverFlags = m_coverFlags;
			pResponse->m_coverSlot = 0;
			pResponse->m_vPosition = GetHintUsePosition(pAI);
			pResponse->m_fOffset = GetOffset();
		}

		return true;
	}





	if (pAI->GetCurrentHint(false) && pAI->GetCurrentHint(false)->GetHintType() == HINTTYPE_AmbushPoint)
	{
		TAIWMFact factAmbushQuery;
		factAmbushQuery.SetFactType(FACT_Task, 1.0f);
		factAmbushQuery.SetTaskType(TASK_Ambush, 1.0f);
		pFact = pAI->GetWorkingMemory()->FindWMFact(factAmbushQuery);

		if (pFact && pFact->GetTargetObject() == pAI->GetCurrentHint(false)->GetID())

			return true;

	}



	if (!TAITools::AllowCover(pAI))

		return false;


	const TVector& vTestPos = GetHintUsePosition(pAI);





	if (pRequest && (pRequest->m_coverFlags & m_coverFlags) < pRequest->m_coverFlags)

		return false;





	bool bFavorLeft = false;
	bool bFavorRight = false;
	bool bFavorCenter = false;

	GetFavoredDirection(pAI, pRequest, pResponse, bFavorLeft, bFavorRight, bFavorCenter);



	if (!IsPointTacticallyValid(this, m_fSafetyRadius, m_fFOV, pAI, vTestPos, eStrictness))

		return false;

	// Retail records the selected flags even though this path leaves them unused.
	unsigned int nUseFlags = m_coverFlags;
	if (pResponse)
	{
		pResponse->m_coverFlags = m_coverFlags;
		pResponse->m_coverSlot = 0;
		pResponse->m_vPosition = vTestPos;
		pResponse->m_fOffset = GetOffset();


		if (bFavorCenter && (pResponse->m_coverFlags & COVERFLAG_Over) > 0)
		{
			if (pRequest && (pRequest->m_coverFlags & COVERFLAG_Over) > 0)

				pResponse->m_coverFlags = COVERFLAG_Over;


		}
		else if (bFavorLeft && (pResponse->m_coverFlags & COVERFLAG_Left) > 0)
		{
			if (pRequest && (pRequest->m_coverFlags & COVERFLAG_Left) > 0)

				pResponse->m_coverFlags = COVERFLAG_Left;


		}
		else if (bFavorRight && (pResponse->m_coverFlags & COVERFLAG_Right) > 0)
		{
			if (pRequest && (pRequest->m_coverFlags & COVERFLAG_Right) > 0)

				pResponse->m_coverFlags = COVERFLAG_Right;
		}






		if (pRequest && pRequest->m_coverFlags && !(pResponse->m_coverFlags & pRequest->m_coverFlags))

			return false;


		nUseFlags = pResponse->m_coverFlags;
	}








	if (pAI->GetBrain()->Get_TargetType() == TARGET_Character && eStrictness == TACTICS_Strict)


	{
		bool bCheckVis = true;
		TVector vVisibleFromPos;
		TVector vHintRight = Mtx_GetWorld().rx;
		float fHalfWidth = m_fWidth * 0.5;

		if (bFavorCenter || (!bFavorCenter && !bFavorLeft && !bFavorRight))
		{
			vVisibleFromPos = vTestPos;

			vVisibleFromPos.y += pAI->m_pCharacter->GetPrimaryBoundHeight() * 0.8f;
		}
		else if (bFavorLeft)
		{
			vVisibleFromPos = vTestPos - vHintRight * (fHalfWidth + 18.0);
		}
		else if (bFavorRight)
		{
			vVisibleFromPos = vTestPos + vHintRight * (fHalfWidth + 18.0);
		}


		if (bCheckVis)
		{

			if (m_hLastVisTestCharacter != pAI->m_pCharacter->GetID() || TAITools::GetElapsedTime() - m_fLastVisTestTime > 2.0)
			{
				m_hLastVisTestCharacter = pAI->m_pCharacter->GetID();
				m_fLastVisTestTime = TAITools::GetElapsedTime();

				TCollision coll;
				TTimerManager::PushTimer(__FILE__, __LINE__, "_HintVisTest");

				if (TGO::TestCollision_LineTrace(coll, vVisibleFromPos, pAI->GetTarget()->GetVisiblePosition(), 0.0f, 0x20000c, 0, 0))
				{
					TTimerManager::PopTimer(__FILE__, __LINE__);
					m_bLastVisTestResult = false;
					return false;
				}

				m_bLastVisTestResult = true;
				TTimerManager::PopTimer(__FILE__, __LINE__);
			}

			else
			{
				return m_bLastVisTestResult;
			}
		}

	}
	return true;
}













































































































































































































// Fills in how the AI should use the cover, and which side it should favor for the position of its target.
// Always returns true, even if the cover is not valid. With "Allow Standing" set, the hint loses its flag for
// firing over the top.
bool ICoverHint::GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response) // FUNCTION: SHH 0x106c26f0
{
	if (m_bAllowStanding)
		m_coverFlags &= ~COVERFLAG_Over;
	if (IsTacticallyValid(pAI, &request, &response, TACTICS_Standard))
	{
		response.m_coverFlags = response.m_coverFlags;
		response.m_coverSlot = 0;
		response.m_vPosition = response.m_vPosition;
		response.m_fOffset = response.m_fOffset;
		response.m_coverFlagFavored = 0;
		bool bFavorLeft = false;
		bool bFavorRight = false;
		bool bFavorCenter = false;
		GetFavoredDirection(pAI, &request, &response, bFavorLeft, bFavorRight, bFavorCenter);
		if (bFavorCenter)
			response.m_coverFlagFavored |= COVERFLAG_Over;
		else if (bFavorLeft)
			response.m_coverFlagFavored |= COVERFLAG_Left;
		else if (bFavorRight)
			response.m_coverFlagFavored |= COVERFLAG_Right;
		else
			response.m_coverFlagFavored = response.m_coverFlags;
	}
	return true;
}
// Finds out with traces whether a character here can lean out to the left, to the right or over the top.
void ICoverHint::CalculateCoverFlags() // FUNCTION: SHH 0x106c2820
{
	m_coverFlags = COVERFLAG_INVALID;
	TCollision col;
	IObject* pHit = 0;
	const TVector& basePos = Mtx_GetPosition() + TVector(0.0f, 12.0f, 0.0f);
	TVector right = Mtx_GetWorld().rx;
	TVector forward = Mtx_GetWorld().rz * 80.0f;
	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	float radius = 30.0f;
	if (pPlayer)
		radius = pPlayer->GetPrimaryBoundRadius();
	float sideOffset = static_cast<float>(radius * 2.5);
	TVector leftPos = basePos + right * -sideOffset;
	TVector rightPos = basePos + right * sideOffset;
	TVector overPos = basePos;
	overPos.y += 40.0f;

	if (!TGO::TestCollision_LineTrace(col, basePos, basePos + forward, 2.0f, 0xc, &pHit, 0))
	{
		m_coverFlags = COVERFLAG_NoWallhug | COVERFLAG_Over;
		return;
	}

	if (!TGO::TestCollision_LineTrace(col, leftPos, leftPos + forward, 2.0f, 0xc, &pHit, 0))
		m_coverFlags |= COVERFLAG_Left;

	if (!TGO::TestCollision_LineTrace(col, rightPos, rightPos + forward, 2.0f, 0xc, &pHit, 0))
		m_coverFlags |= COVERFLAG_Right;

	if (!TGO::TestCollision_LineTrace(col, overPos, overPos + forward, 2.0f, 0xc, &pHit, 0))
		m_coverFlags |= COVERFLAG_Over;

	if ((m_coverFlags & (COVERFLAG_Left | COVERFLAG_Right)) && !(m_coverFlags & COVERFLAG_Over))
		m_coverFlags |= COVERFLAG_Standing;
}
// Picks the side that faces the target, or the center if the target is nearly straight ahead.
void ICoverHint::GetFavoredDirection(TAI* pAI, const THintUsageRequest* pRequest, const THintUsageResponse* pResponse, bool& bFavorLeft, bool& bFavorRight, bool& bFavorCenter) // FUNCTION: SHH 0x106c2c40
{
	if (m_coverFlags & (COVERFLAG_Left | COVERFLAG_Right))
	{
		unsigned int hTarget = (pRequest && pRequest->m_hTarget) ? pRequest->m_hTarget : pAI->GetBrain()->Get_TargetObject();
		if (hTarget)
		{
			TVector vTargetPos;
			TAITools::GetObjectPosition(hTarget, vTargetPos);
			TVector vToTarget = vTargetPos - GetHintUsePosition(pAI);
			TVector vFacing = Facing();
			float fDot = vToTarget.Normal() ^ vFacing.Normal();
			float fCrossY = (float)(vToTarget.x * vFacing.z - vToTarget.z * vFacing.x);
			if ((m_coverFlags & COVERFLAG_Over) && fDot > 0.9f)
				bFavorCenter = true;
			else if ((m_coverFlags & COVERFLAG_Left) > 0 && fCrossY < 0.0)
				bFavorLeft = true;
			else if ((m_coverFlags & COVERFLAG_Right) > 0 && fCrossY > 0.0)
				bFavorRight = true;
		}
	}
}
// Draws the hint, its field of view and the cover area, if it is in view and has any cover flags.
void ICoverHint::RenderDebug() // FUNCTION: SHH 0x106c2e30
{
	if (!TGO::InViewFrustum(Mtx_GetPosition(), 0.0f))
		return;
	if (!m_coverFlags)
		return;
	IAIHint::RenderDebug();

	TRotation rotPos(Mtx_GetWorld().ry, static_cast<float>(m_fFOV * 0.5));
	TRotation rotNeg(Mtx_GetWorld().ry, static_cast<float>(-m_fFOV * 0.5));
	TVector pos = Mtx_GetPosition();
	pos.y += 6.0f;

	TVector end1 = (rotPos.ToMatrix() * Mtx_GetWorld().rz) * 24.0f;
	TVector end2 = (rotNeg.ToMatrix() * Mtx_GetWorld().rz) * 24.0f;

	TRnd3DPrim::Line(pos, pos + end1, 1.0f, TRGBA(1.0f, 1.0f, 1.0f, 0.0f), false, -1);
	TRnd3DPrim::Line(pos, pos + end2, 1.0f, TRGBA(1.0f, 1.0f, 1.0f, 0.0f), false, -1);
	TRnd3DPrim::Sphere(Mtx_GetPosition(), 12.0f, TRGBA(0.25f, 1.0f, 1.0f, 0.0f), 6, 6, false, false, -1);

	TBoundBox box;
	GetRenderBox(box);
	const TMatrix4& world = Mtx_GetWorld();
	TRnd3DPrim::Box(&world, box, TRGBA(0.4f, 0.5f, 0.5f, 1.0f), false, false, -1);
}
// Adds the cover area to the box for display: 80 units high for standing cover, otherwise 32.
void ICoverHint::GetRenderBox(TBoundBox& box) // FUNCTION: SHH 0x106c3320 // The aligned vector temporaries await matching.
{
	float fHeight = (m_coverFlags & COVERFLAG_Standing) ? 80.0f : 32.0f;


	TVector vMin(static_cast<float>(-m_fWidth * 0.5), 0.0f, 24.0f);
	TVector vMax(static_cast<float>(m_fWidth * 0.5), fHeight, 28.0f);
	box.AddPoint(vMin);
	box.AddPoint(vMax);
}




























// Shows the field of view and the cover area in the editor. Also sets the flag for standing cover if "Allow
// Standing" is on.
void ICoverHint::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x106c3420
{
	dList.Add(new TInstRenderDataFOV(m_fFOV, 36.0f, 0.0f));
	TBoundBox box;
	GetRenderBox(box);
	dList.Add(new TInstRenderDataBox(TVector(box.GetXLength(), box.GetYLength(), box.GetZLength()), true, TVector(0.0f, -12.0f, box.m_vMin.z)));
	if (m_bAllowStanding)
		m_coverFlags |= COVERFLAG_Standing;
	IAIHint::SlayEd_QueryDrawInfo(dList);
}
// Uses the cover icon in the editor.
const char* ICoverHint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c3730 // The sprite string referent awaits matching.
{
	return "Cover";
}






// FUNCTION: SHH 0x106c4030 ??_EICoverHint@@UAEPAXI@Z // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4070 ?GetTypeInfo@TInstRenderDataFOV@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106c40a0 ?IsTypeOf@TInstRenderDataFOV@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106c4120 ?GetParentTypeInfo@TInstRenderDataFOV@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106c4150 ?GetTypeName@TInstRenderDataFOV@@UAEPBDXZ
// FUNCTION: SHH 0x106c4170 ??_GTInstRenderDataFOV@@UAEPAXI@Z
// FUNCTION: SHH 0x106c41b0 ?CreateInstance@?$TScriptDefTemplate@UICoverHint@@@@UAEPAUIInstance@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4330 ?GetTypeInfo@?$TScriptDefTemplate@UICoverHint@@@@UAE?AUTTypeInfoPrim@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4360 ?CreateDefaultInstance@?$TScriptDefTemplate@UICoverHint@@@@MAEPAUIInstance@@XZ // The hint behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x106c4500 ??_E?$TScriptDefTemplate@UICoverHint@@@@UAEPAXI@Z // The hint behavior, property bindings or generated body needs retail verification.
