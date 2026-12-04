#include "IStripFX.h"
#include "InstanceManager.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"














INSTANCE_IMPLEMENT(IStripFX, IEntity) // FUNCTION: SHH 0x1073b240 // FUNCTION: SHH 0x1073b250 // FUNCTION: SHH 0x1073b260 // FUNCTION: SHH 0x1073b270 // FUNCTION: SHH 0x1073b280


IStripFX::IStripFX() // STUB: SHH 0x1073b2c0 // The packed tick state written by the constructor still needs reconstruction.
{
	// The packed tick state written by the constructor still needs reconstruction.
	m_pInstance = 0;
	managerFlags |= MANAGERFLAG_UNK8;
	Sleep_Allow(false);





}



IStripFX::~IStripFX() // FUNCTION: SHH 0x1073b360
{
	IStripFX::DumpData();
}



void IStripFX::Event_Delete() // FUNCTION: SHH 0x1073b3c0
{
	Parent::Event_Delete();
	DumpData();
}



void IStripFX::Object_Remove() // FUNCTION: SHH 0x1073b3f0
{
	Parent::Object_Remove();
	DumpData();
}



void IStripFX::DumpData() // STUB: SHH 0x1073b420 // Needs the strip instance release and resource ownership checks.
{
	// Needs the strip instance release and resource ownership checks.


}



bool IStripFX::Init() // STUB: SHH 0x1073b4c0 // Needs the FX strip template instantiation and transform setup.
{
	// Needs the FX strip template instantiation and transform setup.
	return false;





}



void IStripFX::Tick(const TGTickParams& params) // STUB: SHH 0x1073b6a0 // Needs the strip resource ownership, tick policy, or instance spawn path.
{



}



void IStripFX::RenderSetup(const TGTickParams& params) // STUB: SHH 0x1073b6f0 // Needs the strip resource ownership, tick policy, or instance spawn path.
{


}




void IStripFX::Trigger() // FUNCTION: SHH 0x1073b740
{
	m_pInstance->Trigger();
}




void IStripFX::UnTrigger() // FUNCTION: SHH 0x1073b770
{
	m_pInstance->UnTrigger();
}




bool IStripFX::PreCache(const char* texturePath, int frames) // FUNCTION: SHH 0x1073b7a0
{
	return true;


























}



IStripFX* IStripFX::SpawnBegin(TResource<TFXStripTemplate>& pTemplate) // STUB: SHH 0x1073b7b0 // Needs the game instance spawn path.
{
	// Needs the game instance spawn path.
	return 0;


}



IStripFX* IStripFX::Spawn(TResource<TFXStripTemplate>& pTemplate) // STUB: SHH 0x1073b810 // Needs the post-spawn initialization path.
{
	// Needs the post-spawn initialization path.
	return 0;




}



IStripFX* IStripFX::SpawnCustom(TResource<TFXStripTemplate>& pTemplate, TFXStripInstance* pInstance) // STUB: SHH 0x1073b890 // Needs the custom FX instance ownership path.
{
	// Needs the custom FX instance ownership path.
	return 0;




}



void IStripFX::MoveToNewPositions(const TVector& startPos, const TVector& endPos) // STUB: SHH 0x1073b8f0 // Needs the strip resource ownership, tick policy, or instance spawn path.
{








}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1073bce0 ??_EIStripFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1073c4e0 ??_G?$TScriptDefTemplate@UIStripFX@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1073c190 ?CreateInstance@?$TScriptDefTemplate@UIStripFX@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1073c310 ?GetTypeInfo@?$TScriptDefTemplate@UIStripFX@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1073c340 ?CreateDefaultInstance@?$TScriptDefTemplate@UIStripFX@@@@MAEPAUIInstance@@XZ

// STUB: SHH 0x1073bd20 ??C?$TResource@UTFXStripTemplate@@@@QAEPAUTFXStripTemplate@@XZ // Needs the strip resource ownership, tick policy, or instance spawn path.
template TFXStripTemplate* TResource<TFXStripTemplate>::operator->();

// STUB: SHH 0x1073be80 ?Free@?$TResource@UTFXStripTemplate@@@@QAE_N_N@Z // Needs the strip resource ownership, tick policy, or instance spawn path.
// STUB: SHH 0x1073c120 ??$rtti_cast@UTFXStripTracer@@@@YAPAUTFXStripTracer@@PAUTRTTI@@@Z // Needs the strip resource ownership, tick policy, or instance spawn path.
