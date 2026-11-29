#ifndef FXPARTICLESIM_H
#define FXPARTICLESIM_H

#include "StdRTTI.h"
#include "StdMathVector.h"

struct TParticle;
struct TArchive;

struct TFXSimType
{
	const char* m_pszName;
};

extern TFXSimType g_SimTypeNames[];

struct TFXParticleSim : public TRTTI
{
	RTTI_DECLARE_NO_ID(TFXParticleSim, TRTTI) // FUNCTION: SHH 0x110271b0 // FUNCTION: SHH 0x110271e0 // FUNCTION: SHH 0x11027210 // FUNCTION: SHH 0x11026840
protected:
	TFXParticleSim* m_pNext;
	float m_fAge;
	float m_fElapsedTime;
	TVector m_vPosition;
public:
	TFXParticleSim();

	virtual ~TFXParticleSim();
	virtual void SetPosition(const TVector& vPos);
	virtual void Tick(float fElapsed);
	virtual bool Simulate(TParticle*) = 0;
	virtual int GetClassID() = 0;
	virtual const char* GetClassName() { return g_SimTypeNames[GetClassID()].m_pszName; } // FUNCTION: SHH 0x11026760
	void SetNext(TFXParticleSim* pNext);
	TFXParticleSim* Next();
	static int EnumerateSimulationTypes();
	static const char* SimulationTypeName(int nIdx);
	static TFXParticleSim* CreateSimulation(const char* pszSimulationName);
	static int CountSims(TFXParticleSim* pSim);
	static bool DeleteSim(TFXParticleSim* pSim);
	static void DeleteAllSims(TFXParticleSim*& pSim);
	static void SerializeSim(TArchive& aArchive, TFXParticleSim*& pSim);
	virtual void Serialize(TArchive&) = 0;



};

TArchive& operator<<(TArchive& aArchive, TFXParticleSim*& pSim);

#endif
