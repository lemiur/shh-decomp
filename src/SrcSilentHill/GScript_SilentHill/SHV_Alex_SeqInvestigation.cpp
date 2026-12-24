// SHV_Alex_SeqInvestigation.cpp
#include "SHV_AlexCharacter.h"



// Alex's pose while he investigates a workbench, held in a loop. Sets the right stick to pick the focus points,
// but the stick only does that in a puzzle that reads it.
short sq_idx_Alex_Investigation_Enter_WorkBench;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, "Alex_Investigation_Enter_WorkBench", sq_idx_Alex_Investigation_Enter_WorkBench) // FUNCTION: SHH 0x108f66e0

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_WorkBench) // FUNCTION: SHH 0x108f6730
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 5;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 5;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_WorkBench) // FUNCTION: SHH 0x108f67b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6870
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f6890







	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f68e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f6900
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_WorkBench, char_script_Alex) // FUNCTION: SHH 0x108f6920

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_WorkBench)




// Alex's pose for the slider puzzle on the desk. It uses the workbench animations with a narrow 30 degree view,
// and the right stick picks the focus points.
short sq_idx_Alex_Investigation_Enter_Desk_Slider_Puzzle;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, "Alex_Investigation_Enter_Desk_Slider_Puzzle", sq_idx_Alex_Investigation_Enter_Desk_Slider_Puzzle) // FUNCTION: SHH 0x108f6950

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle) // FUNCTION: SHH 0x108f69a0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 5;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 5;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle) // FUNCTION: SHH 0x108f6a20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6ae0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(30.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, -0.6f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f6b00








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f6b70
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f6b90
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle, char_script_Alex) // FUNCTION: SHH 0x108f6bb0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Desk_Slider_Puzzle)




// Alex's pose for investigating a toilet tub, with a 40 degree view. Unlike most investigation poses it is not
// marked as looping.
short sq_idx_Alex_Investigation_Enter_ToiletTub;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, "Alex_Investigation_Enter_ToiletTub", sq_idx_Alex_Investigation_Enter_ToiletTub) // FUNCTION: SHH 0x108f6be0

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_ToiletTub) // FUNCTION: SHH 0x108f6c30
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "inv_toilettub_neutral_idle, INV_Toilet_9_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_ToiletTub) // FUNCTION: SHH 0x108f6ca0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6d60
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.InvestigationCamera_SetFOV(40.0f, 0.0f);
		c.SetupNPoseBlendRatios(0.0f, 0.0f);

		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f6d80


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f6de0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f6e00
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_ToiletTub, char_script_Alex) // FUNCTION: SHH 0x108f6e20

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_ToiletTub)




// Alex stands in front of a keypad, with a 30 degree view. The left stick picks the focus points on a grid.
short sq_idx_Alex_Investigation_Enter_Keypad_Standing;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, "Alex_Investigation_Enter_Keypad_Standing", sq_idx_Alex_Investigation_Enter_Keypad_Standing) // FUNCTION: SHH 0x108f6e50

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Keypad_Standing) // FUNCTION: SHH 0x108f6ea0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_KeyPad_Idle, INV_KeyPad_9_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Keypad_Standing) // FUNCTION: SHH 0x108f6f20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f6fe0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(30.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(16, 0);) // FUNCTION: SHH 0x108f7000








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7060
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7080
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Keypad_Standing, char_script_Alex) // FUNCTION: SHH 0x108f70a0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Keypad_Standing)




// Alex stands in front of an X-ray viewer. Keeps the camera's field of view and the way of picking focus
// points.
short sq_idx_Alex_Investigation_Enter_XRay_Standing;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, "Alex_Investigation_Enter_XRay_Standing", sq_idx_Alex_Investigation_Enter_XRay_Standing) // FUNCTION: SHH 0x108f70d0

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_XRay_Standing) // FUNCTION: SHH 0x108f7120
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "INV_Xray_Idle, INV_Xray_blend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_XRay_Standing) // FUNCTION: SHH 0x108f7190
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7250
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SetupNPoseBlendRatios(0.0f, 0.0f);
		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f7270




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f72b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f72d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_XRay_Standing, char_script_Alex) // FUNCTION: SHH 0x108f72f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_XRay_Standing)




// Alex's pose for the coffin puzzle, with a 45 degree view. The right stick picks the focus points.
short sq_idx_Alex_Investigation_Enter_CoffinPuzzle;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, "Alex_Investigation_Enter_CoffinPuzzle", sq_idx_Alex_Investigation_Enter_CoffinPuzzle) // FUNCTION: SHH 0x108f7320

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_CoffinPuzzle) // FUNCTION: SHH 0x108f7370
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "inv_coffinpuzzle_idle, inv_coffinpuzzle_9pointblend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_CoffinPuzzle) // FUNCTION: SHH 0x108f73e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f74a0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(45.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f74c0








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7520
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7540
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_CoffinPuzzle, char_script_Alex) // FUNCTION: SHH 0x108f7560

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_CoffinPuzzle)




// Alex's pose in front of a bookshelf, held in a loop. Sets the right stick to pick the focus points, but the
// stick only does that in a puzzle that reads it.
short sq_idx_Alex_Investigation_Enter_Bookshelf;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, "Alex_Investigation_Enter_Bookshelf", sq_idx_Alex_Investigation_Enter_Bookshelf) // FUNCTION: SHH 0x108f7590

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Bookshelf) // FUNCTION: SHH 0x108f75e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Bookshelf) // FUNCTION: SHH 0x108f7660
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7720
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(18, 0);) // FUNCTION: SHH 0x108f7740







	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7790
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f77b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Bookshelf, char_script_Alex) // FUNCTION: SHH 0x108f77d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Bookshelf)



// Alex looks at the cross he has found, with a wide 80 degree view. It borrows the bookshelf animations, and
// the left stick picks focus points on a grid.
short sq_idx_Alex_Investigation_Enter_FoundCross;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, "Alex_Investigation_Enter_FoundCross", sq_idx_Alex_Investigation_Enter_FoundCross) // FUNCTION: SHH 0x108f7800

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_FoundCross) // FUNCTION: SHH 0x108f7850
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_FoundCross) // FUNCTION: SHH 0x108f78d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7990
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(80.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(16, 0);) // FUNCTION: SHH 0x108f79b0








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7a10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7a30
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_FoundCross, char_script_Alex) // FUNCTION: SHH 0x108f7a50

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_FoundCross)



// Alex's pose at the iron curtain, borrowed from the coffin puzzle. The view is a wide 80 degrees and the left
// stick picks focus points by direction.
short sq_idx_Alex_Investigation_Enter_IronCurtain;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, "Alex_Investigation_Enter_IronCurtain", sq_idx_Alex_Investigation_Enter_IronCurtain) // FUNCTION: SHH 0x108f7a80

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_IronCurtain) // FUNCTION: SHH 0x108f7ad0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "inv_coffinpuzzle_idle, inv_coffinpuzzle_9pointblend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_IronCurtain) // FUNCTION: SHH 0x108f7b50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7c10
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(80.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, -0.6f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(17, 0);) // FUNCTION: SHH 0x108f7c30








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7ca0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7cc0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_IronCurtain, char_script_Alex) // FUNCTION: SHH 0x108f7ce0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_IronCurtain)





// Alex's pose at a table, borrowed from the workbench but with fewer blend poses. The view is 30 degrees and
// the left stick picks focus points on a grid.
short sq_idx_Alex_Investigation_Enter_Table;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_Table, char_script_Alex, "Alex_Investigation_Enter_Table", sq_idx_Alex_Investigation_Enter_Table) // FUNCTION: SHH 0x108f7d10

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_Table) // FUNCTION: SHH 0x108f7d60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_Table) // FUNCTION: SHH 0x108f7de0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f7ea0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(30.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, 0.0f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(16, 0);) // FUNCTION: SHH 0x108f7ec0








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f7f20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_Table, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f7f40
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_Table, char_script_Alex) // FUNCTION: SHH 0x108f7f60

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_Table)





// Alex looks at a wall, in the pose of the X-ray viewer but with a wide 80 degree view. The left stick picks
// focus points by direction.
short sq_idx_Alex_Investigation_Enter_WallLook;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, "Alex_Investigation_Enter_WallLook", sq_idx_Alex_Investigation_Enter_WallLook) // FUNCTION: SHH 0x108f7f90

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_WallLook) // FUNCTION: SHH 0x108f7fe0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_Xray_Idle, INV_Xray_blend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_WallLook) // FUNCTION: SHH 0x108f8060
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f8120
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(80.0f, 0.1f); c.SetupNPoseBlendRatios(0.0f, 0.5f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(17, 0);) // FUNCTION: SHH 0x108f8140








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f81b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WallLook, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f81d0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_WallLook, char_script_Alex) // FUNCTION: SHH 0x108f81f0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_WallLook)



// Alex's pose at the bench with the knife. Same animations as the workbench, but it leaves the way of picking
// focus points as it is.
short sq_idx_Alex_Investigation_Enter_KnifeBench;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, "Alex_Investigation_Enter_KnifeBench", sq_idx_Alex_Investigation_Enter_KnifeBench) // FUNCTION: SHH 0x108f8220

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_KnifeBench) // FUNCTION: SHH 0x108f8270
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);



	m_animName = "INV_WorkBench_Neutral_Idle_v2, INV_WorkBench_13_PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 5;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 5;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_KnifeBench) // FUNCTION: SHH 0x108f82f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f83b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.SetupNPoseBlendRatios(0.0f, 0.0f);
		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f83d0




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f8410
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f8430
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_KnifeBench, char_script_Alex) // FUNCTION: SHH 0x108f8450

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_KnifeBench)





// Second pose for the bench with the knife, borrowed from the bookshelf. The view is 60 degrees and the left
// stick picks focus points by direction.
short sq_idx_Alex_Investigation_Enter_KnifeBench2;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, "Alex_Investigation_Enter_KnifeBench2", sq_idx_Alex_Investigation_Enter_KnifeBench2) // FUNCTION: SHH 0x108f8480

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_KnifeBench2) // FUNCTION: SHH 0x108f84d0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;



SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_KnifeBench2) // FUNCTION: SHH 0x108f8540
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f8600
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.InvestigationCamera_SetFOV(60.0f, 0.0f); c.SetupNPoseBlendRatios(0.0f, -0.8f); c.UpdateBlendRatio(0, 1.0f); c.SendMessageToInvestigation(17, 0);) // FUNCTION: SHH 0x108f8620








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f8690
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f86b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_KnifeBench2, char_script_Alex) // FUNCTION: SHH 0x108f86d0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_KnifeBench2)



// Alex's pose at the wheel of fate, borrowed from the bookshelf, with a wide 80 degree view.
short sq_idx_Alex_Investigation_Enter_WheelOfFate;
SCRIPT_SEQUENCE(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, "Alex_Investigation_Enter_WheelOfFate", sq_idx_Alex_Investigation_Enter_WheelOfFate) // FUNCTION: SHH 0x108f8700

SCRIPT_SEQUENCE_INIT(seq_Alex_Investigation_Enter_WheelOfFate) // FUNCTION: SHH 0x108f8750
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);



	m_animName = "INV_BookShelf_Idle, INV_BookShelf_9PoseBlend";
	m_style = 10;
	m_stylePoseCounts[0] = 3;
	m_stylePoseCounts[1] = 3;
	m_stylePoseCounts[2] = 3;
	m_stylePoseCounts[3] = 3;
	m_pPoseViewSightBoneName = "bind_sight";
SCRIPT_SEQUENCE_EVENTS(seq_Alex_Investigation_Enter_WheelOfFate) // FUNCTION: SHH 0x108f87d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f8890
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.InvestigationCamera_SetFOV(80.0f, 0.0f);
		c.SetupNPoseBlendRatios(0.0f, -0.6f);


		c.UpdateBlendRatio(0, 1.0f);) // FUNCTION: SHH 0x108f88b0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), ) // FUNCTION: SHH 0x108f8910
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f8930
SCRIPT_SEQUENCE_TICK(seq_Alex_Investigation_Enter_WheelOfFate, char_script_Alex) // FUNCTION: SHH 0x108f8950

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Investigation_Enter_WheelOfFate)
