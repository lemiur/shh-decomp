#include "WpnComCasing.h"





















TWeaponComponentCasing::TWeaponComponentCasing() : m_ejectInstantly(false), m_speedMin(1.0f), m_speedMax(10.0f), m_cylRadius(0.25f), m_cylHeight(1.0f), m_spinMin(0.0f), m_spinMax(2.0f), m_stopTime(25.0f), m_deathTime(60.0f), m_mass(6.5f), m_friction(0.6f), m_angularDamping(0.75f), m_linearDamping(0.75f), m_minVelForSfx(70.0f), m_restitution(0.4f) // FUNCTION: SHH 0x1045b520
{
}

// void TWeaponComponentCasing::PreCache(TXMLPropertyFormatter& f) // STUB: SHH 0x1045b690 // Needs the owning type declarations and the retail body.
// {



// }

// void TWeaponComponentCasing::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x1045b720 // Needs the owning type declarations and the retail body.
// {


















// }

// bool TWeaponComponentCasing::Init(IWeapon* owner) // STUB: SHH 0x1045b8a0 // Needs the owning type declarations and the retail body.
// {


















// }

// bool TWeaponComponentCasing::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x1045bb50 // Needs the owning type declarations and the retail body.
// {



























































// }

bool TWeaponComponentCasing::EndAction(const int actionToFinish) // FUNCTION: SHH 0x1045c440
{
	return false;
}

// void TWeaponComponentCasing::Tick(const TGTickParams& params) // STUB: SHH 0x1045c450 // Needs the owning type declarations and the retail body.
// {
// }


// Compiler-generated in this object:
// FUNCTION: SHH 0x1045cac0 ??_ETWeaponComponentCasing@@UAEPAXI@Z
// FUNCTION: SHH 0x1045cb00 ??1TWeaponComponentCasing@@UAE@XZ
// FUNCTION: SHH 0x1045c9a0 ?XML_GetInstName@TWeaponComponentCasing@@UBEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045c9c0 ?GetTypeInfo@TWeaponComponentCasing@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045c9f0 ?IsTypeOf@TWeaponComponentCasing@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045ca70 ?GetParentTypeInfo@TWeaponComponentCasing@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045caa0 ?GetTypeName@TWeaponComponentCasing@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
