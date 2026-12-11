#ifndef SHV_ALEXSTATE_INVESTIGATION_H
#define SHV_ALEXSTATE_INVESTIGATION_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"

template <class T>
struct TScriptState_investigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 9,
	};

	TScriptState_investigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "investigation", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.Inventory_FadeDown(1.0f);
		c.Phys_ScaleMyGravity(0.0f);
		c.Phys_SetWorldCollision(false, true);
		c.FootLeveling_Enable(false);
		c.Nav_Reset();
		c.Phys_TurnOffAllCollisions();
		c.Flashlight_EnableParticleFogHighlighting(false, 0.5f);
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			_UI::IUIManager::Instance()->EnableCursor();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Inventory_FadeUp(0.5f);
		c.Phys_ScaleMyGravity(1.0f);
		c.Phys_SetWorldCollision(true, true);
		c.FootLeveling_Enable(true);
		c.Phys_RestoreCollisions();
		c.Flashlight_EnableParticleFogHighlighting(true, 0.3f);
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			_UI::IUIManager::Instance()->DisableCursor();
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (!c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && !c.Swarm_IsAnyAttachmentPointClaimed())
		{
			int iSequence = c.InvestigationGetSequenceIdx();
			c.Blend(iSequence, 0, 0, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return false;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		{ // R36: the X360 PDB records this inner scope (curseq, the LS_ flags and the packed controls); curseq and the LS_ flags are never read
			int curseq = c.CurSequence_GetIndex();

			if (c.InvestigationTransitionRequested())
			{
				int sq_idx = c.InvestigationGetSequenceIdx();
				c.Blend(sq_idx, 0, 0, false);
			}
			else
			{
				if ((c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) || c.Swarm_IsAnyAttachmentPointClaimed()) && !c.InvestigationNotActive())
				{
					c.InvestigationInterrupted();
					c.BlendFromCommittedState(-1, -1);
				}

				if (c.InvestigationNotActive())
				{
					if (c.IMS_IsUsingIMS(0))
						c.IMS_Use(c.idIMS, 0);
					else
					{
						c.BlendFromCommittedState(-1, 0);
						c.Command_FlushStream();
					}
				}

				if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
				{
					if (c.gbCommand_WasOn(49, 0, 0, 2))
					{
						c.Command_FlushStream();
						c.EatButtonInput(49);
						c.EatButtonInput(79);
						c.tExitInvestigationTimer = 60;
						c.InvestigationBack();
					}
					c.InvestigationInput(0, 0);
					return;
				}

				bool LS_U = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f);
				bool LS_D = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f);
				bool LS_L = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f);
				bool LS_R = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f);

				unsigned int BitPackedStickControls =
					(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f) ? 0x80 : 0)
					| (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f) ? 0x40 : 0)
					| (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f) ? 0x20 : 0)
					| (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f) ? 0x10 : 0)
					| (STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, 0.0f, 90.0f) ? 0x08 : 0)
					| (STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, 180.0f, 90.0f) ? 0x04 : 0)
					| (STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, -90.0f, 90.0f) ? 0x02 : 0)
					| (STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, 90.0f, 90.0f) ? 0x01 : 0);
				unsigned int BitPackedDPadControls =
					(c.gbCommand_WasOn(26, 0, 0, 2) ? 0x80 : 0)
					| (c.gbCommand_WasOn(27, 0, 0, 2) ? 0x40 : 0)
					| (c.gbCommand_WasOn(28, 0, 0, 2) ? 0x20 : 0)
					| (c.gbCommand_WasOn(29, 0, 0, 2) ? 0x10 : 0);

				if (c.gbCommand_WasOn(34, 0, 0, 2))
				{
					c.Command_IgnoreUntilReleased(34);
					c.InvestigationAction();
				}
				else if (c.gbCommand_WasOn(4, 0, 0, 2))
				{
					c.Command_IgnoreUntilReleased(4);
					c.InvestigationAction2();
				}
				else if (c.gbCommand_WasOn(6, 0, 0, 2))
				{
					c.Command_FlushStream();
					c.EatButtonInput(6);
					c.EatButtonInput(34);
					c.tExitInvestigationTimer = 60;
					c.InvestigationBack();
				}
				else if (BitPackedStickControls || BitPackedDPadControls)
					c.InvestigationInput(BitPackedStickControls, BitPackedDPadControls);
			}
		}
	}
};

#endif
