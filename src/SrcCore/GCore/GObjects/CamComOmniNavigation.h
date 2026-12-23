#ifndef CAMCOMOMNINAVIGATION_H
#define CAMCOMOMNINAVIGATION_H

#include "CameraControlComponents.h"
#include "GOTypes.h"
#include "StdMathMatrix.h"

struct ICharacter;
struct TProximity;
struct TDebugDrawOptions;



// A value between 0 and 1 that moves back and forth along a cosine curve, so that it starts and stops gently.
struct TCosAccel
{
	TCosAccel() {}
	TCosAccel(float duration);
	void Init(float duration);
	float GetValue();
	bool TweenIn(float elapsed);
	bool TweenOut(float elapsed);

	float t;
	float durRecip;
};

// One character that the camera keeps in view during combat, with how strongly it pulls on the camera.
struct TEnemyFocus
{
	int charId;
	bool bTracking;
	TVector location;
	TVector focus;
	float oldDistance;
	TCosAccel accel;

	TEnemyFocus();
	TEnemyFocus(ICharacter* pCharacter, const TVector& hub, float trackSpeed);
	float GetRelDistance(const TVector& hub);
	void DumpDebug();
	void UpdateLocation(ICharacter* pCharacter, float latency);
	void TurnOnTracking();
	bool Update(float elapsed, const TVector& hub, bool bTrack, bool bBossFight, bool bCombatArena);
	ICharacter* GetChar();
	TVector GetFocusOffset(const TVector& center);
	bool InLOS(const TVector& target);
	bool ShouldCameraTrack(ICharacter* pPlayer, const TProximity& range, const TProximity& bossRange, bool bCombatArena);
};
// All characters that the camera keeps in view during combat, and a sphere around them.
struct TEnemyArray : public TArray<TEnemyFocus>
{
	float trackTimer;
	float trackSpeed;
	TCosAccel accel;
	TSphere sphere;
	TArray<IInstancePtr<ICharacter> > dTempList;


	// Starts empty. Call Init() before use, since the timers are not set here.
	TEnemyArray() {} // FUNCTION: SHH 0x10835f00
	void Init(float initSpeed, float _trackSpeed);
	int GetActiveEnemies();
	void DumpDebug();
	TVector GetCenter();

	float GetRadius() { return sphere.radius; }
	float GetTweenValue() { return accel.GetValue(); }
	bool Tick(float elapsed, ICharacter* pPlayer, const TVector& focus, const TVector& viewLocation);
	void UpdateSphere(TSphere& _sphere, const TVector& center, bool bBossesOnly);
	TVector GetFocusOffset(const TVector& focus, const TVector& viewLocation);
	void FadeLOSBrushes(float elapsed, const TVector& viewLocation, bool bCombatArena);
	float TestCameraLOS(const TVector& viewLocation, TVector& outVector);
	int FindChar(ICharacter* pCharacter);
};





// Third-person camera that follows the player, turns with the player's input, stays out of walls and shifts its
// view toward enemies in combat.
struct TCamComOmniNavigation : public TCameraControlComponentBase, public TControllerItemInterface<TCamComOmniNavigation>
{
	RTTI_DECLARE(TCamComOmniNavigation, TCameraControlComponentBase) // FUNCTION: SHH 0x10836060 // FUNCTION: SHH 0x10836090 // FUNCTION: SHH 0x10836110 // FUNCTION: SHH 0x10836140
	CAMERA_COMPONENT_XML_DECLARE("ComponentOmniNavigation") // FUNCTION: SHH 0x10836160
	TMatrix4 m_worldMat;
	TVector m_worldPosition;
	TVector m_worldFocus;
	float m_weight;
	bool m_isActive;
	bool m_inFirstPersonMode;
	bool m_bOrigLocked;
	TMatrix4 playerMat;
	TEnemyArray enemyArray;
	TVector absolutePlayerFocus;
	TVector playerFocus;
	TVector combatFocusOffset;
	TVector resetVector;
	TVector focus;
	TVector location;
	TVector oldLocation;
	TVector parentMovement;
	TVector addFocus;
	TVector2 rotRate;
	TVector2 forceRotRate;
	float timeSinceInput;
	float resetRate;
	float resetRateAccel;
	float camDistance;
	float combatDistance;
	float pitch;
	float desiredPitch;
	float lastResetAngle;
	float time;
	float timeScalar;
	float combatRatio;
	float focusRatio;
	float cameraModifier;
	float desiredFOV;
	float upAdjust;
	float headFocusOffset;
	int stuckInLimbo;
	bool bPlayerRotating;
	bool bLastHitWall;
	bool bfocusLocked;
	bool bTrackingEnemies;
	bool bBossFight;
	bool m_bUsingMouse;








	TCamComOmniNavigation();
	virtual ~TCamComOmniNavigation();
	bool IsResetting() { return resetRate != 0.0f; }
	bool IsRotating() { return rotRate.x != 0.0f || rotRate.y != 0.0f; }
	bool InDebugMode();
	ICharacter* GetCharTarget();
	// Draws no debug graphics.
	virtual void Render_Debug(const TDebugDrawOptions&) {} // FUNCTION: SHH 0x10836180
	TVector GetFocus();
	TVector GetViewVector();
	virtual void SnapCamera(const TVector& _dir);
	virtual void ResetVars();
	virtual void Activate(bool status);
	void ResetCamera(TVector* dir, bool bSnap, bool bFacePlayer, float rate);
	void SetReset(float rate, TVector* dir);
	void ResetReset();
	void TickReset();
	virtual void AdjustLocation(const TVector& newLocation, bool bForceUpdate);
	virtual void AdjustMatrix(const TMatrix4& newMatrix, bool bForceUpdate);
	void UpdatePlayerMat();
	void UpdateCameraDistance(const TVector& newLocation);
	float GetStandardCameraDistance();
	float GetCombatCameraDistance();
	float GetCameraDistance();
	TVector CalcNewLocation(const TVector& newFocus, const TVector& oldLocation);
	virtual void Tick(const TGTickParams& params) { Tick(params.elapsed); } // FUNCTION: SHH 0x10836190
	virtual bool Tick(float _elapsedTime);
	virtual TString Description();
	void CalcPlayerToCameraModifier();
	void GetMinMaxPitch(float& minPitch, float& maxPitch);
	void CalcHeadFocusOffset(bool bForceUseCylinder);
	TVector GetAbsolutePlayerFocus();
	void SetFOV(float rFOV);
	void AdjustFOV();
	void DumpDebug(unsigned int stage, float v);
	void CombatAdjust();
	void AdjustCamera(bool bForceMoveFocus);
	void SetCamera(TVector& loc, TVector& foc, bool bSnap);
	void FindValidVantagePoint();
	void ControlCamera();
	bool IsTargetInvisible(IObject* pObj);
	virtual void Init(ICameraControl* pOwner);
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
	// Returns the number by which cameras identify this kind of component.
	virtual int GetComponentId() const { return 17; } // FUNCTION: SHH 0x108361c0
	virtual void Trigger();
	virtual void Reset(TCamData& camData);
	virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime);
	virtual void GetDebugStrings(TArray<TColorString>& dStrings);
};

#endif
