#include "CamComOmniNavigation.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "StdMathInclude.h"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GameCharState.h"
#include "TMeshInfo.h"
// FUNCTION: SHH 0x10836540 ?Clear@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXXZ
template void TArray<IInstancePtr<ICharacter> >::Clear();
#include "CharScriptImplement.h"
#include "ILevelProperties.h"
































































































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





void TCamComOmniNavigation::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10826e30
{

	dStrings.Add(TColorString(g_colorCyan, "    << OMNI NAVIGATION >>"));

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














































void TCamComOmniNavigation::Activate(bool status) // STUB: SHH 0x10827d80
{

	if (m_isActive == status)
		return;


	if (status)
	{

		timeScalar = 1.0f;
		time = 0.0f;
		ResetVars();
		ASSERTMSG((playerMat.rz).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", playerMat.rz.x, playerMat.rz.y, playerMat.rz.z, __LINE__, __FILE__));
		SnapCamera(playerMat.rz);
	}
	m_isActive = status;
}




void TCamComOmniNavigation::ResetCamera(TVector* dir, bool bSnap, bool bFacePlayer, float rate) // FUNCTION: SHH 0x10827ee0
{
	ICharacter* pPlayer = GetCharTarget();
	if (!pPlayer)
		return;

	UpdatePlayerMat();
	TVector resetDir;
	if (dir)
	{
		resetDir = *dir;
		resetDir.y = 0.0f;
		if (resetDir.Normalize() == 0.0)
			resetDir = playerMat.rz;
	}
	else
	{
		resetDir = playerMat.rz;
	}

	if (bFacePlayer)
	{
		TMatrix4 m(true);
		m.rz = resetDir;
		TVector right = m.ry % m.rz;
		m.rx = right;
		m.rl = pPlayer->Mtx_GetPosition();
		pPlayer->Mtx_SetWorld(m, true);
		pPlayer->m_intendedFacingDir = resetDir;
	}
	if (bSnap)
	{
		ResetVars();
		ASSERTMSG((resetDir).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", resetDir.x, resetDir.y, resetDir.z, __LINE__, __FILE__));
		SnapCamera(resetDir);
		return;
	}
	else
	{
		resetVector = resetDir;
		if (rate == 0.0)
			rate = 0.03f;
		if (resetRate < rate)
			resetRate = rate;
		resetRateAccel = 0.0f;
		lastResetAngle = 3.14159274f;
	}
	rotRate = forceRotRate = TVector2(0.0f, 0.0f);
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







































void TCamComOmniNavigation::AdjustLocation(const TVector& newLocation, bool bForceUpdate) // STUB: SHH 0x10828930 -- blocked by TVector::Normal() inlined in StdMathVector.h (retail calls Normal())
{
	if (bForceUpdate || (!InDebugMode() && !IsResetting() && !IsRotating()))
	{
		ResetVars();
		location = oldLocation = newLocation;
		ASSERTMSG((location).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", location.x, location.y, location.z, __LINE__, __FILE__));

		TVector view = (playerFocus - location).Normal();
		pitch = MACos(view ^ TVector(0.0f, 0.0f, 1.0f));
		UpdateCameraDistance(location);

		ASSERTMSG((view).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", view.x, view.y, view.z, __LINE__, __FILE__));
		SnapCamera(view);
	}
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


void TCamComOmniNavigation::UpdateCameraDistance(const TVector& newLocation) // FUNCTION: SHH 0x10829620
{
	ASSERTMSG((location).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", location.x, location.y, location.z, __LINE__, __FILE__));
	ASSERTMSG((newLocation).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newLocation.x, newLocation.y, newLocation.z, __LINE__, __FILE__));
	camDistance = MathMax(4.0f, MathMin(GetCameraDistance(), (newLocation - playerFocus).Length()));


	ASSERTMSG(MValidFloat(camDistance), TString("Cam distance %.2f invalid:  (%.4f) <%8.5f, %8.5f, %8.5f> <%8.5f, %8.5f, %8.5f>", camDistance, GetCameraDistance(), newLocation.x, newLocation.y, newLocation.z, playerFocus.x, playerFocus.y, playerFocus.z));
}



float TCamComOmniNavigation::GetStandardCameraDistance() // FUNCTION: SHH 0x10829a50
{


	float distance = IStandard->base.pIF->pDynamicParams->cameraDistance;
	float pitchOffset = pitch - 0.13f;
	if (pitchOffset > 0.0f)
		pitchOffset *= 40.0f;
	else
		pitchOffset *= 140.0f;
	distance += pitchOffset;
	return MClamp((location - playerFocus).Length(), distance * 0.85f, distance * 1.2f);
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




void TCamComOmniNavigation::CalcPlayerToCameraModifier() // FUNCTION: SHH 0x1082ab20
{
	float modifier = 0.0f;
	TVector toCamera = playerFocus - location;
	float distanceRatio = MathMax(1.0f, toCamera ^ m_worldMat.rz) / (IStandard->base.pIF->pDynamicParams->cameraDistance * 0.5f);
	if (toCamera.Normalize() != 0.0f)
	{
		float facing = MathMax(0.0f, (toCamera ^ m_worldMat.rz) / 0.75f);
		modifier = MathMin(1.0f, MathMin(facing * facing, distanceRatio * distanceRatio));
	}

	cameraModifier += (modifier - cameraModifier) * 0.2f;
}



void TCamComOmniNavigation::GetMinMaxPitch(float& minPitch, float& maxPitch) // FUNCTION: SHH 0x1082ad10
{

	minPitch = -24.0f;
	maxPitch = 60.0f;

	ICharacter* pCharacter = GetCharTarget();
	if (!pCharacter)
		return;
	bool bAiming = pCharacter->pScriptData->pState->GetCurrentStateId() == 64;

	if (bAiming)
	{
		minPitch = -70.0f;
		maxPitch = 70.0f;
	}
	else if (bTrackingEnemies)
	{
		float horizDist = (oldLocation - playerFocus).LengthHoriz() * 1.4f;
		minPitch = MathMax(-40.0f, -MATan(horizDist, headFocusOffset) * 57.29578f);
		maxPitch = MathMin(40.0f, MATan(horizDist, pCharacter->pBaseInformation->m_characterBoundDefaultHeight) * 57.29578f);
	}

}




void TCamComOmniNavigation::CalcHeadFocusOffset(bool bForceUseCylinder) // FUNCTION: SHH 0x1082af80
{
	ICharacter* pCharacter = GetCharTarget();
	if (pCharacter)
	{
		float targetOffset = pCharacter->pBaseInformation->m_characterBoundDefaultHeight * 0.85f;



		bool bKnockedDown = false;
		if (pCharacter->pState)
		{
			bKnockedDown |= pCharacter->pState->IsCurCategory(_sqcat_knockdown);
			bKnockedDown |= pCharacter->pState->IsCurCategory(_sqcat_knockedfacedown);
		}

		if (bKnockedDown)
			targetOffset -= 35.0f;

		if (headFocusOffset < 0.0f)
			headFocusOffset = targetOffset;














		else
			headFocusOffset += (targetOffset - headFocusOffset) * MathMin(0.5f, timeScalar * 0.1f);


	}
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











void TCamComOmniNavigation::CombatAdjust() // FUNCTION: SHH 0x1082b2a0
{
	ICharacter* pPlayer = GetCharTarget();
	if (!pPlayer)
		return;

	bTrackingEnemies = enemyArray.Tick(time, pPlayer, playerFocus, location);
	ILevelProperties* pLevelProps = ILevelProperties::GetGlobalInstance();
	bBossFight = bTrackingEnemies && pLevelProps;

	combatRatio = enemyArray.GetTweenValue();
	combatFocusOffset = enemyArray.GetFocusOffset(playerFocus, location);
	combatDistance = enemyArray.GetRadius() + GetCombatCameraDistance();

	if (bTrackingEnemies)
	{
		timeSinceInput = 0.0f;
		float fovAdd = MClamp((enemyArray.GetRadius() / IStandard->base.pIF->pDynamicParams->cameraDistance) * 9.0f - 6.0f, 0.0f, 30.0f);
		desiredFOV = IStandard->base.pIF->pDynamicParams->defaultfov + fovAdd;
	}
	else
	{
		desiredFOV = IStandard->base.pIF->pDynamicParams->defaultfov;
	}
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



float TEnemyFocus::GetRelDistance(const TVector& hub) // FUNCTION: SHH 0x108314c0
{
	return (location - hub).Length();
}


void TEnemyFocus::DumpDebug() // FUNCTION: SHH 0x108314f0
{
	Log(TString("%d T:%.2f  V:%.2f  OD:%.2f  Foc[%.2f %.2f %.2f] ID:%d", bTracking, accel.t, accel.GetValue(), oldDistance, focus.x, focus.y, focus.z, charId));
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


bool TEnemyFocus::Update(float elapsed, const TVector& hub, bool bTrack, bool bBossFight, bool bCombatArena) // FUNCTION: SHH 0x10831700
{
	if (elapsed > 0.0f)
	{

		if (!bTrack)
			bTracking = false;

		ICharacter* pChar = GetChar();
		if (pChar)
			UpdateLocation(pChar, MathMin(0.5f, elapsed * 6.0f));


		float newDistance = GetRelDistance(hub);





		float speed = (oldDistance - newDistance) / elapsed;
		oldDistance = newDistance;
		if (!bCombatArena && (!bBossFight || !pChar))
		{
			if (speed < 0.0f)
				elapsed += speed * 0.00035f;
			else if (bTracking)
				elapsed += speed * 0.00005f;
		}
		if (bTracking && elapsed > 0.0f)
		{
			accel.TweenIn(elapsed);
		}
		else
			return !accel.TweenOut(MAbs(elapsed)) || bTracking;
	}

	return true;
}




ICharacter* TEnemyFocus::GetChar() // FUNCTION: SHH 0x108318f0
{
	return static_cast<ICharacter*>(TGO::GetObject(charId, false));
}



TVector TEnemyFocus::GetFocusOffset(const TVector& center) // FUNCTION: SHH 0x10831910
{
	return (focus - center) * accel.GetValue();
}


bool TEnemyFocus::InLOS(const TVector& target) // FUNCTION: SHH 0x10831960
{
	TCollision collision; // constructed but unused: retail keeps no line-of-sight trace here
	ASSERTMSG((target).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", target.x, target.y, target.z, __LINE__, __FILE__));
	ASSERTMSG((focus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", focus.x, focus.y, focus.z, __LINE__, __FILE__));

	return true;



}



bool TEnemyFocus::ShouldCameraTrack(ICharacter* pPlayer, const TProximity& range, const TProximity& bossRange, bool bCombatArena) // FUNCTION: SHH 0x10831b10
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


void TEnemyArray::DumpDebug() // FUNCTION: SHH 0x10831c30
{
	Log(TString("------------------------------------------------"));
	Log(TString("#:%d  T:%.2f  V:%.2f  Rad:%.2f  Sphere[%.2f %.2f %.2f]", Length(), accel.t, accel.GetValue(), sphere.radius, sphere.center.x, sphere.center.y, sphere.center.z));
	Log(TString("------------------------------------------------"));
	for (int i = 0; i < Length(); i++)
	{
		TEnemyFocus& enemy = At(i);
		enemy.DumpDebug();
	}
}











































































































void TEnemyArray::UpdateSphere(TSphere& _sphere, const TVector& center, bool bBossesOnly) // FUNCTION: SHH 0x10832540
{
	_sphere.center = center;
	_sphere.radius = 0.0f;
	for (int i = 0; i < Length(); i++)
	{
		TEnemyFocus& enemy = At(i);
		if (bBossesOnly)
		{
			ICharacter* pChar = enemy.GetChar();
			if (!pChar)
				continue;
		}
		TVector offset = enemy.GetFocusOffset(_sphere.center);

		float distance = offset.Length();


		if (distance > _sphere.radius)
		{
			offset /= distance;
			float newRadius = (_sphere.radius + distance) * 0.5f;
			_sphere.center += offset * (newRadius - _sphere.radius);
			_sphere.radius = newRadius;
		}
	}
}






TVector TEnemyArray::GetFocusOffset(const TVector& focus, const TVector& viewLocation) // FUNCTION: SHH 0x10832750
{
	float minAngle = 0.0f;
	float maxAngle = 0.0f;
	TVector look = sphere.center - viewLocation;
	float angle = GetVectorAngleOnPlane(look, focus - viewLocation, TVector(0.0f, 1.0f, 0.0f));
	if (angle < minAngle)
		minAngle = angle;
	else if (angle > maxAngle)
		maxAngle = angle;

	for (int i = 0; i < Length(); ++i)
	{
		TEnemyFocus& enemy = (*this)[i];
		TVector v = sphere.center + enemy.GetFocusOffset(sphere.center);
		angle = GetVectorAngleOnPlane(look, v - viewLocation, TVector(0.0f, 1.0f, 0.0f));
		if (angle < minAngle)
			minAngle = angle;
		else if (angle > maxAngle)
			maxAngle = angle;
	}

	angle = minAngle + (maxAngle - minAngle) * 0.5f;
	SpinViewAroundY(-angle, look);
	return (viewLocation + look) - focus;
}











void TEnemyArray::FadeLOSBrushes(float elapsed, const TVector& viewLocation, bool bCombatArena) // FUNCTION: SHH 0x10832bf0
{
}























float TEnemyArray::TestCameraLOS(const TVector& viewLocation, TVector& outVector) // FUNCTION: SHH 0x10832c00
{
	float maxT = 0.0f;
	TCollision collision;

	for (int i = 0; i < Length(); i++)
	{
		TEnemyFocus& enemy = At(i);
		if (enemy.bTracking)
		{

			ASSERTMSG((enemy.focus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", enemy.focus.x, enemy.focus.y, enemy.focus.z, __LINE__, __FILE__));
			if (!TGO::TestCollision_LineTrace(collision, enemy.focus, viewLocation, 4.0f, 0x6001c, 0, 0))
				return 1.0f;
			else if (collision.t > maxT)
			{
				maxT = collision.t;
				outVector = collision.contactPoint;
			}
		}
	}
	return maxT;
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
