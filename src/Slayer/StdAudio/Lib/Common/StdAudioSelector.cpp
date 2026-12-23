#include "../../StdAudioGroup.h"
#include "../../StdAudioMath.h"
#include "StdAudioProperty.h"
#include <TXMLPropertyFormatter.hpp>
#include "StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioFilter.h"
static const char* sg_SelTypeNames[] = { "Random", "RandomNoRepeat", "Sequential", 0 };





















// Starts without a last selection. Picks its children at random, but not the same one twice in a row unless it
// is the only one.
StdAudio::StdAudioSelector::StdAudioSelector() // FUNCTION: SHH 0x10c5ce80
{
	m_Type = SA_ITEM_SELECTOR;
	m_nLastSelection = -1;
	m_Size = sizeof(StdAudioSelector);
	m_SelType = SelType_RandomNoRepeat;
}
// Nothing to release beyond the members.
StdAudio::StdAudioSelector::~StdAudioSelector() // FUNCTION: SHH 0x10c5ced0
{

}
// Serializes the group, the last selection and the way in which the next child is selected.
void StdAudio::StdAudioSelector::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5cef0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioGroup::XML_Serialize(f);
	f.XML_Attr("LastSelection", m_nLastSelection);
	f.XML_EnumAttr("SelectionType", reinterpret_cast<unsigned int&>(m_SelType), sg_SelTypeNames);
}

// Serializes the selection type. Text output leaves it out if it is the default, RandomNoRepeat.
void StdAudio::StdAudioSelector::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5cf40
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_SelType != SelType_RandomNoRepeat)
		f.XML_EnumAttr("SelectionType", reinterpret_cast<unsigned int&>(m_SelType), sg_SelTypeNames);
}



// Loads the selection type from packed data and returns its size in bytes.
long StdAudio::StdAudioSelector::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c5cfe0
{
	m_SelType = *reinterpret_cast<const SelectionType*>(pProperties);
	return sizeof(SelectionType);

}
// Writes the selection type as packed data, byte-swapped if asked, and returns its size in bytes.
long StdAudio::StdAudioSelector::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c5d000
{

	SelectionType* pSelection = reinterpret_cast<SelectionType*>(pProperties);
	*pSelection = m_SelType;
	if (bSwapEndian)
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pSelection));
	return sizeof(SelectionType);

}

// Returns the names of the selection types, in the order of the enum and ended by a null pointer.
const char* const* StdAudio::StdAudioSelector::GetSelectionTypeNames() // FUNCTION: SHH 0x10c5d070
{ // The selector name table contains pointer relocations the comparer cannot verify.
	return sg_SelTypeNames;
}

// Passes the event to a single child: a start selects a new child, every other event goes to the last selected
// one. Also queues an event of the same type for the selector itself.
StdAudio::SA_ERROR StdAudio::StdAudioSelector::EnqueueEvent(StdAudio::StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c5d080
{
	int id;
	int nSelection;
	StdAudioProcess* pProcess;
	SA_ERROR result;

	if (theEvent.m_EventType != SA_EVENT_START)
	{
		nSelection = m_nLastSelection;
	}
	else
	{
		m_nLastSelection = Select();
		nSelection = m_nLastSelection;
	}

	if (nSelection < 0)
	{
		m_pContext->ReleaseEvent(&theEvent);
		return SA_ERROR_GROUP_EMPTY;
	}

	id = GetLockless(nSelection);
	pProcess = LockTurn<StdAudioProcess>(id);
	if (IsError(pProcess))
		return SA_ERROR_EVENT_GROUP_FULL;

	pProcess->SetParent(this);
	result = pProcess->EnqueueEvent(theEvent);
	if (pProcess->DoesProduceSound())
		m_pFavoriteChild = static_cast<StdAudioTimeline*>(pProcess);
	pProcess->Unlock();

	StdAudioEvent* pEvent = m_pContext->GetFreeEvent();
	if (IsError(pEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pEvent->m_EventType = theEvent.m_EventType;
	StdAudioProcess::EnqueueEvent(*pEvent);
	return result;
}






















// Queues a stop event for the selector itself only. The children get no event of their own, and exceptId is
// ignored.
StdAudio::SA_ERROR StdAudio::StdAudioSelector::StopAllExcept(int exceptId) // FUNCTION: SHH 0x10c5d1c0
{
	StdAudioEvent* pNewEvent = m_pContext->GetFreeEvent();
	if (IsError(pNewEvent))
		return SA_ERROR_OUT_OF_EVENTS;
	pNewEvent->m_EventType = SA_EVENT_STOP;
	StdAudioProcess::EnqueueEvent(*pNewEvent);
	return SA_ERROR_OK;
}






// Attaches all children, as any timeline does.
StdAudio::SA_ERROR StdAudio::StdAudioSelector::Attach() // FUNCTION: SHH 0x10c5d210
{
	return StdAudioTimeline::Attach();


}

// Detaches all children, as any timeline does.
StdAudio::SA_ERROR StdAudio::StdAudioSelector::Detach() // FUNCTION: SHH 0x10c5d230
{
	return StdAudioTimeline::Detach();


}

// Sets how a start event selects the child to play: at random, at random without repeats, or in order.
void StdAudio::StdAudioSelector::SetSelectionType(StdAudio::StdAudioSelector::SelectionType SelType) // FUNCTION: SHH 0x10c5d250
{
	m_SelType = SelType;
}
// Returns how a start event selects the child to play.
StdAudio::StdAudioSelector::SelectionType StdAudio::StdAudioSelector::GetSelectionType() const // FUNCTION: SHH 0x10c5d270
{
	return m_SelType;
}
// Returns the index of the next child to play according to the selection type, or -1 if there are no children.
int StdAudio::StdAudioSelector::Select() // FUNCTION: SHH 0x10c5d290
{
	switch (m_SelType)
	{
	case SelType_RandomNoRepeat:
		return SelectRandomNoRepeat();
	case SelType_Sequential:
		return SelectSequential();
	default:
		return SelectRandom();
	}

}


// Returns the index of a random child, which may be the last one again, or -1 if there are no children.
int StdAudio::StdAudioSelector::SelectRandom() // FUNCTION: SHH 0x10c5d2d0
{
	unsigned int nLength = LengthLockless();
	if (nLength > 0)
		return StdAudioMath::RandomUnsignedInt(nLength);
	return -1;



}
// Returns a random child index that differs from the last one if there is a choice, or -1 without children.
int StdAudio::StdAudioSelector::SelectRandomNoRepeat() // FUNCTION: SHH 0x10c5d320
{
	unsigned int nLength = LengthLockless();
	if (nLength > 0)
	{
		int nSelection;
		do
		{
			nSelection = SelectRandom();
		} while (nLength > 1 && nSelection == m_nLastSelection);
		return nSelection;
	}
	return -1;


}
// Returns the index after the last selection, back at 0 after the final child, or -1 without children.
int StdAudio::StdAudioSelector::SelectSequential() // FUNCTION: SHH 0x10c5d370
{
	unsigned int nLength = LengthLockless();
	if (nLength > 0)
	{
		int nSelection = m_nLastSelection + 1;
		if (static_cast<unsigned int>(nSelection) >= nLength)
			nSelection = 0;
		return nSelection;
	}
	return -1;
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5d6a0 ??_EStdAudioSelector@StdAudio@@UAEPAXI@Z
