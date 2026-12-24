// SHV_Sepulcher_SeqGrapple.cpp
#include "SHV_SepulcherCharacter.h"
#include "SHV_SequenceCategories.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "ICameraAnim.h"




// The upright Sepulcher reaches out with the left arm to grab the player. The hand can catch from frame 44 to
// 51, at twice its normal thickness. The player can dodge roll back, left or right in ticks 18 to 39. A miss
// leads back to the normal behavior.
short sq_idx_Sepul_Grapple_Attempt;
SCRIPT_SEQUENCE(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, "Sepul_Grapple_Attempt", sq_idx_Sepul_Grapple_Attempt) // FUNCTION: SHH 0x10a741f0

SCRIPT_SEQUENCE_INIT(seq_Sepul_Grapple_Attempt) // FUNCTION: SHH 0x10a74240
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_animName = "sp_grappleattempt";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Grapple_Attempt) // FUNCTION: SHH 0x10a74280
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74460
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a74480


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(0, 43, -1), ) // FUNCTION: SHH 0x10a744b0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHand, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftHandIndex1, 2.0f, 1.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftForearmRoll1, 2.0f, 1.0f);) // FUNCTION: SHH 0x10a744d0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(45, 50, -1), ) // FUNCTION: SHH 0x10a74590
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHand, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftHandIndex1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftForearmRoll1, false);) // FUNCTION: SHH 0x10a745b0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Grapple_Attempt, char_script_Sepulcher, TFrameRangeCondition condition(52, -1, -1), ) // FUNCTION: SHH 0x10a74610
SCRIPT_SEQUENCE_TICK(seq_Sepul_Grapple_Attempt, char_script_Sepulcher) // FUNCTION: SHH 0x10a74630
	c.Melee_OfferPerfectDefense("DodgeRoll_BLR", 38, 39, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Grapple_Attempt)

// Lifts the grabbed player, with one of the grapple cameras picked at random. The player's own sequence starts
// the struggle that follows.
short sq_idx_GR_Sepul_GrappleLift;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, "GR_Sepul_GrappleLift", sq_idx_GR_Sepul_GrappleLift) // FUNCTION: SHH 0x10a74670
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleLift) // FUNCTION: SHH 0x10a746c0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplelift";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleLift) // FUNCTION: SHH 0x10a746f0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74790
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(false, true, true); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_SP_GrappleLift_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10a747b0



	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleLift, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a74810
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleLift, char_script_Sepulcher) // FUNCTION: SHH 0x10a74830

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleLift)

// Holds the struggling player and keeps the camera path of the lift. The player's own sequence decides what
// follows: more than 7 button presses free him, fewer lead to the finisher.
short sq_idx_GR_Sepul_GrappleStruggleLoop;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, "GR_Sepul_GrappleStruggleLoop", sq_idx_GR_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x10a74860
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x10a748b0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplestruggleloop";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x10a748e0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74980
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_SP_GrappleStruggleLoop_CAM); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x10a749a0







	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a74b00
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleStruggleLoop, char_script_Sepulcher) // FUNCTION: SHH 0x10a74b20

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleStruggleLoop)

// Throws the player down after a lost struggle and lets go of him at frame 50. Restarts the attack timer and
// returns to the normal behavior at the end.
short sq_idx_GR_Sepul_GrappleFinisher;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, "GR_Sepul_GrappleFinisher", sq_idx_GR_Sepul_GrappleFinisher) // FUNCTION: SHH 0x10a74b50
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleFinisher) // FUNCTION: SHH 0x10a74ba0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplefinisher";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleFinisher) // FUNCTION: SHH 0x10a74bd0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a74d30
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_SP_GrappleFinisher_CAM); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x10a74d50







	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release(); c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a74eb0





	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x10a74ef0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TFrameRangeCondition condition(50, 50, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10a74f10


	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a74f30
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleFinisher, char_script_Sepulcher) // FUNCTION: SHH 0x10a74f50

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleFinisher)

// Lets go of a player who has won the struggle. Restarts the attack timer and returns to the normal behavior at
// the end.
short sq_idx_GR_Sepul_GrappleRelease;
SCRIPT_SEQUENCE(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, "GR_Sepul_GrappleRelease", sq_idx_GR_Sepul_GrappleRelease) // FUNCTION: SHH 0x10a74f80
SCRIPT_SEQUENCE_INIT(seq_GR_Sepul_GrappleRelease) // FUNCTION: SHH 0x10a74fd0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "ga_sp_grapplerelease";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Sepul_GrappleRelease) // FUNCTION: SHH 0x10a75000
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a750c0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), TAnimatedCameraPotentialPathSet pathSet(c.GA_SP_GrappleRelease_CAM); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet);) // FUNCTION: SHH 0x10a750e0







	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release(); c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a75240




	SCRIPT_SEQUENCE_EVENT(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a75280
SCRIPT_SEQUENCE_TICK(seq_GR_Sepul_GrappleRelease, char_script_Sepulcher) // FUNCTION: SHH 0x10a752a0

SCRIPT_SEQUENCE_INSTANCE(seq_GR_Sepul_GrappleRelease)
