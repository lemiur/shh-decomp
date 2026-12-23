#include "RenderAPI.h"
#include "RndTextureProcedure.h"
#include "Material/RndTextureProcedureManager.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdString.h"
#include "XMLHeader.h"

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

	const ProcedureTypeStringMapping ProcedureTypeStrings[] =
	{
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_BASE, "RND_TEXTUREPROCEDURE_TYPE_BASE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_DAMAGE, "RND_TEXTUREPROCEDURE_TYPE_DAMAGE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_TEXTUREHINT, "RND_TEXTUREPROCEDURE_TYPE_TEXTUREHINT"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_PROJECTEDDAMAGE, "RND_TEXTUREPROCEDURE_TYPE_PROJECTEDDAMAGE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_DYNAMICWATER, "RND_TEXTUREPROCEDURE_TYPE_DYNAMICWATER")
	};
}




















// Creates the given number of unconnected input slots and registers the procedure with the manager, which
// deletes it at an update when nothing references it.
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



// Nothing to release beyond the members. The procedure is not removed from the manager's list.
TRndTextureProcedure::~TRndTextureProcedure() // FUNCTION: SHH 0x1106d980
{
}
// Connects an input slot to an output texture of another procedure. Does nothing if the slot does not exist.
void TRndTextureProcedure::SetInputProcedure(unsigned int inputSlot, TRndTextureProcedure* procedure, int sourceOutputTextureSlot) // FUNCTION: SHH 0x1106d9e0
{
	ASSERTMSG(inputSlot < GetInputProcedureSlotCount(), "Trying to set an out of bounds input procedure on a procedure");

	if (inputSlot < GetInputProcedureSlotCount())
	{
		m_InputMapping.At(inputSlot).procedure = procedure;
		m_InputMapping.At(inputSlot).outputSlot = sourceOutputTextureSlot;
	}




}
// Returns the number of input slots, which is fixed when the procedure is created.
unsigned int TRndTextureProcedure::GetInputProcedureSlotCount() // FUNCTION: SHH 0x1106dac0
{
	return m_InputMapping.Length();
}
// Returns the texture that the procedure draws for an output slot, or 0 if the slot does not exist.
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
// Returns whether one of the execution flags, such as EXECUTED_THIS_FRAME, is set.
bool TRndTextureProcedure::GetFlag(TRndTextureProcedure::Flags flag) // FUNCTION: SHH 0x1106dc00
{
	return (m_Flags & (1 << flag)) != 0;




}






// Copies the name to a new instance of a procedure. Flags and input connections are not copied.
void TRndTextureProcedure::CopyBase(const TRndTextureProcedure* pBase, TRndTextureProcedure* pInstance) // FUNCTION: SHH 0x1106dc30
{
	pInstance->m_Name = pBase->m_Name;
}

// Finds the type for a name such as "RND_TEXTUREPROCEDURE_TYPE_DAMAGE"; TYPE_INVALID if it is unknown.
TRndTextureProcedure::ProcedureType TRndTextureProcedure::GetProcedureTypeFromString(const char* pStrProcedureType) // FUNCTION: SHH 0x1106dc50
{
	TString typeName(pStrProcedureType);
	typeName.ToUpper();
	for (unsigned int i = 0; i < sizeof(ProcedureTypeStrings) / sizeof(ProcedureTypeStrings[0]); ++i)
	{
		if (typeName == ProcedureTypeStrings[i].name)
		{
			return ProcedureTypeStrings[i].type;
		}
	}
	return TYPE_INVALID;
}


// Does nothing; the base class has no settings of its own in the file.
void TRndTextureProcedure::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1106dd10
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1106de70 ??_ETRndTextureProcedure@@UAEPAXI@Z
// FUNCTION: SHH 0x1106e160 ??_G?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1106deb0 ??0?$TArray@UInputMapping@TRndTextureProcedure@@@@QAE@XZ
// FUNCTION: SHH 0x1106df30 ??1?$TArray@UInputMapping@TRndTextureProcedure@@@@UAE@XZ
// FUNCTION: SHH 0x1106e040 ?OnHeapSwitch@?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEXXZ
// FUNCTION: SHH 0x1106e080 ?OnHeapReset@?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEXXZ
// FUNCTION: SHH 0x1106e1a0 ?At@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEAAUInputMapping@TRndTextureProcedure@@H@Z
// FUNCTION: SHH 0x1106e290 ?Add@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEHABUInputMapping@TRndTextureProcedure@@@Z
// FUNCTION: SHH 0x1106e3f0 ?SetAllocLength@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEXH@Z
// FUNCTION: SHH 0x1106e620 ?Erase@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEXPAUInputMapping@TRndTextureProcedure@@0@Z
// FUNCTION: SHH 0x1106e720 ?Expand@?$TArray@UInputMapping@TRndTextureProcedure@@@@AAEXH@Z
// FUNCTION: SHH 0x1106e7c0 ?Allocate@?$TArray@UInputMapping@TRndTextureProcedure@@@@CAPAUInputMapping@TRndTextureProcedure@@H@Z
// FUNCTION: SHH 0x1106e810 ?MoveToNewBuffer@?$TArray@UInputMapping@TRndTextureProcedure@@@@AAEXXZ
