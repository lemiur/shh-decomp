#ifndef RNDMODEL_HPP
#define RNDMODEL_HPP

#include "Geometry/rndModel.h"
#include "StdAssert.h"



inline TRndMeshStatic* TRndModel::GetMesh(unsigned short meshIdx) const
{
	ASSERTMSG(meshIdx<m_numMeshes, TString("Out of range mesh access in mesh %s", GetName()));
	ASSERTMSG(m_pMeshes, TString("No meshes allocated for this model"));
	return &m_pMeshes[meshIdx];
}













inline void TRndModel::SetVisible(bool bActive)
{
	if (bActive) ClearGhostingStateFlag();
	else SetGhostingStateFlag();
}

inline void TRndModel::GetLocalBoundSphere(unsigned short meshIdx, TBoundSphere& sphere) const
{
	GetMesh(meshIdx)->GetTemplate()->GetBoundSphere(sphere);
}

inline void TRndModel::GetLocalBoundBox(unsigned short meshIdx, TBoundBox& box) const
{
	GetMesh(meshIdx)->GetTemplate()->GetBoundBox(box);
}

inline void TRndModel::GetCurrentBoundBox(unsigned short meshIdx, TBoundBox& box) const
{
	GetMesh(meshIdx)->GetBoundBox(box);
}

inline void TRndModel::GetCurrentBoundSphere(unsigned short meshIdx, TBoundSphere& sphere) const
{
	GetMesh(meshIdx)->GetBoundSphere(sphere);
}

struct TRndMeshEntry
{
	TIDString name;
	unsigned short meshIndex;
	unsigned short pad;
};





inline void TRndModel::GetMeshEntries(TArray<TRndMeshEntry>& dList) const
{


	TRndMeshStatic* pMesh = m_pMeshes;

	for (unsigned short meshIndex = 0; meshIndex < m_numMeshes; ++meshIndex)

	{
		TRndMeshEntry value;
		value.meshIndex = meshIndex;
		value.name = TIDString(pMesh->GetName());
		dList.Add(value);
		++pMesh;
	}
}

#endif
