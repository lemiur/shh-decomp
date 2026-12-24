#include "SHV_SilentHillConsole.h"
#include "StdDynArray.hpp"
#include "./PC/StdMathMatrix_pc.hpp"
#include "GO.h"
#include "ICameraControl.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "input.h"
#include "CameraPriorityNames.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "SHV_CharClassNames.h"
// GLOBAL: SHH 0x11debde4
int TConsoleDebugDisplayGrappleCam::m_selectionIndex;
#include "CameraDebugModes.h"
// GLOBAL: SHH 0x118fa038
#include "XMLHeader.h"
#include "VariableOperationNames.h"
TConsoleDebugDisplayGrappleCam::TConsoleDebugDisplayGrappleCam() // FUNCTION: SHH 0x10df45a0
{
	m_selectionIndex = 0;
	m_prevElapsed = 9999999.0f;
}
float TConsoleDebugDisplayGrappleCam::m_prevElapsed = 9999999.0f;
void TConsoleDebugDisplayGrappleCam::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10df4620
{
	TVector2 vOffset(0.0f, 0.0f);

	TMatrix4 playerMtx = TGO::GetPlayer()->Mtx_GetWorld();
	playerMtx.rl.Set(0.0f, 0.0f, 0.0f);
	TMatrix4 mtx;
	Matrix4Inverse(&mtx, &playerMtx);
	TVector offset = (*mtx.Get_Matrix3()) * (TGO::GetCamera()->Mtx_GetPosition() - TGO::GetPlayer()->Mtx_GetPosition());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Relative to player: Offset(%.3f,%.3f,%.3f)", offset.x, offset.y, offset.z).GetBufPtr(), vOffset, TRGBA(0.8f, 0.8f, 0.8f, 1.0f), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	TCamComGrapple* pGrapple = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(0x20));
	if (pGrapple)
	{
		if (pGrapple->m_elapsedTime < m_prevElapsed)
			m_selectionIndex = 0;
		m_prevElapsed = pGrapple->m_elapsedTime;

		int count = 0;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Time: %.3f, %.3f", pGrapple->m_elapsedTime, pGrapple->m_activeBehavior.m_tweenTime).GetBufPtr(), vOffset, TRGBA(0.8f, 0.8f, 0.8f, 1.0f), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;

		for (int i = 0; i < TCamComGrapple::MaxPriority; ++i)
		{
			const TArray<TCamComGrapple::TBehavior>& behaviors = pGrapple->m_behaviors[i];
			if (!behaviors.IsEmpty())
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Priority: %i", i).GetBufPtr(), vOffset, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
				for (int j = 0; j < behaviors.Length(); ++j)
				{
					const TCamComGrapple::TBehavior& behavior = behaviors[j];
					if (behavior.active)
					{
						IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%sBehavior: {%s}", count == m_selectionIndex ? "-->" : "   ", GetBehaviorTypeString(behavior.m_data[0])).GetBufPtr(), vOffset, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), DBGALIGN_LEFT);
						vOffset.y += vTextExtent.y;
						IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("             {%s}", GetBehaviorTypeString(behavior.m_data[1])).GetBufPtr(), vOffset, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), DBGALIGN_LEFT);
						vOffset.y += vTextExtent.y;
						IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("             %s", GetBehaviorInfoString(behavior)).GetBufPtr(), vOffset, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), DBGALIGN_LEFT);
						vOffset.y += vTextExtent.y;
					}
					else
					{
						IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%sBehavior: {%s}", count == m_selectionIndex ? "-->" : "   ", GetBehaviorTypeString(behavior.m_data[0])).GetBufPtr(), vOffset, TRGBA(0.8f, 0.8f, 0.8f, 1.0f), DBGALIGN_LEFT);
						vOffset.y += vTextExtent.y;
						IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("             {%s}", GetBehaviorTypeString(behavior.m_data[1])).GetBufPtr(), vOffset, TRGBA(0.8f, 0.8f, 0.8f, 1.0f), DBGALIGN_LEFT);
						vOffset.y += vTextExtent.y;
						IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("             %s", GetBehaviorInfoString(behavior)).GetBufPtr(), vOffset, TRGBA(0.8f, 0.8f, 0.8f, 1.0f), DBGALIGN_LEFT);
						vOffset.y += vTextExtent.y;
					}
					++count;
				}
			}
		}
		if (m_selectionIndex >= count)
			m_selectionIndex = count - 1;
	}
}
// Describes one part of a grapple camera move as text. The text is overwritten by the next call.
const char* TConsoleDebugDisplayGrappleCam::GetBehaviorTypeString(const TCamComGrapple::TBehaviorData& behavior) // FUNCTION: SHH 0x10df5460
{
	static TString str;
	str.Empty();
	switch (behavior.m_type)
	{
	case TCamComGrapple::BEHAVIOR_Undefined:
		str.Set("BEHAVIOR_Undefined");
		break;
	case TCamComGrapple::BEHAVIOR_Translate:
		str.Set("BEHAVIOR_Translate (%.2f, %.2f, %.2f)", behavior.m_vector.x, behavior.m_vector.y, behavior.m_vector.z);
		break;
	case TCamComGrapple::BEHAVIOR_TranslateTo:
		str.Set("BEHAVIOR_TranslateTo target id: (%i) bone: (%i) offset:(%.2f, %.2f, %.2f)", behavior.m_objectId, behavior.m_boneIndex, behavior.m_vector.x, behavior.m_vector.y, behavior.m_vector.z);
		break;
	case TCamComGrapple::BEHAVIOR_Rotate:
		str.Set("BEHAVIOR_Rotate (%.2f, %.2f, %.2f)", behavior.m_vector.x, behavior.m_vector.y, behavior.m_vector.z);
		break;
	case TCamComGrapple::BEHAVIOR_FocusTo:
		str.Set("BEHAVIOR_FocusTo target id: (%i) bone: (%i) offset:(%.2f, %.2f, %.2f)", behavior.m_objectId, behavior.m_boneIndex, behavior.m_vector.x, behavior.m_vector.y, behavior.m_vector.z);
		break;
	}
	return *str;
}
// Lists a camera move's slots and whether it is active, allowed or blocked by the level, as text.
const char* TConsoleDebugDisplayGrappleCam::GetBehaviorInfoString(const TCamComGrapple::TBehavior& behavior) // FUNCTION: SHH 0x10df5660
{
	static TString str;
	str.Empty();
	str += TString("Slots: (");
	for (int i = 0; i < 8; ++i)
	{
		if (behavior.m_slotFlags & (1 << i))
			str += TString("%i,", i + 1);
	}
	if (behavior.m_slotFlags != 0)
		str.Remove(str.Length() - 1, 1);
	str += TString(") ");
	str += TString("Flags: ");
	if (behavior.active)
		str += TString("Active, ");
	if (behavior.allowed)
		str += TString("Allowed, ");
	if (behavior.failedCollision)
		str += TString("Failed collision");
	return *str;
}
// Lets the arrow or keypad keys select a camera move in the list and Enter make it the active one.
void TConsoleDebugDisplayGrappleCam::Tick() // FUNCTION: SHH 0x10df58f0
{
	if (IEngine()->Input()->DebugKeyState(0xd0) == 1 || IEngine()->Input()->DebugKeyState(0x50) == 1)
		++m_selectionIndex;
	if (IEngine()->Input()->DebugKeyState(0xc8) == 1 || IEngine()->Input()->DebugKeyState(0x48) == 1)
	{
		if (--m_selectionIndex < 0)
			m_selectionIndex = 0;
	}
	if (IEngine()->Input()->DebugKeyState(0x1c) == 1)
	{
		TCamComGrapple* pGrapple = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(0x20));
		if (pGrapple)
		{
			int count = 0;
			for (int i = 0; i < TCamComGrapple::MaxPriority; ++i)
			{
				TArray<TCamComGrapple::TBehavior>& behaviors = pGrapple->m_behaviors[i];
				if (!behaviors.IsEmpty())
				{
					for (int j = 0; j < behaviors.Length(); ++j)
					{
						if (count == m_selectionIndex)
						{
							pGrapple->m_activeBehavior = behaviors[j];
							behaviors[j].active = true;
						}
						else if (behaviors[j].active == true)
						{
							behaviors[j].active = false;
						}
						++count;
					}
				}
			}
		}
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10df6210 ??_ETConsoleDebugDisplayGrappleCam@@UAEPAXI@Z

// FUNCTION: SHH 0x10df6260 ?At@?$TArray@UTBehavior@TCamComGrapple@@@@QBEABUTBehavior@TCamComGrapple@@H@Z
