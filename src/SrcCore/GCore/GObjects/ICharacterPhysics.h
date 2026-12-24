#ifndef ICHARACTERPHYSICS_H
#define ICHARACTERPHYSICS_H

#include "StdRtti.h"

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

// Base class for a controller that takes over a character's movement for a while, such as the one that makes it
// follow its grapple partner.
struct TCommitCharacterPhysics : public TRTTI /* +0x0 */
{
	ICharacter* pCharacter; /* +0x004 */









	RTTI_DECLARE(TCommitCharacterPhysics, TRTTI) // FUNCTION: SHH 0x106e98f0 // FUNCTION: SHH 0x106e9920 // FUNCTION: SHH 0x106e99c0 // FUNCTION: SHH 0x106e99f0





	TCommitCharacterPhysics(ICharacter* _pCharacter) : pCharacter(_pCharacter) { }
	virtual ~TCommitCharacterPhysics() { }
	// Meant to let bumps into others push the character, but that code never runs. Not allowed by default.
	virtual bool AllowWallBumping() { return false; } // FUNCTION: SHH 0x106e9a10
	virtual bool Tick(float) = 0;
	virtual void ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) { } // FUNCTION: SHH 0x106e9a20
	virtual bool DoGroundDropCheck() { return false; } // FUNCTION: SHH 0x106e9a30
	virtual bool FirstPersonIsValid() { return false; } // FUNCTION: SHH 0x106e9a40
	// Called after each physics step. Does nothing by default.
	virtual void Event_PostPhysics(TEventParams_PostPhysics& physics) { } // FUNCTION: SHH 0x106e9a50

	// Called when the character touches something. Returning true removes the controller.
	virtual bool Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) { return false; } // FUNCTION: SHH 0x106e9a60
	// Called when the character has just switched to another sequence. Returning false removes the controller.
	virtual bool ChangeSequence(const scripting::TSequence* pNewSequence) { return true; } // FUNCTION: SHH 0x106e9a80
	// Called when the character lets go of the controller. Returning true lets the character delete it.
	virtual bool Removed() { return true; } // FUNCTION: SHH 0x106e9aa0
	virtual bool CharacterAlwaysVertical() { return true; } // FUNCTION: SHH 0x106e9ab0
	virtual TGCommitCharacterPhysicsType GetType() const = 0;
	virtual const char* Desc() = 0;

	// Returns true to stop scripts and animation events changing an AI character's velocity. Off by default.
	virtual bool BlockVelocityChanges() { return false; } // FUNCTION: SHH 0x106e9ac0
	virtual void DoRenderFixup(TMatrix4& mPlayer) { } // FUNCTION: SHH 0x106e9ad0
	virtual bool WantRenderFixup() { return false; } // FUNCTION: SHH 0x106e9ae0
	virtual void PreAnimTranslation() { } // FUNCTION: SHH 0x106e9af0
	virtual void PostAnimTranslation() { } // FUNCTION: SHH 0x106e9b00
	virtual bool RequiresFixedTick() { return false; } // FUNCTION: SHH 0x106e9b10
	virtual bool RequiresBoneUpdates() { return false; } // FUNCTION: SHH 0x106e9b20
	virtual void HandleCapsulesBump(const TEventParams_Bump& params) { } // FUNCTION: SHH 0x106e9b30
	// Draws debug aids for the controller. There are none by default.
	virtual void Render_Debug(const TDebugDrawOptions& options) { } // FUNCTION: SHH 0x106e9b40
	// Adds lines about the controller to the character's debug text. There are none by default.
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, TVector& worldOrigin) { return false; } // FUNCTION: SHH 0x106e9b50
	virtual void Event_ReceivedMessage_Script(TScriptMessage* pMessage) { } // FUNCTION: SHH 0x106e9b70
	virtual bool OverrideCharFixTicking() { return false; } // FUNCTION: SHH 0x106e9b80
	// Meant to add the controller's settings to the tweak menu, but nothing calls it.
	virtual void Prop_TweakUI(TCTweakUIAvatar* pAvatar) { } // FUNCTION: SHH 0x106e9b90
}; // sizeof 0x8

#endif
