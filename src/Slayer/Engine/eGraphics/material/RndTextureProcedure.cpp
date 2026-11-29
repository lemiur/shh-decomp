#include "RndTextureProcedure.h"
#include "RndTextureProcedureManager.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdString.h"



namespace
{
	struct ProcedureTypeStringMapping
	{
		TRndTextureProcedure::ProcedureType type;
		const char* name;

		ProcedureTypeStringMapping(TRndTextureProcedure::ProcedureType type, const char* name)
			: type(type), name(name)
		{
		}
	};

	const ProcedureTypeStringMapping s_procedureTypeMapping[] =
	{
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_BASE, "RND_TEXTUREPROCEDURE_TYPE_BASE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_DAMAGE, "RND_TEXTUREPROCEDURE_TYPE_DAMAGE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_TEXTUREHINT, "RND_TEXTUREPROCEDURE_TYPE_TEXTUREHINT"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_PROJECTEDDAMAGE, "RND_TEXTUREPROCEDURE_TYPE_PROJECTEDDAMAGE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_DYNAMICWATER, "RND_TEXTUREPROCEDURE_TYPE_DYNAMICWATER")
	};
}






















TRndTextureProcedure::TRndTextureProcedure(ProcedureType type, unsigned int numberOfInputs, TIDString name) // FUNCTION: SHH 0x1106d880
	: m_Flags(0), m_Type(type), m_Name(name), m_ReferenceCount(0)
{
	m_InputMapping.Reserve(numberOfInputs);
	for (unsigned int i = 0; i < numberOfInputs; ++i)
	{
		InputMapping mapping;
		m_InputMapping.Add(mapping);
	}
	TRndTextureProcedureManager::RegisterTextureProcedure(this);
}




TRndTextureProcedure::~TRndTextureProcedure() // FUNCTION: SHH 0x1106d980
{
}

void TRndTextureProcedure::SetInputProcedure(unsigned int inputSlot, TRndTextureProcedure* procedure, int sourceOutputTextureSlot) // FUNCTION: SHH 0x1106d9e0
{
	ASSERTMSG(inputSlot < GetInputProcedureSlotCount(), "Trying to set an out of bounds input procedure on a procedure");

	if (inputSlot < GetInputProcedureSlotCount())
	{
		m_InputMapping.At(inputSlot).procedure = procedure;
		m_InputMapping.At(inputSlot).outputSlot = sourceOutputTextureSlot;
	}




}

unsigned int TRndTextureProcedure::GetInputProcedureSlotCount() // FUNCTION: SHH 0x1106dac0
{
	return m_InputMapping.Length();
}

TRndDynamicTexture* TRndTextureProcedure::GetOutputTexture(unsigned int slotIndex) // FUNCTION: SHH 0x1106dae0
{
	ASSERTMSG(slotIndex < GetOutputTextureSlotCount(), "Trying to fetch an out of bounds output texture from a procedure");

	if (slotIndex < GetOutputTextureSlotCount())
		return GetOutputTextureInternal(slotIndex);
	return 0;
}
void TRndTextureProcedure::SetFlag(Flags flag, bool value) // FUNCTION: SHH 0x1106dbb0
{
	if (value)
	{
		m_Flags |= 1 << flag;
	}
	else
	{
		m_Flags &= ~(1 << flag);
	}



}

bool TRndTextureProcedure::GetFlag(TRndTextureProcedure::Flags flag) // FUNCTION: SHH 0x1106dc00
{
	return (m_Flags & (1 << flag)) != 0;




}







void TRndTextureProcedure::CopyBase(const TRndTextureProcedure* pBase, TRndTextureProcedure* pInstance) // FUNCTION: SHH 0x1106dc30
{
	pInstance->m_Name = pBase->m_Name;
}


TRndTextureProcedure::ProcedureType TRndTextureProcedure::GetProcedureTypeFromString(const char* pStrProcedureType) // FUNCTION: SHH 0x1106dc50
{
	TString typeName(pStrProcedureType);
	typeName.ToUpper();
	for (unsigned int i = 0; i < sizeof(s_procedureTypeMapping) / sizeof(s_procedureTypeMapping[0]); ++i)
	{
		if (typeName == s_procedureTypeMapping[i].name)
		{
			return s_procedureTypeMapping[i].type;
		}
	}
	return TYPE_INVALID;
}



void TRndTextureProcedure::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1106dd10
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1106de70 ??_ETRndTextureProcedure@@UAEPAXI@Z
// FUNCTION: SHH 0x1106e160 ??_G?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1106deb0 ??0?$TArray@UInputMapping@TRndTextureProcedure@@@@QAE@XZ
// STUB: SHH 0x1106df30 ??1?$TArray@UInputMapping@TRndTextureProcedure@@@@UAE@XZ // The managed-heap array destructor still differs.
// FUNCTION: SHH 0x1106e040 ?OnHeapSwitch@?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEXXZ
// STUB: SHH 0x1106e080 ?OnHeapReset@?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEXXZ // The managed-heap reset path still differs.
// FUNCTION: SHH 0x1106e1a0 ?At@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEAAUInputMapping@TRndTextureProcedure@@H@Z
// STUB: SHH 0x1106e290 ?Add@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEHABUInputMapping@TRndTextureProcedure@@@Z // The managed-heap input mapping insertion still differs.
// STUB: SHH 0x1106e3f0 ?SetAllocLength@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEXH@Z // The managed-heap input mapping resize still differs.
// FUNCTION: SHH 0x1106e620 ?Erase@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEXPAUInputMapping@TRndTextureProcedure@@0@Z
// FUNCTION: SHH 0x1106e720 ?Expand@?$TArray@UInputMapping@TRndTextureProcedure@@@@AAEXH@Z
// STUB: SHH 0x1106e7c0 ?Allocate@?$TArray@UInputMapping@TRndTextureProcedure@@@@CAPAUInputMapping@TRndTextureProcedure@@H@Z // The managed-heap input mapping allocation still differs.
// FUNCTION: SHH 0x1106e810 ?MoveToNewBuffer@?$TArray@UInputMapping@TRndTextureProcedure@@@@AAEXXZ
