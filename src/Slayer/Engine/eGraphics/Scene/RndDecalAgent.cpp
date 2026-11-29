#include "RndDecalAgent.h"
#include "../Geometry/RndGeometry.h"
#include "../material/RndMaterial.h"
#include "../../../Standard/StdMathTrig.h"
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
	int numberOfTrianglesAngleCulled;
};

#include "../Geometry/rndModel.h"







float Max3(float a, float b, float c) // STUB: SHH 0x111029e0 // The nested maximum helper expands without the retail branch structure.
{
	return MMax(MMax(a, b), c);

}
float Min3(float a, float b, float c) // STUB: SHH 0x11102a40 // The nested minimum helper expands without the retail branch structure.
{
	return MMin(MMin(a, b), c);

}
bool SpheresIntersect(const TVector& v1, const TVector& v2, float r1, float r2) // FUNCTION: SHH 0x11102aa0
{
	return (v1 - v2).LengthSquared() < r1 * r1 + 2.0 * r1 * r2 + r2 * r2;
}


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











































bool DecalVertexPool::AddVertex(WorkFace::Vertex& vertex) // STUB: SHH 0x1110b760 // The decal work-data, clipping, or vertex emission path is incomplete.
{
	return false;































}






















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





void VisibilityArray::Clear() // FUNCTION: SHH 0x1110bb80
{
	for (int i = 0; i < BankCount; ++i) { m_Data[i] = 0; }

}











void VisibilityArray::Set(unsigned int index, bool value) // FUNCTION: SHH 0x1110b4c0
{
	if (index >= Capacity)
	{
		return;
	}
	int bank = index / 32;
	int remainder = index - bank * 32;
	if (value)
	{
		m_Data[bank] |= 1U << remainder;
	}
	else
	{
		m_Data[bank] &= ~(1U << remainder);
	}
}



bool VisibilityArray::Get(unsigned int index) // FUNCTION: SHH 0x1110bbd0
{
	if (index >= Capacity) { return true; }
	int bank = index / 32;
	int remainder = index - bank * 32;
	return (m_Data[bank] & (1U << remainder)) != 0;


}

void VisibilityArray::UnitTest() // STUB: SHH 0x1110ac80 // The PC helper body and its original caller have not both been recovered.
{
























}












DecalWorkData::DecalWorkData() : numberOfStreams(-1) // FUNCTION: SHH 0x1110bc30
{
	for (int i = 0; i < 8; ++i) { vertexSizes[i] = 0; }
}



























































































































TRndDecalAgent::TRndDecalAgent() // STUB: SHH 0x11102b00 // The decal work-data, clipping, or vertex emission path is incomplete.
{
	InitLists(1, 0, 1);
	VisibilityArray::UnitTest();













}

TRndDecalAgent::~TRndDecalAgent() // FUNCTION: SHH 0x11102bd0
{




}




void TRndDecalAgent::Execute() // STUB: SHH 0x11102c30 // The decal work-data, clipping, or vertex emission path is incomplete.
{



































































































































































}


static TResource<TRndTexture> GetGeometryLightmap(TRndGeometry* pRenderable) // STUB: SHH 0x11104ad0 static GetGeometryLightmap // The two checked parent pointers still use different stack slots.
{
	if (!pRenderable->GetLightmappedSortFlag())
	{
		return TResource<TRndTexture>();
	}
	const TRndStaticRenderable* pGeometryParent = pRenderable->m_pParent;
	if (!pGeometryParent)
	{
		return TResource<TRndTexture>();
	}
	const TRndModel* pModel = static_cast<const TRndModel*>(pGeometryParent->m_pParent);
	if (!pModel)
	{
		return TResource<TRndTexture>();
	}
	return pModel->GetLightmap();


}

void TRndDecalAgent::OnMapUnload() // FUNCTION: SHH 0x11103370
{
	ClearDecals();
}

void ExpandClippedVertices(const TRndDecalInterface::TDecal& decal, const WorkFace& face, WorkFace::Vertex* vertices, const int vertexCount) // STUB: SHH 0x11103380 // The projection or clipping math and its inline vector operations are incomplete.
{






















































































































































}










bool CheckGeometryMiniBoundingBoxes(TTRndMiniBBox** miniBBoxes, unsigned int& numMiniBBoxes, TRndGeometry* geometry, TRndDecalInterface::TDecal& decal, TBoundBox& decalBoundingBox, VisibilityArray& visibilityCache) // STUB: SHH 0x11104480 // The decal work-data, clipping, or vertex emission path is incomplete.
{
	return false;



































}


void CalculateTangentAndBinormal(const TRndDecalInterface::TDecal& decal, WorkFace& face) // STUB: SHH 0x111046b0 // The decal work-data, clipping, or vertex emission path is incomplete.
{






































}



TRndDecalInterface::DecalDataSet* DetermineDecalSet(TRndGeometry* geometry, TRndDecalInterface::TDecal& decal) // STUB: SHH 0x11104a40 // The map extent includes the file-static GetGeometryLightmap body at 0x11104ad0.
{
	TResource<TRndTexture> lightmap = GetGeometryLightmap(geometry);
	TRndDecalInterface::DecalDataSet* pDecalSet = 0;
	for (unsigned int i = 0; i < decal.GetDecalDataSetCount(); ++i)
	{
		if (decal.m_decalDataSets[i].m_pLightmap == lightmap)
		{
			return &decal.m_decalDataSets[i];
		}
	}
	pDecalSet = decal.GetNewDecalDataSet();
	if (pDecalSet)
	{
		pDecalSet->m_pLightmap = lightmap;
	}
	return pDecalSet;












}



bool ReadVertexComponentOffsets(DecalWorkData& workData, const TRndGeometry* geometry) // STUB: SHH 0x11104b50 // The decal work-data, clipping, or vertex emission path is incomplete.
{
	return false;



































































}



void ReadFaceVertexPositionsAndBases(const DecalWorkData& workData, WorkFace& face, unsigned char** vertexBuffers) // STUB: SHH 0x11104d80 // The decal work-data, clipping, or vertex emission path is incomplete.
{





















}


bool AngleCullTriangle(const TRndDecalInterface::TDecal& decal, const WorkFace& face) // FUNCTION: SHH 0x11104f50
{
	float faceDotNormal = face.m_faceNormal ^ -decal.m_decalMatrix.rz;
	if (decal.m_includeNegativeTolerance)
	{
		faceDotNormal = MAbs(faceDotNormal);
	}
	return faceDotNormal <= decal.m_surfaceNormalACosTolerance;


}


bool SphereCullTriangle(const DecalWorkData& workData, const WorkFace& face) // STUB: SHH 0x11105060 // The decal work-data, clipping, or vertex emission path is incomplete.
{
	return false;




























}





void ReadFaceVertexComponents(const DecalWorkData& workData, WorkFace& face) // STUB: SHH 0x11105270 // The decal work-data, clipping, or vertex emission path is incomplete.
{





























































































}



void ClipTriangles(const DecalWorkData& workData, const WorkFace& face, WorkFace::Vertex* targetBuffer, unsigned int& finalNumberOfVertices) // STUB: SHH 0x11105620 // The projection or clipping math and its inline vector operations are incomplete.
{
































































































}


bool TRndDecalAgent::CalculateDecalVertexData(TRndDecalInterface::TDecal& decal) // STUB: SHH 0x11105cb0 // The decal work-data, clipping, or vertex emission path is incomplete.
{
	return false;





































































































































































































































































































































































































































































}






TRndImmGeometry* TRndDecalAgent::CreateImmGeometry(TRndDecalInterface::DecalDataSet& decalDataSet, TResource<TRndMaterial>) // STUB: SHH 0x11108b20 // The typed resource lookup, archive read, or streaming ownership path is incomplete.
{
	return 0;






































































































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1110b560 ??_GTRndDecalAgent@@UAEPAXI@Z
// STUB: SHH 0x1110be00 ??0Vertex@WorkFace@@QAE@XZ // The decal work-data, clipping, or vertex emission path is incomplete.
// STUB: SHH 0x1110bee0 ??0DecalVertexPool@@QAE@XZ // The decal work-data, clipping, or vertex emission path is incomplete.

// Additional functions owned by this object.
// STUB: SHH 0x1110b5a0 ?SetHasBeenProcessed@TDecal@TRndDecalInterface@@QAEXXZ // The decal work-data, clipping, or vertex emission path is incomplete.
// STUB: SHH 0x1110b6e0 ??ZTVector@@QAEAAU0@M@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x1110bad0 ??0TRndImmPByte@@QAE@ABUTVector@@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x1110be20 ?SetAttribute@TRndImmStreamAPI@@QAEXW4TRndVtxAttributeUsage@@ABUTRndColor@@I@Z // The PC helper body and its original caller have not both been recovered.
