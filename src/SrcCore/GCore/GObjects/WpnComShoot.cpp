#include "StdDynArray.hpp"
#include "WpnComShoot.h"
#include "TXMLPropertyFormatter.hpp"
#include "GOTypes.h"
#include "IFXHandleManager.h"







































































































































































































































bool TWeaponComponentShoot::EndAction(const int actionFinished) // FUNCTION: SHH 0x10467f00
{
	switch (actionFinished)
	{
	case WEAPON_ACTION_SHOOT:
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->ChangeState(WEAPONSTATE_READY);
		}
		return true;
	default:
		return true;
	}
}



void TWeaponComponentShoot::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10467f60
{
}


bool TWeaponComponentShoot::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10467f70
{
	if (actionToFulfill == WEAPON_ACTION_SHOOT)
	{
		if (actionData)
		{
			const int fireGroup = *static_cast<const int*>(actionData);
			if (fireGroup == m_FireGroup)
				return true;
			else
				return false;
		}
		return true;
	}
	return false;
}






































































































































































































































































bool TWeaponComponentShoot::ReInitialize() // FUNCTION: SHH 0x10468780
{
	return true;
}

bool TWeaponComponentShoot::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10468790
{
	return true;
}


void TWeaponComponentShoot::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104687a0
{
	m_ElapsedSinceLastFire += params.elapsed;
}






void TWeaponComponentShoot::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x104687d0
{
}


void TWeaponComponentShoot::WeaponStateExiting() // STUB: SHH 0x104687e0 // The inlined usage flag and owner temporaries use different stack slots.
{
	if (GetInUse() == true)
	{
		// NOTE: The original reads the owner without acting on it.
		IWeapon* pOwner = GetOwner(); // RULE-EXCEPTION: R17, the PC routine reads the owner and returns.
	}
}
void TWeaponComponentShoot::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10468810
{
	TString muzzleFX;
	f.XML_Attr("MuzzleFX", muzzleFX);
	IFXHandleManager::PreCacheEffect(TIDString(muzzleFX));
}

































void TShootRangeInformation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10468ab0
{
	f.XML_Attr("RangeLimit", m_RangeLimit);
	f.XML_Attr("AccuracyInRange", m_AccuracyInRange);
	f.XML_Attr("ToHitSpeed", m_ToHitSpeed);
}




void TShellCasingsFX::Setup(const TIDString& shellCasingFXId, const TIDString& shellCasingAttachmentId) // FUNCTION: SHH 0x10468b00
{
	m_shellCasingFXId = shellCasingFXId;
	m_shellCasingAttachmentId = shellCasingAttachmentId;
}

void TShellCasingsFX::Init(IObject* owner) // FUNCTION: SHH 0x10468b30
{
	if (!m_shellCasingFXId.IsEmpty())
	{
		if (IFXHandleManager::PreCacheEffect(m_shellCasingFXId))
			m_shellCasingAttachmentPoint = owner->Attachment_Get(m_shellCasingAttachmentId, true);
	}
}




















struct TFXHandle;
struct TShootRangeInformation;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x10469520 ??0?$TArray@PAUTFXHandle@@@@QAE@XZ
// FUNCTION: SHH 0x104695a0 ?Reset@?$TArray@PAUTFXHandle@@@@QAEXXZ
// FUNCTION: SHH 0x104699b0 ?At@?$TArray@PAUTFXHandle@@@@QAEAAPAUTFXHandle@@H@Z

template TArray<TFXHandle*>::TArray();
template void TArray<TFXHandle*>::Reset();
template TFXHandle*& TArray<TFXHandle*>::At(int);
// FUNCTION: SHH 0x104694a0 ??0?$TArray@UTShootRangeInformation@@@@QAE@XZ
template TArray<TShootRangeInformation>::TArray();
// FUNCTION: SHH 0x104698c0 ?At@?$TArray@UTShootRangeInformation@@@@QAEAAUTShootRangeInformation@@H@Z
template TShootRangeInformation& TArray<TShootRangeInformation>::At(int);
// FUNCTION: SHH 0x10469e80 ?SetLength@?$TArray@UTShootRangeInformation@@@@QAEXHABUTShootRangeInformation@@@Z
template void TArray<TShootRangeInformation>::SetLength(int, TShootRangeInformation const&);
// FUNCTION: SHH 0x10469aa0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TShootRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TShootRangeInformation>&, int);
// FUNCTION: SHH 0x10469be0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TShootRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TShootRangeInformation>&, int);
// FUNCTION: SHH 0x10469cb0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TShootRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TShootRangeInformation>&, int);

#include "StdRTTI.h"

// FUNCTION: SHH 0x10469650 ??$rtti_cast@UTWeaponComponentShoot@@@@YAPAUTWeaponComponentShoot@@PAUTRTTI@@@Z
template TWeaponComponentShoot* rtti_cast<TWeaponComponentShoot>(TRTTI*);
// FUNCTION: SHH 0x104696c0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TShootRangeInformation>(char const*, TArray<TShootRangeInformation>&, int);
