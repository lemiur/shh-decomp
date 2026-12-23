#ifndef RNDCLOTHMESHDATA_HPP
#define RNDCLOTHMESHDATA_HPP

#include "RndClothMeshData.h"
#include "StdDynArray.hpp"
// Starts with the default simulation settings (one iteration, light gravity, no wind) and no geometry.
TRndClothMeshData::TRndClothMeshData() // FUNCTION: SHH 0x1102f010
	: AutoBiasCompute(true), SkipDisjointGeometryValidation(false), SkipAttatchmentDistanceComputation(false),
	  BuildEdgeConstraintsForBoundVertPairs(false), StitchUpSeams(false), IsClothMeshActive(true),
	  NumIterations(1), Gravity(-1.0f), Damping(0.9997999f), TimeStep(0.25f), Stiffness(0.45f),
	  HorzStretch(0.0f), VertStretch(0.0f), UseWind(false), WindVelocity(4.0f), WindTurbulence(4.0f),
	  CollisionFlags(0), CollisionGroup(0), NumEdgeConstraintsPerBatch(0), NumStiffConstraintsPerBatch(0),
	  PtrVerticesBlock(0),
	  PtrTrianglesBlock(0),
	  PtrCollisionTrianglesBlock(0),
	  PtrEdgeConstraintsBlock(0),
	  PtrStiffConstraintsBlock(0),
	  PtrBoundConstraintsBlock(0),
	  PtrSpheresBlock(0),
	  PtrCapsulesBlock(0),
	  PtrTaperedCapsulesBlock(0),
	  PtrTriangleTaperedCapsulesBlock(0)
{
	WindDirection = TVector(0.0f, 0.0f, 0.0f);
}
// Frees all loaded vertices, triangles, constraints and collision shapes.
TRndClothMeshData::~TRndClothMeshData() // FUNCTION: SHH 0x1102f2e0
{
	ClearDataArrays();
}

#include "../../../Standard/StdArchive.h"

#include "../../../Standard/StdTrivialMemoryPool.h"

#define RNDTCLOTHMESHDATA_MAKE_TAG(a, b, c, d) ((unsigned int)(a) | ((unsigned int)(b) << 8) | ((unsigned int)(c) << 16) | ((unsigned int)(d) << 24))





























// Empties all lists and frees the memory blocks that their elements live in.
void TRndClothMeshData::ClearDataArrays() // FUNCTION: SHH 0x1102f400
{
	Vertices.Clear();
	Triangles.Clear();
	CollisionTriangles.Clear();
	EdgeConstraints.Clear();
	StiffConstraints.Clear();
	BoundConstraints.Clear();
	Spheres.Clear();
	Capsules.Clear();
	TaperedCapsules.Clear();
	TriangleTaperedCapsules.Clear();

	if (PtrVerticesBlock)
	{
		delete[] PtrVerticesBlock;
		PtrVerticesBlock = 0;
	}

	if (PtrTrianglesBlock)
	{
		delete[] PtrTrianglesBlock;
		PtrTrianglesBlock = 0;
	}

	if (PtrCollisionTrianglesBlock)
	{
		delete[] PtrCollisionTrianglesBlock;
		PtrCollisionTrianglesBlock = 0;
	}

	if (PtrEdgeConstraintsBlock)
	{
		delete[] PtrEdgeConstraintsBlock;
		PtrEdgeConstraintsBlock = 0;
	}

	if (PtrStiffConstraintsBlock)
	{
		delete[] PtrStiffConstraintsBlock;
		PtrStiffConstraintsBlock = 0;
	}

	if (PtrBoundConstraintsBlock)
	{
		delete[] PtrBoundConstraintsBlock;
		PtrBoundConstraintsBlock = 0;
	}

	if (PtrSpheresBlock)
	{
		delete[] PtrSpheresBlock;
		PtrSpheresBlock = 0;
	}
	if (PtrCapsulesBlock)
	{
		delete[] PtrCapsulesBlock;
		PtrCapsulesBlock = 0;
	}

	if (PtrTaperedCapsulesBlock)
	{
		delete[] PtrTaperedCapsulesBlock;
		PtrTaperedCapsulesBlock = 0;
	}

	if (PtrTriangleTaperedCapsulesBlock)
	{
		delete[] PtrTriangleTaperedCapsulesBlock;
		PtrTriangleTaperedCapsulesBlock = 0;
	}
}




// Reads or writes one cloth vertex: position, attachment, bone weights and texture coordinates. The stiffness
// and bias values exist only in files newer than version 0xb0031.
static TArchive& operator<<(TArchive& archive, TRndClothMeshData_Vertex& vertex) // FUNCTION: SHH 0x1102fe50 static ??6@YAAAUTArchive@@AAU0@AAUTRndClothMeshData_Vertex@@@Z
{
	archive << vertex.VertexInModelSpace.x;
	archive << vertex.VertexInModelSpace.y;
	archive << vertex.VertexInModelSpace.z;
	archive << vertex.AttachmentDistance;
	archive << vertex.IsBoundVertex;
	for (unsigned int i = 0; i < 4; ++i)
		archive << vertex.SkinningWeights[i];
	for (unsigned int i = 0; i < 4; ++i)
		archive << vertex.SkinningIndices[i];
	archive << vertex.UV[0];
	archive << vertex.UV[1];
	if (archive.version > 0xb0031)
	{
		archive << vertex.StiffnessMultiplier;
		archive << vertex.EdgeBias;
		archive << vertex.StiffBias;
	}
	return archive;
}






// Reads or writes the three vertex indices of a triangle.
static TArchive& operator<<(TArchive& archive, TRndClothMeshData_Triangle& triangle) // FUNCTION: SHH 0x1102ffa0 static ??6@YAAAUTArchive@@AAU0@AAUTRndClothMeshData_Triangle@@@Z
{
	archive << triangle.Indices[0];
	archive << triangle.Indices[1];
	archive << triangle.Indices[2];
	return archive;
}

// Reads or writes a distance constraint: its two vertices, their distance and the bias of each vertex.
static TArchive& operator<<(TArchive& archive, TRndClothMeshData_Constraint& constraint) // FUNCTION: SHH 0x1102fff0 static ??6@YAAAUTArchive@@AAU0@AAUTRndClothMeshData_Constraint@@@Z
{
	archive << constraint.VertexIndices[0];
	archive << constraint.VertexIndices[1];
	archive << constraint.Distance;
	archive << constraint.Bias[0];
	archive << constraint.Bias[1];
	return archive;
}

// Reads or writes a collision sphere: center, radius and the bones that move it.
static TArchive& operator<<(TArchive& archive, TRndClothMeshData_Sphere& sphere) // FUNCTION: SHH 0x11030060 static ??6@YAAAUTArchive@@AAU0@AAUTRndClothMeshData_Sphere@@@Z
{
	archive << sphere.CenterPosition.x;
	archive << sphere.CenterPosition.y;
	archive << sphere.CenterPosition.z;
	archive << sphere.Radius;
	for (unsigned int i = 0; i < 4; ++i)
		archive << sphere.SkinningWeights[i];
	for (unsigned int i = 0; i < 4; ++i)
		archive << sphere.SkinningIndices[i];
	return archive;
}

// Reads or writes a collision capsule: both end points, one radius and the bones that move each end.
static TArchive& operator<<(TArchive& archive, TRndClothMeshData_Capsule& capsule) // FUNCTION: SHH 0x11030120 static ??6@YAAAUTArchive@@AAU0@AAUTRndClothMeshData_Capsule@@@Z
{
	archive << capsule.CenterPositions[0].x;
	archive << capsule.CenterPositions[0].y;
	archive << capsule.CenterPositions[0].z;
	archive << capsule.CenterPositions[1].x;
	archive << capsule.CenterPositions[1].y;
	archive << capsule.CenterPositions[1].z;
	archive << capsule.Radius;
	for (unsigned int i = 0; i < 2; ++i)
	{
		for (unsigned int j = 0; j < 4; ++j)
			archive << capsule.SkinningWeights[i][j];
	}
	for (unsigned int i = 0; i < 2; ++i)
	{
		for (unsigned int j = 0; j < 4; ++j)
			archive << capsule.SkinningIndices[i][j];
	}
	return archive;
}

// Reads or writes a tapered capsule, which has a separate radius and set of bones for each end.
static TArchive& operator<<(TArchive& archive, TRndClothMeshData_TaperedCapsule& capsule) // FUNCTION: SHH 0x11030260 static ??6@YAAAUTArchive@@AAU0@AAUTRndClothMeshData_TaperedCapsule@@@Z
{
	archive << capsule.CenterPositions[0].x;
	archive << capsule.CenterPositions[0].y;
	archive << capsule.CenterPositions[0].z;
	archive << capsule.CenterPositions[1].x;
	archive << capsule.CenterPositions[1].y;
	archive << capsule.CenterPositions[1].z;
	archive << capsule.Radius[0];
	archive << capsule.Radius[1];
	for (unsigned int i = 0; i < 2; ++i)
	{
		for (unsigned int j = 0; j < 4; ++j)
			archive << capsule.SkinningWeights[i][j];
	}
	for (unsigned int i = 0; i < 2; ++i)
	{
		for (unsigned int j = 0; j < 4; ++j)
			archive << capsule.SkinningIndices[i][j];
	}
	return archive;
}




// Writes the cloth settings and geometry in the newest file layout, behind a "CLTH" tag.
void TRndClothMeshData::SaveToArchive(TArchive& archive) // FUNCTION: SHH 0x1102f720
{
	unsigned int tag = RNDTCLOTHMESHDATA_MAKE_TAG('C', 'L', 'T', 'H');
	archive << tag;
	unsigned int uLongValue;



	archive << AutoBiasCompute;
	archive << SkipDisjointGeometryValidation;
	archive << SkipAttatchmentDistanceComputation;
	archive << BuildEdgeConstraintsForBoundVertPairs;
	archive << StitchUpSeams;
	archive << IsClothMeshActive;
	uLongValue = NumIterations;
	archive << uLongValue;
	archive << Gravity;
	archive << Damping;
	archive << TimeStep;
	archive << Stiffness;
	archive << HorzStretch;
	archive << VertStretch;
	archive << UseWind;
	archive << WindDirection.x;
	archive << WindDirection.y;
	archive << WindDirection.z;
	archive << WindVelocity;
	archive << CollisionFlags;
	archive << CollisionGroup;
	archive << WindTurbulence;

	uLongValue = Vertices.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)Vertices.Length(); ++i)
		archive << *Vertices[i];

	uLongValue = Triangles.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)Triangles.Length(); ++i)
		archive << *Triangles[i];

	uLongValue = CollisionTriangles.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)CollisionTriangles.Length(); ++i)
		archive << *CollisionTriangles[i];

	uLongValue = EdgeConstraints.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)EdgeConstraints.Length(); ++i)
		archive << *EdgeConstraints[i];

	uLongValue = StiffConstraints.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)StiffConstraints.Length(); ++i)
		archive << *StiffConstraints[i];

	uLongValue = BoundConstraints.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)BoundConstraints.Length(); ++i)
		archive << *BoundConstraints[i];

	uLongValue = Spheres.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)Spheres.Length(); ++i)
		archive << *Spheres[i];

	uLongValue = Capsules.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)Capsules.Length(); ++i)
		archive << *Capsules[i];

	uLongValue = TaperedCapsules.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)TaperedCapsules.Length(); ++i)
		archive << *TaperedCapsules[i];

	uLongValue = TriangleTaperedCapsules.Length();
	archive << uLongValue;
	for (unsigned int i = 0; i < (unsigned int)TriangleTaperedCapsules.Length(); ++i)
		archive << *TriangleTaperedCapsules[i];
}








































// Reads a cloth written by SaveToArchive(). Files of older versions lack some settings, collision triangles,
// bound constraints and triangle capsules; those keep their defaults or stay empty.
void TRndClothMeshData::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110303c0
{
	unsigned int tag;
	archive << tag;


	ASSERTMSG(tag == RNDTCLOTHMESHDATA_MAKE_TAG('C', 'L', 'T', 'H'), "This is not a cloth mesh!");

	unsigned int uLongValue;

	if (archive.version > 0xb0031)
	{
		archive << AutoBiasCompute;
		archive << SkipDisjointGeometryValidation;
		archive << SkipAttatchmentDistanceComputation;
		archive << BuildEdgeConstraintsForBoundVertPairs;
		archive << StitchUpSeams;
	}

	if (archive.version > 0xb002b)
	{
		archive << IsClothMeshActive;
	}

	archive << uLongValue;
	NumIterations = uLongValue;
	archive << Gravity;
	archive << Damping;
	archive << TimeStep;
	archive << Stiffness;
	archive << HorzStretch;
	archive << VertStretch;

	if (archive.version > 0xb0018)
	{
		archive << UseWind;
		archive << WindDirection.x;
		archive << WindDirection.y;
		archive << WindDirection.z;
		archive << WindVelocity;
		archive << CollisionFlags;
		archive << CollisionGroup;
	}

	if (archive.version > 0xb0027)
	{
		archive << WindTurbulence;
	}

	TTrivialMemoryPool::Enable();

	unsigned int numOfVertices;
	archive << numOfVertices;
	Vertices.Reserve(numOfVertices);
	PtrVerticesBlock = array_pool_new<TRndClothMeshData_Vertex>(numOfVertices);
	for (unsigned int i = 0; i < numOfVertices; ++i)
	{
		TRndClothMeshData_Vertex* pNewVertex = &PtrVerticesBlock[i];
		archive << *pNewVertex;
		Vertices.Add(pNewVertex);
	}

	unsigned int numOfTriangles;
	archive << numOfTriangles;
	Triangles.Reserve(numOfTriangles);
	PtrTrianglesBlock = array_pool_new<TRndClothMeshData_Triangle>(numOfTriangles);
	for (unsigned int i = 0; i < numOfTriangles; ++i)
	{
		TRndClothMeshData_Triangle* pNewTriangle = &PtrTrianglesBlock[i];
		archive << *pNewTriangle;
		Triangles.Add(pNewTriangle);
	}

	if (archive.version > 0xb002b)
	{
		unsigned int numOfCollisionTriangles;
		archive << numOfCollisionTriangles;
		CollisionTriangles.Reserve(numOfCollisionTriangles);
		PtrCollisionTrianglesBlock = array_pool_new<TRndClothMeshData_Triangle>(numOfCollisionTriangles);
		for (unsigned int i = 0; i < numOfCollisionTriangles; ++i)
		{
			TRndClothMeshData_Triangle* pNewTriangle = &PtrCollisionTrianglesBlock[i];
			archive << *pNewTriangle;
			CollisionTriangles.Add(pNewTriangle);
		}
	}

	unsigned int numOfEdgeConstraints;
	archive << numOfEdgeConstraints;
	EdgeConstraints.Reserve(numOfEdgeConstraints);
	PtrEdgeConstraintsBlock = array_pool_new<TRndClothMeshData_Constraint>(numOfEdgeConstraints);
	for (unsigned int i = 0; i < numOfEdgeConstraints; ++i)
	{
		TRndClothMeshData_Constraint* pNewEdgeConstraint = &PtrEdgeConstraintsBlock[i];
		archive << *pNewEdgeConstraint;
		EdgeConstraints.Add(pNewEdgeConstraint);
	}

	unsigned int numOfStiffConstraints;
	archive << numOfStiffConstraints;
	StiffConstraints.Reserve(numOfStiffConstraints);
	PtrStiffConstraintsBlock = array_pool_new<TRndClothMeshData_Constraint>(numOfStiffConstraints);
	for (unsigned int i = 0; i < numOfStiffConstraints; ++i)
	{
		TRndClothMeshData_Constraint* pNewStiffConstraint = &PtrStiffConstraintsBlock[i];
		archive << *pNewStiffConstraint;
		StiffConstraints.Add(pNewStiffConstraint);
	}

	if (archive.version > 0xb001f)
	{
		unsigned int numOfBoundConstraints;
		archive << numOfBoundConstraints;
		BoundConstraints.Reserve(numOfBoundConstraints);
		PtrBoundConstraintsBlock = array_pool_new<TRndClothMeshData_Constraint>(numOfBoundConstraints);
		for (unsigned int i = 0; i < numOfBoundConstraints; ++i)
		{
			TRndClothMeshData_Constraint* pNewBoundConstraint = &PtrBoundConstraintsBlock[i];
			archive << *pNewBoundConstraint;
			BoundConstraints.Add(pNewBoundConstraint);
		}
	}

	unsigned int numOfSpheres;
	archive << numOfSpheres;
	Spheres.Reserve(numOfSpheres);
	PtrSpheresBlock = array_pool_new<TRndClothMeshData_Sphere>(numOfSpheres);
	for (unsigned int i = 0; i < numOfSpheres; ++i)
	{
		TRndClothMeshData_Sphere* pNewSphere = &PtrSpheresBlock[i];
		archive << *pNewSphere;
		Spheres.Add(pNewSphere);
	}

	unsigned int numOfCapsules;
	archive << numOfCapsules;
	Capsules.Reserve(numOfCapsules);
	PtrCapsulesBlock = array_pool_new<TRndClothMeshData_Capsule>(numOfCapsules);
	for (unsigned int i = 0; i < numOfCapsules; ++i)
	{
		TRndClothMeshData_Capsule* pNewCapsule = &PtrCapsulesBlock[i];
		archive << *pNewCapsule;
		Capsules.Add(pNewCapsule);
	}

	unsigned int numOfTaperedCapsules;
	archive << numOfTaperedCapsules;
	TaperedCapsules.Reserve(numOfTaperedCapsules);
	PtrTaperedCapsulesBlock = array_pool_new<TRndClothMeshData_TaperedCapsule>(numOfTaperedCapsules);
	for (unsigned int i = 0; i < numOfTaperedCapsules; ++i)
	{
		TRndClothMeshData_TaperedCapsule* pNewTaperedCapsule = &PtrTaperedCapsulesBlock[i];
		archive << *pNewTaperedCapsule;
		TaperedCapsules.Add(pNewTaperedCapsule);
	}

	if (archive.version > 0xb002d)
	{
		unsigned int numOfTriangleTaperedCapsules;
		archive << numOfTriangleTaperedCapsules;
		TriangleTaperedCapsules.Reserve(numOfTriangleTaperedCapsules);
		PtrTriangleTaperedCapsulesBlock = array_pool_new<TRndClothMeshData_TaperedCapsule>(numOfTriangleTaperedCapsules);
		for (unsigned int i = 0; i < numOfTriangleTaperedCapsules; ++i)
		{
			TRndClothMeshData_TaperedCapsule* pNewTriangleTaperedCapsule = &PtrTriangleTaperedCapsulesBlock[i];
			archive << *pNewTriangleTaperedCapsule;
			TriangleTaperedCapsules.Add(pNewTriangleTaperedCapsule);
		}
	}

	TTrivialMemoryPool::Disable();
}

#endif
