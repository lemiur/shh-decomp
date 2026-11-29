#ifndef HAVOKWORLDAPI_H
#define HAVOKWORLDAPI_H

class hkpCollisionListener;
class hkpEntity;
class hkpPhantom;
class hkpConstraintInstance;
class hkBool;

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
};

#endif
