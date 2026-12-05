// include: c:\slayer\pc\srccore\gcore
#include "SHV_AIMovementControllerFormationScript.h"
#include "AI.h"
#include "AIXML.h"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"

























void TAIMovementControllerFormationScript::DefineFormation() // FUNCTION: SHH 0x10e0c3d0
{






	TMovementControllerEntry& xmlData = m_xmlData;



	const TXMLCustomField* pFieldScript = xmlData.GetCustomField(TIDStringLiteral("SetupScript"));
	const TXMLCustomField* pFieldFormationName = xmlData.GetCustomField(TIDStringLiteral("FormationName"));
	if (pFieldScript && pFieldFormationName)
	{
		TIDString scriptFunc(pFieldScript->GetAsString());
		TIDString formationName(pFieldFormationName->GetAsString());
		if (!scriptFunc.ToUlong() || !formationName.ToUlong())
			return;


		TScriptData_FormationSector sectorInfo;


		sectorInfo.m_formationName = formationName;
		sectorInfo.m_nPositionID = 1;
		sectorInfo.m_flags = 3;
		sectorInfo.m_continue = false;

		while (m_pAI->GetCharacter()->m_script->Script_ExecuteScript(scriptFunc, &sectorInfo) && sectorInfo.m_continue)
		{
			TFormationSector newSector;
			newSector.m_vCenter = sectorInfo.m_vCenter;
			newSector.m_fSectorWidth = sectorInfo.m_fWidth;
			newSector.m_fSectorLength = sectorInfo.m_fLength;
			newSector.m_flags = sectorInfo.m_flags;

			m_dFormationSectors.Add(newSector);

			sectorInfo.m_continue = false;
			sectorInfo.m_nPositionID++;
			sectorInfo.m_flags = 3;
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e0c8e0 ??1TScriptData_FormationSector@@QAE@XZ

#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e0c900
template int TArray<TAIMovementControllerFormationBase::TFormationSector>::Add(const TAIMovementControllerFormationBase::TFormationSector&);
// FUNCTION: SHH 0x10e0cb10
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::Expand(int);
// FUNCTION: SHH 0x10e0cbb0
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::MoveToNewBuffer();
// STUB: SHH 0x10e0cc30 // The shared capacity-change template emits different instructions.
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::SetAllocLength(int);
// FUNCTION: SHH 0x10e0cd90
template TAIMovementControllerFormationBase::TFormationSector* TArray<TAIMovementControllerFormationBase::TFormationSector>::Allocate(int);
// FUNCTION: SHH 0x10e0cde0
// FUNCTION: SHH 0x10e0cea0
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::Erase(TAIMovementControllerFormationBase::TFormationSector*, TAIMovementControllerFormationBase::TFormationSector*);
// FUNCTION: SHH 0x10e0cfa0
