#ifndef TNAVMESHOCCUPIER_H
#define TNAVMESHOCCUPIER_H
struct IObject;
// Partial: the update flags and the members that the units in this tree call. The X360 PDB records the
// whole class (tnavmeshoccupier.h, sizeof 0x6C); the members from m_NM_NearestFace on are open work.
struct TNavMeshOccupier {
	bool m_bNMUpdateOnce; /* +0x000 */
	bool m_bNMUpdateEveryTick; /* +0x001 */
	bool m_bManagedTick; /* +0x002 */
	bool m_bFloodFillBlocking; /* +0x003 */
	void UpdateOnce() { m_bNMUpdateOnce = true; } // tnavmeshoccupier.h:57
	static float GetObjectMass(IObject* pObject);
};
#endif
