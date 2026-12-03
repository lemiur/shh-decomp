// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdAssert.h"
#include "AIWorldState.h"
#include "AITools.h"
#include "Slayer/standard/StdBitField.h"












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





















TAIWorldStateProperty::TAIWorldStateProperty() // FUNCTION: SHH 0x1061f630
	: m_eWSKey(WSK_INVALID), m_eWSType(WST_INVALID), m_hSubject(0), m_nWSValue(-1)
{
}









TAIWorldStateProperty& TAIWorldStateProperty::operator=(const TAIWorldStateProperty& otherProp) // FUNCTION: SHH 0x1061f680
{


	m_eWSKey = otherProp.m_eWSKey;
	m_eWSType = otherProp.m_eWSType;
	m_nWSValue = otherProp.m_nWSValue;
	return *this;
}









void TAIWorldStateProperty::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x1061f6c0
{
}









void TAIWorldStateProperty::DebugText(TString& text, TAI* pAI) const // FUNCTION: SHH 0x1061f6d0
{
}














TAIWorldState::TAIWorldState() // FUNCTION: SHH 0x1061f6e0
{
	m_maskPropsSet.Clear();
	m_WSProps.SetLength(TAITools::GetNumWorldStateProps(), TAIWorldStateProperty());
}

TAIWorldState::~TAIWorldState() // FUNCTION: SHH 0x1061f7a0
{
}









void TAIWorldState::Save() // FUNCTION: SHH 0x1061f800
{

}

void TAIWorldState::Load() // FUNCTION: SHH 0x1061f810
{

}









void TAIWorldState::AddWSProp(TAIWorldStateProperty& prop) // FUNCTION: SHH 0x1061f820
{
	m_WSProps[prop.m_eWSKey] = prop;
	m_maskPropsSet.Set(prop.m_eWSKey);
}









void TAIWorldState::SetWSProp(TAIWorldStateProperty* pProp) // FUNCTION: SHH 0x1061f870
{
	if (pProp)
	{
		m_WSProps[pProp->m_eWSKey] = *pProp;
		m_maskPropsSet.Set(pProp->m_eWSKey, true); // original quirk: 2-arg Set(a, b) sets bits a and 1
	}
}

void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, TAIWorldStateProperty* pProp) // FUNCTION: SHH 0x1061f8d0
{



	if (pProp)
	{
		m_WSProps[eKey] = *pProp;
		m_WSProps[eKey].m_eWSKey = eKey;
		m_maskPropsSet.Set(eKey);
	}
}






void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, bool bValue) // FUNCTION: SHH 0x1061f930
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;



	m_WSProps[eKey].m_nWSValue = -1;
	m_WSProps[eKey].m_bWSValue = bValue;

	m_maskPropsSet.Set(eKey);
}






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






void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, unsigned int hObject) // FUNCTION: SHH 0x1061fa50
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;
	m_WSProps[eKey].m_hWSValue = hObject;
	m_WSProps[eKey].m_hSubject = hSubject;

	m_maskPropsSet.Set(eKey);
}









void TAIWorldState::ClearWSProp(EAIWorldStatePropKey ePropKey, unsigned int hSubject) // FUNCTION: SHH 0x1061fad0
{
	m_maskPropsSet.Set(ePropKey); // original quirk: calls Set instead of Unset
}









unsigned int TAIWorldState::GetNumWSProps() const // FUNCTION: SHH 0x1061faf0
{
	return TAITools::GetNumWorldStateProps();
}










bool TAIWorldState::HasWSProp(EAIWorldStatePropKey eKey, unsigned int __formal) // FUNCTION: SHH 0x1061fb00
{
	return m_maskPropsSet.IsSet(eKey);
}









TAIWorldStateProperty* TAIWorldState::GetWSProp(EAIWorldStatePropKey eKey, unsigned int __formal) // FUNCTION: SHH 0x1061fb20
{
	if (m_maskPropsSet.IsSet(eKey))
	{
		return &m_WSProps[eKey];
	}

	return 0;
}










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









void TAIWorldState::RenderDebug() // FUNCTION: SHH 0x1061ff60
{

}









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
