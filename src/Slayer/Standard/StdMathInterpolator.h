#ifndef STDMATHINTERPOLATOR_H
#define STDMATHINTERPOLATOR_H

#include "StdMathMatrix.h"
#include "StdMathQuat.h"
#include "StdDynArray.h"

struct TInterpolator
{
	TInterpolator(float tickTime);
	void Reset(const TMatrix4& matrix);
	void Reset(float tickTime, const TMatrix4& matrix);
	void SetTarget(const TMatrix4& to);
	void SetTarget(const TQuat& to_orient, const TVector& to_pos);
	void SetTargetPos(const TVector& vector);
	void GetFullTarget(TMatrix4& target) const;
	bool IsActive();
	const TMatrix4& Elapse(float time);
	void ElapseToTarget();
	void GetDebugInfo(TMatrix4& curmat, TVector& from, TVector& to, float& t);
	void SetInterpTime(float tickTime);
protected:
	bool m_anyDelta;
	TQuat m_quatFrom;
	TQuat m_quatTo;
	TVector m_posFrom;
	TVector m_posTo;
	float m_tNow;
	float m_tEnd;
	float m_tEndRcp;
	TMatrix4 m_matrix;
};

struct TInterpolateVector
{
	TInterpolateVector(float tickTime);
	void Reset(const TVector& startat);
	void SetTarget(const TVector& to);
	void GetFullTarget(TVector& target) const;
	const TVector& Elapse(float time);
protected:
	bool m_anyDelta;
	TVector m_current;
	TVector m_from;
	TVector m_to;
	float m_tNow;
	float m_tEnd;
	float m_tEndRcp;
};

struct TInterpolator_RotTrans
{
	TInterpolator_RotTrans();
	void Reset(const TQuat& rotFrom, const TVector& transFrom, float time);
	void SetTarget(const TQuat& rotTo, const TVector& transTo);
	void Elapse(TQuat& rotOut, TVector& transOut, float elapsed);
protected:
	TQuat m_rotFrom;
	TQuat m_rotTo;
	TVector m_transFrom;
	TVector m_transTo;
	float m_tEnd;
};

struct TTrajectory
{
	TTrajectory();
	~TTrajectory();
	void GenerateQuadraticTrajectory(const TVector& initialPosition, const TVector& velocity, int tickCount, float gravity);
	void Activate();
	bool IsActive() const;
	bool Tick(TVector& delta);
	TArray<TVector> points;
	void Serialize(TArchive&);
protected:
	bool m_active;
	TArray<TVector> m_dDeltas;
};
inline bool TInterpolator::IsActive()
{
	return m_tNow < m_tEnd || m_anyDelta;
}

inline void TInterpolator::SetInterpTime(float tickTime)
{
	m_tEnd = tickTime;
	m_tEndRcp = 1.0 / tickTime;
}

#endif
