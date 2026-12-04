#include "IScreenShake.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "StdMem_Track.h"
#include "GO.h"
#include "ICameraControl.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../TGCoreInterface.h"




































bool IScreenShake::m_globalEnable = true;

INSTANCE_IMPLEMENT(IScreenShake, IEntity) // FUNCTION: SHH 0x104ab1f0 // FUNCTION: SHH 0x104ab200 // FUNCTION: SHH 0x104ab210 // FUNCTION: SHH 0x104ab220 // FUNCTION: SHH 0x104ab230

void IScreenShake::SetGlobalEnable(bool status) // FUNCTION: SHH 0x104ab270
{
	m_globalEnable = status;
}

// IScreenShake::IScreenShake() // STUB: SHH 0x104ab280 // Retail calls TPerlinNoiseSpec out of line. The shared constructor expands inline, and the manager flags need names.
// {






































// }

IScreenShake::~IScreenShake() // FUNCTION: SHH 0x104ab530
{
	delete m_pPerlin1D;
}

bool IScreenShake::Init() // FUNCTION: SHH 0x104ab5e0
{
	if (!IEntity::Init())
		return false;

	if (m_usePerlin)
	{
		m_pPerlin1D = new TPerlinNoise(1);
		m_pPerlin1D->m_noiseSpec = m_perlinSpec;
	}




	mSound.Init();
	mSound.LinkToObject(GetID());

	return true;
}

void IScreenShake::Prop_Serialize() // FUNCTION: SHH 0x104ab6e0
{
	IEntity::Prop_Serialize();
	Prop_Serialize(GetClassScriptDef());

}

// void IScreenShake::Prop_Serialize(TScriptDef* pDef) // STUB: SHH 0x104ab710 // Needs the owning type declarations and the retail body.
// {





















// }

// void IScreenShake::Trigger() // STUB: SHH 0x104abb00 // Needs the owning type declarations and the retail body.
// {
































// }

void IScreenShake::UnTrigger() // FUNCTION: SHH 0x104abd50
{
	m_bPlaying = false;
	mSound.Stop();
	IObject* pCamera = TGO::GetCamera();
	if (pCamera)
	{
		ICameraControlManager* unk1 = rtti_cast<ICameraControlManager>(pCamera);
		if (unk1)
			unk1->RemoveScreenShake(this);
	}
	if (m_bRumble && IStandard->base.pIF->pStaticParams)
		TGCoreInterface::GetGCoreInterface()->StopGlobalRumble("ScreenShake");
	SetManagerFlags(managerFlags & ~8);




}

void IScreenShake::SlayEd_Trigger() // FUNCTION: SHH 0x104abe00
{
	Trigger();

}


void IScreenShake::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104abe20
{
	DoTick(params.elapsed);
}

// void IScreenShake::DoTick(float fElapsed) // STUB: SHH 0x104abe40 // Needs the owning type declarations and the retail body.
// {

































































// }

int IScreenShake::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x104ac260
{
	DoTick(fElapsed);
	return IEntity::SlayEd_Tick(fElapsed);




}

// bool IScreenShake::UpdateCamera(TMatrix4& matrix) // STUB: SHH 0x104ac290 // Needs the owning type declarations and the retail body.
// {























// }

// void IScreenShake::UpdatePlayMagnitude() // STUB: SHH 0x104ac400 // Needs the owning type declarations and the retail body.
// {






























// }

// void IScreenShake::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x104ac5e0 // Needs the owning type declarations and the retail body.
// {









// }


// Compiler-generated in this object:
// FUNCTION: SHH 0x104acee0 ??_GIScreenShake@@UAEPAXI@Z
// FUNCTION: SHH 0x104ad320 ??_G?$TScriptDefTemplate@UIScreenShake@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104acdc0 ?GetTypeInfo@IScreenShake@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104acdf0 ?IsTypeOf@IScreenShake@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104ace80 ?GetParentTypeInfo@IScreenShake@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104aceb0 ?GetTypeName@IScreenShake@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104aced0 ?IsEditorType@IScreenShake@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x104acf20 ??DTVector@@QBE?AU0@ABU0@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104acfd0 ?CreateInstance@?$TScriptDefTemplate@UIScreenShake@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104ad150 ?GetTypeInfo@?$TScriptDefTemplate@UIScreenShake@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104ad180 ?CreateDefaultInstance@?$TScriptDefTemplate@UIScreenShake@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
