// SHV_Elle_SeqIMS.cpp
#include "SHV_ElleCharacter.h"
#include "AutoGenCharSeq.h"










// Elle stands on a chair with a stapler in her hand, idling. Goes on to Elle_Chair_Stand_Look at the end; the
// three chair clips form a loop. On leaving, the stapler is put away or deleted.
short sq_idx_Elle_Chair_Stand_Idle;
SCRIPT_SEQUENCE(seq_Elle_Chair_Stand_Idle, char_script_Elle, "Elle_Chair_Stand_Idle", sq_idx_Elle_Chair_Stand_Idle) // FUNCTION: SHH 0x109136c0

SCRIPT_SEQUENCE_INIT(seq_Elle_Chair_Stand_Idle) // FUNCTION: SHH 0x10913710
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_chairstand_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Chair_Stand_Idle) // FUNCTION: SHH 0x10913740
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10913820
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RenderBound_SetOffset(TVector(0.0f, 30.0f, 0.0f)); c.Inventory_EquipID(c.Weapon_GetID("M04_Stapler"), true, 0, 0);) // FUNCTION: SHH 0x10913840



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Inventory_GetPickupID(0) > 0) { c.Inventory_Pack(c.Weapon_GetID("M04_Stapler"), false); } else { c.Inventory_Delete("M04_Stapler"); } c.RenderBound_SetOffset(TVector(0.0f, 0.0f, 0.0f));) // FUNCTION: SHH 0x109138b0







	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Elle_Chair_Stand_Look, 0, 0, false);) // FUNCTION: SHH 0x10913940


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Idle, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913970
SCRIPT_SEQUENCE_TICK(seq_Elle_Chair_Stand_Idle, char_script_Elle) // FUNCTION: SHH 0x10913990

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Chair_Stand_Idle)


// Elle looks round from the chair, stapler in hand. Goes on to Elle_Chair_Stand_HeadShake.
short sq_idx_Elle_Chair_Stand_Look;
SCRIPT_SEQUENCE(seq_Elle_Chair_Stand_Look, char_script_Elle, "Elle_Chair_Stand_Look", sq_idx_Elle_Chair_Stand_Look) // FUNCTION: SHH 0x109139c0

SCRIPT_SEQUENCE_INIT(seq_Elle_Chair_Stand_Look) // FUNCTION: SHH 0x10913a10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_chairstand_look";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Chair_Stand_Look) // FUNCTION: SHH 0x10913a40
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10913b20
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RenderBound_SetOffset(TVector(0.0f, 30.0f, 0.0f)); c.Inventory_EquipID(c.Weapon_GetID("M04_Stapler"), true, 0, 0);) // FUNCTION: SHH 0x10913b40



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Inventory_GetPickupID(0) > 0) { c.Inventory_Pack(c.Weapon_GetID("M04_Stapler"), false); } else { c.Inventory_Delete("M04_Stapler"); } c.RenderBound_SetOffset(TVector(0.0f, 0.0f, 0.0f));) // FUNCTION: SHH 0x10913bb0







	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Elle_Chair_Stand_HeadShake, 0, 0, false);) // FUNCTION: SHH 0x10913c40


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_Look, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913c70
SCRIPT_SEQUENCE_TICK(seq_Elle_Chair_Stand_Look, char_script_Elle) // FUNCTION: SHH 0x10913c90

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Chair_Stand_Look)


// Elle shakes her head on the chair, stapler in hand. Goes back to Elle_Chair_Stand_Idle.
short sq_idx_Elle_Chair_Stand_HeadShake;
SCRIPT_SEQUENCE(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, "Elle_Chair_Stand_HeadShake", sq_idx_Elle_Chair_Stand_HeadShake) // FUNCTION: SHH 0x10913cc0

SCRIPT_SEQUENCE_INIT(seq_Elle_Chair_Stand_HeadShake) // FUNCTION: SHH 0x10913d10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_ell_chairstand_headshake";

SCRIPT_SEQUENCE_EVENTS(seq_Elle_Chair_Stand_HeadShake) // FUNCTION: SHH 0x10913d40
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10913e20
	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RenderBound_SetOffset(TVector(0.0f, 30.0f, 0.0f)); c.Inventory_EquipID(c.Weapon_GetID("M04_Stapler"), true, 0, 0);) // FUNCTION: SHH 0x10913e40



	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.Inventory_GetPickupID(0) > 0) { c.Inventory_Pack(c.Weapon_GetID("M04_Stapler"), false); } else { c.Inventory_Delete("M04_Stapler"); } c.RenderBound_SetOffset(TVector(0.0f, 0.0f, 0.0f));) // FUNCTION: SHH 0x10913eb0







	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Elle_Chair_Stand_Idle, 0, 0, false);) // FUNCTION: SHH 0x10913f40


	SCRIPT_SEQUENCE_EVENT(seq_Elle_Chair_Stand_HeadShake, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10913f70
SCRIPT_SEQUENCE_TICK(seq_Elle_Chair_Stand_HeadShake, char_script_Elle) // FUNCTION: SHH 0x10913f90

SCRIPT_SEQUENCE_INSTANCE(seq_Elle_Chair_Stand_HeadShake)


// Loop of Elle lying as if dead in the overturned police car. She cannot be hurt meanwhile.
short sq_idx_IMS_Elle_Car_UpsideDown;
SCRIPT_SEQUENCE(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, "IMS_Elle_Car_UpsideDown", sq_idx_IMS_Elle_Car_UpsideDown) // FUNCTION: SHH 0x10913fc0

SCRIPT_SEQUENCE_INIT(seq_IMS_Elle_Car_UpsideDown) // FUNCTION: SHH 0x10914010
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_ell_policecar_dead";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Elle_Car_UpsideDown) // FUNCTION: SHH 0x10914050
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TDummyCondition condition, ) // FUNCTION: SHH 0x10914110
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10914130

	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10914170


	SCRIPT_SEQUENCE_EVENT(seq_IMS_Elle_Car_UpsideDown, char_script_Elle, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10914190
SCRIPT_SEQUENCE_TICK(seq_IMS_Elle_Car_UpsideDown, char_script_Elle) // FUNCTION: SHH 0x109141b0

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Elle_Car_UpsideDown)
