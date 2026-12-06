#include "RndVolumetric.h"
#include "../Geometry/RndIMM.h"
#include "../system/RndCameraState.hpp"
#include "../Geometry/RndVtxFormat.h"
#include "../../../Standard/StdSimple.h"

static TRndVtxFormat* s_pVtxFormat; // GLOBAL: SHH 0x11e0da7c















TRndVolumetric::TRndVolumetric() : m_shineDirection(0.0f, 0.0f, 1.0f) // FUNCTION: SHH 0x110feac0
{
	TRndConvexHull(); // R36: The original constructs and discards a temporary base object here.
	m_pIMMGeometry = 0;
	m_depthComplexityCalc = RND_VOLUMETRIC_DEPTH_COMPLEXITY_AUTO_CALCULATE;
	m_depthComplexity = 4;
	m_color.x = m_color.y = m_color.z = 1.0f;
	m_origin = TVector(0.0f, 0.0f, 0.0f);
	m_attenuationRange = 1000.0f;
	m_attenuationPower = 1.0f;
	m_densityScale = 1000.0f;
	m_densityPower = 1.0f;
	SetRenderableType(RND_RENDERABLE_VOLUMETRIC);
	DisableSectorable();
	DisableFrustumCulling();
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





























void TRndVolumetric::ConstructIMMGeometry() // FUNCTION: SHH 0x110fef10
{
	if (!s_pVtxFormat)
	{
		TRndVtxFormat::Begin(2);
		TRndVtxFormat::AddStreamDelimiter(0);
		TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
		s_pVtxFormat = TRndVtxFormat::EndAndRegister(true, false);
	}
	TVector farPoint(0.0f, 0.0f, 0.0f);
	float maxDistSq = 0.0f;
	unsigned int numVertices = m_numVertices;
	m_pIMMGeometry = TRndImmGeometry::Create(0, numVertices, 0, 3, static_cast<eRndCoordSystem>(0));
	if (m_pIMMGeometry)
	{
		m_pIMMGeometry->SetWorldMtx(&TMatrix4::IDENTITY);
		m_pIMMGeometry->SetVertexFormat(s_pVtxFormat);
		m_pIMMGeometry->SetBoundSphere(m_bound);
		TRndImmStream& stream = m_pIMMGeometry->GetStream(IMMSTREAM_VERTEX);
		if (stream.Lock(0, -1))
		{
			for (unsigned int i = 0; i != m_numVertices; ++i)
			{
				stream.SetAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, m_pVertices[i], 0);
				stream.Next();
				TVector diff = m_pVertices[i] - m_origin;
				float distSq = diff.LengthSquared();
				if (distSq > maxDistSq)
				{
					farPoint = m_pVertices[i];
					maxDistSq = distSq;
				}
			}
			stream.Unlock();
		}
	}
	m_shineDirection = farPoint - m_origin;
	m_shineDirection.Normalize();
	ConstructBoundingPrimitives();
}





















































void TRndVolumetric::Render() // STUB: SHH 0x110ff1a0 // 100% instruction match; retail frame is 0x90B larger (declined inline TRndDynamicRenderable::SetWorldTransform in RndRenderable.h).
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
