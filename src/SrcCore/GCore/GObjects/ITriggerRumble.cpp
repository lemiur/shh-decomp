#include "ITriggerRumble.h"
#include "InstanceManager.h"
#include "../../../Slayer/Standard/StdDynArray.inl"
#include "ICharacter.h"
#include "GO.h"



INSTANCE_IMPLEMENT(ITriggerRumble, IEntity) // FUNCTION: SHH 0x104f5680 // FUNCTION: SHH 0x104f5690 // FUNCTION: SHH 0x104f56a0 // FUNCTION: SHH 0x104f56b0 // FUNCTION: SHH 0x104f56c0

ITriggerRumble::ITriggerRumble() // FUNCTION: SHH 0x104f5700
{
	m_time = 1.0f;
	m_fadeUpTime = 0.0f;
	m_fadeDownTime = 0.0f;
	m_range = 0.0f;
	m_pRumbleSource = 0;
	m_nRumbleSourceID = -1;
	managerFlags |= MANAGERFLAG_UNK8;
}

bool ITriggerRumble::Init() // FUNCTION: SHH 0x104f5820
{
	if (!Parent::Init())
		return false;

	if (m_pRumbleSource)
	{
		m_nRumbleSourceID = m_pRumbleSource->GetID();
		Sleep_Allow(false);
	}


	return true;
}

void ITriggerRumble::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104f5890
{
	Parent::Tick(params);

	if (m_nRumbleSourceID)
	{
		IObject* pSource = TGO::GetObject(m_nRumbleSourceID, false);
		if (pSource)
			Mtx_SetWorld(pSource->Mtx_GetWorld(), true);
	}
}

void ITriggerRumble::Trigger() // STUB: SHH 0x104f58f0 (frame 8 short: Log() is an inline in the original whose locals VC8 reserves; matches once StdSimple.h defines it)
{
	ICharacter* pPlayer = (ICharacter*)TGO::GetPlayer();
	if (!m_name.IsEmpty())
		pPlayer->Rumble(*m_name, m_time, m_fadeUpTime, m_fadeDownTime, false, GetID(), m_range);
	else
		Log(TString("Error: Can't find rumble of name: %s", *m_name));
}

void ITriggerRumble::Prop_Serialize() // STUB: SHH 0x104f5a60 (frame 0x18 short: matches once StdDynArray.inl has the End/Add change in the lane report)
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddStr("Rumble Name", m_name, 0)->SetHelpText("Name of rumble in rumble file.");
	GetClassScriptDef()->Prop_AddFlt("Rumble Time", m_time, 0, -1e38f, 1e38f)->SetHelpText("How long to play rumble.");
	GetClassScriptDef()->Prop_AddFlt("Fade Up Time", m_fadeUpTime, 0, -1e38f, 1e38f)->SetHelpText("Fade Up Time.");
	GetClassScriptDef()->Prop_AddFlt("Fade Down Time", m_fadeDownTime, 0, -1e38f, 1e38f)->SetHelpText("Fade Down Time.");
	GetClassScriptDef()->Prop_AddFlt("Range", m_range, 0, -1e38f, 1e38f)->SetHelpText("0 means infinite range - Ramp is linear.");
	GetClassScriptDef()->Prop_AddInstPtr("Rumble Source", m_pRumbleSource, 0)->SetHelpText("The object to use as the source of the rumble.  If not set, this ITriggerRumble will be the source.");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104f5e90 ??_EITriggerRumble@@UAEPAXI@Z
// FUNCTION: SHH 0x104f6260 ??_E?$TScriptDefTemplate@UITriggerRumble@@@@UAEPAXI@Z
