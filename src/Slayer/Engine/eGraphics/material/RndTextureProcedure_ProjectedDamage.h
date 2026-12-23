#ifndef RNDTEXTUREPROCEDURE_PROJECTEDDAMAGE_H
#define RNDTEXTUREPROCEDURE_PROJECTEDDAMAGE_H
#include "../../../Standard/StdColor.h"
#include "RndTextureProcedure.h"
#include "RndTextureOperator_RenderProjectionToUV.h"
#include "StdGlobalResource.h"
#include "../../../Standard/StdSimple.h"
struct TRndModel;
// Draws damage such as wound decals into a texture of a model, as a list of queued instructions.
class TRndTextureProcedure_ProjectedDamage : public TRndTextureProcedure
{
public:
	TRndTextureProcedure_ProjectedDamage(TResource<TRndModel>, TRndDynamicTexture*);
	TRndTextureProcedure_ProjectedDamage(TResource<TRndModel>, TArray<int>, TArray<int>, TRndDynamicTexture*);
	TRndTextureProcedure_ProjectedDamage();
	virtual ~TRndTextureProcedure_ProjectedDamage();
	class Instruction
	{
	public:
		Instruction(TResource<TRndTexture>, TRectangle, TRndFinalBlendType);
		Instruction(TResource<TRndTexture>, const TMatrix4x4&, float, float, TRndFinalBlendType);
		Instruction(const TColor& clearColor);
		Instruction(const TRndTextureProcedure_ProjectedDamage::Instruction& copySource);
		enum InstructionType
		{
			Rectangle = 0,
			Projection = 1,
			Clear = 2,
		};
	private:
		friend class TRndTextureProcedure_ProjectedDamage;
		InstructionType m_InstructionType;
		TRndFinalBlendType m_BlendType;
		TResource<TRndTexture> m_Texture;
		TRectangle m_Rectangle;
		TMatrix4x4 m_ProjectionMatrix;
		float m_ProjectionNear;
		float m_ProjectionFar;
		TColor m_ClearColor;
	};
	void PushInstruction(const TRndTextureProcedure_ProjectedDamage::Instruction& instruction);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	virtual unsigned int GetOutputTextureSlotCount();
	virtual TRndDynamicTexture* GetOutputTextureInternal(int slotIndex);
	virtual void SynchronizeForMultithreadingInternal();
	virtual void ExecuteUpdate();
	virtual void ExecuteVisible(TRndRenderable* renderable);
	virtual TRndTextureProcedure* CreateInstance() const;
	TResource<TRndModel> m_Model;
	TArray<int> m_MeshIndices;
	TArray<int> m_MaterialIndices;
	TRndDynamicTexture* m_ResultRenderTarget;
	typedef TArray<TRndTextureProcedure_ProjectedDamage::Instruction> InstructionArray;
	TArray<TRndTextureProcedure_ProjectedDamage::Instruction> m_Instructions[2];
	int m_RenderInstructionsIndex;
	void ExecuteInstructionClear(const TRndTextureProcedure_ProjectedDamage::Instruction& instruction);
	void ExecuteInstructionRectangle(TRndTextureProcedure_ProjectedDamage::Instruction& instruction);
	void ExecuteInstructionProjection(TRndTextureProcedure_ProjectedDamage::Instruction& instruction);
	TRndTextureOperator_OverrideModelRenderToTexture m_ModelRenderer;
};
// Returns 1; the only output is the damage texture.
inline unsigned int TRndTextureProcedure_ProjectedDamage::GetOutputTextureSlotCount() // FUNCTION: SHH 0x1107cdc0
{
	return 1;
}
// Returns the damage texture for every slot.
inline TRndDynamicTexture* TRndTextureProcedure_ProjectedDamage::GetOutputTextureInternal(int slotIndex) // FUNCTION: SHH 0x1107cde0
{
	return m_ResultRenderTarget;
}
// Does nothing; all drawing is done in ExecuteUpdate().
inline void TRndTextureProcedure_ProjectedDamage::ExecuteVisible(TRndRenderable* renderable) // FUNCTION: SHH 0x1107ce00
{
}





// Copies an instruction; the texture is shared with the original.
inline TRndTextureProcedure_ProjectedDamage::Instruction::Instruction(const Instruction& copySource) // FUNCTION: SHH 0x1107db70

{
	m_InstructionType = copySource.m_InstructionType;
	m_BlendType = copySource.m_BlendType;
	m_Texture = copySource.m_Texture;
	m_Rectangle = copySource.m_Rectangle;
	m_ProjectionMatrix = copySource.m_ProjectionMatrix;
	m_ProjectionNear = copySource.m_ProjectionNear;
	m_ProjectionFar = copySource.m_ProjectionFar;
	m_ClearColor = copySource.m_ClearColor;
}
// An instruction that fills the whole damage texture with one color.
inline TRndTextureProcedure_ProjectedDamage::Instruction::Instruction(const TColor& clearColor)
{
	m_InstructionType = Clear;
	m_ClearColor = clearColor;
}
// An instruction that projects a texture onto the model with the given projection matrix.
inline TRndTextureProcedure_ProjectedDamage::Instruction::Instruction(TResource<TRndTexture> tex, const TMatrix4x4& mat, float nearVal, float farVal, TRndFinalBlendType blend)
{
	m_InstructionType = Projection;
	m_ProjectionMatrix = mat;
	m_ProjectionNear = nearVal;
	m_ProjectionFar = farVal;
	m_BlendType = blend;
	m_Texture = tex;
}
// An instruction that draws a texture into a rectangle of the damage texture.
inline TRndTextureProcedure_ProjectedDamage::Instruction::Instruction(TResource<TRndTexture> tex, TRectangle rect, TRndFinalBlendType blend)
{
	m_InstructionType = Rectangle;
	m_Rectangle = rect;
	m_BlendType = blend;
	m_Texture = tex;
}
















// Not supported: asserts and reads or writes nothing.
inline void TRndTextureProcedure_ProjectedDamage::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1107cd00
{
	ASSERTMSG(FALSE, "XML Serialisation of TRndTextureProcedure_ProjectedDamage");

}

// Not supported: asserts and returns 0.
inline TRndTextureProcedure* TRndTextureProcedure_ProjectedDamage::CreateInstance() const // FUNCTION: SHH 0x1107ce10
{

	ASSERTMSG(FALSE, "XML Serialisation of TRndTextureProcedure_ProjectedDamage");

	return 0;
}

#endif
