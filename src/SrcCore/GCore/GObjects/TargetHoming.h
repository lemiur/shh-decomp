#ifndef TARGETHOMING_H
#define TARGETHOMING_H

#include "StdMathVector.h"

struct ICharacter;
struct IObject;
struct TMatrix4;
struct TRotation;

struct THoming
{
	int idTarget;
	int boneIndex;
	float m_homeTime;
	short nDegsOffset;
	short nDegsPerSec;
	short distance;
	short nMoveSpeed;
	float xOffset;
	float zOffset;
	short priority;

	THoming()
	{
		idTarget = 0;
		boneIndex = -1;
		m_homeTime = 0.0f;
		nDegsOffset = 0;
		nDegsPerSec = 0;
		distance = -1;
		nMoveSpeed = 0;
		xOffset = 0.0f;
		zOffset = 0.0f;
		priority = 0;
	}
};

struct TTargetHomer
{
protected:
	ICharacter* m_pMe;
	int m_idTarget;
	int m_homingBone;
	short m_lastPriority;
	bool m_rotationRemaining;
	float m_distance;
	TVector m_vOffset;
	float m_rotationOffset;
	float m_rotateDuration;
	float m_rotateElapsed;
	float m_rotatePrevElapsed;
	float m_moveDuration;
	float m_moveElapsed;
	float m_movePrevElapsed;
	float m_moveDist;
	float m_prevMoveDist;
	TVector m_moveDir;
	TVector m_lastTargetPos;
	float m_startAngle;
	float m_endAngle;
	TMatrix4 GetTargetMatrix(IObject* pObject);
	void Initialize(float rotationOffset);
	void ApplyMovement(const TVector& movement, const TVector& facing, const TRotation& rotation);
	float SmoothScale(float scale);
	float NormalizeAngle(float angle);
public:
	TTargetHomer(ICharacter* pCharacter);
	bool IsHoming() { return m_moveElapsed < m_moveDuration || m_rotateElapsed < m_rotateDuration; }
	void LockOnTarget(const THoming& homing);
	void Tick(float elapsed);
	void UnlockTarget()
	{
		m_idTarget = 0;
		m_moveDuration = 0.0f;
		m_rotateDuration = 0.0f;
	}
	int GetHomingTarget() const { return m_idTarget; }
};

#endif
