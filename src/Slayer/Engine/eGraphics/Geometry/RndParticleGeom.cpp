#include "RndParticleGeom.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdDynArray.hpp"













































































































void TRndParticleGeom::Init(unsigned int particleBudget) // STUB: SHH 0x1105a210 // The PC particle vertex-buffer and pool initialization are incomplete.
{





































































}


void TRndParticleGeom::ShutDown() // STUB: SHH 0x1105a390 // The PC particle vertex-buffer and pool shutdown calls are incomplete.
{


















}


// STUB: SHH 0x1105a3b0 ??0TRndParticleGeom@@QAE@_N0@Z // The PC vtable needs the original access of the inherited virtuals.
































































TRndParticleGeom* TRndParticleGeom::Create(TResource<TRndMaterial>& pMaterial, bool bIsLit, bool bAllocFromPool) // STUB: SHH 0x1105a6e0 // The PC pool allocation and material attachment are incomplete.
{
	return 0;
}




















void TRndParticleGeom::MarkForDeletion() // STUB: SHH 0x1105a800 // The reference-count and deferred-deletion paths still differ.
{
	TRndDeviceManager::AddDeadRenderable(this);
}



void TRndParticleGeom::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a820
{




























}




void TRndParticleGroup::Clear() // FUNCTION: SHH 0x1105a830
{
	if (m_renderListFlags == 0)
	{
		m_particle[0].Clear();
	}
}



void TRndParticleGroup::MarkForDeletion() // STUB: SHH 0x1105a860 // The call to the particle deletion path still differs.
{
	TRndDeviceManager::AddDeadRenderable(this);
}



void TRndParticleGroup::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a880
{



































}


void TRndParticleGroup::AddToRenderList(const int renderList) // STUB: SHH 0x1105a890 // The particle-array traversal and render-list dispatch still differ.
{




















































}


void TRndParticleGroup::AddToGroup(TRndParticleGeom* pGeom, unsigned short renderList) // STUB: SHH 0x1105b1f0 // The particle group update needs the original array helpers.
{
	if (pGeom)
	{
		const unsigned int renderListMask = 1 << renderList;
		if (!(m_renderListFlags & renderListMask))
		{
			pGeom->AddStateFlag(0x100, 0);
			pGeom->AddToRenderList(renderList, -1);
			m_particle[0].Add(pGeom);
		}
	}
}
















void TRndParticleGeom::OnMapUnload() // FUNCTION: SHH 0x1105a380
{
}
// Compiler-generated in this object:
// STUB: SHH 0x1105b720 ??_ETRndParticleGeom@@UAEPAXI@Z // Emission depends on the particle geometry vtable and destructor.
// STUB: SHH 0x1105b770 ?Clear@?$TArray@PAUTRndParticleGeom@@@@QAEXXZ // The managed-heap particle array clear path is unresolved.
// STUB: SHH 0x1105b7f0 ?Add@?$TArray@PAUTRndParticleGeom@@@@QAEHABQAUTRndParticleGeom@@@Z // The managed-heap particle array growth path is unresolved.
// STUB: SHH 0x1105b950 ?At@?$TArray@PAUTRndParticleGeom@@@@QAEAAPAUTRndParticleGeom@@H@Z // The array bounds assertion requires the original particle-array instantiation.
// STUB: SHH 0x1105ba40 ?Expand@?$TArray@PAUTRndParticleGeom@@@@AAEXH@Z // The managed-heap particle array expansion path is unresolved.
// STUB: SHH 0x1105bae0 ?MoveToNewBuffer@?$TArray@PAUTRndParticleGeom@@@@AAEXXZ // The managed-heap particle array buffer move is unresolved.
