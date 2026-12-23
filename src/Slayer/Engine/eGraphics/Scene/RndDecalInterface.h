#ifndef RNDDECALINTERFACE_H
#define RNDDECALINTERFACE_H

#include "StdGlobalResource.h"
#include "Geometry/RndImm.h"
#include "../../../Standard/StdAssert.h"
#include "../RndAccess.h"
struct TVector;
struct TRndMaterial;
struct TRndImmGeometry;
struct TRndTexture;
struct TRndDecalInterface
{
	static bool AddDecal(const TVector& position, const TVector& normal, const TVector& up, float depth, float width, float height, float surfaceNormalACosTolerance, bool includeNegativeTolerance, TResource<TRndMaterial> material, float lifetimeMS, float fadeTimeMS, bool allowMerge);
	static void ClearDecals();
	struct DecalDataSet
	{




























		// Starts without a lightmap or geometry.
		DecalDataSet() // FUNCTION: SHH 0x110e8960
			: m_pLightmap(TResource<TRndTexture>::Null)
			, m_pGeometry(0)
		{
		}
		DecalDataSet(TRndImmGeometry*, TResource<TRndTexture>);
		void SetGeometry(TRndImmGeometry* geometry) { if (m_pGeometry) m_pGeometry->MarkForDeletion(); m_pGeometry = geometry; }
		TRndImmGeometry* GetGeometry() { return m_pGeometry; }











		// Queues the geometry for deletion and drops the lightmap, so that the set can be used again.
		void Clear() // FUNCTION: SHH 0x110e8790
		{
			m_pLightmap = TResource<TRndTexture>::Null;
			if (m_pGeometry)
				m_pGeometry->MarkForDeletion();
			m_pGeometry = 0;
			m_TriangleCount = 0;
		}
		TResource<TRndTexture> m_pLightmap;
		TBoundBox m_boundingBox;
		int m_SetIndex;
		int m_TriangleCount;
	private:
		TRndImmGeometry* m_pGeometry;
	};
	struct TDecal
	{


















		// Starts as a free decal and numbers its data sets; each vertex uses that number to name the set it
		// belongs to.
		TDecal() // FUNCTION: SHH 0x110e87f0
			: m_decalMatrix(true)
			, m_surfaceNormalACosTolerance(0.0f)
			, m_includeNegativeTolerance(false)
			, m_remainingLifetime(0.0f)
			, m_fadeTimeMS(0.0f)
			, m_depth(0.0f)
			, m_width(1.0f)
			, m_height(0.0f)
			, m_lifetime(0.0f)
			, m_allowMerge(false)
			, m_bFree(true)
			, m_UsedDecalCount(0)
		{
			for (int i = 0; i < s_MaxDecalSets; ++i)
				m_decalDataSets[i].m_SetIndex = i;
		}
		TMatrix4 m_decalMatrix; // check alignment
		float m_surfaceNormalACosTolerance;
		bool m_includeNegativeTolerance;
		TResource<TRndMaterial> m_material;
		float m_remainingLifetime;
		float m_fadeTimeMS;
		float m_depth;
		float m_width;
		float m_height;
		float m_lifetime;
		bool m_allowMerge;
		bool IsFree() { return m_bFree; }
		void SetUsed() // FUNCTION: SHH 0x110e85b0
		{
			ASSERT(m_bFree == true);
			m_bFree = false;
		}
		// Frees the decal: drops its material and geometry and makes its place available for a new decal.
		void Clear() // FUNCTION: SHH 0x110e86d0
		{
			m_fadeTimeMS = 0.0f;
			m_remainingLifetime = 0.0f;
			m_lifetime = 0.0f;
			for (int i = 0; i < s_MaxDecalSets; ++i)
				m_decalDataSets[i].Clear();
			m_UsedDecalCount = 0;
			m_material = TResource<TRndMaterial>::Null;
			m_bFree = true;
			m_Processed = false;
		}




		// Marks the decal as being worked on, so that other code leaves it alone. Asserts if it is already
		// marked.
		void SetBusy() // FUNCTION: SHH 0x110e8610
		{
			ASSERT(!m_bIsBusy);
			m_bIsBusy = true;
		}
		// Marks the decal as no longer being worked on. Asserts if it wasn't marked.
		void ClearBusy() // FUNCTION: SHH 0x110e8670
		{
			ASSERT(m_bIsBusy);
			m_bIsBusy = false;
		}
		bool IsBusy() { return m_bIsBusy; }
		int GetDecalDataSetCount() { return m_UsedDecalCount; }
		TRndDecalInterface::DecalDataSet* GetNewDecalDataSet();
		bool HasBeenProcessed() { return m_Processed; }
		void SetHasBeenProcessed();
		static const int s_MaxDecalSets = 5;
		TRndDecalInterface::DecalDataSet m_decalDataSets[s_MaxDecalSets];
	private:
		bool m_bIsBusy;
		bool m_bFree;
		bool m_Processed;
		int m_UsedDecalCount;
	};
RND_PRIVATE: static const int s_MaxDecals = 64; public:
	static TRndDecalInterface::TDecal m_Decals[s_MaxDecals];
};

#include "../../../Standard/StdSimple.h"



// Marks the decal's geometry as built, so that the agent doesn't build it again. Asserts if it was built
// before.
inline void TRndDecalInterface::TDecal::SetHasBeenProcessed() // FUNCTION: SHH 0x1110b5a0
{
	ASSERT(!m_Processed);
	m_Processed = true;
}

// Takes the next unused data set of the decal; returns null if all five are in use.
inline TRndDecalInterface::DecalDataSet* TRndDecalInterface::TDecal::GetNewDecalDataSet() // FUNCTION: SHH 0x1110b600
{
	if (m_UsedDecalCount >= s_MaxDecalSets)
	{
		Log("Decal Agent ran out of Decal Sets");
		return 0;
	}
	++m_UsedDecalCount;
	return m_decalDataSets + (m_UsedDecalCount - 1);
}

#endif
