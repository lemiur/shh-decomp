#ifndef HAVOKUTILITIES_H
#define HAVOKUTILITIES_H

class hkVector4;
class hkpCollidable;
class hkpCharacterProxy;
class hkpRigidBody;
class hkpPhantom;
struct TRotation;
struct IObject;

namespace physics
{
struct TRigidBody;
struct TPhantom;
struct TCharacterProxy;
struct TCollisionRep;

hkVector4 ToHavokVector(const TRotation& rot);
TRigidBody* GetRigidBody(const hkpCollidable* c);
TPhantom* GetPhantom(const hkpCollidable* c);
TCharacterProxy* GetCharacterProxy(const hkpCollidable* c);
TCollisionRep* GetRep(const hkpCollidable* c);
IObject* GetOwner(const hkpCollidable* c);
IObject* GetOwner(hkpCharacterProxy* c);
void AddToWorld(hkpRigidBody* pEntity);
void AddToWorld(hkpPhantom* phantom);
void RemoveFromWorld(hkpRigidBody* pEntity);
void RemoveFromWorld(hkpPhantom* phantom);
unsigned int GetLastShapeKeyFromHierarchy(const unsigned int* keys);
}

#endif
