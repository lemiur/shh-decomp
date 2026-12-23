#include "RenderAPI.h"
#include "RndVolumetric.h"
#include "Geometry/RndImm.h"
#include "System/RndCameraState.hpp"
#include "../Geometry/RndVtxFormat.h"
#include "../../../Standard/StdSimple.h"
static TRndVtxFormat* s_pVolumetricVtxFormat; // GLOBAL: SHH 0x11e0da7c













// Starts as a white fog volume with a range and density scale of 1000, which is never culled by the camera. The
// shape and the density clamp are not set until the volume is loaded.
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







// Marks the render geometry for deletion.
TRndVolumetric::~TRndVolumetric() // FUNCTION: SHH 0x110fecc0
{
	m_pIMMGeometry->MarkForDeletion();
	m_pIMMGeometry = 0;
}


// Frees the vertex format that all volumes share. It is created again when the next volume is built.
void TRndVolumetric::OnMapUnload() // FUNCTION: SHH 0x110fed60
{
	if (s_pVolumetricVtxFormat)
	{
		TRndVtxFormat::Destroy(s_pVolumetricVtxFormat);
		s_pVolumetricVtxFormat = 0;
	}
}








// Computes the bounding box and sphere from the corner points of the hull.
void TRndVolumetric::ConstructBoundingPrimitives() // FUNCTION: SHH 0x110fed90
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


// Does nothing: volumes need no synchronization between threads.
void TRndVolumetric::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110fef00
{
}



























// Builds the geometry to draw from the hull's points, and updates the bounds. The shine direction becomes the
// direction from the light's origin to the point farthest from it.
void TRndVolumetric::ConstructIMMGeometry() // FUNCTION: SHH 0x110fef10
{
	if (!s_pVolumetricVtxFormat)
	{
		TRndVtxFormat::Begin(2);
		TRndVtxFormat::AddStreamDelimiter(0);
		TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
		s_pVolumetricVtxFormat = TRndVtxFormat::EndAndRegister(true, false);
	}
	TVector farPoint(0.0f, 0.0f, 0.0f);
	float maxDistSq = 0.0f;
	unsigned int numVertices = m_numVertices;
	m_pIMMGeometry = TRndImmGeometry::Create(0, numVertices, 0, 3, static_cast<eRndCoordSystem>(0));
	if (m_pIMMGeometry)
	{
		m_pIMMGeometry->SetWorldMtx(&TMatrix4::IDENTITY);
		m_pIMMGeometry->SetVertexFormat(s_pVolumetricVtxFormat);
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




















































// Draws the volume's geometry with the volume's world transform; warns if the geometry was never built.
void TRndVolumetric::Render() // FUNCTION: SHH 0x110ff1a0
{
	if (m_pIMMGeometry)
	{
		m_pIMMGeometry->SetWorldTransform(m_worldTransform[0], TVector::ZERO);
		static_cast<TRndRenderable*>(m_pIMMGeometry)->Render();
	}
	else
		Warning(WARNING_Programming, "You attempted to render a volumetric with no renderable. It wont show up");
}












// Selects the volume's world matrix for the draw calls that follow.
void TRndVolumetric::PrepareRender() // FUNCTION: SHH 0x110ff290
{
	TRndCameraState::SetWorldMtx(m_worldTransform);
}


// Builds the geometry to draw. LoadFromArchive() already does this for a volume that comes from a file.
void TRndVolumetric::Construct() // FUNCTION: SHH 0x110ff300
{
	ConstructIMMGeometry();
}

// Reads the hull, origin, color, density and attenuation, then builds the geometry to draw. Older files have no
// depth complexity, so it keeps its default.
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
