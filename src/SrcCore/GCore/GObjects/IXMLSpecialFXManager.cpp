#include "IXMLSpecialFXManager.h"
#include "InstanceManager.h"
#include "ILevelProperties.h"
#include "TInstRenderData.h"
#include "StdMem_Track.h"
#include "StdDynArray.hpp"













INSTANCE_IMPLEMENT(IXMLSpecialFXTrigger, IEntity) // FUNCTION: SHH 0x1073c530 // FUNCTION: SHH 0x1073c540 // FUNCTION: SHH 0x1073c550 // FUNCTION: SHH 0x1073c560 // FUNCTION: SHH 0x1073c570



void IXMLSpecialFXTrigger::Prop_Serialize() // FUNCTION: SHH 0x1073c5b0
{
	Parent::Prop_Serialize();

	TArray<TString>& effectsList = ILevelProperties::GetXMLEffectsList();

	if (effectsList.Length() == 0)
	{
		effectsList.Add(TString("No XML file specified yet"));
	}

	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 1", m_xmlEffectName[0], 0, effectsList);
	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 2", m_xmlEffectName[1], 0, effectsList);
	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 3", m_xmlEffectName[2], 0, effectsList);
	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 4", m_xmlEffectName[3], 0, effectsList);
}


void IXMLSpecialFXTrigger::Trigger() // STUB: SHH 0x1073c6f0 // Needs the XML effect activation and warnings.
{
	// Needs the XML effect activation and warnings.




















}


void IXMLSpecialFXTrigger::UnTrigger() // STUB: SHH 0x1073c810 // Needs the XML effect removal and warnings.
{
	// Needs the XML effect removal and warnings.

















}


void IXMLSpecialFXTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& list) // FUNCTION: SHH 0x1073c930
{
	list.Add(new TInstRenderDataSprite("Glow", 32.0f));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1073d030 ??_G?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1073d080 ??_GIXMLSpecialFXTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x1073cb80 ?CreateInstance@?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1073cd00 ?GetTypeInfo@?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1073cd30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@MAEPAUIInstance@@XZ
