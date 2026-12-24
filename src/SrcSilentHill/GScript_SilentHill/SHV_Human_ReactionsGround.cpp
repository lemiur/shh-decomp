// SHV_Human_ReactionsGround.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"














// The character lies on his back for a moment (65 ticks), then gets up. The player can shorten it with a button
// or the stick. With no health left he goes to OnBack_Dead instead.
short sq_idx_OnBack_Idle;
SCRIPT_SEQUENCE(seq_OnBack_Idle, char_script_Human, "OnBack_Idle", sq_idx_OnBack_Idle) // FUNCTION: SHH 0x10b9b820
SCRIPT_SEQUENCE_INIT(seq_OnBack_Idle) // FUNCTION: SHH 0x10b9b870
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnBack";
SCRIPT_SEQUENCE_EVENTS(seq_OnBack_Idle) // FUNCTION: SHH 0x10b9b8a0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9ba00
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_OnBack_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10b9ba20



	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10b9ba70

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b9baa0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10b9bac0 // FUNCTION: SHH 0x10b9bae0
SCRIPT_SEQUENCE_TICK(seq_OnBack_Idle, char_script_Human) // FUNCTION: SHH 0x10b9bb00
	c.Melee_HandleGetUpSpeed();
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_OnBack_GetUp, 0, 10, false, 24); }

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_Idle)



// The character lies on his face for a moment (65 ticks), then gets up. The player can shorten it with a button
// or the stick. With no health left he goes to OnFront_Dead instead.
short sq_idx_OnFront_Idle;
SCRIPT_SEQUENCE(seq_OnFront_Idle, char_script_Human, "OnFront_Idle", sq_idx_OnFront_Idle) // FUNCTION: SHH 0x10b9bc30
SCRIPT_SEQUENCE_INIT(seq_OnFront_Idle) // FUNCTION: SHH 0x10b9bc80
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnFront";
SCRIPT_SEQUENCE_EVENTS(seq_OnFront_Idle) // FUNCTION: SHH 0x10b9bcb0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9be10
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_OnFront_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10b9be30



	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10b9be80

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b9beb0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10b9bed0 // FUNCTION: SHH 0x10b9bef0
SCRIPT_SEQUENCE_TICK(seq_OnFront_Idle, char_script_Human) // FUNCTION: SHH 0x10b9bf10
	c.Melee_HandleGetUpSpeed();
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(34, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(63, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_OnFront_GetUp, 0, 10, false, 24); }

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_Idle)





// Death of a character who already lies on his back. If he holds the saw, it stalls. The death of Curtis is
// shown by an animated camera until frame 71.
short sq_idx_OnBack_Death;
SCRIPT_SEQUENCE(seq_OnBack_Death, char_script_Human, "OnBack_Death", sq_idx_OnBack_Death) // FUNCTION: SHH 0x10b9c040

SCRIPT_SEQUENCE_INIT(seq_OnBack_Death) // FUNCTION: SHH 0x10b9c090
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_d_onback";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_Death) // FUNCTION: SHH 0x10b9c0c0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9c220
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { if (c.nLastCameraID != c.ALX_OnBack_Death_CAM) { if (c.nLastCameraPath == 1) { c.nLastCameraPath = 0; } else { if (c.nLastCameraPath == 0) { c.nLastCameraPath = 1; } } } c.AnimCam_PreferLastPath(c.ALX_OnBack_Death_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10b9c240


















	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9c330
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b9c350
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TFrameRangeCondition condition(71, 71, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.AnimCam_Stop(); }) // FUNCTION: SHH 0x10b9c370


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TFrameRangeCondition condition(72, -1, -1), ) // FUNCTION: SHH 0x10b9c3b0
SCRIPT_SEQUENCE_TICK(seq_OnBack_Death, char_script_Human) // FUNCTION: SHH 0x10b9c3d0

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_Death)



// Death of a character who already lies on his face. If he holds the saw, it stalls. Curtis gets an animated
// camera until frame 71, unless the one for this death is already running.
short sq_idx_OnFront_Death;
SCRIPT_SEQUENCE(seq_OnFront_Death, char_script_Human, "OnFront_Death", sq_idx_OnFront_Death) // FUNCTION: SHH 0x10b9c400

SCRIPT_SEQUENCE_INIT(seq_OnFront_Death) // FUNCTION: SHH 0x10b9c450
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_d_onfront";

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_Death) // FUNCTION: SHH 0x10b9c480
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9c5e0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f) && c.nLastCameraID != c.ALX_OnFront_Death_CAM) { if (c.nLastCameraPath == 1) { c.nLastCameraPath = 0; } else { if (c.nLastCameraPath == 0) { c.nLastCameraPath = 1; } } c.AnimCam_PreferLastPath(c.ALX_OnFront_Death_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10b9c600
















	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9c6f0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b9c710
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TFrameRangeCondition condition(71, 71, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.AnimCam_Stop(); }) // FUNCTION: SHH 0x10b9c730


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TFrameRangeCondition condition(72, -1, -1), ) // FUNCTION: SHH 0x10b9c770
SCRIPT_SEQUENCE_TICK(seq_OnFront_Death, char_script_Human) // FUNCTION: SHH 0x10b9c790

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_Death)








// The character lies dead on his back. After about 120 ticks the animation is frozen. The normal death
// animation stays off while this plays.
short sq_idx_OnBack_Dead;
SCRIPT_SEQUENCE(seq_OnBack_Dead, char_script_Human, "OnBack_Dead", sq_idx_OnBack_Dead) // FUNCTION: SHH 0x10b9c7c0

SCRIPT_SEQUENCE_INIT(seq_OnBack_Dead) // FUNCTION: SHH 0x10b9c810
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_Dead) // FUNCTION: SHH 0x10b9c840
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9c9a0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9c9c0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9c9e0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b9ca00
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10b9ca20
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10b9ca40

SCRIPT_SEQUENCE_TICK(seq_OnBack_Dead, char_script_Human) // FUNCTION: SHH 0x10b9ca70

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_Dead)

// The character lies dead on his face. After about 120 ticks the animation is frozen. The normal death
// animation stays off while this plays.
short sq_idx_OnFront_Dead;
SCRIPT_SEQUENCE(seq_OnFront_Dead, char_script_Human, "OnFront_Dead", sq_idx_OnFront_Dead) // FUNCTION: SHH 0x10b9caa0

SCRIPT_SEQUENCE_INIT(seq_OnFront_Dead) // FUNCTION: SHH 0x10b9caf0
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnFront";

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_Dead) // FUNCTION: SHH 0x10b9cb20
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9cc80
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9cca0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9ccc0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b9cce0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10b9cd00
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10b9cd20

SCRIPT_SEQUENCE_TICK(seq_OnFront_Dead, char_script_Human) // FUNCTION: SHH 0x10b9cd50

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_Dead)






// The character is hit while he lies on his back. If the hit kills him, he goes to OnBack_Death at frame 41,
// for Curtis with an animated camera. Otherwise he gets up: Order soldiers at normal speed, everyone else fast.
short sq_idx_R_OnBack;
SCRIPT_SEQUENCE(seq_R_OnBack, char_script_Human, "R_OnBack", sq_idx_R_OnBack) // FUNCTION: SHH 0x10b9cd80

SCRIPT_SEQUENCE_INIT(seq_R_OnBack) // FUNCTION: SHH 0x10b9cdd0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_r_onback_v2";
	m_speed = 1.45f;

SCRIPT_SEQUENCE_EVENTS(seq_R_OnBack) // FUNCTION: SHH 0x10b9ce20
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9d040
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9d060

	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9d080
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.AI_GetCharClass() == 11) { c.Blend(sq_idx_OnBack_GetUp, 0, 10, false); } else { c.Blend(sq_idx_OnBack_GetUp_Fast, 0, 10, false); }) // FUNCTION: SHH 0x10b9d0a0





	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b9d0f0
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { int iCameraPath = 0; if (c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) >= 130.0) { iCameraPath = 2; } c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_OnBack_Death_CAM, iCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); c.nLastCameraID = c.ALX_OnBack_Death_CAM; }) // FUNCTION: SHH 0x10b9d110











	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(12, 40, -1), ) // FUNCTION: SHH 0x10b9d1d0
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(41, 41, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x10b9d1f0





	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b9d240
SCRIPT_SEQUENCE_TICK(seq_R_OnBack, char_script_Human) // FUNCTION: SHH 0x10b9d260

SCRIPT_SEQUENCE_INSTANCE(seq_R_OnBack)

// The character is hit while he lies on his face. If the hit kills him, he goes to OnFront_Death at frame 41,
// for Curtis with an animated camera. Otherwise he gets up as in R_OnBack.
short sq_idx_R_OnFront;
SCRIPT_SEQUENCE(seq_R_OnFront, char_script_Human, "R_OnFront", sq_idx_R_OnFront) // FUNCTION: SHH 0x10b9d290

SCRIPT_SEQUENCE_INIT(seq_R_OnFront) // FUNCTION: SHH 0x10b9d2e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_r_onfront_v2";

SCRIPT_SEQUENCE_EVENTS(seq_R_OnFront) // FUNCTION: SHH 0x10b9d320
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9d540
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9d560

	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9d580
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.AI_GetCharClass() == 11) { c.Blend(sq_idx_OnFront_GetUp, 0, 10, false); } else { c.Blend(sq_idx_OnFront_GetUp_Fast, 0, 10, false); }) // FUNCTION: SHH 0x10b9d5a0





	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b9d5f0
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_OnFront_Death_CAM, 0, 0.0f, 0.0f, false, ITP_NONE, false); c.nLastCameraID = c.ALX_OnFront_Death_CAM; }) // FUNCTION: SHH 0x10b9d610







	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(11, 40, -1), ) // FUNCTION: SHH 0x10b9d690
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(41, 41, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnFront_Death, 0, 10, false); }) // FUNCTION: SHH 0x10b9d6b0





	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b9d700
SCRIPT_SEQUENCE_TICK(seq_R_OnFront, char_script_Human) // FUNCTION: SHH 0x10b9d720

SCRIPT_SEQUENCE_INSTANCE(seq_R_OnFront)






// The character gets up from his back and turns around by 180 degrees. For the player it is shown by an
// animated camera.
short sq_idx_OnBack_GetUp_180;
SCRIPT_SEQUENCE(seq_OnBack_GetUp_180, char_script_Human, "OnBack_GetUp_180", sq_idx_OnBack_GetUp_180) // FUNCTION: SHH 0x10b9d750

SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp_180) // FUNCTION: SHH 0x10b9d7a0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack_Recovery_180";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp_180) // FUNCTION: SHH 0x10b9d7d0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9d8b0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_PlayPath(c.CAM_ALX_OnBack_Recovery_180, 0, 0.5f, 0.0f, false, ITP_LINEAR); }) // FUNCTION: SHH 0x10b9d8d0




	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9d940


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x10b9d970


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b9d990
SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp_180, char_script_Human) // FUNCTION: SHH 0x10b9d9b0

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp_180)

// The character gets up from his back; the player speeds it up by mashing buttons. He can defend himself from
// frame 55 on and no longer counts as knocked down from frame 80 on. AI characters who have been in reactions
// for half a second cannot be harmed meanwhile.
short sq_idx_OnBack_GetUp;
SCRIPT_SEQUENCE(seq_OnBack_GetUp, char_script_Human, "OnBack_GetUp", sq_idx_OnBack_GetUp) // FUNCTION: SHH 0x10b9d9e0

SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp) // FUNCTION: SHH 0x10b9da30
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack_Recovery";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp) // FUNCTION: SHH 0x10b9da60

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9dc30
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(0.5f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9dc50







	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.ClearImmunity(0);

		c.rGetUp_AnimSpeed = 1.0f; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b9dd00
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9dd50



	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10b9dd80
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(55, 79, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9dda0

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(80, 80, 0),
		c.Melee_OfferDefenses();
		c.SetSqCat(14, false);) // FUNCTION: SHH 0x10b9ddd0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(81, -1, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9de10

SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp, char_script_Human) // FUNCTION: SHH 0x10b9de40
	int iSeqTick = c.Sequence_GetTick(0); if (iSeqTick >= 0 && iSeqTick < 58) { c.Melee_HandleGetUpSpeed(); } else { c.Anim_SetSpeed(1.1f, 0); }




SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp)

// The character gets up from his face at normal speed; from frame 78 on he no longer counts as knocked face
// down. AI characters who have been in reactions for 2 seconds cannot be harmed meanwhile.
short sq_idx_OnFront_GetUp;
SCRIPT_SEQUENCE(seq_OnFront_GetUp, char_script_Human, "OnFront_GetUp", sq_idx_OnFront_GetUp) // FUNCTION: SHH 0x10b9dea0

SCRIPT_SEQUENCE_INIT(seq_OnFront_GetUp) // FUNCTION: SHH 0x10b9def0
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnFront_Recovery";

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_GetUp) // FUNCTION: SHH 0x10b9df20
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9e0a0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(2.0f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9e0c0







	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b9e170


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9e190


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(0, 77, -1), ) // FUNCTION: SHH 0x10b9e1c0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(78, 78, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10b9e1e0

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x10b9e210
SCRIPT_SEQUENCE_TICK(seq_OnFront_GetUp, char_script_Human) // FUNCTION: SHH 0x10b9e230

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_GetUp)


// Gets the character up from his back at 1.5 times normal speed; from frame 65 on he no longer counts as
// knocked down. AI characters who have been in reactions for 2 seconds cannot be harmed meanwhile.
short sq_idx_OnBack_GetUp_Fast;
SCRIPT_SEQUENCE(seq_OnBack_GetUp_Fast, char_script_Human, "OnBack_GetUp_Fast", sq_idx_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10b9e260

SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10b9e2b0
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10b9e2f0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9e470
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(2.0f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9e490







	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9e540


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b9e570


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10b9e590
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(65, 65, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10b9e5b0

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x10b9e5e0
SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10b9e600

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp_Fast)

// Gets the character up from his face at 1.5 times normal speed; from frame 54 on he no longer counts as
// knocked face down. The protection for AI characters is the same as in OnBack_GetUp_Fast.
short sq_idx_OnFront_GetUp_Fast;
SCRIPT_SEQUENCE(seq_OnFront_GetUp_Fast, char_script_Human, "OnFront_GetUp_Fast", sq_idx_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10b9e630

SCRIPT_SEQUENCE_INIT(seq_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10b9e680
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnFront_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10b9e6c0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9e840
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(2.0f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9e860








	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9e910


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b9e940


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10b9e960
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(54, 54, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10b9e980

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x10b9e9b0
SCRIPT_SEQUENCE_TICK(seq_OnFront_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10b9e9d0

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_GetUp_Fast)


// Quick recovery from the back with a handspring, the reward for a well-timed button press after a knockdown.
// From frame 48 on he no longer counts as knocked down, and from frame 77 on he can defend himself.
short sq_idx_OnBack_GetUp_Handspring;
SCRIPT_SEQUENCE(seq_OnBack_GetUp_Handspring, char_script_Human, "OnBack_GetUp_Handspring", sq_idx_OnBack_GetUp_Handspring) // FUNCTION: SHH 0x10b9ea00
SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp_Handspring) // FUNCTION: SHH 0x10b9ea50
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnBack_Recovery_Fast";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp_Handspring) // FUNCTION: SHH 0x10b9ea90
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9ec20
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9ec40

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b9ec70
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(48, 48, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10b9ec90

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(49, 76, -1), ) // FUNCTION: SHH 0x10b9ecc0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(77, -1, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9ece0
SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp_Handspring, char_script_Human) // FUNCTION: SHH 0x10b9ed10
SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp_Handspring)


// Quick recovery from the face with a handspring. From frame 57 on the character no longer counts as knocked
// face down, and from frame 77 on he can defend himself.
short sq_idx_OnFront_GetUp_Handspring;
SCRIPT_SEQUENCE(seq_OnFront_GetUp_Handspring, char_script_Human, "OnFront_GetUp_Handspring", sq_idx_OnFront_GetUp_Handspring) // FUNCTION: SHH 0x10b9ed40
SCRIPT_SEQUENCE_INIT(seq_OnFront_GetUp_Handspring) // FUNCTION: SHH 0x10b9ed90
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnFront_Recovery_Fast";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_OnFront_GetUp_Handspring) // FUNCTION: SHH 0x10b9edd0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9ef60
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9ef80

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(0, 56, -1), ) // FUNCTION: SHH 0x10b9efb0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(57, 57, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10b9efd0

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(58, 76, -1), ) // FUNCTION: SHH 0x10b9f000
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(77, -1, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9f020
SCRIPT_SEQUENCE_TICK(seq_OnFront_GetUp_Handspring, char_script_Human) // FUNCTION: SHH 0x10b9f050
SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_GetUp_Handspring)
