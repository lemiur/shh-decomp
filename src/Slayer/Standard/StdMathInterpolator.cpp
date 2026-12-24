// flags: /O2 /Ob2
#include "StdMathInterpolator.h"
#include "StdDynArray.hpp"
#include <exception>
float m_tEnd; // GLOBAL: SHH 0x119f3520
TQuat m_rotTo; // GLOBAL: SHH 0x119f3530
TVector m_transTo; // GLOBAL: SHH 0x119f3540
TVector m_transFrom; // GLOBAL: SHH 0x119f3550
TQuat m_rotFrom; // GLOBAL: SHH 0x119f3560









// Starts at the identity transform without a target; tickTime is how long a move takes. Reset() must be called
// before the first move, because the elapsed time is not set here.
TInterpolator::TInterpolator(float tickTime) // FUNCTION: SHH 0x1007c6b0
{
	m_anyDelta = false;
	m_matrix.Identity();
	m_tEnd = tickTime;
	m_tEndRcp = 1.0 / m_tEnd;
}

// Starts again at the given transform, with no time elapsed and no target.
void TInterpolator::Reset(const TMatrix4& matrix) // FUNCTION: SHH 0x1007bb60
{
	m_matrix = matrix;
	m_tNow = 0.0f;
	m_posFrom = m_matrix.rl;
	m_anyDelta = false;
	m_posTo = m_matrix.rl;
	m_quatFrom = m_quatTo = MQuatFromMatrix(m_matrix);
}

// Starts again at the given transform and sets how long the next move takes.
void TInterpolator::Reset(float tickTime, const TMatrix4& matrix) // FUNCTION: SHH 0x1007bc20
{
	Reset(matrix);
	m_tEnd = tickTime;
	m_tEndRcp = 1.0 / m_tEnd;
}

// Sets the transform to move to. The elapsed time and the start rotation still come from the last Reset().
void TInterpolator::SetTarget(const TMatrix4& to) // FUNCTION: SHH 0x1007bc70
{
	m_anyDelta = true;
	m_posTo = to.rl;
	m_posFrom = m_matrix.rl;
	m_quatTo = MQuatFromMatrix(to);
	m_quatTo.MakeClosest(m_quatFrom);
}

// Sets the rotation and position to move to; the current rotation goes back to that of the last Reset().
void TInterpolator::SetTarget(const TQuat& to_orient, const TVector& to_pos) // FUNCTION: SHH 0x1007bdc0
{
	m_anyDelta = true;
	m_quatTo = to_orient;
	m_posFrom = m_matrix.rl;
	m_posTo = to_pos;
	*reinterpret_cast<TMatrix3*>(&m_matrix) = MMatrix3FromQuat(m_quatFrom);
	m_matrix.rl = m_posFrom;
	m_quatTo.MakeClosest(m_quatFrom);
}



// Changes only the position to move to. The start position, the rotations and the elapsed time stay the same.
void TInterpolator::SetTargetPos(const TVector& vector) // FUNCTION: SHH 0x1007bf80
{
	m_posTo = vector;
	m_anyDelta = true;
}
void TInterpolator::GetFullTarget(TMatrix4& target) const // FUNCTION: SHH 0x1007bfb0
{
	*reinterpret_cast<TMatrix3*>(&target) = MMatrix3FromQuat(m_quatTo);
	target.rl = m_posTo; }
// Moves on by the given time and returns the new transform; stays at the target once it is reached.
const TMatrix4& TInterpolator::Elapse(float time) // FUNCTION: SHH 0x1007c760
{
	if (!m_anyDelta)
		return m_matrix;
	if (m_tNow + time > m_tEnd)
		time = m_tEnd - m_tNow;
	if (time == 0.0f)
		return m_matrix;
	m_tNow += time;
	float t = m_tNow * m_tEndRcp;
	TQuat q = MQuatSlerp(m_quatFrom, m_quatTo, t, true);
	*reinterpret_cast<TMatrix3*>(&m_matrix) = MMatrix3FromQuat(q);



	m_matrix.rl = m_posFrom + (m_posTo - m_posFrom) * t;
	if (m_tNow >= m_tEnd)
		m_anyDelta = false;
	return m_matrix;
}








// Goes to the target at once and ends the move. Does nothing when there is no move in progress.
void TInterpolator::ElapseToTarget() // FUNCTION: SHH 0x1007c9e0
{
	if (!m_anyDelta)
		return;
	m_tNow = m_tEnd;
	float t = m_tNow * m_tEndRcp;
	TQuat q = MQuatSlerp(m_quatFrom, m_quatTo, t, true);
	*reinterpret_cast<TMatrix3*>(&m_matrix) = MMatrix3FromQuat(q);



	m_matrix.rl = m_posFrom + (m_posTo - m_posFrom) * t;
	if (m_tNow >= m_tEnd)
		m_anyDelta = false;
}






// Returns the current transform, the start and target position, and the time spent moving since the last
// Reset().
void TInterpolator::GetDebugInfo(TMatrix4& curmat, TVector& from, TVector& to, float& t) // FUNCTION: SHH 0x1007c050
{
	curmat = m_matrix;
	from = m_posFrom;
	to = m_posTo;
	t = m_tNow;
}




// Starts at the origin without a target; tickTime is how long each move takes.
TInterpolateVector::TInterpolateVector(float tickTime) // FUNCTION: SHH 0x1007c0c0
{
	m_anyDelta = false;
	m_current.Zero();
	m_tEnd = tickTime;
	m_tNow = 0.0f;
	m_tEndRcp = 1.0 / tickTime;
	m_from.Zero();
	m_to.Zero();
}
// Jumps to the given position and drops the target.
void TInterpolateVector::Reset(const TVector& startat) // FUNCTION: SHH 0x1007c140
{
	m_current = startat;
	m_anyDelta = false;
	m_tNow = 0.0f;
	m_from = startat;
}
void TInterpolateVector::SetTarget(const TVector& to) // FUNCTION: SHH 0x1007c190
{
	m_tNow = 0.0f;
	m_anyDelta = true;
	m_from = m_current;
	m_to = to;
}
// Returns the position that the current move leads to.
void TInterpolateVector::GetFullTarget(TVector& target) const // FUNCTION: SHH 0x1007c1e0
{
	target = m_to; }
// Moves on by the given time and returns the new position; stays at the target once it is reached.
const TVector& TInterpolateVector::Elapse(float time) // FUNCTION: SHH 0x1007cc00
{
	if (!m_anyDelta)
		return m_current;
	if (time == 0.0f)
		return m_current;
	if (m_tNow + time > m_tEnd)
		time = m_tEnd - m_tNow;
	m_tNow += time;
	float t = m_tNow * m_tEndRcp;
	m_current = m_from + (m_to - m_from) * t;
	return m_current;
}

















// Starts with no rotation, no offset and no time left.
TInterpolator_RotTrans::TInterpolator_RotTrans() // FUNCTION: SHH 0x1007cdc0
{
	m_rotFrom.Identity();
	m_rotTo.Identity();
	m_transFrom.Zero();
	m_transTo.Zero();
	m_tEnd = 0.0f;
}

// Sets the rotation and position to start from, and how long the move takes.
void TInterpolator_RotTrans::Reset(const TQuat& rotFrom, const TVector& transFrom, float time) // FUNCTION: SHH 0x1007c200
{
	m_tEnd = time;
	m_rotFrom = rotFrom;
	m_transFrom = transFrom;
}

// Sets the rotation and position to move to.
void TInterpolator_RotTrans::SetTarget(const TQuat& rotTo, const TVector& transTo) // FUNCTION: SHH 0x1007c250
{
	m_rotTo = rotTo;
	m_transTo = transTo; }

// Moves on by `elapsed`. By mistake, the result is undefined until the time is up; then it is the target.
void TInterpolator_RotTrans::Elapse(TQuat& rotOut, TVector& transOut, float elapsed) // FUNCTION: SHH 0x1007c290
{
	float t; // BUG: the retail countdown branch leaves the interpolation fraction uninitialized.
	if (elapsed < m_tEnd)
		m_tEnd -= elapsed;
	else
	{
		m_tEnd = 0.0f;
		t = 1.0f;
	}
	rotOut = MQuatSlerp(m_rotFrom, m_rotTo, t, true);
	MVectorLerp(transOut, m_transFrom, m_transTo, t);
}





// Starts inactive and without a path.
TTrajectory::TTrajectory() // FUNCTION: SHH 0x1007d1e0
{
	m_active = false; }
// Empties the list of steps.
TTrajectory::~TTrajectory() // FUNCTION: SHH 0x1007d280
{
	m_dDeltas.Clear();
}
// Computes a path under gravity as tickCount steps of 1/60 second; `points` receives its line segments.
void TTrajectory::GenerateQuadraticTrajectory(const TVector& initialPosition, const TVector& velocity, int tickCount, float gravity) // FUNCTION: SHH 0x1007d5e0
{
	TArray<TVector> deltas;
	TVector currentPosition(initialPosition);
	TVector lastPosition(initialPosition);

	points.Clear();
	m_dDeltas.Clear();
	float time = 0.0f;
	const float tickTime = 1.0f / 60.0f;
	for (int i = 0; i < tickCount; ++i)
	{
		currentPosition.x = velocity.x * time + initialPosition.x;
		currentPosition.z = velocity.z * time + initialPosition.z;
		currentPosition.y = velocity.y * time + initialPosition.y - 0.5 * gravity * time * time;
		deltas.Push(currentPosition - lastPosition);
		points.Push(lastPosition);
		points.Push(currentPosition);
		lastPosition = currentPosition;
		time += tickTime;
	}
	if (deltas.Length() > 0)
	{
		int deltaLength = deltas.Length();
		do
		{
			m_dDeltas.Push(deltas.Pop());
		} while (--deltaLength);
	}
}
// Returns the next step of the path in delta. At the end, returns false with a delta of zero.
bool TTrajectory::Tick(TVector& delta) // FUNCTION: SHH 0x1007d3d0
{
	if (m_dDeltas.Length())
	{
		TVector d = m_dDeltas.Pop();
		delta.Set(d);
		return true;
	}
	delta.Zero();
	m_active = false;
	return false; }























// FUNCTION: SHH 0x1007b920 ??2@YAPAXIPAX@Z
// FUNCTION: SHH 0x1007b930 ??_U@YAPAXI@Z
// FUNCTION: SHH 0x1007b950 ??_V@YAXPAX@Z
// FUNCTION: SHH 0x1007b960 ??0TVector@@QAE@XZ
// FUNCTION: SHH 0x1007b970 ??0TVector4@@QAE@XZ // The shared TVector4 stays an aggregate for the existing renderer brace initializers.
// FUNCTION: SHH 0x1007b980 ?Set@TVector@@QAEXABU1@@Z
// FUNCTION: SHH 0x1007b9a0 ?Set@TVector@@QAEXMMM@Z
// FUNCTION: SHH 0x1007b9d0 ?Zero@TVector@@QAEXXZ
// FUNCTION: SHH 0x1007b9f0 ??0TMatrix4@@QAE@XZ
// FUNCTION: SHH 0x1007ba00 ?Identity@TMatrix4@@QAEXXZ
// FUNCTION: SHH 0x1007ba60 ?Identity@TQuat@@QAEXXZ
// FUNCTION: SHH 0x1007ba90 ?MakeClosest@TQuat@@QAEAAU1@ABU1@@Z
// FUNCTION: SHH 0x1007c360 ??0?$TArray@UTVector@@@@QAE@XZ
// FUNCTION: SHH 0x1007c390 ?OnHeapSwitch@?$TArray@UTVector@@@@UAEXXZ
// FUNCTION: SHH 0x1007c3b0 ?Length@?$TArray@UTVector@@@@QBEHXZ
// FUNCTION: SHH 0x1007c3c0 ?IsPtrType@?$type_utils@UTVector@@@@SA_NXZ
// FUNCTION: SHH 0x1007c3d0 ?IsInGlobalHeap@?$type_utils@UTVector@@@@SA_NABUTVector@@@Z
// FUNCTION: SHH 0x1007c3e0 ?Begin@?$TArray@UTVector@@@@QAEPAUTVector@@XZ
// FUNCTION: SHH 0x1007c3f0 ?End@?$TArray@UTVector@@@@QAEPAUTVector@@XZ
// FUNCTION: SHH 0x1007c400 ?Allocate@?$TArray@UTVector@@@@CAPAUTVector@@H@Z
// FUNCTION: SHH 0x1007c430 ??$DestroyOpt@PAUTVector@@@detail@opt@@YAXPAUTVector@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x1007c440 ??$UninitializedCopyOpt@PAUTVector@@PAU1@@detail@opt@@YAXPAUTVector@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x1007c480 ??$MoveOpt@UTVector@@@detail@opt@@YAXPAUTVector@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x1007c4b0 ??0TVector@@QAE@MMM@Z
// FUNCTION: SHH 0x1007c4e0 ??0TVector@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1007c500 ??DTVector@@QBE?AU0@M@Z
// FUNCTION: SHH 0x1007c570 ??HTVector@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x1007c5f0 ??GTVector@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x1007c670 ??0TQuat@@QAE@_N@Z
// FUNCTION: SHH 0x1007ce30 ??$Destroy@PAUTVector@@@opt@@YAXPAUTVector@@0@Z
// FUNCTION: SHH 0x1007ce40 ??$UninitializedCopy@PAUTVector@@PAU1@@opt@@YAXPAUTVector@@00@Z
// FUNCTION: SHH 0x1007ce80 ??$Move@PAUTVector@@PAU1@@opt@@YAXPAUTVector@@00@Z
// FUNCTION: SHH 0x1007ceb0 ??1?$TArray@UTVector@@@@UAE@XZ
// FUNCTION: SHH 0x1007cf50 ?Clear@?$TArray@UTVector@@@@QAEXXZ
// FUNCTION: SHH 0x1007cf80 ?OnHeapReset@?$TArray@UTVector@@@@UAEXXZ
// FUNCTION: SHH 0x1007cfd0 ??_G?$TArray@UTVector@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1007d000 ?Erase@?$TArray@UTVector@@@@QAEXPAUTVector@@0@Z
// FUNCTION: SHH 0x1007d080 ?MoveToNewBuffer@?$TArray@UTVector@@@@AAEXXZ
// FUNCTION: SHH 0x1007d100 ?SetAllocLength@?$TArray@UTVector@@@@QAEXH@Z
// FUNCTION: SHH 0x1007d310 ?Pop@?$TArray@UTVector@@@@QAE?AUTVector@@XZ
// FUNCTION: SHH 0x1007d360 ?Expand@?$TArray@UTVector@@@@AAEXH@Z
// FUNCTION: SHH 0x1007d490 ?Add@?$TArray@UTVector@@@@QAEHABUTVector@@@Z
// FUNCTION: SHH 0x1007d5d0 ?Push@?$TArray@UTVector@@@@QAEXABUTVector@@@Z
