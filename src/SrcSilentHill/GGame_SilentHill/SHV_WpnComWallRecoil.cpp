#include "SHV_WpnComWallRecoil.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "ICharacterCapsules.h"
#include "IBreakable.h"
#include "IAnimatedMesh.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "GOTypes.h"
#include "StdAssert.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../SrcCore/GHavokPhysics/HavokCollisionTests.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"

struct TWallRecoilMessage : public TScriptMessage
{
	TVector m_ContactPoint;
	TVector m_Normal;
	bool m_bReact;
	TWallRecoilMessage(const TVector& contactPoint, const TVector& normal)
	{
		m_ContactPoint = contactPoint;
		m_Normal = normal;
		m_bReact = false;
	}
};
void TWeaponRecoilData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee8bf0
{
	f.XML_Attr("SurfaceMaterial", m_surfaceMaterial);
	f.XML_Attr("EnvironmentAttackName", m_environmentAttackName);
}
TWeaponComponentWallRecoil::TWeaponComponentWallRecoil() {} // FUNCTION: SHH 0x10ee8c30
TWeaponComponentWallRecoil::~TWeaponComponentWallRecoil() {} // FUNCTION: SHH 0x10ee8c90

bool TWeaponComponentWallRecoil::IgnoreRecoilOnObject(IObject* pHitObject) // FUNCTION: SHH 0x10ee8cf0
{
	if (rtti_cast<ICharacterCapsules>(pHitObject))
		return true;
	if (rtti_cast<IBreakable>(pHitObject))
		return true;
	if (rtti_cast<IAnimatedMesh>(pHitObject))
		return true;
	return false;
}

void TWeaponComponentWallRecoil::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10ee8d40
{
	if (GetOwner()->m_currentState != WEAPONSTATE_USE)
		return;
	if (IgnoreRecoilOnObject(params.m_pTouched))
		return;
	IWeapon* pWeapon = GetOwner();
	ASSERT(pWeapon);
	const TBaseProperty* pMaterial = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(params.m_surfaceMaterialId);
	static TIDString idsAny = TIDStringLiteral("Any");
	for (int i = 0, listLength = m_dRecoilList.Length(); i < listLength; ++i)
	{
		if (m_dRecoilList[i].m_surfaceMaterial == idsAny || m_dRecoilList[i].m_surfaceMaterial == pMaterial->m_name)
		{
			if (pWeapon->HasOwner())
			{
				ICharacter* pCharacterHoldingWeapon = rtti_cast<ICharacter>(TGO::GetObject(pWeapon->GetOwnerID(), false));
				if (pCharacterHoldingWeapon)
				{
					TVector pointToWeapon = GetOwner()->Mtx_GetWorld().rl - params.m_contactPoint;
					pointToWeapon.Normalize();
					pointToWeapon *= 5.0f;
					TVector from = params.m_contactPoint - pointToWeapon;
					TVector to = params.m_contactPoint + pointToWeapon;
					physics::tests::TWorldTraceOutput output;
					if (physics::tests::LineTrace(output, from, to, 0x2411c, 0))
					{
						pCharacterHoldingWeapon->m_storedAttackPowerLevel = 0;
						TWallRecoilMessage recoilMessage(output.m_details.contactPoint, output.m_details.normal);
						pCharacterHoldingWeapon->ExecuteScript(TIDStringLiteral("ValidateEnvironmentalAttack"), 0.0f, &recoilMessage);
						if (recoilMessage.m_bReact)
						{
							TGO::EnvironmentalAttack(pCharacterHoldingWeapon, 0, *m_dRecoilList[i].m_environmentAttackName, params.m_contactPoint, 0, 0.0f, true, 0);
						}
					}
				}
			}
			break;
		}
	}
}

void TWeaponComponentWallRecoil::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee9330
{
	TWeaponComponentBase::XML_Serialize(f);
	f.XML_ElementList("RecoilData", m_dRecoilList);
}

// FUNCTION: SHH 0x10ee9830 ??0?$TArray@UTWeaponRecoilData@@@@QAE@XZ
template TArray<TWeaponRecoilData>::TArray();
// FUNCTION: SHH 0x10ee98b0 ??1?$TArray@UTWeaponRecoilData@@@@UAE@XZ
template TArray<TWeaponRecoilData>::~TArray();
// FUNCTION: SHH 0x10ee99b0 ?OnHeapSwitch@?$TArray@UTWeaponRecoilData@@@@UAEXXZ
template void TArray<TWeaponRecoilData>::OnHeapSwitch();
// FUNCTION: SHH 0x10ee99f0 ?OnHeapReset@?$TArray@UTWeaponRecoilData@@@@UAEXXZ
template void TArray<TWeaponRecoilData>::OnHeapReset();
// FUNCTION: SHH 0x10ee9ac0 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TWeaponRecoilData>(const char*, TArray<TWeaponRecoilData>&, int);
// FUNCTION: SHH 0x10ee9d00 ?At@?$TArray@UTWeaponRecoilData@@@@QAEAAUTWeaponRecoilData@@H@Z
template TWeaponRecoilData& TArray<TWeaponRecoilData>::At(int);
// FUNCTION: SHH 0x10ee9df0 ??$Destroy@PAUTWeaponRecoilData@@@opt@@YAXPAUTWeaponRecoilData@@0@Z
template void opt::Destroy<TWeaponRecoilData*>(TWeaponRecoilData*, TWeaponRecoilData*);
// FUNCTION: SHH 0x10eea3e0 ?SetLength@?$TArray@UTWeaponRecoilData@@@@QAEXHABUTWeaponRecoilData@@@Z
template void TArray<TWeaponRecoilData>::SetLength(int, TWeaponRecoilData const&);
// FUNCTION: SHH 0x10eea560 ?Add@?$TArray@UTWeaponRecoilData@@@@QAEHABUTWeaponRecoilData@@@Z
template int TArray<TWeaponRecoilData>::Add(TWeaponRecoilData const&);
// FUNCTION: SHH 0x10eea7c0 ?Erase@?$TArray@UTWeaponRecoilData@@@@QAEXPAUTWeaponRecoilData@@0@Z
template void TArray<TWeaponRecoilData>::Erase(TWeaponRecoilData*, TWeaponRecoilData*);
// FUNCTION: SHH 0x10eea8c0 ?SetAllocLength@?$TArray@UTWeaponRecoilData@@@@QAEXH@Z
template void TArray<TWeaponRecoilData>::SetAllocLength(int);
// FUNCTION: SHH 0x10eeaa30 ?Expand@?$TArray@UTWeaponRecoilData@@@@AAEXH@Z
template void TArray<TWeaponRecoilData>::Expand(int);
// FUNCTION: SHH 0x10eeaad0 ?Allocate@?$TArray@UTWeaponRecoilData@@@@CAPAUTWeaponRecoilData@@H@Z
template TWeaponRecoilData* TArray<TWeaponRecoilData>::Allocate(int);
// FUNCTION: SHH 0x10eeab20 ?MoveToNewBuffer@?$TArray@UTWeaponRecoilData@@@@AAEXXZ
template void TArray<TWeaponRecoilData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ee9cc0 ??_G?$TArray@UTWeaponRecoilData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee9ea0 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TWeaponRecoilData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponRecoilData>&, int);
// FUNCTION: SHH 0x10eea060 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TWeaponRecoilData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponRecoilData>&, int);
// FUNCTION: SHH 0x10eea1b0 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TWeaponRecoilData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponRecoilData>&, int);

// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee97f0 ??_GTWeaponComponentWallRecoil@@UAEPAXI@Z
// FUNCTION: SHH 0x10eea380 ??1TWeaponRecoilData@@QAE@XZ
// FUNCTION: SHH 0x10eeaba0 ??$UninitializedCopy@PAUTWeaponRecoilData@@PAU1@@opt@@YAXPAUTWeaponRecoilData@@00@Z
// FUNCTION: SHH 0x10eeac90 ??$MoveOpt@PAUTWeaponRecoilData@@PAU1@@detail@opt@@YAXPAUTWeaponRecoilData@@00U?$IsPODTag@$0A@@01@@Z
