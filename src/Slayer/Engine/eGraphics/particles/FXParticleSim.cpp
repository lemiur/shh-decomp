// FXParticleSim.cpp -- particle simulation chain
#include "RenderAPI.h"
#include "FXParticleSim.h"
#include "FXParticleCollisionSim.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdMem_Track.h"

// GLOBAL: SHH 0x119007e0
TFXSimType g_SimTypeNames[] = { { "Collision" } };










// TFXParticleSim::TFXParticleSim
TFXParticleSim::TFXParticleSim() // FUNCTION: SHH 0x11026a00
{
	m_pNext = 0;
	m_fAge = 0.0f;
	m_vPosition.Zero();
}
// TFXParticleSim::~TFXParticleSim
TFXParticleSim::~TFXParticleSim() // FUNCTION: SHH 0x11026a80
{

}
// TFXParticleSim::SetNext
void TFXParticleSim::SetNext(TFXParticleSim* pNext) // FUNCTION: SHH 0x11026aa0
{
	m_pNext = pNext;
}
// TFXParticleSim::Next
TFXParticleSim* TFXParticleSim::Next() // FUNCTION: SHH 0x11026ac0
{
	return m_pNext;
}
// TFXParticleSim::SetPosition
void TFXParticleSim::SetPosition(const TVector& vPos) // FUNCTION: SHH 0x11026ae0
{
	m_vPosition = vPos;
}
// TFXParticleSim::Tick
void TFXParticleSim::Tick(float fElapsed) // FUNCTION: SHH 0x11026b10
{
	m_fAge += fElapsed;
	m_fElapsedTime = fElapsed;
}
// TFXParticleSim::CountSims
int TFXParticleSim::CountSims(TFXParticleSim* pSim) // FUNCTION: SHH 0x11026b50
{
	TFXParticleSim* pCurrent = pSim;
	int nCount = 0;
	while (pCurrent)
	{
		++nCount;
		pCurrent = pCurrent->Next();
	}
	return nCount;

}
bool TFXParticleSim::DeleteSim(TFXParticleSim* pSim) // FUNCTION: SHH 0x11026b90
{
	ASSERT(pSim);

	bool bResult = false;
	switch (pSim->GetClassID())
	{
		case 0:
			delete static_cast<TFXParticleCollisionSim*>(pSim);
			bResult = true;
			break;
	}
	return bResult;
}





// TFXParticleSim::DeleteAllSims
void TFXParticleSim::DeleteAllSims(TFXParticleSim*& pSim) // FUNCTION: SHH 0x11026c20
{
	while (pSim)
	{
		TFXParticleSim* pNext = pSim->Next();
		DeleteSim(pSim);
		pSim = pNext;
	}
	pSim = 0;



}

// TFXParticleSim::EnumerateSimulationTypes
int TFXParticleSim::EnumerateSimulationTypes() // FUNCTION: SHH 0x11026c60
{
	return sizeof(g_SimTypeNames) / sizeof(g_SimTypeNames[0]);
}
// TFXParticleSim::SimulationTypeName
const char* TFXParticleSim::SimulationTypeName(int nIdx) // FUNCTION: SHH 0x11026c70
{
	if (nIdx >= 0 && nIdx < static_cast<int>(sizeof(g_SimTypeNames) / sizeof(g_SimTypeNames[0])))
		return g_SimTypeNames[nIdx].m_pszName;
	return 0;




}
TFXParticleSim* TFXParticleSim::CreateSimulation(const char* pszSimulationName) // FUNCTION: SHH 0x11026c90
{
	ASSERTMSG(pszSimulationName, TString("Unable to create an unnamed simulation!"));



	TFXParticleSim* pSim = 0;
	if (!StrCmp(g_SimTypeNames[0].m_pszName, pszSimulationName))
		pSim = new TFXParticleCollisionSim;


	return pSim;
}
// TFXParticleSim::SerializeSim
void TFXParticleSim::SerializeSim(TArchive& aArchive, TFXParticleSim*& pSim) // FUNCTION: SHH 0x11026dd0
{
	int nClassID;
	if (aArchive.IsReading())
	{
		aArchive << nClassID;
		switch (nClassID)
		{
			case 0:
				pSim = new TFXParticleCollisionSim;
				break;
		}
	}



	else
	{

		ASSERT(pSim);
		nClassID = pSim->GetClassID();
		aArchive << nClassID;
	}


	ASSERT(pSim);
	pSim->Serialize(aArchive);
}

// Reads or writes a chain of particle simulations. Reading deletes the old chain first.
TArchive& operator<<(TArchive& aArchive, TFXParticleSim*& pSim) // FUNCTION: SHH 0x11026f20
{
	int nCount;
	if (aArchive.IsReading())
	{
		TFXParticleSim::DeleteAllSims(pSim);
		aArchive << nCount;
		TFXParticleSim* pNewSim;
		TFXParticleSim* pCurrentSim;
		for (int simIndex = 0; simIndex < nCount; ++simIndex)
		{
			if (simIndex == 0)
			{
				TFXParticleSim::SerializeSim(aArchive, pSim);
				pCurrentSim = pSim;
			}
			else
			{
				TFXParticleSim::SerializeSim(aArchive, pNewSim);
				pCurrentSim->SetNext(pNewSim);
				pCurrentSim = pNewSim;
			}
		}
	}
	else
	{
		if (pSim)
			nCount = TFXParticleSim::CountSims(pSim);
		else
			nCount = 0;
		aArchive << nCount;
		TFXParticleSim* pCurrent = pSim;
		while (pCurrent)
		{
			TFXParticleSim::SerializeSim(aArchive, pCurrent);
			pCurrent = pCurrent->Next();
		}
	}
	return aArchive;
}
















// Compiler-generated in this object:
// FUNCTION: SHH 0x11027230 ??_GTFXParticleSim@@UAEPAXI@Z
