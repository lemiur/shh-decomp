#include "RndVolumetric.h"
#include "../Geometry/RndIMM.h"
#include "../system/RndCameraState.hpp"
#include "../Geometry/RndVtxFormat.h"
#include "../../../Standard/StdSimple.h"

static TRndVtxFormat* s_pVtxFormat; // GLOBAL: SHH 0x11e0da7c















TRndVolumetric::TRndVolumetric() // STUB: SHH 0x110feac0 // The PC base constructor and bound setup sequence differ.
{
	m_shineDirection.Set(0.0f, 0.0f, 1.0f);
	m_pIMMGeometry = 0;
	m_depthComplexityCalc = RND_VOLUMETRIC_DEPTH_COMPLEXITY_AUTO_CALCULATE;
	m_depthComplexity = 4;
	m_color.Set(1.0f, 1.0f, 1.0f);
	m_origin.Set(0.0f, 0.0f, 0.0f);
	m_attenuationRange = 1000.0f;
	m_attenuationPower = 1.0f;
	m_densityScale = 1000.0f;
	m_densityPower = 1.0f;
	SetRenderableType(RND_RENDERABLE_VOLUMETRIC);
}








TRndVolumetric::~TRndVolumetric() // FUNCTION: SHH 0x110fecc0
{
	m_pIMMGeometry->MarkForDeletion();
	m_pIMMGeometry = 0;
}



void TRndVolumetric::OnMapUnload() // FUNCTION: SHH 0x110fed60
{
	if (s_pVtxFormat)
	{
		TRndVtxFormat::Destroy(s_pVtxFormat);
		s_pVtxFormat = 0;
	}
}









void TRndVolumetric::ConstructBoundingPrimitives() // STUB: SHH 0x110fed90 // 367/367B: all instructions match; retail frame is 0x14 bytes larger (0xdc vs 0xc8).
{
	TBoundBox boundBox;
	for (unsigned int i = 0; i < m_numVertices; ++i)
	{
		boundBox.AddPoint(m_pVertices[i]);
	}
	TBoundSphere boundSphere;
	boundBox.ToSphere(boundSphere);
	SetTemplateBoundSphere(boundSphere);
	SetBoundBox(boundBox);
	SetBoundSphere(boundSphere);
}



void TRndVolumetric::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110fef00
{
}





























void TRndVolumetric::ConstructIMMGeometry() // STUB: SHH 0x110fef10 // Immediate-mode geometry construction and vertex format need recovery.
{
}





















































void TRndVolumetric::Render() // STUB: SHH 0x110ff1a0 // The PC immediate geometry renderer and failure path need reconstruction.
{
	if (m_pIMMGeometry)
	{
		m_pIMMGeometry->SetWorldTransform(m_worldTransform[0], TVector::ZERO);
		static_cast<TRndRenderable*>(m_pIMMGeometry)->Render();
	}
	else
		Warning(WARNING_Programming, "You attempted to render a volumetric with no renderable. It wont show up");
}













void TRndVolumetric::PrepareRender() // FUNCTION: SHH 0x110ff290
{
	TRndCameraState::SetWorldMtx(m_worldTransform);
}



void TRndVolumetric::Construct() // FUNCTION: SHH 0x110ff300
{
	ConstructIMMGeometry();
}



void TRndVolumetric::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110ff320
{
	TRndConvexHull::LoadFromArchive(archive);
	m_memoryOwned |= 0x2;
	if (archive.version > 0xb0030)
	{
		unsigned int depthComplexityCalcUlong;
		archive << depthComplexityCalcUlong;
		m_depthComplexityCalc = static_cast<TRndVolumetricDepthComplexityCalc>(depthComplexityCalcUlong);
		archive << m_depthComplexity;
	}
	archive << m_origin.x;
	archive << m_origin.y;
	archive << m_origin.z;
	archive << m_color.x;
	archive << m_color.y;
	archive << m_color.z;
	archive << m_densityScale;
	archive << m_densityPower;
	archive << m_densityClamp;
	archive << m_attenuationRange;
	archive << m_attenuationPower;
	ConstructIMMGeometry();
}


































// FUNCTION: SHH 0x110ff710
