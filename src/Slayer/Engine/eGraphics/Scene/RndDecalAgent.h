#ifndef RNDDECALAGENT_H
#define RNDDECALAGENT_H

#include "RndAgent.h"
#include "RndPortalAgent.h"
#include "Scene/RndDecalInterface.h"

template <class T> struct TResource;
struct TRndMaterial;
struct TRndImmGeometry;
struct TRndDecalAgent : public TRndAgent, public TRndDecalInterface
{
private:
	TRndPortalAgent m_portalAgent;
public:
	TRndDecalAgent();
	virtual ~TRndDecalAgent();
	virtual void Execute();
	static TRndImmGeometry* CreateImmGeometry(TRndDecalInterface::DecalDataSet& decalDataSet, TResource<TRndMaterial>);
	bool CalculateDecalVertexData(TRndDecalInterface::TDecal& decal);
	static void OnMapUnload();
};

#endif
