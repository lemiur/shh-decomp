#include "RenderAPI.h"
#include "RndTextureProcedure_ProjectedDamage.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdSimple.h"
#include "StdDynArray.hpp"
#include "Scene/RndCamera.hpp"
#include "System/RndCameraState.hpp"
#include "../system/RndDriver.h"
#include "Geometry/RndImm.h"
#include "RndImm.hpp"
#include "../Helpers/Rnd2DPrim.h"
#include "Scene/RndScene.h"
#include "RndDynamicTextureManager.h"
#include "Geometry/rndModel.h"
#include "RndTexture.h"




// Starts without a model or target texture. ExecuteUpdate() asserts and draws nothing in this state.
TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage() // FUNCTION: SHH 0x1107bc60
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_ResultRenderTarget(0), m_RenderInstructionsIndex(0)
{
}



// Prepares to draw damage for all meshes of a model into the given texture.
TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage(TResource<TRndModel> model, TRndDynamicTexture* renderTarget) // FUNCTION: SHH 0x1107bd70
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_Model(model), m_ResultRenderTarget(renderTarget), m_RenderInstructionsIndex(0)
{
}




// Prepares to draw damage for the chosen meshes and materials of a model into the given texture. An empty mesh
// list selects the whole model, whatever the material list holds.
TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage(TResource<TRndModel> model, TArray<int> meshIndices, TArray<int> materialIndices, TRndDynamicTexture* renderTarget) // FUNCTION: SHH 0x1107be70
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_Model(model), m_MeshIndices(meshIndices), m_MaterialIndices(materialIndices), m_ResultRenderTarget(renderTarget), m_RenderInstructionsIndex(0)
{
}
// Nothing to release beyond the members. The target texture is not given back.
TRndTextureProcedure_ProjectedDamage::~TRndTextureProcedure_ProjectedDamage() // FUNCTION: SHH 0x1107bf90
{
}


// Does nothing.
void TRndTextureProcedure_ProjectedDamage::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x1107c030
{



}


// Fills the damage texture with the instruction's color.
void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionClear(const TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c040
{
	static TRndCamera camera2D(0xC);
	TRndCameraState::PushCurrent(&camera2D);
	TRndCameraState::BeginContext(0, false);
	TRndFrameBuffer fb(m_ResultRenderTarget->GetTexture(), true);
	TRndCameraState::SetRenderTarget(fb, true);
	TRndDriver::ClearFrameBuffer(1, instruction.m_ClearColor, 0.0f, 0);
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
}

// Draws the instruction's texture into a rectangle of the damage texture. It is always added with alpha; the
// instruction's own blend type is ignored.
void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionRectangle(TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c140
{
	static TRndCamera camera2D(0xC);
	TRndCameraState::PushCurrent(&camera2D);
	TRndCameraState::BeginContext(0, false);
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(m_ResultRenderTarget->GetTexture(), true), true);
	TRndImm::SetMaterial(instruction.m_Texture, 7, RND_FINALBLEND_ADD_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
	TRndImmStreamAPI* pStream = TRndImm::Begin(TRndScene::GetDefaultUI2DListID(), 1, 4, RND2DCOORD_VIRTUAL, 3);
	if (pStream)
	{
		TVector verts[4] =
		{
			TVector(instruction.m_Rectangle.x, instruction.m_Rectangle.y, 0.0f),
			TVector(instruction.m_Rectangle.x + instruction.m_Rectangle.width, instruction.m_Rectangle.y, 0.0f),
			TVector(instruction.m_Rectangle.x, instruction.m_Rectangle.y + instruction.m_Rectangle.height, 0.0f),
			TVector(instruction.m_Rectangle.x + instruction.m_Rectangle.width, instruction.m_Rectangle.y + instruction.m_Rectangle.height, 0.0f)
		};
		static TVector2 uvs[4] =
		{
			TVector2(0.0f, 0.0f),
			TVector2(1.0f, 0.0f),
			TVector2(0.0f, 1.0f),
			TVector2(1.0f, 1.0f)
		};
		for (int i = 0; i < 4; ++i)
		{
			pStream->SetPosition(verts[i]);
			pStream->SetColor(TColor(255, 255, 255, 255));
			pStream->SetUV(uvs[i]);
			pStream->Next();
		}
		TRndImm::EndAndRenderNow();
	}
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
}





// Projects the instruction's texture onto the model and draws the result into the damage texture, using the
// model's third UV set. The near and far distances of the instruction are ignored.
void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionProjection(TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c560
{
	ASSERTMSG(m_Model.IsPtrValid(), "Attempted to execute a TRndTextureProcedure_ProjectedDamage Projection instruction without a valid model");
	if (!m_Model.IsPtrValid())
		return;
	m_ModelRenderer.m_Model = m_Model.GetPtr();
	m_ModelRenderer.m_MappingChannel = 2;
	m_ModelRenderer.m_RenderTarget = m_ResultRenderTarget;
	m_ModelRenderer.m_Texture = instruction.m_Texture.GetPtr();
	m_ModelRenderer.m_ProjectionMatrix = instruction.m_ProjectionMatrix;
	m_ModelRenderer.m_BlendType = instruction.m_BlendType;
	m_ModelRenderer.Execute(m_MeshIndices, m_MaterialIndices);
}

// Runs the queued instructions in order and empties the queue. Asserts and does nothing without a target
// texture.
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

// Queues a drawing instruction for the next update; warns when more than 128 are already waiting.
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
// FUNCTION: SHH 0x1107d0d0 ??1?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAE@XZ
// FUNCTION: SHH 0x1107d1e0 ?Clear@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXXZ
// FUNCTION: SHH 0x1107d280 ?OnHeapSwitch@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEXXZ
// FUNCTION: SHH 0x1107d2c0 ?OnHeapReset@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEXXZ
// FUNCTION: SHH 0x1107d3a0 ?Add@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEHABVInstruction@TRndTextureProcedure_ProjectedDamage@@@Z
// FUNCTION: SHH 0x1107d7e0 ?Expand@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@AAEXH@Z
// FUNCTION: SHH 0x1107d880 ?MoveToNewBuffer@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@AAEXXZ
// FUNCTION: SHH 0x1107d900 ?SetAllocLength@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXH@Z
// FUNCTION: SHH 0x1107da60 ?Allocate@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@CAPAVInstruction@TRndTextureProcedure_ProjectedDamage@@H@Z
// FUNCTION: SHH 0x1107dab0 ??$UninitializedCopy@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00@Z
// FUNCTION: SHH 0x1107dc40 ?Erase@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@0@Z
// FUNCTION: SHH 0x1107dd50 ??$Move@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00@Z


