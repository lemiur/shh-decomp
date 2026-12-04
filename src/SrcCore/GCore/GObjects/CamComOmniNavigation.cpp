#include "CamComOmniNavigation.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "StdMathInclude.h"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"

// FUNCTION: SHH 0x10836540 ?Clear@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXXZ
template void TArray<IInstancePtr<ICharacter> >::Clear();



































































































TCamComOmniNavigation::TCamComOmniNavigation() // STUB: SHH 0x10826b90 // The member initializer and EH layout need verification.
	: m_weight(0.0f), m_isActive(false), m_inFirstPersonMode(false), m_bOrigLocked(false)
{
	location.Zero();
	m_bUsingMouse = false;
}


TCamComOmniNavigation::~TCamComOmniNavigation() // FUNCTION: SHH 0x10826c60
{
}





void TCamComOmniNavigation::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10826ce0
{
	Parent::Prop_Serialize(pScriptDef);
}





void TCamComOmniNavigation::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10826d00
{
}






void TCamComOmniNavigation::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10826d10
{
	Parent::Init(pOwner);
}





void TCamComOmniNavigation::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10826d30
{
	Tick(modified.m_elapsed);
	modified.m_pos = m_worldPosition;
	modified.m_foc = m_worldFocus;
}






void TCamComOmniNavigation::Trigger() // FUNCTION: SHH 0x10826da0
{
	Activate(true);
}





void TCamComOmniNavigation::Reset(TCamData& camData) // FUNCTION: SHH 0x10826dc0
{
	ResetCamera(0, true, false, 0.0f);
	camData.m_pos = m_worldPosition;
	camData.m_foc = m_worldFocus;
}

















ICharacter* TCamComOmniNavigation::GetCharTarget() // FUNCTION: SHH 0x10826ee0
{
	return rtti_cast<ICharacter>(TGO::GetPlayer());
}



TVector TCamComOmniNavigation::GetFocus() // FUNCTION: SHH 0x10826f00
{
	UpdatePlayerMat();
	return GetAbsolutePlayerFocus();
}




TVector TCamComOmniNavigation::GetViewVector() // FUNCTION: SHH 0x10826f30 // Verify the normalized vector and camera-axis fallback.
{


	TVector view = playerFocus - location;
	view.y = 0.0f;
	if (view.Normalize() == 0.0f)
		view = playerMat.rz;
	return view;
}

































bool TCamComOmniNavigation::InDebugMode() // FUNCTION: SHH 0x10827850
{
	return false;
}







































































































































void TCamComOmniNavigation::SetReset(float rate, TVector* dir) // FUNCTION: SHH 0x108282d0
{
	ResetCamera(dir, false, false, rate);
}




void TCamComOmniNavigation::ResetReset() // FUNCTION: SHH 0x10828300
{
	timeSinceInput = 0.0f;
	resetRate = 0.0f;
}

















































































void TCamComOmniNavigation::UpdatePlayerMat() // FUNCTION: SHH 0x10829590
{
	ICharacter* pCharacter = GetCharTarget();
	if (pCharacter)
	{
		playerMat = pCharacter->Mtx_GetWorld();

		playerMat.rl = pCharacter->Render_GetPosition();
	}
	else
	{
		playerMat.Identity();
	}
}






























float TCamComOmniNavigation::GetCombatCameraDistance() // FUNCTION: SHH 0x10829bb0 // Verify the original unused combat-distance default.
{
	float combatCameraDistance = 70.0f; // RULE-EXCEPTION: R17, retail initializes this default before returning the standard camera distance.
	return GetStandardCameraDistance();
}
























































bool TCamComOmniNavigation::Tick(float _elapsedTime) // FUNCTION: SHH 0x1082aa00 // Verify the elapsed-time helper expansion.
{

	if (!m_isActive)
		Activate(true);

	if (m_isActive && GetCharTarget())
	{
		UpdatePlayerMat();
		time = MAbs(_elapsedTime);
		timeScalar = time / (1.0f / 60.0f);

		AdjustCamera(false);
		AdjustFOV();
		SetCamera(location, focus, false);
	}

	return true;
}

































TString TCamComOmniNavigation::Description() // FUNCTION: SHH 0x1082aaf0
{
	return TString("OmniNavigationMode");
}





























































































TVector TCamComOmniNavigation::GetAbsolutePlayerFocus() // FUNCTION: SHH 0x1082b100
{
	TVector position = playerMat.rl;
	position.y += headFocusOffset;
	return position;
}



void TCamComOmniNavigation::SetFOV(float rFOV) // FUNCTION: SHH 0x1082b1a0 // Verify the dynamic FOV and desired FOV stores.
{
	IStandard->base.pIF->pDynamicParams->fov = rFOV;
	desiredFOV = rFOV;
}




void TCamComOmniNavigation::AdjustFOV() // FUNCTION: SHH 0x1082b1e0
{

	float fov = IStandard->base.pIF->pDynamicParams->fov;
	IStandard->base.pIF->pDynamicParams->fov = fov + (desiredFOV - fov) * MathMin(0.5f, timeScalar * 0.2f);
}




void TCamComOmniNavigation::DumpDebug(unsigned int stage, float v) // FUNCTION: SHH 0x1082b290
{
}















































































































































































































































































































































































































































































































































































































































































































































































































































































































































bool TCamComOmniNavigation::IsTargetInvisible(IObject* pObj) // FUNCTION: SHH 0x10831200
{
	return false;
}














TCosAccel::TCosAccel(float duration) // FUNCTION: SHH 0x10831210
{
	Init(duration);
}



void TCosAccel::Init(float duration) // FUNCTION: SHH 0x10831230
{
	t = 0.0f;
	durRecip = static_cast<float>(1.0 / duration);
}



float TCosAccel::GetValue() // FUNCTION: SHH 0x10831270
{
	return (MCos(t * 3.14159265f) - 1.0f) * -0.5f;
}



bool TCosAccel::TweenIn(float elapsed) // FUNCTION: SHH 0x108312c0
{
	t = MathMin(1.0f, t + elapsed * durRecip);
	return t == 1.0;
}



bool TCosAccel::TweenOut(float elapsed) // FUNCTION: SHH 0x10831360
{
	t = MathMax(0.0f, t - elapsed * durRecip);
	return t == 0.0;
}




TEnemyFocus::TEnemyFocus(ICharacter* pCharacter, const TVector& hub, float trackSpeed) // FUNCTION: SHH 0x10831400
	: charId(pCharacter->GetID()), bTracking(true)
{

	accel.Init(trackSpeed);
	location.Zero();
	focus = location;
	UpdateLocation(pCharacter, 1.0f);
	oldDistance = GetRelDistance(hub);
}



float TEnemyFocus::GetRelDistance(const TVector& hub) // STUB: SHH 0x108314c0 // Retail calls the vector subtraction operator out of line.
{
	return (location - hub).Length();
}









void TEnemyFocus::UpdateLocation(ICharacter* pCharacter, float latency) // FUNCTION: SHH 0x10831610
{
	TVector offset(g_vZero);




	location = pCharacter->Mtx_GetPosition() + offset;
	focus += (TGO::GetEyeLocation(pCharacter) + offset - focus) * latency;
}




void TEnemyFocus::TurnOnTracking() // FUNCTION: SHH 0x108316e0
{
	bTracking = true;
}












































ICharacter* TEnemyFocus::GetChar() // FUNCTION: SHH 0x108318f0
{
	return static_cast<ICharacter*>(TGO::GetObject(charId, false));
}



TVector TEnemyFocus::GetFocusOffset(const TVector& center) // FUNCTION: SHH 0x10831910
{
	return (focus - center) * accel.GetValue();
}
















bool TEnemyFocus::ShouldCameraTrack(ICharacter* pPlayer, const TProximity& range, const TProximity& bossRange, bool bCombatArena) // STUB: SHH 0x10831b10 // The proximity calls retain more inline stack storage in retail.
{
	ICharacter* pCharacter = GetChar();
	if (!pCharacter)
		return false;

	if (!pCharacter || pPlayer->m_health.isDead) // Original quirk (R36): the player check repeats the focus validity guard.
		return false;

	if (bCombatArena)
		return bossRange.InProximity(location);
	else
		return range.InProximity(location);
}







void TEnemyArray::Init(float initSpeed, float _trackSpeed) // FUNCTION: SHH 0x10831b80
{
	trackTimer = 0.0f;
	trackSpeed = _trackSpeed;
	accel.Init(initSpeed);
	Reset();
}



int TEnemyArray::GetActiveEnemies() // FUNCTION: SHH 0x10831bd0
{
	int count = 0;
	for (int i = 0; i < Length(); ++i)
	{
		const TEnemyFocus& enemy = At(i);
		if (enemy.bTracking)
			++count;
	}
	return count;
}






























































































































































































void TEnemyArray::FadeLOSBrushes(float elapsed, const TVector& viewLocation, bool bCombatArena) // FUNCTION: SHH 0x10832bf0
{
}



















































int TEnemyArray::FindChar(ICharacter* pCharacter) // FUNCTION: SHH 0x10832de0 // Verify the array accessor and character ID temporaries.
{
	int charId = pCharacter->GetID();
	for (int i = 0; i < Length(); ++i)
	{
		if ((*this)[i].charId == charId)
			return i;
	}
	return -1;
}



// FUNCTION: SHH 0x10835fe0 ??_ETEnemyArray@@UAEPAXI@Z // Emitted by the TEnemyArray vtable.
// FUNCTION: SHH 0x108361e0 ??_ETCamComOmniNavigation@@UAEPAXI@Z // Emitted by the TCamComOmniNavigation vtable.
// FUNCTION: SHH 0x10836220 ??0?$TArray@UTEnemyFocus@@@@QAE@XZ
template TArray<TEnemyFocus>::TArray();
// FUNCTION: SHH 0x108362a0 ??1?$TArray@UTEnemyFocus@@@@UAE@XZ
template TArray<TEnemyFocus>::~TArray();
// FUNCTION: SHH 0x108363b0 ?OnHeapSwitch@?$TArray@UTEnemyFocus@@@@UAEXXZ
template void TArray<TEnemyFocus>::OnHeapSwitch();
// FUNCTION: SHH 0x108363f0 ?OnHeapReset@?$TArray@UTEnemyFocus@@@@UAEXXZ
template void TArray<TEnemyFocus>::OnHeapReset();
// FUNCTION: SHH 0x108364d0 ?Remove@?$TArray@UTEnemyFocus@@@@QAE_NH@Z
template bool TArray<TEnemyFocus>::Remove(int);
// FUNCTION: SHH 0x10836600 ??_G?$TArray@UTEnemyFocus@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10836640 ?At@?$TArray@UTEnemyFocus@@@@QAEAAUTEnemyFocus@@H@Z
template TEnemyFocus& TArray<TEnemyFocus>::At(int);
