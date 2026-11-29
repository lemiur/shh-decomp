#ifndef SURFACEOPTIONS_H
#define SURFACEOPTIONS_H

#include "../../Standard/TOptionsList.h"

struct TSurfaceOptions : public TOptionsList
{
	TSurfaceOptions();
	void Init(bool);
	bool IsSceneMesh();
	bool IsCollisionMesh() { return m_bCollisionMesh; }
	bool IsNavMesh() { return m_bNavMesh; }
	void GetNavMeshSurfaceFlagNames(TArray<TIDString>&);

	TArray<TArray<TString> > m_surfProps;
	TArray<TString> m_surfSelection;
	TArray<bool> m_NavFaceFlags;
	TArray<bool> m_dCharacterDisallowFlags;

protected:
	bool m_bScene;
	bool m_bCollisionMesh;
	bool m_bNavMesh;
	TArray<TString> m_groupNames;
};

#endif
