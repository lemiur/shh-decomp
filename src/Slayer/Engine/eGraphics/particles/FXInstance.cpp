// FXInstance.cpp -- effect instance state and transforms

#include "FXInstance.h"
#include "StdAssert.h"















TFXInstance::TFXInstance() : m_ptmOffset(0), m_ptmFrozen(0), m_aCurrentState(FXINACTIVE), m_aNextState(FXNONE),
	m_fNextStateTime(0.0f), m_fScale(1.0f), m_fTimeToFreeze(-0.0001f), m_bPropUpdated(true), m_bHidden(false) // FUNCTION: SHH 0x10ff9eb0
{
}
// TFXInstance::~TFXInstance
TFXInstance::~TFXInstance() // FUNCTION: SHH 0x10ff9f50
{
	Cleanup();
}
// TFXInstance::Cleanup
void TFXInstance::Cleanup() // FUNCTION: SHH 0x10ff9fb0
{
	Reset(TMatrix4(false));
}
// TFXInstance::Reset
void TFXInstance::Reset(const TMatrix4& ptmParent) // FUNCTION: SHH 0x10ff9fe0
{
	if (m_ptmFrozen)
	{
		TMatrix4List::FreeMatrix(m_ptmFrozen);
	}

	m_ptmFrozen = 0;
	m_tmActive = ptmParent;
}
// TFXInstance::GetStateName
const char* TFXInstance::GetStateName(unsigned char aState) // FUNCTION: SHH 0x10ffa030
{
	switch (aState)
	{
		case FXNONE: return "FXNONE";
		case FXCHANGED: return "FXCHANGED";
		case FXACTIVATE: return "FXACTIVATE";
		case FXDEACTIVATE: return "FXDEACTIVATE";
		case FXFINISH: return "FXFINISH";
		case FXACTIVE: return "FXACTIVE";
		case FXINACTIVE: return "FXINACTIVE";
		case FXFINISHED: return "FXFINISHED";
		default: return "[UNKNOWN STATE]";
	}
}
// TFXInstance::Tick
int TFXInstance::Tick(float fTimeElapsed, const TMatrix4& ptmParent) // FUNCTION: SHH 0x10ffa0b0
{
	m_tmActive = ptmParent;
	return 0;
}
// TFXInstance::UpdateState
unsigned char TFXInstance::UpdateState(float fTimeElapsed) // FUNCTION: SHH 0x10ffa0e0
{
	if (m_fNextStateTime > 0.0f)
	{
		m_fNextStateTime -= fTimeElapsed;

		if (m_fNextStateTime <= 0.0f)
			ApplyNextState(m_aNextState);
	}

	if (m_fTimeToFreeze >= 0.0f)
	{
		m_fTimeToFreeze -= fTimeElapsed;
		if (m_fTimeToFreeze < 0.0f)
		{
			if (!m_ptmFrozen)
			{
				m_ptmFrozen = TMatrix4List::GetPoolPointerMgr()->Allocate();
				ASSERTMSG(m_ptmFrozen, TString("TFXInstance::UpdateState() - Failed to allocate drop-off matrix! (Increase limit: %d)", TMatrix4List::GetMax()));

				m_ptmFrozen->GetMatrix() = m_tmActive;
			}

			m_tmActive = m_ptmFrozen->GetMatrix();
		}
	}

	return m_aCurrentState;
}




// TFXInstance::SetTemplate
bool TFXInstance::SetTemplate(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffa2c0
{
	m_pTemplate = 0;
	Reset(TMatrix4(false));
	m_pTemplate = pTemplate;
	return true;
}
// TFXInstance::ApplyNextState
void TFXInstance::ApplyNextState(unsigned char state) // FUNCTION: SHH 0x10ffa320
{
	switch (state)
	{
		case FXACTIVATE:
			m_aCurrentState = FXACTIVE;
			m_aNextState = FXCHANGED;
			break;
		case FXDEACTIVATE:
			m_aCurrentState = FXINACTIVE;
			m_aNextState = FXCHANGED;
			break;
		case FXFINISH:
			m_aCurrentState = FXFINISHED;
			m_aNextState = FXCHANGED;
			break;
	}


}

// TFXInstance::ChangeState
void TFXInstance::ChangeState(unsigned char aState, float fTimeToChange) // FUNCTION: SHH 0x10ffa380
{
	ASSERTMSG(aState != FXACTIVE, TString("Invalid TFXInstance state passed in: %s!", GetStateName(FXACTIVE)));
	ASSERTMSG(aState != FXINACTIVE, TString("Invalid TFXInstance state passed in: %s!", GetStateName(FXINACTIVE)));
	ASSERTMSG(aState != FXFINISHED, TString("Invalid TFXInstance state passed in: %s!", GetStateName(FXFINISHED)));





	if (fTimeToChange <= 0.0f)
	{
		ApplyNextState(aState);
		m_fNextStateTime = 0.0f;
	}
	else
	{
		m_aNextState = aState;
		m_fNextStateTime = fTimeToChange;
	}
}
// TFXInstance::Finish
void TFXInstance::Finish(float fTimeToFinish) // FUNCTION: SHH 0x10ffa620
{ ChangeState(FXFINISH, fTimeToFinish); }


// TFXInstance::IsFinished
bool TFXInstance::IsFinished() const // FUNCTION: SHH 0x10ffa650
{
	return m_aCurrentState == FXFINISHED;
}
// TFXInstance::toString
TString TFXInstance::toString() const // FUNCTION: SHH 0x10ffa670
{
	return TString("pTemplate = 0x%x\nCurrent State = %s; Next = %s\nState Time = %0.3f\n", m_pTemplate.m_pResBase, GetStateName(m_aCurrentState), GetStateName(m_aNextState), m_fNextStateTime);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ffa990 ??_GTFXInstance@@UAEPAXI@Z

// STUB: SHH 0x10ffa9d0 ?Allocate@?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@QAEPAUTMatrix4Data@TMatrix4List@@XZ // The free-list Next expansion and local slots differ.
// STUB: SHH 0x10ffaae0 ?Free@?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@QAEPAUTMatrix4Data@TMatrix4List@@PAU23@@Z // The matrix-data Next expansion emits an extra branch.
// FUNCTION: SHH 0x10ffac20 ?GetIndex@?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@QAEHPAUTMatrix4Data@TMatrix4List@@@Z
