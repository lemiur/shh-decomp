#ifndef ICHARACTERPHYSICS_H
#define ICHARACTERPHYSICS_H

#include "../../../Slayer/Standard/StdRTTI.h"

struct ICharacter;
struct TVector;
struct TMatrix4;
struct TEventParams_PostPhysics;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TDebugDrawOptions;
struct TWatchText;
struct TScriptMessage;
struct TCTweakUIAvatar;
template <class T> struct TArray;
namespace scripting { struct TSequence; }

enum TGCommitCharacterPhysicsType
{
	GCOMMIT_None = 0,
	GCOMMIT_GRAPPLEDEFEND = 1,
	GCOMMIT_MAGNET = 2,
	GCOMMIT_STALK = 3,
	GCOMMIT_WALLHUG = 4,
	GCOMMIT_UserType = 5,
	GCOMMIT_Count = 6
};



struct TCommitCharacterPhysics : public TRTTI /* +0x0 */
{
	ICharacter* pCharacter; /* +0x004 */









	RTTI_DECLARE(TCommitCharacterPhysics, TRTTI) // FUNCTION: SHH 0x106e98f0 // FUNCTION: SHH 0x106e9920 // FUNCTION: SHH 0x106e99c0 // FUNCTION: SHH 0x106e99f0





	TCommitCharacterPhysics(ICharacter* _pCharacter) : pCharacter(_pCharacter) { }
	virtual ~TCommitCharacterPhysics() { }

	virtual bool AllowWallBumping() { return false; } // FUNCTION: SHH 0x106e9a10
	virtual bool Tick(float) = 0;
	virtual void ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) { } // FUNCTION: SHH 0x106e9a20
	virtual bool DoGroundDropCheck() { return false; } // FUNCTION: SHH 0x106e9a30
	virtual bool FirstPersonIsValid() { return false; } // FUNCTION: SHH 0x106e9a40

	virtual void Event_PostPhysics(TEventParams_PostPhysics& physics) { } // FUNCTION: SHH 0x106e9a50


	virtual bool Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) { return false; } // FUNCTION: SHH 0x106e9a60

	virtual bool ChangeSequence(const scripting::TSequence* pNewSequence) { return true; } // FUNCTION: SHH 0x106e9a80

	virtual bool Removed() { return true; } // FUNCTION: SHH 0x106e9aa0
	virtual bool CharacterAlwaysVertical() { return true; } // FUNCTION: SHH 0x106e9ab0
	virtual TGCommitCharacterPhysicsType GetType() const = 0;
	virtual const char* Desc() = 0;


	virtual bool BlockVelocityChanges() { return false; } // FUNCTION: SHH 0x106e9ac0
	virtual void DoRenderFixup(TMatrix4& mPlayer) { } // FUNCTION: SHH 0x106e9ad0
	virtual bool WantRenderFixup() { return false; } // FUNCTION: SHH 0x106e9ae0
	virtual void PreAnimTranslation() { } // FUNCTION: SHH 0x106e9af0
	virtual void PostAnimTranslation() { } // FUNCTION: SHH 0x106e9b00
	virtual bool RequiresFixedTick() { return false; } // FUNCTION: SHH 0x106e9b10
	virtual bool RequiresBoneUpdates() { return false; } // FUNCTION: SHH 0x106e9b20
	virtual void HandleCapsulesBump(const TEventParams_Bump& params) { } // FUNCTION: SHH 0x106e9b30

	virtual void Render_Debug(const TDebugDrawOptions& options) { } // FUNCTION: SHH 0x106e9b40

	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, TVector& worldOrigin) { return false; } // FUNCTION: SHH 0x106e9b50
	virtual void Event_ReceivedMessage_Script(TScriptMessage* pMessage) { } // FUNCTION: SHH 0x106e9b70
	virtual bool OverrideCharFixTicking() { return false; } // FUNCTION: SHH 0x106e9b80

	virtual void Prop_TweakUI(TCTweakUIAvatar* pAvatar) { } // FUNCTION: SHH 0x106e9b90
}; // sizeof 0x8

#endif
