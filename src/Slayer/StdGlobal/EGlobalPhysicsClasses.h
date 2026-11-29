#ifndef EGLOBALPHYSICSCLASSES_H
#define EGLOBALPHYSICSCLASSES_H

struct TString;

extern unsigned int g_CollisionFilterMap[];
extern const char* g_CollisionFilterMapName[];

int GetCollisionFilterIndex(const char* pName);
const char* GetCollisionFilterMapName(int i);
void GetCollisionFilterMapCollisionNames(int i, TString* pString);

#endif
