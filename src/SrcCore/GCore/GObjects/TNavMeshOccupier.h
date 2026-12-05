#ifndef TNAVMESHOCCUPIER_H
#define TNAVMESHOCCUPIER_H
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"
struct IObject;
// Partial: the update flags and the members that the units in this tree call. The X360 PDB records the
// whole class (tnavmeshoccupier.h, sizeof 0x6C); the members from m_NM_NearestFace on are open work.
struct TNavMeshOccupier {
	bool m_bNMUpdateOnce; /* +0x000 */
	bool m_bNMUpdateEveryTick; /* +0x001 */
	bool m_bManagedTick; /* +0x002 */
	bool m_bFloodFillBlocking; /* +0x003 */
	TNMFaceLocater m_NM_NearestFace; /* +0x004 */
	unsigned char unk08[0x64]; /* +0x008..+0x06B */
	void UpdateOnce() { m_bNMUpdateOnce = true; } // tnavmeshoccupier.h:57
	void UpdateOn() { m_bNMUpdateEveryTick = true; }
	static float GetObjectMass(IObject* pObject);
	TNavMeshOccupier(); // tnavmeshoccupier.cpp:274
	~TNavMeshOccupier(); // tnavmeshoccupier.cpp:280
	void RegisterObject(IObject* pObj); // tnavmeshoccupier.cpp:294
	void UnregisterBlocker(); // tnavmeshoccupier.cpp:320
	void Tick(IObject* pObj); // tnavmeshoccupier.cpp:867
	void UnBlockNavMesh(IObject* pObj); // tnavmeshoccupier.cpp:694
	void Reset(); // tnavmeshoccupier.cpp:286
};
#endif
