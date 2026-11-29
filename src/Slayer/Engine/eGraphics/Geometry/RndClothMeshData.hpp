#ifndef RNDCLOTHMESHDATA_HPP
#define RNDCLOTHMESHDATA_HPP

#include "RndClothMeshData.h"
#include "../../../Standard/StdDynArray.hpp"

TRndClothMeshData::TRndClothMeshData() // STUB: SHH 0x1102f010 // The aligned wind vector and member initialization sequence differ.
	: AutoBiasCompute(true), SkipDisjointGeometryValidation(false), SkipAttatchmentDistanceComputation(false),
	  BuildEdgeConstraintsForBoundVertPairs(false), StitchUpSeams(false), IsClothMeshActive(true),
	  NumIterations(1), Gravity(-1.0f), Damping(0.9998f), TimeStep(0.25f), Stiffness(0.45f),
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

TRndClothMeshData::~TRndClothMeshData() // FUNCTION: SHH 0x1102f2e0
{
	ClearDataArrays();
}

void TRndClothMeshData::ClearDataArrays() // STUB: SHH 0x1102f400 // The array cleanup and typed delete expansions differ.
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

	delete[] PtrVerticesBlock;
	PtrVerticesBlock = 0;
	delete[] PtrTrianglesBlock;
	PtrTrianglesBlock = 0;
	delete[] PtrCollisionTrianglesBlock;
	PtrCollisionTrianglesBlock = 0;
	delete[] PtrEdgeConstraintsBlock;
	PtrEdgeConstraintsBlock = 0;
	delete[] PtrStiffConstraintsBlock;
	PtrStiffConstraintsBlock = 0;
	delete[] PtrBoundConstraintsBlock;
	PtrBoundConstraintsBlock = 0;
	delete[] PtrSpheresBlock;
	PtrSpheresBlock = 0;
	delete[] PtrCapsulesBlock;
	PtrCapsulesBlock = 0;
	delete[] PtrTaperedCapsulesBlock;
	PtrTaperedCapsulesBlock = 0;
	delete[] PtrTriangleTaperedCapsulesBlock;
	PtrTriangleTaperedCapsulesBlock = 0;
}

#endif
