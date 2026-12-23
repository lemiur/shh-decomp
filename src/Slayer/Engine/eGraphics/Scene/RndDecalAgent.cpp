// path: Slayer\Engine\eGraphics\scene\RndDecalAgent.cpp
#include "RenderAPI.h"
#include "RndDecalAgent.h"
#include "../Geometry/RndGeometry.h"
#include "Material/RndMaterial.h"
#include "../../../Standard/StdMathInclude.h"
#include "../../../Standard/StdMathPlane.h"
struct DecalWorkData
{
	DecalWorkData();
	int numberOfStreams;
	float reciprocalWidth;
	float reciprocalHeight;
	TPlane clippingPlanes[6];
	TBoundBox boundingBox;
	TVector boundCenter;
	float boundRadius;
	struct VertexDataSource
	{
		static const unsigned int invalidOffset = -1;
		int streamIndex;
		unsigned int offset;
		VertexDataSource() : streamIndex(-1), offset(invalidOffset) {}
	};
	VertexDataSource vPosition;
	VertexDataSource vAmbientColor;
	VertexDataSource vNormal;
	VertexDataSource vAmbientVector;
	VertexDataSource vLightmapUV;
	unsigned int lightmapOrdinal;
	unsigned int vertexSizes[8];
	int clockwiseWinding;
	bool indicesAre16Bit;
	int numberOfTrianglesProcessed;
	int numberOfTrianglesSphereCulled;
	int numberOfTrianglesMiniboxCulled;
	int numberOfTrianglesMaterialCulled;
	int numberOfTrianglesGenerated;
	int numberOfTrianglesFullyClipped;
	int numberOfTrianglesGeometrySphereCulled;
	static const int sizeOfClipedVertexBuffer = 36;
	int numberOfTrianglesAngleCulled;
};
#include "Geometry/rndModel.h"
#include "Scene/RndCamera.hpp"
#include "System/RndCameraState.hpp"
#include "../platform_specific/dx9/RndResource_DX9.h"
#include "../../../Standard/StdTimer.h"
#include "../../../Standard/StdStatistics.h"














// One triangle of level geometry while a decal is being cut out of it, with its three vertices unpacked to
// floats.
struct WorkFace
{
	struct Vertex
	{
		TVector m_position;
		TVector m_normal;
		TVector m_binormal;
		TVector m_tangent;
		TVector2 m_uv;
		TVector2 m_luv;
		TVector m_ambientVector;
		TVector4 m_ambientColor;
		float m_alpha;
		unsigned char m_decalSetIndex;
		unsigned char m_textureLightmapped;
	};
	Vertex m_vertices[3];
	unsigned int m_indices[3];
	unsigned char* m_vertexBases[8][3];
	TVector m_faceNormal;
	bool m_IsTextureLightmapped;
	TVector m_tangent;
	TVector m_binormal;
	unsigned char m_decalSetIndex;
};
// A shared buffer of up to 3072 finished vertices, filled by the one decal that is being built at the moment.
struct DecalVertexPool
{
	struct Vertex
	{
		Vertex() : m_position(0.0f, 0.0f, 0.0f), m_u(0), m_v(0), m_alpha(255) {}
		TVector m_position;
		TVector m_normal;
		TVector m_tangent;
		TVector m_binormal;
		union
		{
			struct
			{
				unsigned int m_ambientVector;
				unsigned int m_ambientColor;
			} vertexLightmap;
			struct
			{
				float m_lu;
				float m_lv;
			} textureLightmap;
		};
		unsigned char m_u;
		unsigned char m_v;
		unsigned char m_alpha;
		unsigned char m_ownerDecalSet;
	};
	static const int s_MaxVertices = 3072;
	bool AddVertex(WorkFace::Vertex& vertex);
	int GetVertexCount() { return m_UsedVertexCount; }
	void Reset() { m_UsedVertexCount = 0; }
	Vertex* GetVertices() { return m_Vertices; }
private:
	Vertex m_Vertices[s_MaxVertices];
	int m_UsedVertexCount;
};
static unsigned __int64 endDecal; // GLOBAL: SHH 0x11e0daa0
static unsigned __int64 startDecal; // GLOBAL: SHH 0x11e0daa8
static unsigned int gNumVerticesThisFrame = 0; // GLOBAL: SHH 0x11e0dab0
static unsigned int gNumLocksThisFrame = 0; // GLOBAL: SHH 0x11e0dab4
static unsigned int gLargestNumVertices = 0; // GLOBAL: SHH 0x11e0dab8
static unsigned int gLargestNumLocks = 0; // GLOBAL: SHH 0x11e0dabc
static float gLastMSDecalGenerationThisFrame = 0.0f; // GLOBAL: SHH 0x11e0dac0
static float gLargestMSDecalGeneration = 0.0f; // GLOBAL: SHH 0x11e0dac4
// GLOBAL: SHH 0x11e0dad0
static DecalVertexPool s_VertexScratchPool;
































#include "Geometry/RndImm.h"
// Returns the largest of three values.
float Max3(float a, float b, float c) // FUNCTION: SHH 0x111029e0
{
	return MathMax(MathMax(a, b), c);

}
// Returns the smallest of three values.
float Min3(float a, float b, float c) // FUNCTION: SHH 0x11102a40
{
	return MathMin(MathMin(a, b), c);

}
// Returns true if two spheres overlap; spheres that only touch don't count.
bool SpheresIntersect(const TVector& v1, const TVector& v2, float r1, float r2) // FUNCTION: SHH 0x11102aa0
{
	return (v1 - v2).LengthSquared() < r1 * r1 + 2.0 * r1 * r2 + r2 * r2;
}







































// A fixed array of 512 bits that records which parts of a mesh a decal can touch.
struct VisibilityArray
{
	static const int BankCount = 16;
	static const int Capacity = BankCount * 32;
	VisibilityArray() : m_Used(0) { Clear(); }
	void Clear();
	bool Push(bool value);
	void Set(unsigned int index, bool value);
	bool IsVisible(unsigned int index) { return Get(index); }
	bool Get(unsigned int index);
	static void UnitTest();
private:
	unsigned int m_Data[BankCount];
	int m_Used;
};




// Sets all bits to false. The count of pushed values is kept, so a later Push goes on after the last one.
inline void VisibilityArray::Clear() // FUNCTION: SHH 0x1110bb80
{
	for (int i = 0; i < BankCount; ++i)
		m_Data[i] = 0;
}

// Appends a value; returns false if all 512 places are taken.
inline bool VisibilityArray::Push(bool value)
{
	if (m_Used >= Capacity)
		return false;
	Set(m_Used, value);
	++m_Used;
	return true;
}
// Sets one bit. An index beyond the last bit is ignored.
inline void VisibilityArray::Set(unsigned int index, bool value) // FUNCTION: SHH 0x1110b4c0
{


	if (index >= Capacity)
		return;

	int bank = index / 32;
	int remainder = index - bank * 32;
	if (value)
		m_Data[bank] |= 1U << remainder;
	else
		m_Data[bank] &= ~(1U << remainder);
}




// Returns one bit. An index beyond the last bit returns true, so that whatever the array has no room for still
// counts as visible.
inline bool VisibilityArray::Get(unsigned int index) // FUNCTION: SHH 0x1110bbd0
{

	if (index >= Capacity)
		return true;
	int bank = index / 32;
	int remainder = index - bank * 32;
	return (m_Data[bank] & (1U << remainder)) != 0;
}
// Checks Push, Set, Get and Clear, including an index that is out of range, with asserts.
inline void VisibilityArray::UnitTest() // FUNCTION: SHH 0x1110ac80
{
	VisibilityArray a;
	a.Push(true);
	a.Push(false);
	a.Push(false);
	a.Push(true);
	ASSERT(a.Get( 0 ));
	ASSERT(!a.Get( 1 ));
	ASSERT(!a.Get( 2 ));
	ASSERT(a.Get( 3 ));
	a.Clear();
	ASSERT(!a.Get( 1 ));
	int largeIndex = 256;
	a.Set(largeIndex, false);
	ASSERT(!a.Get( largeIndex ));
	a.Set(largeIndex, true);
	ASSERT(a.Get( largeIndex ));
	a.Clear();
	ASSERT(!a.Get( largeIndex ));

	int outOfBoundsIndex = 522;
	a.Set(outOfBoundsIndex, false);
	ASSERT(a.Get( outOfBoundsIndex ));
	a.Set(outOfBoundsIndex, true);
	ASSERT(a.Get( outOfBoundsIndex ));
}









































































































































// Creates the agent with one input list and no output lists. Also logs how much memory decals take and runs the
// unit test of VisibilityArray.
TRndDecalAgent::TRndDecalAgent() // FUNCTION: SHH 0x11102b00
{
	InitLists(1, 0, 1);
	Log(TErrorString("Sizeof DecalAgent data is %d kb", (sizeof(m_Decals) + sizeof(s_VertexScratchPool)) / 1024));
	VisibilityArray::UnitTest();












}
// Releases only the members. Decals that are still alive stay in the decal interface's shared array.
TRndDecalAgent::~TRndDecalAgent() // FUNCTION: SHH 0x11102bd0
{




}

// Runs once per frame: builds the geometry of at most two new decals, ages all of them, and adds the live ones
// to the input list for rendering. A decal fades out at the end of its life and is removed when its time is up
// or its geometry can't be built.
void TRndDecalAgent::Execute() // FUNCTION: SHH 0x11102c30
{


	gNumVerticesThisFrame = 0;
	gNumLocksThisFrame = 0;
	gLastMSDecalGenerationThisFrame = 0.0f;






	unsigned int numberOfDecalsExpandedThisExecution = 0;

	for (int i = 0; i < s_MaxDecals; ++i)
	{
		if (numberOfDecalsExpandedThisExecution >= 2)
			break;

		TRndDecalInterface::TDecal* pCurrentDecal = &TRndDecalInterface::m_Decals[i];

		if (pCurrentDecal->IsFree())
			continue;



		if (pCurrentDecal->IsBusy())
			continue;


		if (pCurrentDecal->m_remainingLifetime <= 0.0f)
			continue;

		if (pCurrentDecal->HasBeenProcessed())
			continue;


		pCurrentDecal->SetBusy();

		++numberOfDecalsExpandedThisExecution;


		TTimerManager::PushTimer(__FILE__, __LINE__, "CalculatePoolVertex");
		{

			bool success = CalculateDecalVertexData(*pCurrentDecal);
			if (success)
			{
				pCurrentDecal->SetHasBeenProcessed();

				if (s_VertexScratchPool.GetVertexCount() == 0)
					pCurrentDecal->Clear();
			}
			else
			{
				Log("DecalAgent failed to process a decal, the geometry must have been too complex");
				pCurrentDecal->Clear();
			}
		}
		TTimerManager::PopTimer(__FILE__, __LINE__);

		if (!pCurrentDecal->IsFree())
		{

			bool bOutOfIMMBatches = false;
			for (unsigned int i = 0; i < pCurrentDecal->GetDecalDataSetCount(); ++i)
			{

				TRndDecalInterface::DecalDataSet* pDecalDataSet = &pCurrentDecal->m_decalDataSets[i];


				if (pDecalDataSet->m_TriangleCount == 0)
					continue;


				pDecalDataSet->SetGeometry(CreateImmGeometry(*pDecalDataSet, pCurrentDecal->m_material));



				if (pDecalDataSet->GetGeometry() == 0)
				{
					bOutOfIMMBatches = true;
					break;
				}
			}


			if (bOutOfIMMBatches)
			{
				Log("DecalAgent couldn't convert a processed decal into an IMM batch");
				pCurrentDecal->Clear();
			}
		}

		pCurrentDecal->ClearBusy();
	}


	for (int i = 0; i < s_MaxDecals; ++i)
	{
		TRndDecalInterface::TDecal* pCurrentDecal = &TRndDecalInterface::m_Decals[i];

		if (pCurrentDecal->IsFree())
			continue;

		if (pCurrentDecal->IsBusy())
			continue;

		pCurrentDecal->SetBusy();

		pCurrentDecal->m_remainingLifetime -= TRndDeviceManager::GetTimeDeltaMs();
		if (pCurrentDecal->m_remainingLifetime > 0.0f)
		{
			for (unsigned int i = 0; i < pCurrentDecal->GetDecalDataSetCount(); ++i)
			{
				TRndDecalInterface::DecalDataSet* pDecalDataSet = &pCurrentDecal->m_decalDataSets[i];
				if (pDecalDataSet->GetGeometry())
				{




					if (pCurrentDecal->m_remainingLifetime < pCurrentDecal->m_fadeTimeMS)
						pDecalDataSet->GetGeometry()->VisualHint_Tint(pCurrentDecal->m_remainingLifetime / pCurrentDecal->m_fadeTimeMS, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);


					m_pInputLists[0]->m_renderableList.CreateAndAddLink(pDecalDataSet->GetGeometry(), RND_SCENELINK_RENDERABLE);

				}

			}
		}
		else
			pCurrentDecal->Clear();

		pCurrentDecal->ClearBusy();
	}



	if (gLargestNumLocks < gNumLocksThisFrame)
	{
		gLargestNumLocks = gNumLocksThisFrame;
		Log(TErrorString("RndDecalAgent : largest number of vb locks %d", gLargestNumLocks));
	}
	{ static TIDString __s_statName("Max total vertex/index buffer Locks"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_DECALS, gLargestNumLocks); }

	if (gLargestNumVertices < gNumVerticesThisFrame)
	{
		gLargestNumVertices = gNumVerticesThisFrame;
		Log(TErrorString("RndDecalAgent : largest number of verts grew to %d", gLargestNumVertices));
	}

	{ static TIDString __s_statName("Max total vertices"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_DECALS, gLargestNumVertices); }

	if (gLargestMSDecalGeneration < gLastMSDecalGenerationThisFrame)
	{
		gLargestMSDecalGeneration = gLastMSDecalGenerationThisFrame;
		Log(TErrorString("RndDecalAgent : most expensive decal processing grew to %f", gLargestMSDecalGeneration));
	}

	{ static TIDString __s_statName("Max time to create decal"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_DECALS, (int)gLargestMSDecalGeneration); }


}

// Returns the lightmap of the model that owns the geometry, or an empty resource if it isn't lightmapped.
static inline TResource<TRndTexture> GetGeometryLightmap(TRndGeometry* pRenderable) // FUNCTION: SHH 0x11104ad0 static GetGeometryLightmap
{
	if (!pRenderable->GetLightmappedSortFlag())
	{
		return TResource<TRndTexture>();
	}
	const TRndStaticRenderable* parent = pRenderable->m_pParent;
	if (!parent)
	{
		return TResource<TRndTexture>();
	}
	const TRndModel* model = static_cast<const TRndModel*>(parent->m_pParent);
	if (!model)
	{
		return TResource<TRndTexture>();
	}
	return model->GetLightmap();


}
// Removes all decals.
void TRndDecalAgent::OnMapUnload() // FUNCTION: SHH 0x11103370
{
	ClearDecals();
}
// Interpolates the clipped vertices over the triangle and fades those whose normal is near the angle limit.
void ExpandClippedVertices(const TRndDecalInterface::TDecal& decal, const WorkFace& face, WorkFace::Vertex* vertices, const int vertexCount) // FUNCTION: SHH 0x11103380
{








	const float dx = MMax(MathAbs(face.m_vertices[1].m_position.x - face.m_vertices[0].m_position.x), MathAbs(face.m_vertices[2].m_position.x - face.m_vertices[0].m_position.x));
	const float dy = MMax(MathAbs(face.m_vertices[1].m_position.y - face.m_vertices[0].m_position.y), MathAbs(face.m_vertices[2].m_position.y - face.m_vertices[0].m_position.y));
	const float dz = MMax(MathAbs(face.m_vertices[1].m_position.z - face.m_vertices[0].m_position.z), MathAbs(face.m_vertices[2].m_position.z - face.m_vertices[0].m_position.z));

	float x1, x2, x3;
	float y1, y2, y3;





	enum { XY, XZ, YZ } barycentricPlane = XY;

	if (dx > dy)
	{



		if (dz > dy)
		{

			x1 = face.m_vertices[0].m_position.x;
			x2 = face.m_vertices[1].m_position.x;
			x3 = face.m_vertices[2].m_position.x;
			y1 = face.m_vertices[0].m_position.z;
			y2 = face.m_vertices[1].m_position.z;
			y3 = face.m_vertices[2].m_position.z;
			barycentricPlane = XZ;
		}
		else
		{
			x1 = face.m_vertices[0].m_position.x;
			x2 = face.m_vertices[1].m_position.x;
			x3 = face.m_vertices[2].m_position.x;
			y1 = face.m_vertices[0].m_position.y;
			y2 = face.m_vertices[1].m_position.y;
			y3 = face.m_vertices[2].m_position.y;
			barycentricPlane = XY;
		}
	}
	else
	{
		if (dz > dx)
		{
			x1 = face.m_vertices[0].m_position.y;
			x2 = face.m_vertices[1].m_position.y;
			x3 = face.m_vertices[2].m_position.y;
			y1 = face.m_vertices[0].m_position.z;
			y2 = face.m_vertices[1].m_position.z;
			y3 = face.m_vertices[2].m_position.z;
			barycentricPlane = YZ;
		}
		else
		{
			x1 = face.m_vertices[0].m_position.x;
			x2 = face.m_vertices[1].m_position.x;
			x3 = face.m_vertices[2].m_position.x;
			y1 = face.m_vertices[0].m_position.y;
			y2 = face.m_vertices[1].m_position.y;
			y3 = face.m_vertices[2].m_position.y;
			barycentricPlane = XY;
		}
	}
	const float determinant = (x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1);
	if (determinant == 0.0)
		return;

	const float reciprocalWidth = 1.0 / decal.m_width;
	const float reciprocalHeight = 1.0 / decal.m_height;

	const float reciprocalDeterminant = 1.0 / determinant;

	for (int i = 0; i < vertexCount; ++i)
	{
		WorkFace::Vertex& vertex = vertices[i];

		float x0, y0;
		switch (barycentricPlane)
		{

		case XY:
			x0 = vertex.m_position.x;
			y0 = vertex.m_position.y;
			break;
		case YZ:
			x0 = vertex.m_position.y;
			y0 = vertex.m_position.z;
			break;
		case XZ:
			x0 = vertex.m_position.x;
			y0 = vertex.m_position.z;
			break;
		default:
			ASSERT(false);
			break;
		}







		TVector weights;
		weights.x = ((x2 - x0) * (y3 - y0) - (x3 - x0) * (y2 - y0)) * reciprocalDeterminant;
		weights.y = ((x3 - x0) * (y1 - y0) - (x1 - x0) * (y3 - y0)) * reciprocalDeterminant;

		weights.z = 1.0 - weights.x - weights.y;

		vertex.m_position = face.m_vertices[0].m_position * weights.x + face.m_vertices[1].m_position * weights.y + face.m_vertices[2].m_position * weights.z;
		vertex.m_normal = face.m_vertices[0].m_normal * weights.x + face.m_vertices[1].m_normal * weights.y + face.m_vertices[2].m_normal * weights.z;
		vertex.m_normal.Normalize();
		vertex.m_ambientVector = face.m_vertices[0].m_ambientVector * weights.x + face.m_vertices[1].m_ambientVector * weights.y + face.m_vertices[2].m_ambientVector * weights.z;
		vertex.m_ambientVector.Normalize();
		vertex.m_ambientColor = face.m_vertices[0].m_ambientColor * weights.x + face.m_vertices[1].m_ambientColor * weights.y + face.m_vertices[2].m_ambientColor * weights.z;





		vertex.m_luv = face.m_vertices[0].m_luv * weights.x + face.m_vertices[1].m_luv * weights.y + face.m_vertices[2].m_luv * weights.z;
		TVector direction = decal.m_decalMatrix.rl - vertex.m_position;
		direction.Normalize();
		const float normalDot = vertex.m_normal ^ direction;
		float alpha = MathAbs(normalDot - decal.m_surfaceNormalACosTolerance) / (1.0f - decal.m_surfaceNormalACosTolerance);

		alpha = MClamp(alpha, 0.0, 1.0);
		alpha = 1.0f - powf(1.0f - alpha, 3.0f);
		vertex.m_alpha = static_cast<unsigned char>(MMin(MMax(alpha, 0.0), 1.0) * 255.0);

		vertex.m_uv.x = (decal.m_decalMatrix.rx ^ ((vertex.m_position - decal.m_decalMatrix.rl) * reciprocalWidth)) + 0.5;
		vertex.m_uv.y = (decal.m_decalMatrix.ry ^ ((vertex.m_position - decal.m_decalMatrix.rl) * reciprocalHeight)) + 0.5;



		vertex.m_binormal = face.m_binormal;
		vertex.m_tangent = face.m_tangent;
		vertex.m_decalSetIndex = face.m_decalSetIndex;
		vertex.m_textureLightmapped = face.m_IsTextureLightmapped;
	}


}



// Finds out which of the mesh's small bounding boxes touch the decal's box and records it in visibilityCache.
// Returns false if none does, so the mesh can be skipped. A mesh without such boxes counts as one visible box.
bool CheckGeometryMiniBoundingBoxes(TTRndMiniBBox** miniBBoxes, unsigned int& numMiniBBoxes, TRndGeometry* geometry, TRndDecalInterface::TDecal& decal, TBoundBox& decalBoundingBox, VisibilityArray& visibilityCache) // FUNCTION: SHH 0x11104480
{


	visibilityCache.Clear();

	if (geometry->m_boundData.m_numMiniBBoxes && !TRndDeviceManager::s_clientParams.m_convertTriStripsIntoTriLists)
	{

		numMiniBBoxes = geometry->m_boundData.m_numMiniBBoxes;
		*miniBBoxes = geometry->m_boundData.m_pMiniBBoxes;



		bool oneCollisionFound = false;
		for (unsigned int i = 0; i < geometry->m_boundData.m_numMiniBBoxes; ++i)
		{
			TBoundBox miniBox;
			miniBox.AddPoint(geometry->m_boundData.m_pMiniBBoxes[i].m_vMin);
			miniBox.AddPoint(geometry->m_boundData.m_pMiniBBoxes[i].m_vMax);
			bool collides = decalBoundingBox.CollidesWith(miniBox, 0.0f);

			visibilityCache.Push(collides);

			if (collides)
				oneCollisionFound = true;
		}

		if (!oneCollisionFound)
			return false;
	}
	else
	{
		visibilityCache.Push(true);
	}

	return true;
}

// Computes the directions on the triangle in which the decal's texture coordinates grow, for normal mapping.
// Also sets the decal texture coordinates of the three corners.
void CalculateTangentAndBinormal(const TRndDecalInterface::TDecal& decal, WorkFace& face) // FUNCTION: SHH 0x111046b0
{

	float reciprocalWidth = 1.0 / decal.m_width;
	float reciprocalHeight = 1.0 / decal.m_height;
	for (unsigned int vertexIndex = 0; vertexIndex != 3; ++vertexIndex)
	{
		face.m_vertices[vertexIndex].m_uv.x = (decal.m_decalMatrix.rx ^ ((face.m_vertices[vertexIndex].m_position - decal.m_decalMatrix.rl) * reciprocalWidth)) + 0.5f;
		face.m_vertices[vertexIndex].m_uv.y = (decal.m_decalMatrix.ry ^ ((face.m_vertices[vertexIndex].m_position - decal.m_decalMatrix.rl) * reciprocalHeight)) + 0.5f;
	}

	const TVector& p0 = face.m_vertices[0].m_position;
	const TVector& p1 = face.m_vertices[1].m_position;
	const TVector& p2 = face.m_vertices[2].m_position;


	TVector delta1 = p1 - p0;
	TVector delta2 = p2 - p0;






	float s1 = face.m_vertices[1].m_uv.x - face.m_vertices[0].m_uv.x;
	float t1 = face.m_vertices[1].m_uv.y - face.m_vertices[0].m_uv.y;
	float s2 = face.m_vertices[2].m_uv.x - face.m_vertices[0].m_uv.x;
	float t2 = face.m_vertices[2].m_uv.y - face.m_vertices[0].m_uv.y;


	float scale = 1.0 / (s1 * t2 - s2 * t1);


	face.m_binormal = (delta1 * t2 - delta2 * t1) * scale;

	face.m_tangent = (delta2 * s1 - delta1 * s2) * scale;

	face.m_tangent.Normalize();
	face.m_binormal.Normalize();
}


// Returns the decal's data set for the lightmap that this geometry uses, starting a new one if necessary.
// Returns null if the decal has already used all five sets.
TRndDecalInterface::DecalDataSet* DetermineDecalSet(TRndGeometry* geometry, TRndDecalInterface::TDecal& decal) // FUNCTION: SHH 0x11104a40
{
	TResource<TRndTexture> pLightmapTexture = GetGeometryLightmap(geometry);
	TRndDecalInterface::DecalDataSet* pDecalDataSet = 0;
	for (unsigned int i = 0; i < decal.GetDecalDataSetCount(); ++i)
	{
		if (decal.m_decalDataSets[i].m_pLightmap == pLightmapTexture)
		{
			return &decal.m_decalDataSets[i];
		}
	}
	pDecalDataSet = decal.GetNewDecalDataSet();
	if (pDecalDataSet)
	{
		pDecalDataSet->m_pLightmap = pLightmapTexture;
	}
	return pDecalDataSet;










}


// Looks up where the mesh's vertex streams hold position, normal, ambient light and lightmap coordinates.
// Returns false if the mesh has more than eight streams or lacks a position or normal. The last texture
// coordinate set found is taken as the lightmap's.
bool ReadVertexComponentOffsets(DecalWorkData& workData, const TRndGeometry* geometry) // FUNCTION: SHH 0x11104b50
{
	workData.numberOfStreams = geometry->GetNumVtxStreams();
	if (workData.numberOfStreams > static_cast<int>(sizeof(workData.vertexSizes) / sizeof(workData.vertexSizes[0])))
		return false;

	for (int i = 0; i < workData.numberOfStreams; ++i)
	{
		workData.vertexSizes[i] = geometry->m_pVtxStreams[i].m_vtxSize;
	}

	for (int i = 0; i < workData.numberOfStreams; ++i)
	{
		workData.vPosition.offset = DecalWorkData::VertexDataSource::invalidOffset;
		workData.vNormal.offset = DecalWorkData::VertexDataSource::invalidOffset;
		workData.vAmbientColor.offset = DecalWorkData::VertexDataSource::invalidOffset;
		workData.vAmbientVector.offset = DecalWorkData::VertexDataSource::invalidOffset;
		workData.vLightmapUV.offset = DecalWorkData::VertexDataSource::invalidOffset;
	}

	const TRndVtxFormat* vertexFormat = geometry->GetVtxFormat();
	int highestUVOrdinal = -1; // The original records the ordinal here without using it.

	for (int i = 0; i < workData.numberOfStreams; ++i)
	{
		if (workData.vPosition.offset == DecalWorkData::VertexDataSource::invalidOffset)
		{
			workData.vPosition.streamIndex = i;
			workData.vPosition.offset = vertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_POSITION, i, 0);
		}

		if (workData.vNormal.offset == DecalWorkData::VertexDataSource::invalidOffset)
		{
			workData.vNormal.streamIndex = i;
			workData.vNormal.offset = vertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, i, 0);
		}

		if (workData.vAmbientColor.offset == DecalWorkData::VertexDataSource::invalidOffset)
		{
			workData.vAmbientColor.streamIndex = i;
			workData.vAmbientColor.offset = vertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_COLOR, i, 1);
		}

		if (workData.vAmbientVector.offset == DecalWorkData::VertexDataSource::invalidOffset)
		{
			workData.vAmbientVector.streamIndex = i;
			workData.vAmbientVector.offset = vertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, i, 1);
		}

		unsigned int uvOrdinal = 0;
		unsigned int uvOffset = vertexFormat->GetByteOffsetForUsageLastOrdinal(RND_VTXATTRIBUTEUSAGE_TEXCOORD, uvOrdinal, i);
		if (uvOffset != DecalWorkData::VertexDataSource::invalidOffset)
		{
			highestUVOrdinal = uvOrdinal;
			workData.vLightmapUV.offset = uvOffset;
			workData.vLightmapUV.streamIndex = i;
		}
	}

	if (workData.vPosition.offset == DecalWorkData::VertexDataSource::invalidOffset)
		return false;
	if (workData.vNormal.offset == DecalWorkData::VertexDataSource::invalidOffset)
		return false;
	return true;
}







// Reads the three corner positions of a triangle from the locked vertex buffers, computes the face normal, and
// remembers where each vertex starts in every stream.
void ReadFaceVertexPositionsAndBases(const DecalWorkData& workData, WorkFace& face, unsigned char** vertexBuffers) // FUNCTION: SHH 0x11104d80
{
	for (int i = 0; i < workData.numberOfStreams; ++i)
	{
		face.m_vertexBases[i][0] = vertexBuffers[i] + face.m_indices[0] * workData.vertexSizes[i];
		face.m_vertexBases[i][1] = vertexBuffers[i] + face.m_indices[1] * workData.vertexSizes[i];
		face.m_vertexBases[i][2] = vertexBuffers[i] + face.m_indices[2] * workData.vertexSizes[i];
	}


	for (int i = 0; i < 3; ++i)
	{
		float* pOffset = reinterpret_cast<float*>(face.m_vertexBases[workData.vPosition.streamIndex][i] + workData.vPosition.offset);

		face.m_vertices[i].m_position.x = pOffset[0];
		face.m_vertices[i].m_position.y = pOffset[1];
		face.m_vertices[i].m_position.z = pOffset[2];
	}


	face.m_faceNormal = (face.m_vertices[2].m_position - face.m_vertices[1].m_position) % (face.m_vertices[1].m_position - face.m_vertices[0].m_position);
	face.m_faceNormal.Normalize();
}

// Returns true if the triangle doesn't face the decal squarely enough to receive it. With
// m_includeNegativeTolerance, triangles that face the opposite way are accepted as well.
bool AngleCullTriangle(const TRndDecalInterface::TDecal& decal, const WorkFace& face) // FUNCTION: SHH 0x11104f50
{
	float faceDotNormal = face.m_faceNormal ^ -decal.m_decalMatrix.rz;
	if (decal.m_includeNegativeTolerance)
	{
		faceDotNormal = MAbs(faceDotNormal);
	}
	return faceDotNormal <= decal.m_surfaceNormalACosTolerance;
}


// Returns true if the triangle's bounding sphere doesn't reach the decal's bounding sphere, so the triangle can
// be skipped.
bool SphereCullTriangle(const DecalWorkData& workData, const WorkFace& face) // FUNCTION: SHH 0x11105060
{
	TVector min;
	TVector max;




	min.x = Min3(face.m_vertices[0].m_position.x, face.m_vertices[1].m_position.x, face.m_vertices[2].m_position.x);
	min.y = Min3(face.m_vertices[0].m_position.y, face.m_vertices[1].m_position.y, face.m_vertices[2].m_position.y);
	min.z = Min3(face.m_vertices[0].m_position.z, face.m_vertices[1].m_position.z, face.m_vertices[2].m_position.z);

	max.x = Max3(face.m_vertices[0].m_position.x, face.m_vertices[1].m_position.x, face.m_vertices[2].m_position.x);
	max.y = Max3(face.m_vertices[0].m_position.y, face.m_vertices[1].m_position.y, face.m_vertices[2].m_position.y);
	max.z = Max3(face.m_vertices[0].m_position.z, face.m_vertices[1].m_position.z, face.m_vertices[2].m_position.z);

	TVector center = min;
	center += max;
	center /= 2.0f;

	max -= min;
	max /= 2.0f;
	float radius = max.Length();

	center -= workData.boundCenter;
	float distanceSquared = center.LengthSquared();

	radius += workData.boundRadius;

	return distanceSquared > radius * radius;
}




// Unpacks the normals, ambient light and lightmap coordinates of a triangle's corners. The ambient colour
// becomes white if the mesh has none; other missing components are left unset.
void ReadFaceVertexComponents(const DecalWorkData& workData, WorkFace& face) // FUNCTION: SHH 0x11105270
{



	if (workData.vAmbientColor.offset != DecalWorkData::VertexDataSource::invalidOffset)
	{
		for (unsigned int vertexIndex = 0; vertexIndex != 3; ++vertexIndex)
		{
			unsigned char* bytes = face.m_vertexBases[workData.vAmbientColor.streamIndex][vertexIndex] + workData.vAmbientColor.offset;




			float t;

			for (int i = 0; i < 4; ++i)
				(&face.m_vertices[vertexIndex].m_ambientColor.x)[i] = static_cast<float>(bytes[i]) / 255.0f;



			t = face.m_vertices[vertexIndex].m_ambientColor.x;
			face.m_vertices[vertexIndex].m_ambientColor.x = face.m_vertices[vertexIndex].m_ambientColor.z;
			face.m_vertices[vertexIndex].m_ambientColor.z = t;

		}
	}
	else
	{
		for (int vert = 0; vert < 3; ++vert)
		{


			face.m_vertices[vert].m_ambientColor.x = face.m_vertices[vert].m_ambientColor.y =
				face.m_vertices[vert].m_ambientColor.z = face.m_vertices[vert].m_ambientColor.w = 1.0f;
		}
	}





	if (workData.vNormal.offset != DecalWorkData::VertexDataSource::invalidOffset)
	{
		for (unsigned int vertexIndex = 0; vertexIndex != 3; ++vertexIndex)
		{

			unsigned int fourBytes = *reinterpret_cast<const unsigned int*>(face.m_vertexBases[workData.vNormal.streamIndex][vertexIndex] + workData.vNormal.offset);
			unsigned char* bytes = reinterpret_cast<unsigned char*>(&fourBytes);






			face.m_vertices[vertexIndex].m_normal.x = static_cast<float>(bytes[0]);
			face.m_vertices[vertexIndex].m_normal.y = static_cast<float>(bytes[1]);
			face.m_vertices[vertexIndex].m_normal.z = static_cast<float>(bytes[2]);
			face.m_vertices[vertexIndex].m_normal *= 1.0f / 127.0f;
			face.m_vertices[vertexIndex].m_normal -= 1.0f;
		}
	}

	if (workData.vAmbientVector.offset != DecalWorkData::VertexDataSource::invalidOffset)
	{
		for (unsigned int vertexIndex = 0; vertexIndex != 3; ++vertexIndex)
		{

			unsigned int fourBytes = *reinterpret_cast<const unsigned int*>(face.m_vertexBases[workData.vAmbientVector.streamIndex][vertexIndex] + workData.vAmbientVector.offset);
			unsigned char* bytes = reinterpret_cast<unsigned char*>(&fourBytes);






			face.m_vertices[vertexIndex].m_ambientVector.x = static_cast<float>(bytes[0]);
			face.m_vertices[vertexIndex].m_ambientVector.y = static_cast<float>(bytes[1]);
			face.m_vertices[vertexIndex].m_ambientVector.z = static_cast<float>(bytes[2]);
			face.m_vertices[vertexIndex].m_ambientVector *= 1.0f / 127.0f;
			face.m_vertices[vertexIndex].m_ambientVector -= 1.0f;
		}
	}



	if (workData.vLightmapUV.offset != DecalWorkData::VertexDataSource::invalidOffset)
	{
		for (int i = 0; i < 3; ++i)
		{
			float* pLightmapUV = reinterpret_cast<float*>(face.m_vertexBases[workData.vLightmapUV.streamIndex][i] + workData.vLightmapUV.offset);
			face.m_vertices[i].m_luv.x = pLightmapUV[0];
			face.m_vertices[i].m_luv.y = pLightmapUV[1];
		}
	}
}

// Cuts a triangle down to the part inside the decal's box. Only positions are written to targetBuffer.
// finalNumberOfVertices is 0 if nothing is left.
void ClipTriangles(const DecalWorkData& workData, const WorkFace& face, WorkFace::Vertex* targetBuffer, unsigned int& finalNumberOfVertices) // FUNCTION: SHH 0x11105620
{
	WorkFace::Vertex aBuffer[DecalWorkData::sizeOfClipedVertexBuffer * 3];
	unsigned int aBufferUsed = 0;




	WorkFace::Vertex* inputBuffer = targetBuffer;
	WorkFace::Vertex* outputBuffer = aBuffer;
	unsigned int* inputCount = &finalNumberOfVertices;
	unsigned int* outputCount = &aBufferUsed;


	*inputCount = 3;
	for (int vertexIndex = 0; vertexIndex != 3; ++vertexIndex)
		inputBuffer[vertexIndex].m_position = face.m_vertices[vertexIndex].m_position;







	bool bufferOrder = true;
	for (unsigned int clippingPlaneIndex = 0; clippingPlaneIndex != 6; ++clippingPlaneIndex)
	{

		if (bufferOrder)
		{
			inputBuffer = targetBuffer;
			inputCount = &finalNumberOfVertices;
			outputBuffer = aBuffer;
			outputCount = &aBufferUsed;

		}
		else
		{
			inputBuffer = aBuffer;
			inputCount = &aBufferUsed;
			outputBuffer = targetBuffer;
			outputCount = &finalNumberOfVertices;
		}
		bufferOrder = !bufferOrder;

		if (*inputCount == 0)
		{
			finalNumberOfVertices = 0;
			return;
		}

		float planeDistances[DecalWorkData::sizeOfClipedVertexBuffer];
		for (unsigned int vertexIndex = 0; vertexIndex < *inputCount; ++vertexIndex)
			planeDistances[vertexIndex] = workData.clippingPlanes[clippingPlaneIndex].DistanceToPlane(inputBuffer[vertexIndex].m_position);


		unsigned int inputCountProper = *inputCount;
		*outputCount = 0;

		for (unsigned int vertexIndex = 0; vertexIndex < inputCountProper; ++vertexIndex)
		{
			int indexCur = vertexIndex;


			int indexNext = (vertexIndex + 1) % inputCountProper;



			if (planeDistances[indexCur] >= 0.0f)
			{
				outputBuffer[*outputCount].m_position = inputBuffer[indexCur].m_position;
				++*outputCount;
			}



			if (planeDistances[indexCur] * planeDistances[indexNext] < 0.0f)
			{
				ASSERT(*outputCount < workData.sizeOfClipedVertexBuffer);
				if (*outputCount >= workData.sizeOfClipedVertexBuffer)
					continue;




				float clipScaleFactor = planeDistances[indexCur] - planeDistances[indexNext];
				if (clipScaleFactor != 0.0f)
					clipScaleFactor = planeDistances[indexCur] / clipScaleFactor;
				ASSERTMSG(( clipScaleFactor >= 0.0f ) && ( clipScaleFactor <= 1.0f ), TErrorString("clipScaleFactor is invalid: %f", clipScaleFactor));


				outputBuffer[*outputCount].m_position = inputBuffer[indexCur].m_position +
					(inputBuffer[indexNext].m_position - inputBuffer[indexCur].m_position) * clipScaleFactor;
				++*outputCount;
			}

		}
	}
}

// Collects the static level triangles inside the decal's box and puts the clipped pieces into the shared vertex
// pool. Returns false if the pool or the decal's lightmap sets run out.
bool TRndDecalAgent::CalculateDecalVertexData(TRndDecalInterface::TDecal& decal) // FUNCTION: SHH 0x11105cb0
{

	decal.m_surfaceNormalACosTolerance = MMin(MMax(MathAbs(decal.m_surfaceNormalACosTolerance), 0.01), 1.0);















	s_VertexScratchPool.Reset();

	DecalWorkData workData;
	enum { LEFT_PLANE, RIGHT_PLANE, FRONT_PLANE, BACK_PLANE, BOTTOM_PLANE, TOP_PLANE };

	TMatrix4& decalMatrix = decal.m_decalMatrix;
	workData.clippingPlanes[LEFT_PLANE].Set(decalMatrix.rx, (-decalMatrix.rx * decal.m_width) / 2.0f + decalMatrix.GetTranslation());
	workData.clippingPlanes[RIGHT_PLANE].Set(-decalMatrix.rx, (decalMatrix.rx * decal.m_width) / 2.0f + decalMatrix.GetTranslation());
	workData.clippingPlanes[FRONT_PLANE].Set(-decalMatrix.rz, (decalMatrix.rz * decal.m_depth) / 2.0f + decalMatrix.GetTranslation());
	workData.clippingPlanes[BACK_PLANE].Set(decalMatrix.rz, (-decalMatrix.rz * decal.m_depth) / 2.0f + decalMatrix.GetTranslation());
	workData.clippingPlanes[BOTTOM_PLANE].Set(decalMatrix.ry, (-decalMatrix.ry * decal.m_height) / 2.0f + decalMatrix.GetTranslation());
	workData.clippingPlanes[TOP_PLANE].Set(-decalMatrix.ry, (decalMatrix.ry * decal.m_height) / 2.0f + decalMatrix.GetTranslation());

	workData.boundingBox.AddPoint(decalMatrix.GetTranslation() + (decalMatrix.rx * decal.m_width) / 2.0f);
	workData.boundingBox.AddPoint(decalMatrix.GetTranslation() + (-decalMatrix.rx * decal.m_width) / 2.0f);
	workData.boundingBox.AddPoint(decalMatrix.GetTranslation() + (decalMatrix.ry * decal.m_height) / 2.0f);
	workData.boundingBox.AddPoint(decalMatrix.GetTranslation() + (-decalMatrix.ry * decal.m_height) / 2.0f);
	workData.boundingBox.AddPoint(decalMatrix.GetTranslation() + (decalMatrix.rz * decal.m_depth) / 2.0f);
	workData.boundingBox.AddPoint(decalMatrix.GetTranslation() + (-decalMatrix.rz * decal.m_depth) / 2.0f);

	workData.boundCenter = workData.boundingBox.GetCenter(); workData.boundRadius = workData.boundingBox.GetRadius();



	startDecal = TTimerManager::GetClocksDelta(0);
	workData.numberOfTrianglesProcessed = 0;
	workData.numberOfTrianglesSphereCulled = 0;
	workData.numberOfTrianglesMiniboxCulled = 0;
	workData.numberOfTrianglesMaterialCulled = 0;
	workData.numberOfTrianglesFullyClipped = 0;
	workData.numberOfTrianglesGenerated = 0;
	workData.numberOfTrianglesGeometrySphereCulled = 0;
	workData.numberOfTrianglesAngleCulled = 0;



	TRndCamera proxyCamera(RND_CAMERA_2D);
	proxyCamera.SetAspectRatio(decal.m_height / decal.m_width);
	proxyCamera.SetFOV(decal.m_height);
	proxyCamera.SetMatrix(decal.m_decalMatrix);
	proxyCamera.SetNearClip(1.0f);
	proxyCamera.SetFarClip(decal.m_depth);


	TRndCameraState::PushCurrent(&proxyCamera);


	m_portalAgent.SetExecutionHints(0x4e);
	m_portalAgent.SetInputList(0, m_pInputLists[0]);
	static_cast<TRndAgent&>(m_portalAgent).Execute();


	TRndSceneLink* runner = m_portalAgent.GetOutputList(RND_PORTALLIST_STATIC, 0)->m_renderableList.GetHead();
	while (runner)
	{
		TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
		TRndRenderableType renderableType = pRenderable->GetRenderableType();


		if (renderableType == RND_RENDERABLE_MESH)
		{
			TRndMeshStatic* mesh = static_cast<TRndMeshStatic*>(pRenderable);



			for (int geometryIndex = 0; geometryIndex != mesh->m_numGeometries; ++geometryIndex)
			{
				TRndGeometry* geometry = &mesh->m_pGeometries[geometryIndex];


				workData.numberOfTrianglesProcessed += geometry->m_numPrimitives;





				TResource<TRndMaterial> geometryMaterial = mesh->GetMaterial(geometryIndex);
				bool materialCulled = false;
				if (geometryMaterial.IsPtrValid())
				{
					if (geometryMaterial->GetFinalBlendMode() != RND_FINALBLEND_REPLACE)
						materialCulled = true;
					if (geometryMaterial->m_alphaTestMode != RND_ALPHATEST_NONE)
						materialCulled = true;
					if (geometryMaterial->GetType() == RND_MATERIAL_DYNAMICWATER)
						materialCulled = true;
				}
				else
				{
					materialCulled = true;
				}

				if (materialCulled)
				{

					workData.numberOfTrianglesMaterialCulled += geometry->m_numPrimitives;

					continue;
				}




				TBoundSphere geometryBoundSphere = geometry->m_boundData.m_boundSphere;

				TVector temp = geometryBoundSphere.m_center;
				if (!SpheresIntersect(temp, workData.boundCenter, geometryBoundSphere.m_radius, workData.boundRadius))
				{

					workData.numberOfTrianglesGeometrySphereCulled += geometry->m_numPrimitives;

					continue;
				}










				TTRndMiniBBox proxyMiniBBox;
				proxyMiniBBox.m_firstPrimitiveID = 0;
				proxyMiniBBox.m_numPrimitives = geometry->m_numPrimitives;

				unsigned int numMiniBBoxes = 1;
				TTRndMiniBBox* miniBBoxes = &proxyMiniBBox;

				VisibilityArray visibilityCache;
				bool boundingBoxesIntersect = CheckGeometryMiniBoundingBoxes(&miniBBoxes, numMiniBBoxes, geometry, decal, workData.boundingBox, visibilityCache);
				if (!boundingBoxesIntersect)
					continue;

				TRndDecalInterface::DecalDataSet* pDecalDataSet = DetermineDecalSet(geometry, decal);
				if (!pDecalDataSet)
				{
					static bool loggedMessage = false;

					loggedMessage = true;
					Log("Failed to decal because we ran out of decal sets");

					return false;
				}

				bool geometryIsLightmapped = pDecalDataSet->m_pLightmap.IsResourceValid();

				bool readSuccess = ReadVertexComponentOffsets(workData, geometry);
				if (!readSuccess)
					continue;

				unsigned int numPrimitives;
				int indexBufferCount;
				int indexBufferIncrement;





				if (geometry->m_primitiveType == D3DPT_TRIANGLELIST)
				{
					numPrimitives = geometry->m_numPrimitives;
					indexBufferCount = numPrimitives * 3;
					indexBufferIncrement = 3;
				}
				else if (geometry->m_primitiveType == D3DPT_TRIANGLESTRIP)
				{
					numPrimitives = geometry->m_numPrimitives;
					indexBufferCount = numPrimitives + 2;
					indexBufferIncrement = 1;
				}
				else
					continue;




				unsigned char* vertexBuffers[8];

				for (int i = 0; i < 8; ++i)
				{
					if (i < workData.numberOfStreams)
					{
						geometry->m_pVtxStreams[i].m_pVertexBuffer->Lock(0, 0, reinterpret_cast<void**>(&vertexBuffers[i]), D3DLOCK_READONLY);
						vertexBuffers[i] += geometry->m_pVtxStreams[i].m_vertexBufferOffset;
					}
					else
						vertexBuffers[i] = 0;
				}


				workData.indicesAre16Bit = geometry->m_useIndex16;
				unsigned short* indexBuffer16 = 0;
				unsigned int* indexBuffer32 = 0;
				if (workData.indicesAre16Bit)

					geometry->m_pIndexBuffer->Lock(0, 0, reinterpret_cast<void**>(&indexBuffer16), D3DLOCK_READONLY);

				else

					geometry->m_pIndexBuffer->Lock(0, 0, reinterpret_cast<void**>(&indexBuffer32), D3DLOCK_READONLY);



				bool failed = false;


				++gNumLocksThisFrame;
				gNumVerticesThisFrame += geometry->m_numVtx;



				for (unsigned int i = 0; i < numMiniBBoxes; ++i)
				{

					if (miniBBoxes[i].m_firstPrimitiveID >= geometry->m_numPrimitives)
						continue;
					if (miniBBoxes[i].m_numPrimitives > geometry->m_numPrimitives - miniBBoxes[i].m_firstPrimitiveID)
						continue;


					if (!visibilityCache.IsVisible(i))
					{

						workData.numberOfTrianglesMiniboxCulled += geometry->m_numPrimitives;

						continue;
					}




					int startIndex;
					int endIndex;

					if (geometry->m_primitiveType == D3DPT_TRIANGLELIST)
					{
						startIndex = miniBBoxes[i].m_firstPrimitiveID * 3 + 2;
						endIndex = (miniBBoxes[i].m_firstPrimitiveID + miniBBoxes[i].m_numPrimitives) * 3;
						workData.clockwiseWinding = 0;
					}
					else if (geometry->m_primitiveType == D3DPT_TRIANGLESTRIP)
					{
						startIndex = miniBBoxes[i].m_firstPrimitiveID + 2;
						endIndex = miniBBoxes[i].m_firstPrimitiveID + miniBBoxes[i].m_numPrimitives + 2;
						workData.clockwiseWinding = (startIndex % 2) == 0;
					}
					else
					{
						ASSERT(false);
					}



					if (geometry->m_renderRangeStart != 0xffffffff && geometry->m_renderRangeCount != 0xffffffff)
					{
						startIndex += geometry->m_renderRangeStart;
						endIndex += geometry->m_renderRangeStart;
					}


					for (int indexBufferIndex = startIndex; indexBufferIndex < endIndex; indexBufferIndex += indexBufferIncrement)
					{

						if (geometry->m_primitiveType == D3DPT_TRIANGLESTRIP)
							workData.clockwiseWinding = !workData.clockwiseWinding;


						WorkFace face;


						if (workData.indicesAre16Bit)
						{
							face.m_indices[0] = indexBuffer16[indexBufferIndex - 2];
							face.m_indices[1 + workData.clockwiseWinding] = indexBuffer16[indexBufferIndex - 1];
							face.m_indices[2 - workData.clockwiseWinding] = indexBuffer16[indexBufferIndex];
						}
						else
						{
							face.m_indices[0] = indexBuffer32[indexBufferIndex - 2];
							face.m_indices[1 + workData.clockwiseWinding] = indexBuffer32[indexBufferIndex - 1];
							face.m_indices[2 - workData.clockwiseWinding] = indexBuffer32[indexBufferIndex];
						}


						if (face.m_indices[0] == face.m_indices[1])
							continue;
						if (face.m_indices[1] == face.m_indices[2])
							continue;
						if (face.m_indices[2] == face.m_indices[0])
							continue;

						ReadFaceVertexPositionsAndBases(workData, face, vertexBuffers);












						if (AngleCullTriangle(decal, face))
						{

							++workData.numberOfTrianglesAngleCulled;

							continue;
						}


						if (SphereCullTriangle(workData, face))
						{

							++workData.numberOfTrianglesSphereCulled;

							continue;
						}








						WorkFace::Vertex clippedVertices[DecalWorkData::sizeOfClipedVertexBuffer];
						unsigned int numberOfClippedVertices = 0;

						ClipTriangles(workData, face, clippedVertices, numberOfClippedVertices);



						if (numberOfClippedVertices < 3)
						{

							++workData.numberOfTrianglesFullyClipped;

							continue;
						}

						ReadFaceVertexComponents(workData, face);
						CalculateTangentAndBinormal(decal, face);

						face.m_IsTextureLightmapped = pDecalDataSet->m_pLightmap.IsResourceValid();
						face.m_decalSetIndex = pDecalDataSet->m_SetIndex;

						ExpandClippedVertices(decal, face, clippedVertices, numberOfClippedVertices);



						for (unsigned int vertexIndex = 2; vertexIndex < numberOfClippedVertices; ++vertexIndex)
						{
							bool success = true;
							success = success && s_VertexScratchPool.AddVertex(clippedVertices[0]);
							success = success && s_VertexScratchPool.AddVertex(clippedVertices[vertexIndex - 1]);
							success = success && s_VertexScratchPool.AddVertex(clippedVertices[vertexIndex]);
							if (!success)
							{
								static bool loggedMessage = false;

								loggedMessage = true;
								Log("Failed to decal because we ran out of vertices ");

								failed = true;
							}
							++pDecalDataSet->m_TriangleCount;

							++workData.numberOfTrianglesGenerated;

						}

						if (failed)
							break;

					}

					if (failed)
						break;

				}


				for (int i = 0; i < 8; ++i)
				{
					if (vertexBuffers[i])
						geometry->m_pVtxStreams[i].m_pVertexBuffer->Unlock();
				}
				geometry->m_pIndexBuffer->Unlock();


				pDecalDataSet->m_boundingBox = workData.boundingBox;

				if (failed)
					return false;

			}
		}


		runner = runner->m_pNext;
	}


	endDecal = TTimerManager::GetClocksDelta(0);
	gLastMSDecalGenerationThisFrame += TTimerManager::ConvertDeltaClocksToMs(endDecal, startDecal);
























	TRndCameraState::PopCurrent();
	return true;
}




// Builds the renderable geometry for one data set of a decal from its vertices in the shared pool. It sends
// only the components that the material's vertex format has. Returns null if the set is empty or the geometry
// can't be created and filled.
TRndImmGeometry* TRndDecalAgent::CreateImmGeometry(TRndDecalInterface::DecalDataSet& decalDataSet, TResource<TRndMaterial> rndMaterial) // FUNCTION: SHH 0x11108b20
{
	if (decalDataSet.m_TriangleCount == 0)
		return 0;



	if (s_VertexScratchPool.GetVertexCount() == 0)
		return 0;


	const TRndVtxFormat* pVertexFormat = rndMaterial->GetVtxFormatStatic();
	if (decalDataSet.m_pLightmap.IsResourceValid())
		pVertexFormat = rndMaterial->GetVtxFormatStaticLightmapped();



	bool bSendNorms = pVertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 0) != DecalWorkData::VertexDataSource::invalidOffset;
	bool bSendBiNrm = pVertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_BINORMAL, 0, 0) != DecalWorkData::VertexDataSource::invalidOffset;
	bool bSendTangt = pVertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TANGENT, 0, 0) != DecalWorkData::VertexDataSource::invalidOffset;
	bool bSendUVs = pVertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TEXCOORD, 0, 0) != DecalWorkData::VertexDataSource::invalidOffset;
	bool bSendColor = pVertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_COLOR, 0, 0) != DecalWorkData::VertexDataSource::invalidOffset;

	bool bSendAmbNorms = false; bool bSendAmbColor = false; bool bSendLightmapUV = false;
	unsigned int lightmapOrdinal = 0;
	if (decalDataSet.m_pLightmap.IsResourceValid())
	{

		bSendLightmapUV = pVertexFormat->GetByteOffsetForUsageLastOrdinal(RND_VTXATTRIBUTEUSAGE_TEXCOORD, lightmapOrdinal, 0) != DecalWorkData::VertexDataSource::invalidOffset;
	}
	else
	{

		bSendAmbNorms = pVertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 1) != DecalWorkData::VertexDataSource::invalidOffset;
		bSendAmbColor = pVertexFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_COLOR, 0, 1) != DecalWorkData::VertexDataSource::invalidOffset;
	}




	TRndImmGeometry* immGeometry = TRndImmGeometry::Create(0x180, decalDataSet.m_TriangleCount * 3, 0, 3, static_cast<eRndCoordSystem>(0));

	if (immGeometry)
	{

		immGeometry->SetWorldMtx(&TMatrix4::IDENTITY);
		immGeometry->SetMaterial(rndMaterial);
		immGeometry->SetVertexFormat(pVertexFormat);
		immGeometry->AddStateFlag(0x1000000, 0);

		immGeometry->AddAndRemoveStateFlag(0x8000, 0x14000, 0);

		TBoundSphere boundSphere(decalDataSet.m_boundingBox.GetCenter(), decalDataSet.m_boundingBox.GetRadius());
		immGeometry->SetBound(boundSphere);

		if (decalDataSet.m_pLightmap.IsResourceValid())
		{
			immGeometry->SetLightmappedSortFlag();
			immGeometry->SetLightmap(decalDataSet.m_pLightmap);
		}


		DecalVertexPool::Vertex* vertexData = s_VertexScratchPool.GetVertices();
		TRndImmStream& s = immGeometry->GetStream(IMMSTREAM_VERTEX);
		if (s.Lock(0, -1))
		{




			int vertexCount = 0;
			int vertexIndex = 0;




			TRndColor color;
			color.r = color.g = color.b = 0.0f;
			bool success = true;
			while (vertexCount < decalDataSet.m_TriangleCount * 3)
			{
				if (vertexIndex >= s_VertexScratchPool.GetVertexCount())
				{
					success = false;
					break;
				}

				if (vertexData[vertexIndex].m_ownerDecalSet != decalDataSet.m_SetIndex)
				{
					vertexIndex++;
					continue;
				}

				s.SetAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, vertexData[vertexIndex].m_position, 0);


				color.a = vertexData[vertexIndex].m_alpha / 255.0f;

				if (bSendColor)
					s.SetAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, color, 0);
				if (bSendUVs)
					s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, TVector2(vertexData[vertexIndex].m_u / 255.0f, vertexData[vertexIndex].m_v / 255.0f), 0);

				if (bSendNorms)
					s.SetAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, TRndImmPByte(vertexData[vertexIndex].m_normal), 0);
				if (bSendBiNrm)
					s.SetAttribute(RND_VTXATTRIBUTEUSAGE_BINORMAL, TRndImmPByte(vertexData[vertexIndex].m_binormal), 0);

				if (bSendTangt)
					s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TANGENT, TRndImmPByte(vertexData[vertexIndex].m_tangent), 0);

				if (!decalDataSet.m_pLightmap.IsResourceValid())
				{
					if (bSendAmbNorms)
						s.SetAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, reinterpret_cast<TRndImmPByte&>(vertexData[vertexIndex].vertexLightmap.m_ambientVector), 1);
					if (bSendAmbColor)
						s.SetAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, reinterpret_cast<TColor&>(vertexData[vertexIndex].vertexLightmap.m_ambientColor), 1);
				}
				else
				{
					if (bSendLightmapUV)
						s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, TVector2(vertexData[vertexIndex].textureLightmap.m_lu, vertexData[vertexIndex].textureLightmap.m_lv), lightmapOrdinal);
				}

				s.Next();
				vertexIndex++;
				vertexCount++;
			}
			s.Unlock();

			if (success)
				return immGeometry;
		}

		immGeometry->MarkForDeletion();
	}
	return 0;
}






// Compiler-generated in this object:
// Packs a vertex into the pool, with clamped texture coordinates; returns false if the pool is full.
bool DecalVertexPool::AddVertex(WorkFace::Vertex& vertex) // FUNCTION: SHH 0x1110b760
{
	if (m_UsedVertexCount >= s_MaxVertices)
		return false;
	Vertex& newVertex = m_Vertices[m_UsedVertexCount];
	++m_UsedVertexCount;
	newVertex.m_position.x = vertex.m_position.x;
	newVertex.m_position.y = vertex.m_position.y;
	newVertex.m_position.z = vertex.m_position.z;

	newVertex.m_normal = vertex.m_normal;
	newVertex.m_binormal = vertex.m_binormal;
	newVertex.m_tangent = vertex.m_tangent;

	if (vertex.m_textureLightmapped)
	{
		newVertex.textureLightmap.m_lu = vertex.m_luv.x;
		newVertex.textureLightmap.m_lv = vertex.m_luv.y;
	}
	else
	{
		newVertex.vertexLightmap.m_ambientVector = TRndImmPByte(vertex.m_ambientVector).m_dataUlong;
		TVector4 color = vertex.m_ambientColor * 255.0f;
		newVertex.vertexLightmap.m_ambientColor = TColor(static_cast<unsigned char>(color.w), static_cast<unsigned char>(color.x), static_cast<unsigned char>(color.y), static_cast<unsigned char>(color.z)).Data();
	}

	newVertex.m_u = static_cast<unsigned char>(MMin(MMax(vertex.m_uv.x, 0.0), 1.0) * 255.0);
	newVertex.m_v = static_cast<unsigned char>(MMin(MMax(vertex.m_uv.y, 0.0), 1.0) * 255.0);

	newVertex.m_ownerDecalSet = vertex.m_decalSetIndex;
	newVertex.m_alpha = static_cast<unsigned char>(vertex.m_alpha);

	return true;
}
// Starts without vertex streams and with all vertex sizes at 0.
DecalWorkData::DecalWorkData() : numberOfStreams(-1) // FUNCTION: SHH 0x1110bc30
{
	for (int i = 0; i < 8; ++i) { vertexSizes[i] = 0; }
}


// FUNCTION: SHH 0x1110b560 ??_GTRndDecalAgent@@UAEPAXI@Z
// FUNCTION: SHH 0x1110be00 ??0Vertex@WorkFace@@QAE@XZ
// FUNCTION: SHH 0x1110bee0 ??0DecalVertexPool@@QAE@XZ
