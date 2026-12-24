// SHV_Doctor_SeqCinematic.cpp
#include "SHV_DoctorCharacter.h"









// Loop of the doctor cutting himself with a scalpel, which is put in his hand at the start. Collision with the
// level is off meanwhile.
short sq_idx_CINE_Doctor_SelfMutilate;
SCRIPT_SEQUENCE(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, "CINE_Doctor_SelfMutilate", sq_idx_CINE_Doctor_SelfMutilate) // FUNCTION: SHH 0x109077a0

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_SelfMutilate) // FUNCTION: SHH 0x109077f0
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_SelfMutilate";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_SelfMutilate) // FUNCTION: SHH 0x10907840
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907900
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Phys_SetWorldCollision(false, true);

		c.Inventory_EquipID(c.IV.Scalpel_ID, true, 0, false);) // FUNCTION: SHH 0x10907920
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907960


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_SelfMutilate, char_script_Doctor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10907990
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_SelfMutilate, char_script_Doctor) // FUNCTION: SHH 0x109079b0

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_SelfMutilate)

// Loop of the doctor grieving in the graveyard, using frames 0 to 120 of the clip. Collision with the level is
// off.
short sq_idx_CINE_Doctor_Grieving_01;
SCRIPT_SEQUENCE(seq_CINE_Doctor_Grieving_01, char_script_Doctor, "CINE_Doctor_Grieving_01", sq_idx_CINE_Doctor_Grieving_01) // FUNCTION: SHH 0x109079e0

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_Grieving_01) // FUNCTION: SHH 0x10907a30
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_Graveyard_Grieving";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_Grieving_01) // FUNCTION: SHH 0x10907a80
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907b40
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetWorldCollision(false, true);) // FUNCTION: SHH 0x10907b60


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907b90


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_01, char_script_Doctor, TFrameRangeCondition condition(0, 120, -1), ) // FUNCTION: SHH 0x10907bc0
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_Grieving_01, char_script_Doctor) // FUNCTION: SHH 0x10907be0

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_Grieving_01)

// Loop of the doctor grieving in the graveyard, using the clip from frame 120 to its end. Collision with the
// level is off.
short sq_idx_CINE_Doctor_Grieving_02;
SCRIPT_SEQUENCE(seq_CINE_Doctor_Grieving_02, char_script_Doctor, "CINE_Doctor_Grieving_02", sq_idx_CINE_Doctor_Grieving_02) // FUNCTION: SHH 0x10907c10

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_Grieving_02) // FUNCTION: SHH 0x10907c60
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_Graveyard_Grieving";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_Grieving_02) // FUNCTION: SHH 0x10907cb0
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907d70
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetWorldCollision(false, true);) // FUNCTION: SHH 0x10907d90


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907dc0


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_02, char_script_Doctor, TFrameRangeCondition condition(120, -1, -1), ) // FUNCTION: SHH 0x10907df0
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_Grieving_02, char_script_Doctor) // FUNCTION: SHH 0x10907e10

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_Grieving_02)


// The grieving doctor sends someone away. Plays once, with the level collision off; nothing in it leads on.
short sq_idx_CINE_Doctor_Grieving_Dismissal;
SCRIPT_SEQUENCE(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, "CINE_Doctor_Grieving_Dismissal", sq_idx_CINE_Doctor_Grieving_Dismissal) // FUNCTION: SHH 0x10907e40

SCRIPT_SEQUENCE_INIT(seq_CINE_Doctor_Grieving_Dismissal) // FUNCTION: SHH 0x10907e90
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "DOC_Graveyard_Grieving_Dis";

SCRIPT_SEQUENCE_EVENTS(seq_CINE_Doctor_Grieving_Dismissal) // FUNCTION: SHH 0x10907ed0
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TDummyCondition condition, ) // FUNCTION: SHH 0x10907f90
	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_SetWorldCollision(false, true);) // FUNCTION: SHH 0x10907fb0


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_SetWorldCollision(true, true);) // FUNCTION: SHH 0x10907fe0


	SCRIPT_SEQUENCE_EVENT(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10908010
SCRIPT_SEQUENCE_TICK(seq_CINE_Doctor_Grieving_Dismissal, char_script_Doctor) // FUNCTION: SHH 0x10908030

SCRIPT_SEQUENCE_INSTANCE(seq_CINE_Doctor_Grieving_Dismissal)
