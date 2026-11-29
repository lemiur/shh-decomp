#include "RndTextureProcedure_ProjectedDamage.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdDynArray.hpp"
















TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage() // FUNCTION: SHH 0x1107bc60
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_ResultRenderTarget(0), m_RenderInstructionsIndex(0)
{
}




TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage(TResource<TRndModel> model, TRndDynamicTexture* renderTarget) // FUNCTION: SHH 0x1107bd70
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_Model(model), m_ResultRenderTarget(renderTarget), m_RenderInstructionsIndex(0)
{
}






TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage(TResource<TRndModel> model, TArray<int> meshIndices, TArray<int> materialIndices, TRndDynamicTexture* renderTarget) // FUNCTION: SHH 0x1107be70
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_Model(model), m_MeshIndices(meshIndices), m_MaterialIndices(materialIndices), m_ResultRenderTarget(renderTarget), m_RenderInstructionsIndex(0)
{
}

TRndTextureProcedure_ProjectedDamage::~TRndTextureProcedure_ProjectedDamage() // FUNCTION: SHH 0x1107bf90
{
}



void TRndTextureProcedure_ProjectedDamage::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x1107c030
{



}



void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionClear(const TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // STUB: SHH 0x1107c040 // The clear command still needs the render target clear and color conversion.
{









}

void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionRectangle(TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // STUB: SHH 0x1107c140 // The rectangle command still needs state setup, quad submission and cleanup.
{








































}

void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionProjection(TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // STUB: SHH 0x1107c560 // The projection command still needs operator configuration, render and release.
{











}


void TRndTextureProcedure_ProjectedDamage::ExecuteUpdate() // FUNCTION: SHH 0x1107c770
{
	ASSERTMSG(m_ResultRenderTarget != NULL, "TRndTextureProcedure_ProjectedDamage asked to execute without a valid render target");


	if (m_ResultRenderTarget == 0)
	{
		return;
	}
	for (Instruction* pInstruction = m_Instructions[m_RenderInstructionsIndex].Begin();
		 pInstruction != m_Instructions[m_RenderInstructionsIndex].End(); ++pInstruction)
	{
		switch (pInstruction->m_InstructionType)
		{
		case Instruction::Projection:
			ExecuteInstructionProjection(*pInstruction);
			break;
		case Instruction::Clear:
			ExecuteInstructionClear(*pInstruction);
			break;
		case Instruction::Rectangle:
			ExecuteInstructionRectangle(*pInstruction);
			break;
		}
	}
	m_Instructions[m_RenderInstructionsIndex].Clear();


}


void TRndTextureProcedure_ProjectedDamage::PushInstruction(const TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c8e0
{
	int index = m_RenderInstructionsIndex;
	
	if (m_Instructions[index].Length() > 128)
	{
		Warning(WARNING_Programming, "TRndTextureProcedure_ProjectedDamage Instruction list growing very large, is this intentional?");
	}
	m_Instructions[index].Add(instruction);
}





// Compiler-generated in this object:
// FUNCTION: SHH 0x1107ced0 ??_ETRndTextureProcedure_ProjectedDamage@@UAEPAXI@Z
// FUNCTION: SHH 0x1107d7a0 ??_E?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1107d050 ??0?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAE@XZ
// STUB: SHH 0x1107d0d0 ??1?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAE@XZ // The instruction array teardown expands a different element-destruction loop.
// FUNCTION: SHH 0x1107d1e0 ?Clear@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXXZ
// FUNCTION: SHH 0x1107d280 ?OnHeapSwitch@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEXXZ
// STUB: SHH 0x1107d2c0 ?OnHeapReset@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEXXZ // The instruction array teardown expands a different element-destruction loop.
// STUB: SHH 0x1107d3a0 ?Add@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEHABVInstruction@TRndTextureProcedure_ProjectedDamage@@@Z // The array insertion path expands a different instruction copy and allocation sequence.
// FUNCTION: SHH 0x1107d7e0 ?Expand@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@AAEXH@Z
// FUNCTION: SHH 0x1107d880 ?MoveToNewBuffer@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@AAEXXZ
// STUB: SHH 0x1107d900 ?SetAllocLength@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXH@Z // The array resize path expands different typed instruction buffer bookkeeping.
// STUB: SHH 0x1107da60 ?Allocate@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@CAPAVInstruction@TRndTextureProcedure_ProjectedDamage@@H@Z // The typed instruction allocator uses a different retail heap allocation path.
// FUNCTION: SHH 0x1107dab0 ??$UninitializedCopy@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00@Z
// FUNCTION: SHH 0x1107dc40 ?Erase@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@0@Z
// FUNCTION: SHH 0x1107dd50 ??$Move@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00@Z

// STUB: SHH 0x1107cf10 ?EndAndRenderNow@TRndImm@@SAXXZ // The rectangle path does not yet emit the immediate render helper.
