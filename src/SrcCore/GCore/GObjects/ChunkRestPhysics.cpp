#include "ChunkRestPhysics.h"
#include "StdMathMatrix.h"










ChunkSystem::TRestPhysics::TRestPhysics() // FUNCTION: SHH 0x10507300
{
	Reset();
}

void ChunkSystem::TRestPhysics::Reset() // FUNCTION: SHH 0x105073b0
{
	m_elapsed = 0.0f;
	m_lerpTime = 0.0f;
	m_sourcePosition.Zero();
	m_targetPosition.Zero();
	m_sourceOrientation.Identity();
	m_targetOrientation.Identity();
}

void ChunkSystem::TRestPhysics::Start(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane, float time) // FUNCTION: SHH 0x105074e0
{
	m_elapsed = 0.0f;
	m_lerpTime = time;
	m_sourcePosition = world.GetTranslation();
	m_sourceOrientation.Set(world);
	CalcRestOrientation(world, localBound, restPlane);
	CalcRestPosition(world, localBound, restPlane);
}

// bool ChunkSystem::TRestPhysics::Update(TVector& currentPosition, TQuat& currentOrientation, float elapsed) // STUB: SHH 0x10507560 // Needs the retail control flow and member operations.
// {











// }











// void ChunkSystem::TRestPhysics::CalcRestOrientation(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane) // STUB: SHH 0x105076b0 // Needs the retail control flow and member operations.
// {















// }

// void ChunkSystem::TRestPhysics::FindRestOrientationSide(const TMatrix4& world, const TBoundBox& localBound) // STUB: SHH 0x10507cd0 // Needs the retail control flow and member operations.
// {




































































// }

// void ChunkSystem::TRestPhysics::CalcRestPosition(const TMatrix4& world, const TBoundBox& localBound, const TPlane& restPlane) // STUB: SHH 0x105081d0 // Needs the retail control flow and member operations.
// {



















// }
// STUB: SHH 0x10508840 ??LTVectorP@@QBE?AU0@ABU0@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10508950 ?Matrix4Transform@@YAXPAUTPlane@@PBUTMatrix4@@PBU1@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x105092d0 ?ProjectPoint@TPlane@@QBEXAAUTVector@@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10509390 ??DTPlane@@QBEMABUTVector@@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10509440 ?Compute@TPlane@@QAEXABUTVector@@00M@Z // Needs the corresponding declaration, inline body or caller.
