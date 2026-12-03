#ifndef HAVOKWORLDAPI_H
#define HAVOKWORLDAPI_H

class hkpCollisionListener;
class hkpEntity;
class hkpPhantom;
class hkpConstraintInstance;
class hkBool;

enum hkpStepResult
{
	HK_STEP_RESULT_SUCCESS,
	HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION,
	HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE,
	HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE
};

// Methods used by the engine's world wrapper.
class hkpWorld
{
public:
	void addCollisionListener(hkpCollisionListener* listener);
	void removeCollisionListener(hkpCollisionListener* listener);
	hkpPhantom* addPhantom(hkpPhantom* phantom);
	void removePhantom(hkpPhantom* phantom);
	hkpConstraintInstance* addConstraint(hkpConstraintInstance* constraint);
	hkBool removeConstraint(hkpConstraintInstance* constraint);
	hkpStepResult stepDeltaTime(float elapsed);
};

#endif
