#ifndef TNAVMESH_H
#define TNAVMESH_H

#include "nm_types.h"

struct TNMArea;
struct TNMFace;

struct TNavMesh
{
private:
	static TNavMesh* s_navmesh;

public:
	static TNavMesh* GetSingleton() { return s_navmesh; }
	TNMArea* GetArea(unsigned char areaidx);
	TNMFace* GetFace(const TNMFaceLocater& areaface);
};

#endif
