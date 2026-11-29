#ifndef RNDMODEL_HPP
#define RNDMODEL_HPP

#include "rndModel.h"
#include "StdAssert.h"



inline TRndMeshStatic* TRndModel::GetMesh(unsigned short meshIdx) const
{
	ASSERTMSG(meshIdx<m_numMeshes, TString("Out of range mesh access in mesh %s", m_pName));
	ASSERTMSG(m_pMeshes, TString("No meshes allocated for this model"));
	return &m_pMeshes[meshIdx];
}

#endif
