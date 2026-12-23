#include "EGlobalPhysicsClasses.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdMem_Helper.h"
#include "../../SrcCore/GCore/GObjects/GPhysicsData.h"
#include <exception>
// GLOBAL: SHH 0x118ff8a8
unsigned int g_CollisionFilterMap[PHYSICS_CLASS_MAX] =
{
	0xffffffff, 0, 0x00004078, 0x0000007c,
	0x0010601c, 0x000f0004, 0x00270004, 0x00010000,
	0x00000100, 0x0000451c, 0, 0,
	0x00001000, 0x00004010, 0x0000601c, 0x0000001c,
	0x020000e0, 0x00000060, 0x00000060, 0x00000020,
	0x00000010, 0x00000040, 0x0002411c, 0x0000001c,
	0x03000060, 0x03010060, 0, 0xffffffff
};

// GLOBAL: SHH 0x118ff918
const char* g_CollisionFilterMapName[PHYSICS_CLASS_MAX + 1] =
{
	"PHYSICS_CLASS_ALL",
	"PHYSICS_CLASS_NONE",
	"PHYSICS_CLASS_SCENE",
	"PHYSICS_CLASS_KEYFRAMED",
	"PHYSICS_CLASS_DYNAMIC",
	"PHYSICS_CLASS_PLAYER",
	"PHYSICS_CLASS_AI",
	"PHYSICS_CLASS_DISABLED_CHARACTER",
	"PHYSICS_CLASS_DEFENSIVECAPSULE",
	"PHYSICS_CLASS_PROJECTILE",
	"PHYSICS_CLASS_PROJECTILEBLOCKER",
	"PHYSICS_CLASS_CAMERABLOCKER",
	"PHYSICS_CLASS_COMBATBOUND",
	"PHYSICS_CLASS_DYNAMICBOUND",
	"PHYSICS_CLASS_RAGDOLL",
	"PHYSICS_CLASS_DEBRIS",
	"PHYSICS_CLASS_ALL_CHARACTERS_TRIGGER",
	"PHYSICS_CLASS_ALL_CHARACTERS_SOLID",
	"PHYSICS_CLASS_ALL_CHARACTERS_INVISIBLE",
	"PHYSICS_CLASS_PLAYER_ONLY",
	"PHYSICS_CLASS_DYNAMICS_ONLY",
	"PHYSICS_CLASS_AI_ONLY",
	"PHYSICS_CLASS_MELEE_WEAPON",
	"PHYSICS_CLASS_PICKUP",
	"PHYSICS_CLASS_CHARACTER_PHANTOM",
	"PHYSICS_CLASS_NPC_CHARACTER_PHANTOM",
	"PHYSICS_CLASS_DEAD_CHARACTER",
	"PHYSICS_CLASS_TEST",
	0
};







































// Returns the index of the physics class with the given name; upper and lower case are the same. An unknown
// name gives PHYSICS_CLASS_ALL.
int GetCollisionFilterIndex(const char* pName) // FUNCTION: SHH 0x10eeadb0
{
	for (int i = 0; g_CollisionFilterMapName[i]; i++)
	{
		if (!StrICmp(g_CollisionFilterMapName[i], pName))
			return i;
	}

	return PHYSICS_CLASS_ALL;
}







// Returns the name of a physics class, such as "PHYSICS_CLASS_PLAYER".
const char* GetCollisionFilterMapName(int i) // FUNCTION: SHH 0x10eeae00
{
	ASSERT(( i >= 0 ) && ( i < PHYSICS_CLASS_MAX ));
	return g_CollisionFilterMapName[i];
}







// Meant to append the names of all classes that class i collides with. The loop reuses the name i, however, so
// it lists every class that collides with its own kind, whichever class was asked for. A class without any
// collisions gives "PHYSICS_CLASS_NONE".
void GetCollisionFilterMapCollisionNames(int i, TString* pString) // FUNCTION: SHH 0x10eeae50
{
	ASSERT(pString);
	ASSERT(( i >= 0 ) && ( i < PHYSICS_CLASS_MAX ));

	TString& str = *pString;
	if (!g_CollisionFilterMap[i])
	{
		str += g_CollisionFilterMapName[PHYSICS_CLASS_NONE];
	}
	else
	{
		for (int i = 0; i < PHYSICS_CLASS_MAX; i++)
		{
			if (g_CollisionFilterMap[i] & (1 << i))
			{
				str += " ";
				str += g_CollisionFilterMapName[i];
			}
		}
	}
}
