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

#include "CharScriptImplement.h"
#include "ILevelProperties.h"
#include "CameraTools.h"
#include "ScriptCharacter.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "ICameraControl.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
























































































// Starts inactive. Most values are set by ResetVars() when the camera is switched on.
TCamComOmniNavigation::TCamComOmniNavigation() // FUNCTION: SHH 0x10826b90
	: m_weight(0.0f), m_isActive(false), m_inFirstPersonMode(false), m_bOrigLocked(false),
	  location(0.0f, 0.0f, 0.0f), m_bUsingMouse(false)
{
}


// Nothing to release beyond the members.
TCamComOmniNavigation::~TCamComOmniNavigation() // FUNCTION: SHH 0x10826c60
{
}




// Has no settings of its own for the editor.
void TCamComOmniNavigation::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10826ce0
{
	Parent::Prop_Serialize(pScriptDef);
}




// Has no settings to read.
void TCamComOmniNavigation::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10826d00
{
}





// Remembers the camera that this component belongs to.
void TCamComOmniNavigation::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10826d10
{
	Parent::Init(pOwner);
}



// Runs the camera for this frame and hands over its position and focus. The input argument is ignored;
// ControlCamera() asks for the input itself.
void TCamComOmniNavigation::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10826d30
{
	Tick(modified.m_elapsed);
	modified.m_pos = m_worldPosition;
	modified.m_foc = m_worldFocus;
}





// Switches the camera on. It then starts right behind the player.
void TCamComOmniNavigation::Trigger() // FUNCTION: SHH 0x10826da0
{
	Activate(true);
}



// Puts the camera right behind the player. This is not the Reset() with a reset time that cameras call on their
// components, so it does not take part in a normal camera reset.
void TCamComOmniNavigation::Reset(TCamData& camData) // FUNCTION: SHH 0x10826dc0
{
	ResetCamera(0, true, false, 0.0f);
	camData.m_pos = m_worldPosition;
	camData.m_foc = m_worldFocus;
}




// Adds the component's name to the camera debug text.
void TCamComOmniNavigation::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10826e30
{

	dStrings.Add(TColorString(g_colorCyan, "    << OMNI NAVIGATION >>"));

}





// Returns the character that the camera follows, which is the player, or null if there is none.
ICharacter* TCamComOmniNavigation::GetCharTarget() // FUNCTION: SHH 0x10826ee0
{
	return rtti_cast<ICharacter>(TGO::GetPlayer());
}


// Returns the point at head height on the player that the camera looks at.
TVector TCamComOmniNavigation::GetFocus() // FUNCTION: SHH 0x10826f00
{
	UpdatePlayerMat();
	return GetAbsolutePlayerFocus();
}


// Returns the horizontal direction from the camera to the player. If the two are above each other, returns the
// player's facing direction.
TVector TCamComOmniNavigation::GetViewVector() // FUNCTION: SHH 0x10826f30 // Verify the normalized vector and camera-axis fallback.
{


	TVector view = playerFocus - location;
	view.y = 0.0f;
	if (view.Normalize() == 0.0f)
		view = playerMat.rz;
	return view;
}

// Puts the camera at once where it sees the player in the direction _dir. A zero direction means behind the
// player. An obstacle in between brings the camera closer.
void TCamComOmniNavigation::SnapCamera(const TVector& _dir) // FUNCTION: SHH 0x10826fe0
{
	TVector dir(_dir);
	ASSERTMSG((playerFocus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", playerFocus.x, playerFocus.y, playerFocus.z, __LINE__, __FILE__));
	ASSERTMSG((dir).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", dir.x, dir.y, dir.z, __LINE__, __FILE__));

	if (dir.Normalize() == 0.0f)
	{
		dir = playerMat.rz;
		ASSERTMSG((dir).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", dir.x, dir.y, dir.z, __LINE__, __FILE__));
	}
	location = CalcNewLocation(playerFocus, playerFocus - dir);

	TCollision first;
	ASSERTMSG((playerFocus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", playerFocus.x, playerFocus.y, playerFocus.z, __LINE__, __FILE__));
	ASSERTMSG((location).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", location.x, location.y, location.z, __LINE__, __FILE__));
	if (!InDebugMode() && TGO::TestCollision_LineTrace(first, playerFocus, location, 8.0f, 0x6001c, NULL, NULL))
	{
		location = first.contactPoint;
		ASSERTMSG((location).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", location.x, location.y, location.z, __LINE__, __FILE__));
	}
	UpdateCameraDistance(location);
	m_worldMat = ConstructLookatMatrix(location, playerFocus, m_worldMat, false);
	m_worldPosition = location;
	m_worldFocus = playerFocus;
	SetCamera(location, focus, true);
}


// Always returns false: there is no debug mode.
bool TCamComOmniNavigation::InDebugMode() // FUNCTION: SHH 0x10827850
{
	return false;
}



// Sets the values for tracking, rotation, distance and pitch back to their start and puts the focus on the
// player's head. Any reset in progress ends.
void TCamComOmniNavigation::ResetVars() // FUNCTION: SHH 0x10827860
{
	enemyArray.Init(0.5f, 1.0f);

	absolutePlayerFocus.Zero();
	playerFocus.Zero();
	focus.Zero();
	combatFocusOffset.Zero();
	resetVector.Zero();
	location.Set(0.0f, 0.0f, 1.0f);
	oldLocation.Zero();
	parentMovement.Zero();
	addFocus.Zero();
	rotRate.Set(0.0f, 0.0f);
	forceRotRate.Set(0.0f, 0.0f);
	timeSinceInput = 0.0f;
	resetRate = 0.0f;
	resetRateAccel = 0.0f;
	camDistance = 0.0f;
	combatDistance = 0.0f;
	desiredPitch = 0.13f;
	pitch = 0.13f;
	lastResetAngle = 0.0f;
	time = 0.0f;
	timeScalar = 0.0f;
	combatRatio = 0.0f;
	focusRatio = 0.0f;
	cameraModifier = 0.0f;
	desiredFOV = IStandard->base.pIF->pDynamicParams->defaultfov;
	upAdjust = 0.0f;
	headFocusOffset = -1.0f;
	stuckInLimbo = 0;
	bPlayerRotating = bLastHitWall = bfocusLocked = bTrackingEnemies = bBossFight = false;
	UpdatePlayerMat();
	CalcHeadFocusOffset(true);
	absolutePlayerFocus = GetAbsolutePlayerFocus();
	playerFocus = focus = absolutePlayerFocus;
	camDistance = combatDistance = GetCameraDistance();
	ResetReset();
}
// Switches the camera on or off. Switching it on places it right behind the player.
void TCamComOmniNavigation::Activate(bool status) // FUNCTION: SHH 0x10827d80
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

// Makes the camera look along dir, or the way the player faces if dir is null. With bSnap this happens at once.
// Otherwise the camera swings around at the given rate, where 0 means 0.03. bFacePlayer turns the player the
// same way.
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

















// Starts to swing the camera around until it looks along dir, or the way the player faces if dir is null.
void TCamComOmniNavigation::SetReset(float rate, TVector* dir) // FUNCTION: SHH 0x108282d0
{
	ResetCamera(dir, false, false, rate);
}



// Stops the camera's swing toward its reset direction, if there is one.
void TCamComOmniNavigation::ResetReset() // FUNCTION: SHH 0x10828300
{
	timeSinceInput = 0.0f;
	resetRate = 0.0f;
}


// Continues the swing toward the reset direction and the standard pitch, picking up speed as it goes. Ends it
// when the camera is close enough or gets no nearer.
void TCamComOmniNavigation::TickReset() // FUNCTION: SHH 0x10828340
{
	if (resetRate != 0.0f)
	{
		TVector view = -GetViewVector();
		float dot = resetVector ^ -view;
		float angle = MACos(dot);
		float absAngle = MAbs(angle);
		float ratio = resetRateAccel / resetRate;
		if (ratio < 0.8f || lastResetAngle - absAngle > ratio * 0.001f)
		{
			lastResetAngle = absAngle;
			float totalAngle = angle + MAbs(pitch - desiredPitch);
			if (totalAngle > 0.02f && (!bPlayerRotating || totalAngle > 0.1f))
			{
				TVector perp = resetVector % TVector(0.0f, 1.0f, 0.0f);
				if ((-view ^ perp) < 0.0f)
					angle *= -1.0f;

				resetRateAccel += (resetRate - resetRateAccel) * MathMin(0.5f, timeScalar * 0.1f);
				SpinViewAroundY(angle * resetRateAccel * timeScalar, view);
				pitch -= (pitch - desiredPitch) * resetRateAccel * timeScalar;
				location = CalcNewLocation(playerFocus, playerFocus + view);
				return;
			}
		}
		ResetReset();
	}
}


// Restarts the camera from a new position, looking at the player. The usual distance limits still apply. The
// tilt is taken from the angle to the world's z axis instead of the horizontal plane, so the camera often ends
// up at a different height than newLocation. Unless bForceUpdate is set, nothing happens while the camera is
// resetting or rotating.
void TCamComOmniNavigation::AdjustLocation(const TVector& newLocation, bool bForceUpdate) // FUNCTION: SHH 0x10828930 // PC materializes the dot product before MACos, as in TickReset.
{
	if (bForceUpdate || (!InDebugMode() && !IsResetting() && !IsRotating()))
	{
		ResetVars();
		location = oldLocation = newLocation;
		ASSERTMSG((location).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", location.x, location.y, location.z, __LINE__, __FILE__));

		TVector view = (playerFocus - location).Normal();
		float dot = TVector(0.0f, 0.0f, 1.0f) ^ view; pitch = MACos(dot);
		UpdateCameraDistance(location);

		ASSERTMSG((view).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", view.x, view.y, view.z, __LINE__, __FILE__));
		SnapCamera(view);
	}
}



// Restarts the camera with the position and direction of newMatrix. The focus is placed in front of it, as far
// away as the player is. Unless bForceUpdate is set, nothing happens while the camera is resetting or rotating.
void TCamComOmniNavigation::AdjustMatrix(const TMatrix4& newMatrix, bool bForceUpdate) // FUNCTION: SHH 0x10828dc0
{	ASSERTMSG((newMatrix.rl).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newMatrix.rl.x, newMatrix.rl.y, newMatrix.rl.z, __LINE__, __FILE__));
	if (bForceUpdate || (!InDebugMode() && !IsResetting() && !IsRotating()))
	{
		ResetVars();


		location = oldLocation = newMatrix.rl;
		camDistance = (location - playerFocus).Length(); ASSERTMSG(MValidFloat(camDistance), TString("Invalid cam distance computed (%.6f), location=<%8.5f, %8.5f, %8.5f>, focus=<%8.5f, %8.5f, %8.5f>", camDistance, location.x, location.y, location.z, playerFocus.x, playerFocus.y, playerFocus.z));
		absolutePlayerFocus = playerFocus = focus = location + (newMatrix.rz * camDistance);

		pitch = -MASin(newMatrix.rz.y);

		ASSERTMSG((newMatrix.rz).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newMatrix.rz.x, newMatrix.rz.y, newMatrix.rz.z, __LINE__, __FILE__));
		SnapCamera(newMatrix.rz);
	}
}


// Reads the player's transform for this frame, with the position at which the player is drawn. Uses the
// identity matrix if there is no player.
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

// Sets the camera distance to that between newLocation and the player, kept from 4 to the wanted distance.
void TCamComOmniNavigation::UpdateCameraDistance(const TVector& newLocation) // FUNCTION: SHH 0x10829620
{
	ASSERTMSG((location).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", location.x, location.y, location.z, __LINE__, __FILE__));
	ASSERTMSG((newLocation).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newLocation.x, newLocation.y, newLocation.z, __LINE__, __FILE__));
	camDistance = MathMax(4.0f, MathMin(GetCameraDistance(), (newLocation - playerFocus).Length()));


	ASSERTMSG(MValidFloat(camDistance), TString("Cam distance %.2f invalid:  (%.4f) <%8.5f, %8.5f, %8.5f> <%8.5f, %8.5f, %8.5f>", camDistance, GetCameraDistance(), newLocation.x, newLocation.y, newLocation.z, playerFocus.x, playerFocus.y, playerFocus.z));
}

// Returns the camera distance outside of combat: the current one, kept between 85 and 120 percent of the
// "cameraDistance" setting. Looking down allows a larger distance, looking up a smaller one.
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


// Returns the standard distance. Combat has no base distance of its own.
float TCamComOmniNavigation::GetCombatCameraDistance() // FUNCTION: SHH 0x10829bb0 // Verify the original unused combat-distance default.
{
	float combatCameraDistance = 70.0f; // RULE-EXCEPTION: R17, retail initializes this default before returning the standard camera distance.
	return GetStandardCameraDistance();
}



// Returns the wanted distance from the player, at least 4. It blends from the standard to the combat distance
// as enemies come into play, and makes up for the focus being shifted toward them.
float TCamComOmniNavigation::GetCameraDistance() // FUNCTION: SHH 0x10829be0
{
	float scalar = MMin(combatRatio, cameraModifier);
	float dist = MMax(1.0f, GetStandardCameraDistance() * (1.0f - scalar) + combatDistance * scalar);

	TVector L = focus - playerFocus;
	TVector D = (location - playerFocus).Normal();
	float d = L ^ D;
	float l2 = L ^ L;
	float m2 = l2 - d * d;

	float toCircum2 = dist * dist - m2;
	if (toCircum2 > 0.0f)
		dist = d + sqrtf(toCircum2);
	ASSERTMSG(MValidFloat(dist), TString("Dist float invalid! (%.3f)  toCircum=%.3f  Standard=%.3f  combatDistance=%.3f  scalar=%.3f   focus=<%8.5f, %8.5f, %8.5f>  playerfocus=<%8.5f, %8.5f, %8.5f>  location=<%8.5f, %8.5f, %8.5f>", dist, toCircum2, GetStandardCameraDistance(), combatDistance, scalar, focus.x, focus.y, focus.z, playerFocus.x, playerFocus.y, playerFocus.z, location.x, location.y, location.z));
	return MMax(4.0f, dist);
}



// Returns the camera position that belongs to a focus point at the current distance and pitch, on the side
// where oldLocation is. If oldLocation is directly above or below the focus, the position is behind the player.
TVector TCamComOmniNavigation::CalcNewLocation(const TVector& newFocus, const TVector& oldLocation) // FUNCTION: SHH 0x1082a180
{	ASSERTMSG((newFocus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newFocus.x, newFocus.y, newFocus.z, __LINE__, __FILE__));
	ASSERTMSG((oldLocation).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", oldLocation.x, oldLocation.y, oldLocation.z, __LINE__, __FILE__));






	TVector pitchOrient(0.0f, 0.0f, 1.0f);
	float pitchAngle = pitch; SpinViewAroundX(pitchAngle, pitchOrient); ASSERTMSG((pitchOrient).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pitchOrient.x, pitchOrient.y, pitchOrient.z, __LINE__, __FILE__));
	TVector currentOrient = newFocus - oldLocation;
	if (currentOrient.LengthHoriz() < 0.1f)
		currentOrient = playerMat.rz;
	ASSERTMSG((currentOrient).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", currentOrient.x, currentOrient.y, currentOrient.z, __LINE__, __FILE__));
	ASSERT(currentOrient.LengthHoriz() > 0);
	currentOrient *= pitchOrient.LengthHoriz() / currentOrient.LengthHoriz();
	currentOrient.y = pitchOrient.y;

	ASSERTMSG(MValidFloat(camDistance), TString("camDistance invalid : %6.2f", camDistance));
	TVector newLocation = newFocus - currentOrient * camDistance;
	ASSERTMSG((newLocation).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newLocation.x, newLocation.y, newLocation.z, __LINE__, __FILE__));
	return newLocation;
}



// Moves the camera for one frame and switches it on if needed. Without a player nothing moves. Always returns
// true.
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
































// Returns the name of this camera mode.
TString TCamComOmniNavigation::Description() // FUNCTION: SHH 0x1082aaf0
{
	return TString("OmniNavigationMode");
}


// Updates how much the combat framing may shift the view. The value drops toward 0 when the camera is very
// close to the player or doesn't face the player, and rises toward 1 otherwise.
void TCamComOmniNavigation::CalcPlayerToCameraModifier() // FUNCTION: SHH 0x1082ab20
{
	float modifier = 0.0f;
	TVector toCamera = playerFocus - location;
	float distanceRatio = MMax(1.0f, toCamera ^ m_worldMat.rz) / (IStandard->base.pIF->pDynamicParams->cameraDistance * 0.5f);
	if (toCamera.Normalize() != 0.0f)
	{
		float facing = MMax(0.0f, (toCamera ^ m_worldMat.rz) / 0.75f);
		modifier = MMin(1.0f, MMin(facing * facing, distanceRatio * distanceRatio));
	}

	cameraModifier += (modifier - cameraModifier) * 0.2f;
}

// Returns how far the view may tilt, in degrees. The range is wider in the swimming state, which no character
// has. While enemies are tracked, it depends on the camera's distance and is at most 40 either way.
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


// Moves the focus height smoothly to 85 percent of the player's height, or 35 units below that while the player
// is knocked down. The first call after a reset sets it at once. bForceUseCylinder is ignored.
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
			headFocusOffset += (targetOffset - headFocusOffset) * MMin(0.5f, timeScalar * 0.1f);


	}
}



// Returns the point on the player to look at: the drawn position, raised by the smoothed focus height.
TVector TCamComOmniNavigation::GetAbsolutePlayerFocus() // FUNCTION: SHH 0x1082b100
{
	TVector position = playerMat.rl;
	position.y += headFocusOffset;
	return position;
}


// Sets the "fov" console variable at once, not blended. The renderer's field of view is separate.
void TCamComOmniNavigation::SetFOV(float rFOV) // FUNCTION: SHH 0x1082b1a0 // Verify the dynamic FOV and desired FOV stores.
{
	IStandard->base.pIF->pDynamicParams->fov = rFOV;
	desiredFOV = rFOV;
}



// Blends the "fov" console variable toward desiredFOV. The renderer's field of view is separate.
void TCamComOmniNavigation::AdjustFOV() // FUNCTION: SHH 0x1082b1e0
{

	float fov = IStandard->base.pIF->pDynamicParams->fov;
	IStandard->base.pIF->pDynamicParams->fov = fov + (desiredFOV - fov) * MMin(0.5f, timeScalar * 0.2f);
}



// Does nothing.
void TCamComOmniNavigation::DumpDebug(unsigned int stage, float v) // FUNCTION: SHH 0x1082b290
{
}









// Updates the enemies that the camera tracks, and takes the focus shift and the distance from them. The wanted
// field of view also grows with their spread, by up to 30 degrees, but the renderer doesn't use it.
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




















// Computes where the camera should be in this frame. It follows the player and whatever the player stands on,
// and applies the combat framing, the player's input and a running reset. If something blocks the view, the
// camera moves in front of it or swings to the side with more room. bForceMoveFocus is ignored.
void TCamComOmniNavigation::AdjustCamera(bool bForceMoveFocus) // FUNCTION: SHH 0x1082b500
{



	ICharacter* pPlayer = GetCharTarget();
	if (!pPlayer)
		return;









	TVector oldFocus = playerFocus; // unused
	oldLocation = location;
	float oldCamDistance = camDistance; // unused
	float oldPitch = pitch; // unused












	TVector playerMovement(0.0f, 0.0f, 0.0f);



	bool bParentMoved = false;




	parentMovement.Zero();

	IObject* pParent = pPlayer->Hier_GetParent();

	if (pParent && pPlayer->m_parentMovement.IsNonZero())
	{

		bParentMoved = true;

		parentMovement = pPlayer->m_parentMovement;
		pPlayer->m_parentMovement.Zero();
	}

































	CalcHeadFocusOffset(false);
	CalcPlayerToCameraModifier();
	CombatAdjust();
	ControlCamera();
	TickReset();
	DumpDebug(0, 0.0f);

	TVector newAbsolutePlayerFocus = GetAbsolutePlayerFocus();
	bool bMoveFocus = true; // never cleared: the focus always follows the player
	if (bMoveFocus)
	{
		bfocusLocked = false;
		playerMovement = newAbsolutePlayerFocus - absolutePlayerFocus - parentMovement;
		absolutePlayerFocus = newAbsolutePlayerFocus;
	}

	playerFocus += parentMovement;
	float focusScale = (1.0f - cameraModifier) * 2.0f + 1.0f;
	playerFocus += (absolutePlayerFocus - playerFocus) * MathMin(0.5f, MathMin(0.5f, timeScalar * 0.3f) * focusScale * timeScalar);

	focus = playerFocus + combatFocusOffset * MathMin(combatRatio, cameraModifier);


	ASSERTMSG((location).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", location.x, location.y, location.z, __LINE__, __FILE__));
	float newDistance = GetCameraDistance();
	camDistance = newDistance;








	location = CalcNewLocation(playerFocus, location);








	if (!InDebugMode())
	{
		unsigned char eIS = pPlayer ? (unsigned char)pPlayer->QueryInputStreamId() : INPUT_STREAM_0;
		bool bPlayerMoving = TGO::GetControl(7, eIS) > 0.2f;
		TVector move = g_vZero;
		if (bPlayerMoving)
		{
			move = playerMovement;
			move.y = 0.0f;
		}





		location += move + parentMovement;
	}



	stuckInLimbo--;
	stuckInLimbo = MMax(0, stuckInLimbo);

























	bool bHitWall = false;

	TVector newFocus = playerFocus;
	TVector newLocation = location;

	bool bFastMove = playerMovement.Length() > timeScalar * 0.5f;

	TCollision first;
	bool bHit = false;
	unsigned int collisionMask = 0x6001c;
	if (!InDebugMode())
	{
		float radius = 8.0f;
		bHit = TGO::TestCollision_LineTrace(first, newFocus, newLocation, radius, collisionMask, NULL, NULL);
		if (bHit)
		{
			float hitDist = (newLocation - newFocus).Length() * first.t;
			float oldDist = (newFocus - oldLocation).Length();
			float minDist = IStandard->base.pIF->pDynamicParams->cameraDistance * 0.3f;
			if (minDist >= hitDist && resetRate <= 0.02f)
				ResetReset();

			TVector strafe = newLocation;
			strafe = first.contactPoint + first.normal * 0.01f;






			if ((bBossFight | bPlayerRotating) || IsResetting() || bParentMoved)
			{
				TCollision coll;


				newLocation += (strafe - newLocation) * MathMin(0.5f, timeScalar * 0.3f);

				if (hitDist < oldDist || TGO::TestCollision_LineTrace(coll, newFocus, newLocation, radius, collisionMask, NULL, NULL))


					newLocation = strafe;
			}
			else
			{
				bool bStrafe = false;






				bool bReversing = bFastMove && ((newFocus - newLocation).Normal() ^ playerMovement.Normal()) < -0.7f;
				bool bFacingWall = (first.normal ^ (first.contactPoint - newFocus).Normal()) > -0.7f;

				TVector hitPoint = newFocus + (newLocation - newFocus) * first.t;
				bool bInFront = ((oldLocation - hitPoint) ^ first.normal) >= 0.0f;


				if (bInFront)
				{
					if (bReversing && bFacingWall)
					{



						newLocation += first.normal * (((first.contactPoint - newLocation) ^ first.normal) + 0.01f);
						float maxMove = playerMovement.Length() * 1.1f;
						float moved = (newLocation - oldLocation).Length();
						if (moved > 0.0f && moved > maxMove)
							newLocation = first.contactPoint + (newLocation - first.contactPoint) * (maxMove / moved);

						ASSERTMSG((first.contactPoint).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", first.contactPoint.x, first.contactPoint.y, first.contactPoint.z, __LINE__, __FILE__));
						ASSERTMSG((newLocation).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newLocation.x, newLocation.y, newLocation.z, __LINE__, __FILE__));
						if (TGO::TestCollision_LineTrace(first, first.contactPoint, newLocation, radius, collisionMask, NULL, NULL))
							newLocation = first.contactPoint + first.normal * 0.01f;
					}
					else
						newLocation = first.contactPoint + first.normal * 0.01f;
				}
				else
					bStrafe = true;










































				if (bStrafe)
				{
					static TVector oldRotImpact;

					bool bRight = false;

					if (forceRotRate.x != 0.0f && (newFocus - oldRotImpact).LengthSquared() < (newFocus - first.contactPoint).LengthSquared() && stuckInLimbo < 4)

						bRight = forceRotRate.x < 0.0f;

					else
					{
						oldRotImpact = first.contactPoint;

						TVector left, right;

						left = right = newLocation - newFocus;

						SpinViewAroundY(-0.25f, left);
						SpinViewAroundY(0.25f, right);


						TCollision collLeft;


						ASSERTMSG((newFocus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", newFocus.x, newFocus.y, newFocus.z, __LINE__, __FILE__));
						ASSERTMSG((left).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", left.x, left.y, left.z, __LINE__, __FILE__));
						ASSERTMSG((right).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", right.x, right.y, right.z, __LINE__, __FILE__));
						TGO::TestCollision_LineTrace(collLeft, newFocus, left + newFocus, 0.0f, collisionMask, NULL, NULL);

						TCollision collRight;
						TGO::TestCollision_LineTrace(collRight, newFocus, right + newFocus, 0.0f, collisionMask, NULL, NULL);
						bRight = collLeft.t > collRight.t;
					}


					if (bRight)
					{
						if (forceRotRate.x > 0.0f)
							forceRotRate.x = 0.0f;
						forceRotRate.x -= timeScalar * 0.04f * 0.3f;
					}
					else
					{
						if (forceRotRate.x < 0.0f)
							forceRotRate.x = 0.0f;
						forceRotRate.x += timeScalar * 0.04f * 0.3f;
					}
					forceRotRate.x = MClamp(forceRotRate.x, -MathMin(0.5f, timeScalar * 0.1f), MathMin(0.5f, timeScalar * 0.1f));
					bHitWall = true;
					ResetReset();
				}
			}
			UpdateCameraDistance(newLocation);
			location = CalcNewLocation(playerFocus, newLocation);
			UpdateCameraDistance(location);
		}
	}

















































	bLastHitWall = bHit;





	if (bHitWall)
		forceRotRate.x -= forceRotRate.x * MathMin(0.5f, timeScalar * 0.1f);
	else
		forceRotRate.x -= forceRotRate.x * MathMin(0.5f, timeScalar * 0.1f) * 1.5f;


}



// Moves the real camera toward loc and foc and builds its matrix. Without bSnap the position is smoothed, and
// the focus only follows once it is more than 10 units off. A low camera looks at a slightly higher point.
void TCamComOmniNavigation::SetCamera(TVector& loc, TVector& foc, bool bSnap) // FUNCTION: SHH 0x1082e8f0 -- blocked by TVector::Normal() inlined in StdMathVector.h (retail calls Normal())
{
	TVector l = loc;
	TVector f = foc;
	ICharacter* pChar = GetCharTarget();
	if (pChar && !bSnap && !InDebugMode())
	{
		float alpha = 1.0f;
		float dist = (playerFocus - location).Length();
		if (dist < 80.0f)
		{
			alpha = MMax(0.0f, dist - 20.0f) / 60.0f;
			alpha *= alpha;
		}
		TVector move = l - m_worldMat.rl;
		if (parentMovement.IsNonZero() && move.IsNonZero())
		{
			TVector dir = move.Normal();
			float dot = parentMovement ^ dir;
			if (dot > 0.0f)
				m_worldMat.rl += dir * dot;
		}
		float smooth = MMin(0.5f, timeScalar * 0.3f);
		TVector smoothPos = m_worldMat.rl + (l - m_worldMat.rl) * smooth;
		l = smoothPos;
		FindValidVantagePoint();
		TVector focusDiff = f - m_worldFocus;
		float focusDist = focusDiff.Length();
		if (focusDist < 10.0f)
			f = m_worldFocus;
		else
			f = f - focusDiff * (10.0f / focusDist);
		float pitchAdj = MMin(0.0f, pitch - 0.13f) * 40.0f;
		upAdjust += (pitchAdj - upAdjust) * 0.05f;
		f.y -= pitchAdj;
	}
	m_worldMat = ConstructLookatMatrix(l, f, m_worldMat, false);
	m_worldFocus = f;
	m_worldPosition = l;
}
















































































// Meant to swing the camera toward open space when a wall presses it against the player in combat, using eight
// test lines around the player. It never gets that far: bBossFight is set whenever enemies are tracked, and
// that ends the function early.
void TCamComOmniNavigation::FindValidVantagePoint() // FUNCTION: SHH 0x1082ef90 -- exact when TVector::Normal's body is not visible (retail calls it; StdMathVector.h's body expands)
{


	if (!bLastHitWall || (bBossFight | bPlayerRotating) || IsResetting())
		return;


	if (!bTrackingEnemies)
		return;


	ICharacter* pChar = GetCharTarget();
	if (!pChar || !pChar->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
		return;


	if (camDistance > 50.0f)
		return;

	struct TTraceLine
	{
		TVector trace;
		TVector n;
		float t;
	};



	TTraceLine traceLines[8];
	TVector dir(0.0f, 0.0f, 1.0f);
	TVector ave = (location - playerFocus).Normal() * -0.2f;
	float best = 0.0f; int bestIdx = 0; TCollision coll;
	ASSERTMSG((playerFocus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (playerFocus).x, (playerFocus).y, (playerFocus).z, __LINE__, __FILE__));
	for (int i = 0; i < 8; ++i)
	{
		coll.Reset();
		if (!TGO::TestCollision_LineTrace(coll, playerFocus, playerFocus + dir * 80.0f, 0.0f, 0x6001c, 0, 0))
			coll.t = 1.0f;

		traceLines[i].t = coll.t;
		traceLines[i].trace = dir;
		traceLines[i].n = coll.normal;

		if (coll.t > best)
		{
			best = coll.t;
			bestIdx = i;
		}
		ave += dir * -coll.t;


		SpinViewAroundY(3.14159265f / 4.0f, dir);
	}
	if (ave.Normalize() == 0.0f)
		return;
	SetReset(0.03f, &ave);
}

// Turns and tilts the camera with the player's stick or mouse input, within the pitch limits. The sliding
// state, which no character has, would swing the camera behind the player unless the player turns it.
void TCamComOmniNavigation::ControlCamera() // FUNCTION: SHH 0x1082f760
{
	TVector moveInput;
	TVector2 rotInput;
	TVector2 fovZoom;
	float rotSpeed = 1.0f;
	ICharacter* pPlayer = GetCharTarget();

	if (!pPlayer)
		return;



	unsigned char eIS = pPlayer ? (unsigned char)pPlayer->QueryInputStreamId() : INPUT_STREAM_0; // unused: GetCameraInput reads INPUT_STREAM_COUNT
	ICameraControlManager* pManager = TGO::GetCameraManager();


	pManager->GetCameraInput(m_bUsingMouse, moveInput, rotInput, fovZoom, false, !TGO::InTimeFreezeMode(), INPUT_STREAM_COUNT);
	if (!m_bUsingMouse)
	{
		if (rotInput.y > -0.4f && rotInput.y < 0.4f)
			rotInput.y = 0.0f;
		else if (rotInput.y < 0.0f)
			rotInput.y += 0.4f;
		else
			rotInput.y -= 0.4f;
		rotInput.x *= MAbs(rotInput.x);
		rotInput.y *= MAbs(rotInput.y);
	}
	else
	{
		rotInput.x *= IStandard->base.pIF->pDynamicParams->rMouseSpeed * 0.8f + 0.2f;
		rotInput.y *= IStandard->base.pIF->pDynamicParams->rMouseSpeed * 0.8f + 0.2f;
	}











	rotSpeed = 0.7f;

	bool bAiming = pPlayer->pScriptData->pState->GetCurrentStateId() == 64; // unused
	bool bState128 = pPlayer->pScriptData->pState->GetCurrentStateId() == 128;
	bool bMoving = pPlayer->IsMoving(false);
	bool bState32 = pPlayer->pScriptData->pState->GetCurrentStateId() == 32; // unused
	bool bFalling = pPlayer->pState->IsCurCategory(_sqcat_falling);




	TVector view = -GetViewVector();


	bPlayerRotating = rotInput.x != 0.0f || rotInput.y != 0.0f;
	bool bForcePitch = false; // never set: the faster pitch tween below is dead code



	desiredPitch = 0.13f;
	if (bState128 || (desiredPitch == 1.0f && bFalling)) // desiredPitch was just set to 0.13f, so only bState128 decides
		desiredPitch = 1.0f;
	else if (bTrackingEnemies)
		desiredPitch = 0.25f;




	if (!IsResetting())
	{
		if (bState128)
			SetReset(0.08f, NULL);
		if (InDebugMode() || (bMoving && resetRate <= 0.02f) || bPlayerRotating)
			ResetReset();
		else
			timeSinceInput += time;
	}
	float pitchScale = pitch - 0.13f < 0.0f ? 0.4f : 1.0f;


	rotInput.x *= timeScalar * 0.04f * rotSpeed;
	rotInput.y *= timeScalar * 0.04f * rotSpeed * pitchScale;












































































	rotRate += rotInput;
	if (!m_bUsingMouse)
	{
		rotRate.x = MClamp(rotRate.x, -MMin(0.5f, timeScalar * 0.1f) * rotSpeed, MMin(0.5f, timeScalar * 0.1f) * rotSpeed);
		rotRate.y = MClamp(rotRate.y, -MMin(0.5f, timeScalar * 0.1f) * rotSpeed, MMin(0.5f, timeScalar * 0.1f) * rotSpeed);
	}
	else
	{
		rotRate.x = MClamp(rotRate.x, -MMin(0.5f, timeScalar * 0.4f) * rotSpeed, MMin(0.5f, timeScalar * 0.4f) * rotSpeed);
		rotRate.y = MClamp(rotRate.y, -MMin(0.5f, timeScalar * 0.4f) * rotSpeed * 0.6f, MMin(0.5f, timeScalar * 0.4f) * rotSpeed * 0.6f);
	}
	if (rotRate.x < -0.000001f || rotRate.x > 0.000001f)
		rotRate.x -= rotRate.x * MMin(0.5f, timeScalar * 0.25f);
	else
		rotRate.x = 0.0f;
	if (rotRate.y < -0.000001f || rotRate.y > 0.000001f)
		rotRate.y -= rotRate.y * MMin(0.5f, timeScalar * 0.25f);
	else
		rotRate.y = 0.0f;
	if (bPlayerRotating)
		forceRotRate.x = 0.0f;
	else if (forceRotRate.x > -0.001f && forceRotRate.x < 0.001f)
		forceRotRate.x = 0.0f;
	else if ((forceRotRate.x < -0.001f && rotRate.x > 0.001f) || (forceRotRate.x > 0.001f && rotRate.x < -0.001f))
		rotRate.x = 0.0f;
	float spin = rotRate.x + forceRotRate.x;




	if (!m_bUsingMouse)
		spin = MClamp(spin, -MMin(0.5f, timeScalar * 0.1f), MMin(0.5f, timeScalar * 0.1f));
	else
		spin = MClamp(spin, -MMin(0.5f, timeScalar * 0.4f), MMin(0.5f, timeScalar * 0.4f));

	if (spin != 0.0f)
		SpinViewAroundY(spin, view);
	float minPitch, maxPitch;
	GetMinMaxPitch(minPitch, maxPitch);



	if (pPlayer->m_health.isDead || pPlayer->pState->IsCurCategory(_sqcat_knockdown, _sqcat_knockedfacedown))
		minPitch = 0.0f;
	float newPitch = MClamp(pitch - rotRate.y, minPitch * 0.017453292f, maxPitch * 0.017453292f);

	if (pitch < minPitch) // compares radians with the degree limits
		pitch = MMax(pitch - rotRate.y, pitch + (newPitch - pitch) * MMin(0.5f, timeScalar * 0.2f));
	else
		pitch = newPitch;


	if (pitch > maxPitch)
		pitch = MMin(pitch - rotRate.y, pitch + (newPitch - pitch) * MMin(0.5f, timeScalar * 0.2f));
	else
		pitch = newPitch;


	if (!bPlayerRotating && (bState128 || bMoving || bForcePitch))
		pitch -= (pitch - desiredPitch) * (bForcePitch ? MMin(0.5f, timeScalar * 0.2f) : MMin(0.5f, timeScalar * 0.04f));














	location = CalcNewLocation(playerFocus, playerFocus + view);
}



// Not implemented: always returns false.
bool TCamComOmniNavigation::IsTargetInvisible(IObject* pObj) // FUNCTION: SHH 0x10831200
{
	return false;
}













// Starts at 0 and takes duration seconds to go all the way to 1.
TCosAccel::TCosAccel(float duration) // FUNCTION: SHH 0x10831210
{
	Init(duration);
}


// Goes back to 0 and sets how many seconds the way to 1 takes.
void TCosAccel::Init(float duration) // FUNCTION: SHH 0x10831230
{
	t = 0.0f;
	durRecip = static_cast<float>(1.0 / duration);
}


// Returns the eased value from 0 to 1, which changes slowly at both ends.
float TCosAccel::GetValue() // FUNCTION: SHH 0x10831270
{
	return (MCos(t * 3.14159265f) - 1.0f) * -0.5f;
}


// Moves toward 1. Returns true once the end is reached.
bool TCosAccel::TweenIn(float elapsed) // FUNCTION: SHH 0x108312c0
{
	t = MMin(1.0f, t + elapsed * durRecip);
	return t == 1.0;
}


// Moves back toward 0. Returns true once it is there.
bool TCosAccel::TweenOut(float elapsed) // FUNCTION: SHH 0x10831360
{
	t = MMax(0.0f, t - elapsed * durRecip);
	return t == 0.0;
}

// Starts to track a character. Its pull on the camera begins at 0 and takes about trackSpeed seconds to grow.
// Update() speeds this up while the character comes closer to the player, and slows or reverses it while the
// character moves away.
TEnemyFocus::TEnemyFocus(ICharacter* pCharacter, const TVector& hub, float trackSpeed) // FUNCTION: SHH 0x10831400
	: charId(pCharacter->GetID()), bTracking(true)
{

	accel.Init(trackSpeed);
	location.Zero();
	focus = location;
	UpdateLocation(pCharacter, 1.0f);
	oldDistance = GetRelDistance(hub);
}


// Returns the distance between the tracked character and hub.
float TEnemyFocus::GetRelDistance(const TVector& hub) // FUNCTION: SHH 0x108314c0
{
	return (location - hub).Length();
}

// Writes the tracking state of this character to the log.
void TEnemyFocus::DumpDebug() // FUNCTION: SHH 0x108314f0
{
	Log(TString("%d T:%.2f  V:%.2f  OD:%.2f  Foc[%.2f %.2f %.2f] ID:%d", bTracking, accel.t, accel.GetValue(), oldDistance, focus.x, focus.y, focus.z, charId));
}

// Reads the character's position and moves the focus toward its eyes by the fraction latency. 1 jumps there at
// once.
void TEnemyFocus::UpdateLocation(ICharacter* pCharacter, float latency) // FUNCTION: SHH 0x10831610
{
	TVector offset(g_vZero);




	location = pCharacter->Mtx_GetPosition() + offset;
	focus += (TGO::GetEyeLocation(pCharacter) + offset - focus) * latency;
}



// Lets the character's pull on the camera grow again.
void TEnemyFocus::TurnOnTracking() // FUNCTION: SHH 0x108316e0
{
	bTracking = true;
}

// Fades the character's pull in, or out if it is dropped or moves away fast. False once a dropped one is gone.
bool TEnemyFocus::Update(float elapsed, const TVector& hub, bool bTrack, bool bBossFight, bool bCombatArena) // FUNCTION: SHH 0x10831700
{
	if (elapsed > 0.0f)
	{

		if (!bTrack)
			bTracking = false;

		ICharacter* pChar = GetChar();
		if (pChar)
			UpdateLocation(pChar, MMin(0.5f, elapsed * 6.0f));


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



// Returns the tracked character, or null if it is gone or disabled.
ICharacter* TEnemyFocus::GetChar() // FUNCTION: SHH 0x108318f0
{
	return static_cast<ICharacter*>(TGO::GetObject(charId, false));
}


// Returns the way from center to the character's eyes, scaled by how far its pull has faded in.
TVector TEnemyFocus::GetFocusOffset(const TVector& center) // FUNCTION: SHH 0x10831910
{
	return (focus - center) * accel.GetValue();
}

// Always returns true: the line of sight is not tested.
bool TEnemyFocus::InLOS(const TVector& target) // FUNCTION: SHH 0x10831960
{
	TCollision collision; // constructed but unused: retail keeps no line-of-sight trace here
	ASSERTMSG((target).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", target.x, target.y, target.z, __LINE__, __FILE__));
	ASSERTMSG((focus).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", focus.x, focus.y, focus.z, __LINE__, __FILE__));

	return true;



}

// Returns whether the character is close enough to track, using bossRange in a combat arena. False if it is
// gone or the player is dead.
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





// Empties the list. The combat framing as a whole fades in over initSpeed seconds, and each new character over
// about _trackSpeed seconds, depending on how it moves.
void TEnemyArray::Init(float initSpeed, float _trackSpeed) // FUNCTION: SHH 0x10831b80
{
	trackTimer = 0.0f;
	trackSpeed = _trackSpeed;
	accel.Init(initSpeed);
	Reset();
}


// Returns how many characters are being tracked, without those that are fading out.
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

// Writes the list, its fade state and its bounding sphere to the log.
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

// Updates the tracked characters and every 0.2 seconds looks for others near the player, friends included.
// Returns true while any is tracked. Levels marked as "no action" track nobody. A character that is fading out
// is not picked up again until it has left the list, because only a copy is changed.
bool TEnemyArray::Tick(float elapsed, ICharacter* pPlayer, const TVector& focus, const TVector& viewLocation) // FUNCTION: SHH 0x10831e80
{
	ILevelProperties* pProps = ILevelProperties::GetGlobalInstance();
	if (!pProps)
		return false;

	TVector offset(g_vZero);
	TVector hub = pPlayer->Mtx_GetPosition() + offset;
	bool bNoCombatCamera = pProps->m_noActionLevel;
	float range = IStandard->base.pIF->pDynamicParams->cameraCombatRange;
	float bossRange = range;
	bool bBossFight = false;

	TProximity combatProximityBigChar(hub, range * 1.2f, 80.0f);
	TProximity combatProximityBigBoss(hub, bossRange * 1.2f, 200.0f);

	for (int i = 0; i < Length(); ++i)
	{
		TEnemyFocus& enemy = At(i);
		bool bShouldTrack = enemy.ShouldCameraTrack(pPlayer, combatProximityBigChar, combatProximityBigBoss, false);
		bool bInLOS = bShouldTrack && (TGO::Rand(1.0f) > 0.1f || enemy.InLOS(focus));
		if (!enemy.Update(elapsed, hub, !bNoCombatCamera && bShouldTrack && bInLOS, bBossFight, false))
		{
			Remove(i);
			--i;
		}
	}

	if (!bNoCombatCamera)
	{
		trackTimer -= elapsed;
		if (trackTimer <= 0.0f)
		{
			trackTimer = 0.2f;
			TProximity combatProximitySmallChar(hub, range, 60.0f);
			TProximity combatProximitySmallBoss(hub, bossRange, 160.0f);

			dTempList.Clear();
			TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dTempList), combatProximitySmallBoss, ICharacter::GetClassScriptDef(), true, ~0U, false);

			for (int i = 0; i < dTempList.Length(); ++i)
			{
				ICharacter* pChar = dTempList.At(i);
				if (!pChar)
					continue;
				if (pPlayer != pChar)
				{
					int idx = FindChar(pChar);
					if (idx == -1)
					{
						TEnemyFocus newEnemy(pChar, hub, trackSpeed);
						if (newEnemy.ShouldCameraTrack(pPlayer, combatProximitySmallChar, combatProximitySmallBoss, false) && newEnemy.InLOS(focus))
							Add(newEnemy);
					}
					else if (!(*this)[idx].bTracking)
					{
						TEnemyFocus enemy = At(idx); // NOTE: original modifies a local copy instead of At(idx).
						if (enemy.ShouldCameraTrack(pPlayer, combatProximitySmallChar, combatProximitySmallBoss, false) && enemy.InLOS(focus))
							enemy.TurnOnTracking();
					}
				}
			}
		}
	}

	UpdateSphere(sphere, focus, false);
	int active = GetActiveEnemies();
	if (active > 0)
		accel.TweenIn(elapsed);
	else
		accel.TweenOut(elapsed);
	return active > 0;
}




























// Computes a sphere that starts at center and grows to take in the tracked characters, each as far as it has
// faded in. bBossesOnly has no real effect: it only leaves out characters that no longer exist.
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




// Returns the shift from focus to a point that centers the player and all tracked characters from left to
// right. The point is as far away and as high as the sphere around them, so the shift is not only sideways.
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










// Does nothing: objects that block the view are not faded.
void TEnemyArray::FadeLOSBrushes(float elapsed, const TVector& viewLocation, bool bCombatArena) // FUNCTION: SHH 0x10832bf0
{
}




















// Checks if the tracked characters can see a camera position. Returns 1 if one of them can. Otherwise returns
// the largest part of the way that is free, with the point of the obstacle in outVector, or 0 if nobody is
// tracked.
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




// Returns the character's index in the list, or -1 if it is not there.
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

// FUNCTION: SHH 0x108362a0 ??1?$TArray@UTEnemyFocus@@@@UAE@XZ

// FUNCTION: SHH 0x108363b0 ?OnHeapSwitch@?$TArray@UTEnemyFocus@@@@UAEXXZ

// FUNCTION: SHH 0x108363f0 ?OnHeapReset@?$TArray@UTEnemyFocus@@@@UAEXXZ

// FUNCTION: SHH 0x108364d0 ?Remove@?$TArray@UTEnemyFocus@@@@QAE_NH@Z

// FUNCTION: SHH 0x10836600 ??_G?$TArray@UTEnemyFocus@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10836640 ?At@?$TArray@UTEnemyFocus@@@@QAEAAUTEnemyFocus@@H@Z

