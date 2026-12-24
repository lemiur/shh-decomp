// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdAssert.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "Slayer\standard\StdBitField.h"









// Returns the name of a world state property, or "OutOfRange" or "InvalidKey" for a bad key. The table has only
// the engine's 20 names: for the first of the game's own two keys the result is null, and for the second the
// read goes past the end of the table.
const char* const GetAIWorldStatePropertyName(EAIWorldStatePropKey eKey) // FUNCTION: SHH 0x1061f5f0
{
	if (eKey < WSK_INVALID || eKey >= TAITools::GetNumWorldStateProps())
	{
		return "OutOfRange";
	}
	if (eKey == WSK_INVALID)
	{
		return "InvalidKey";
	}
	return s_worldStatePropertyKeyNames[eKey];
}




















// Creates an empty property with no key, no type and the value -1.
TAIWorldStateProperty::TAIWorldStateProperty() // FUNCTION: SHH 0x1061f630
	: m_eWSKey(WSK_INVALID), m_eWSType(WST_INVALID), m_hSubject(0), m_nWSValue(-1)
{
}








// Copies the key, type and value. The subject is not copied.
TAIWorldStateProperty& TAIWorldStateProperty::operator=(const TAIWorldStateProperty& otherProp) // FUNCTION: SHH 0x1061f680
{


	m_eWSKey = otherProp.m_eWSKey;
	m_eWSType = otherProp.m_eWSType;
	m_nWSValue = otherProp.m_nWSValue;
	return *this;
}








// Does nothing: there is no debug drawing.
void TAIWorldStateProperty::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x1061f6c0
{
}








// Does nothing: no debug text is added.
void TAIWorldStateProperty::DebugText(TString& text, TAI* pAI) const // FUNCTION: SHH 0x1061f6d0
{
}













// Makes room for every world state property of the game; none of them is set at first.
TAIWorldState::TAIWorldState() // FUNCTION: SHH 0x1061f6e0
{
	m_maskPropsSet.Clear();
	m_WSProps.SetLength(TAITools::GetNumWorldStateProps(), TAIWorldStateProperty());
}
// Nothing to release beyond the members.
TAIWorldState::~TAIWorldState() // FUNCTION: SHH 0x1061f7a0
{
}








// Does nothing: world state is not saved.
void TAIWorldState::Save() // FUNCTION: SHH 0x1061f800
{

}
// Does nothing: world state is not loaded.
void TAIWorldState::Load() // FUNCTION: SHH 0x1061f810
{

}








// Stores a copy of the property under its own key and marks that key as set.
void TAIWorldState::AddWSProp(TAIWorldStateProperty& prop) // FUNCTION: SHH 0x1061f820
{
	m_WSProps[prop.m_eWSKey] = prop;
	m_maskPropsSet.Set(prop.m_eWSKey);
}







// Stores a copy of the property under its own key; a null pointer is ignored. It also marks property 1 as set,
// because the second argument of Set() is another bit and not a value.
void TAIWorldState::SetWSProp(TAIWorldStateProperty* pProp) // FUNCTION: SHH 0x1061f870
{
	if (pProp)
	{
		m_WSProps[pProp->m_eWSKey] = *pProp;
		m_maskPropsSet.Set(pProp->m_eWSKey, true); // original quirk: 2-arg Set(a, b) sets bits a and 1
	}
}
// Stores a copy of the property under the given key, whatever key the copy came with. Ignores null.
void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, TAIWorldStateProperty* pProp) // FUNCTION: SHH 0x1061f8d0
{



	if (pProp)
	{
		m_WSProps[eKey] = *pProp;
		m_WSProps[eKey].m_eWSKey = eKey;
		m_maskPropsSet.Set(eKey);
	}
}





// Sets a yes/no property. The hSubject argument is ignored, so the previous subject stays.
void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, bool bValue) // FUNCTION: SHH 0x1061f930
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;



	m_WSProps[eKey].m_nWSValue = -1;
	m_WSProps[eKey].m_bWSValue = bValue;

	m_maskPropsSet.Set(eKey);
}



// Sets a property with a number value for a subject. The types int and bool have the same enum value, so for
// both of them the lowest byte of the number becomes 1 if the number is above 0, and 0 if not. Other types keep
// the number as it is.
void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, int nValue) // FUNCTION: SHH 0x1061f9b0
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;
	m_WSProps[eKey].m_hSubject = hSubject;




	m_WSProps[eKey].m_nWSValue = nValue;
	if (eType == WST_Bool)
	{
		m_WSProps[eKey].m_bWSValue = (nValue > 0);
	}

	m_maskPropsSet.Set(eKey);
}





// Sets a property whose value is an object ID, for the given subject.
void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, unsigned int hObject) // FUNCTION: SHH 0x1061fa50
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;
	m_WSProps[eKey].m_hWSValue = hObject;
	m_WSProps[eKey].m_hSubject = hSubject;

	m_maskPropsSet.Set(eKey);
}








// Meant to clear a property, but marks it as set instead. The stored value does not change.
void TAIWorldState::ClearWSProp(EAIWorldStatePropKey ePropKey, unsigned int hSubject) // FUNCTION: SHH 0x1061fad0
{
	m_maskPropsSet.Set(ePropKey); // original quirk: calls Set instead of Unset
}








// Returns how many world state properties the game defines, not how many are set.
unsigned int TAIWorldState::GetNumWSProps() const // FUNCTION: SHH 0x1061faf0
{
	return TAITools::GetNumWorldStateProps();
}









// Returns true if the property is set. The subject argument is not used.
bool TAIWorldState::HasWSProp(EAIWorldStatePropKey eKey, unsigned int __formal) // FUNCTION: SHH 0x1061fb00
{
	return m_maskPropsSet.IsSet(eKey);
}








// Returns the property, or null if it is not set. The subject argument is not used.
TAIWorldStateProperty* TAIWorldState::GetWSProp(EAIWorldStatePropKey eKey, unsigned int __formal) // FUNCTION: SHH 0x1061fb20
{
	if (m_maskPropsSet.IsSet(eKey))
	{
		return &m_WSProps[eKey];
	}

	return 0;
}








// Returns the property, following references while its value is the key of another property. Returns null if a
// property on the way is not set, or if the references form a loop.
TAIWorldStateProperty* TAIWorldState::DereferenceWSProp(EAIWorldStatePropKey eKey) // FUNCTION: SHH 0x1061fb60
{

	TAIWorldStateProperty* pEvaluatedProp = GetWSProp(eKey, 0);

	int nRecursionCount = 0;
	while (pEvaluatedProp && pEvaluatedProp->m_eWSType == WST_Variable)
	{
		if (nRecursionCount >= TAITools::GetNumWorldStateProps())
		{
			ASSERTMSG(0, "TAIWorldState::EvaluateWSProp: Recursive properties detected.");
			pEvaluatedProp = 0;
			break;
		}

		++nRecursionCount;
		pEvaluatedProp = GetWSProp(pEvaluatedProp->m_eVariableWSKey, 0);
	}

	return pEvaluatedProp;
}









// Returns the property at an index, or null if the index is too large or the property is not set.
TAIWorldStateProperty* TAIWorldState::GetWSProp(unsigned int iProp) // FUNCTION: SHH 0x1061fc60
{
	if (iProp >= (unsigned int)TAITools::GetNumWorldStateProps())
	{
		return 0;
	}




	if (m_maskPropsSet.IsSet(iProp) && m_WSProps[iProp].m_eWSKey != WSK_INVALID)
	{
		return &m_WSProps[iProp];
	}

	return 0;
}







// Sets the same properties as in another world state, with their keys, types and values. Properties not set
// there become unset here. The subjects are not copied.
void TAIWorldState::CopyWorldState(TAIWorldState& worldState) // FUNCTION: SHH 0x1061fcd0
{
	m_maskPropsSet.Clear();

	for (int iProp = 0; iProp < TAITools::GetNumWorldStateProps(); ++iProp)
	{
		if (worldState.m_maskPropsSet.IsSet(iProp))
		{
			m_maskPropsSet.Set(iProp);
			m_WSProps[iProp] = worldState.m_WSProps[iProp];
		}
	}
}








// Counts the properties that differ between two world states: set in only one of them, or set in both with a
// different value or type.
unsigned int TAIWorldState::GetNumWorldStateDifferences(const TAIWorldState& worldStateB) // FUNCTION: SHH 0x1061fd70
{
	unsigned int nDifferences = 0;
	bool bIsASet;
	bool bIsBSet;
	for (int iProp = 0; iProp < TAITools::GetNumWorldStateProps(); ++iProp)
	{
		bIsASet = m_maskPropsSet.IsSet(iProp);
		bIsBSet = worldStateB.m_maskPropsSet.IsSet(iProp);

		if (bIsASet && bIsBSet)
		{
			if (m_WSProps[iProp].m_nWSValue != worldStateB.m_WSProps[iProp].m_nWSValue ||
				m_WSProps[iProp].m_eWSType != worldStateB.m_WSProps[iProp].m_eWSType)
			{
				++nDifferences;
			}
		}
		else if (bIsASet || bIsBSet)
		{
			++nDifferences;
		}
	}





	return nDifferences;
}









// Counts the properties set here that worldStateB lacks or holds with a different value or type.
unsigned int TAIWorldState::GetNumUnsatisfiedWorldStateProps(const TAIWorldState& worldStateB) // FUNCTION: SHH 0x1061fe70
{
	unsigned int nUnsatisfied = 0;
	for (int iProp = 0; iProp < TAITools::GetNumWorldStateProps(); ++iProp)
	{
		if (!m_maskPropsSet.IsSet(iProp))
		{
			continue;
		}

		if (!worldStateB.m_maskPropsSet.IsSet(iProp))
		{
			++nUnsatisfied;
		}
		else if (m_WSProps[iProp].m_nWSValue != worldStateB.m_WSProps[iProp].m_nWSValue ||
			m_WSProps[iProp].m_eWSType != worldStateB.m_WSProps[iProp].m_eWSType)
		{
			++nUnsatisfied;
		}
	}





	return nUnsatisfied;
}








// Does nothing: there is no debug drawing.
void TAIWorldState::RenderDebug() // FUNCTION: SHH 0x1061ff60
{

}








// Does nothing: no debug text is added.
void TAIWorldState::DebugText(TString& text) // FUNCTION: SHH 0x1061ff70
{

}


// FUNCTION: SHH 0x106202e0 ??0?$TArray@UTAIWorldStateProperty@@@@QAE@XZ
// FUNCTION: SHH 0x10620360 ??1?$TArray@UTAIWorldStateProperty@@@@UAE@XZ
// FUNCTION: SHH 0x10620490 ?OnHeapSwitch@?$TArray@UTAIWorldStateProperty@@@@UAEXXZ
// FUNCTION: SHH 0x106204d0 ?OnHeapReset@?$TArray@UTAIWorldStateProperty@@@@UAEXXZ
// FUNCTION: SHH 0x106205d0 ?SetLength@?$TArray@UTAIWorldStateProperty@@@@QAEXHABUTAIWorldStateProperty@@@Z
// FUNCTION: SHH 0x106206d0 ??_G?$TArray@UTAIWorldStateProperty@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106207e0 ?At@?$TArray@UTAIWorldStateProperty@@@@QAEAAUTAIWorldStateProperty@@H@Z
// FUNCTION: SHH 0x106208d0 ?At@?$TArray@UTAIWorldStateProperty@@@@QBEABUTAIWorldStateProperty@@H@Z
// FUNCTION: SHH 0x106209c0 ?Erase@?$TArray@UTAIWorldStateProperty@@@@QAEXPAUTAIWorldStateProperty@@0@Z
// FUNCTION: SHH 0x10620ae0 ?Expand@?$TArray@UTAIWorldStateProperty@@@@AAEXH@Z
// FUNCTION: SHH 0x10620b80 ?SetAllocLength@?$TArray@UTAIWorldStateProperty@@@@QAEXH@Z
// FUNCTION: SHH 0x10620ce0 ?Allocate@?$TArray@UTAIWorldStateProperty@@@@CAPAUTAIWorldStateProperty@@H@Z

// Compiler-generated and template instantiations in this object:
// FUNCTION: SHH 0x106201e0 ??_ETAIWorldStateProperty@@UAEPAXI@Z
// FUNCTION: SHH 0x10620220 ??_GTAIWorldState@@UAEPAXI@Z
// FUNCTION: SHH 0x10620710 ??0TAIWorldStateProperty@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10620d30 ??$UninitializedCopy@PAUTAIWorldStateProperty@@PAU1@@opt@@YAXPAUTAIWorldStateProperty@@00@Z
// FUNCTION: SHH 0x10620db0 ??$Move@PAUTAIWorldStateProperty@@PAU1@@opt@@YAXPAUTAIWorldStateProperty@@00@Z
// FUNCTION: SHH 0x10620260 ?Set@?$TBitField@$0IA@@@QAEXI@Z
