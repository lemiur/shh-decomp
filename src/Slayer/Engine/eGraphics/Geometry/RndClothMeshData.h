#ifndef RNDCLOTHMESHDATA_H
#define RNDCLOTHMESHDATA_H

#include "../../../Standard/StdDynArray.h"
#include "../../../Standard/StdMathVector.h"

struct TArchive;

struct TRndClothMeshData_Vertex
{
	TVector VertexInModelSpace;
	int AttachmentDistance;
	bool IsBoundVertex;
	float SkinningWeights[4];
	int SkinningIndices[4];
	float UV[2];
	float StiffnessMultiplier;
	float EdgeBias;
	float StiffBias;
	bool bHasBeenReindexed;
	unsigned int OldIndex;
	unsigned int NewIndex;
	TArray<unsigned int> SameVertsList;
};

struct TRndClothMeshData_Triangle
{
	TRndClothMeshData_Triangle() { Indices[0] = Indices[1] = Indices[2] = EdgeOrder = 0; }
	int Indices[3];
	unsigned int EdgeOrder;
};

struct TRndClothMeshData_Constraint
{
	TRndClothMeshData_Constraint() : AttatchmentDistance(0) {}
	int VertexIndices[2];
	float Distance;
	float Bias[2];
	unsigned int TriCount;
	unsigned int TriIndices[2];
	int AttatchmentDistance;
};

struct TRndClothMeshData_Sphere
{
	TVector CenterPosition;
	float Radius;
	float SkinningWeights[4];
	int SkinningIndices[4];
};

struct TRndClothMeshData_Capsule
{
	TVector CenterPositions[2];
	float Radius;
	float SkinningWeights[2][4];
	int SkinningIndices[2][4];
};

struct TRndClothMeshData_TaperedCapsule
{
	TVector CenterPositions[2];
	float Radius[2];
	float SkinningWeights[2][4];
	int SkinningIndices[2][4];
};

struct TRndClothMeshData
{
	TRndClothMeshData();
	~TRndClothMeshData();
	void ClearDataArrays();
	unsigned int GetNumberOfAttachmentBindings() const;
	unsigned int GetNumberOfSphereBindings() const;
	unsigned int GetNumberOfCapsuleBindings() const;
	unsigned int GetNumberOfTaperedCapsuleBindings() const;
	unsigned int GetNumberOfTriangleTaperedCapsuleBindings() const;
	unsigned int GetNumberOfNormalsTangentsBitangents() const;
	bool AutoBiasCompute;
	bool SkipDisjointGeometryValidation;
	bool SkipAttatchmentDistanceComputation;
	bool BuildEdgeConstraintsForBoundVertPairs;
	bool StitchUpSeams;
	bool IsClothMeshActive;
	unsigned int NumIterations;
	float Gravity;
	float Damping;
	float TimeStep;
	float Stiffness;
	float HorzStretch;
	float VertStretch;
	bool UseWind;
	TVector WindDirection;
	float WindVelocity;
	float WindTurbulence;
	unsigned int CollisionFlags;
	unsigned int CollisionGroup;
	unsigned int NumEdgeConstraintsPerBatch;
	unsigned int NumStiffConstraintsPerBatch;
	TArray<TRndClothMeshData_Vertex *> Vertices;
	TArray<TRndClothMeshData_Triangle *> Triangles;
	TArray<TRndClothMeshData_Triangle *> CollisionTriangles;
	TArray<TRndClothMeshData_Constraint *> EdgeConstraints;
	TArray<TRndClothMeshData_Constraint *> StiffConstraints;
	TArray<TRndClothMeshData_Constraint *> BoundConstraints;
	TArray<TRndClothMeshData_Sphere *> Spheres;
	TArray<TRndClothMeshData_Capsule *> Capsules;
	TArray<TRndClothMeshData_TaperedCapsule *> TaperedCapsules;
	TArray<TRndClothMeshData_TaperedCapsule *> TriangleTaperedCapsules;
private:
	TRndClothMeshData_Vertex* PtrVerticesBlock;
	TRndClothMeshData_Triangle* PtrTrianglesBlock;
	TRndClothMeshData_Triangle* PtrCollisionTrianglesBlock;
	TRndClothMeshData_Constraint* PtrEdgeConstraintsBlock;
	TRndClothMeshData_Constraint* PtrStiffConstraintsBlock;
	TRndClothMeshData_Constraint* PtrBoundConstraintsBlock;
	TRndClothMeshData_Sphere* PtrSpheresBlock;
	TRndClothMeshData_Capsule* PtrCapsulesBlock;
	TRndClothMeshData_TaperedCapsule* PtrTaperedCapsulesBlock;
	TRndClothMeshData_TaperedCapsule* PtrTriangleTaperedCapsulesBlock;
public:
	void SaveToArchive(TArchive& archive);
	void LoadFromArchive(TArchive& archive);
};

#endif
