#ifndef SHV_IVERMINSYSTEM_H
#define SHV_IVERMINSYSTEM_H

#include "IEntity.h"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdString.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TXMLPropertyFormatter;
namespace HavokAnimationAPI { struct THavokAnimData; }




struct IVerminManager : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IVerminManager, IEntity, false) // FUNCTION: SHH 0x10ecc880 // FUNCTION: SHH 0x10ecc8b0 // FUNCTION: SHH 0x10ecc940 // FUNCTION: SHH 0x10ecc970 // FUNCTION: SHH 0x10ecc990
	struct TVermin {
		struct TMesh {
			TIDString m_idsName; /* +0x000 */
			TGMMeshSpec m_meshSpec; /* +0x00C */
			bool m_bPreChached; /* +0x064 */
			bool m_bInited; /* +0x065 */
			TString meshfile; /* +0x068 */
			TMesh(); // shv_iverminsystem.cpp:73
			// [compiler-generated] TMesh(const IVerminManager::TVermin::TMesh&);
			void XML_Serialize(TXMLPropertyFormatter& f); // shv_iverminsystem.cpp:77
			bool Init(); // shv_iverminsystem.cpp:118
			void PreCache(); // shv_iverminsystem.cpp:92
			void Reset(); // shv_iverminsystem.cpp:113
			// [compiler-generated] ~TMesh();
			// [compiler-generated] IVerminManager::TVermin::TMesh& operator=(const IVerminManager::TVermin::TMesh&);
			// [compiler-generated] void* __vecDelDtor(unsigned int);
		}; // sizeof 0x6C
		struct TState {
			TIDString m_idsName; /* +0x000 */
			TIDString m_idsMeshName; /* +0x00C */
			TIDString m_idsAnimationName; /* +0x018 */
			TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x024 */
			float m_animationLength; /* +0x028 */
			float m_speed; /* +0x02C */
			float m_repeat; /* +0x030 */
			float m_reset; /* +0x034 */
			float m_pathMultiplier; /* +0x038 */
			float m_animationMultiplier; /* +0x03C */
			float m_animationDistanceSq; /* +0x040 */
			float m_time; /* +0x044 */
			unsigned int m_frames; /* +0x048 */
			TArray<TIDString> m_dNextState; /* +0x04C */
			bool m_bInited; /* +0x06C */
			bool m_bPreCached; /* +0x06D */
			float animationDistance; /* +0x070 */
			TState(); // shv_iverminsystem.cpp:148
			// [compiler-generated] TState(const IVerminManager::TVermin::TState&);
			void XML_Serialize(TXMLPropertyFormatter& f); // shv_iverminsystem.cpp:153
			bool Init(); // shv_iverminsystem.cpp:192
			void PreCache(); // shv_iverminsystem.cpp:178
			void Reset(); // shv_iverminsystem.cpp:186
			// [compiler-generated] ~TState();
			// [compiler-generated] IVerminManager::TVermin::TState& operator=(const IVerminManager::TVermin::TState&);
			// [compiler-generated] void* __vecDelDtor(unsigned int);
		}; // sizeof 0x74
		TIDString m_idsName; /* +0x000 */
		TIDString m_idsIdleState; /* +0x00C */
		unsigned int m_idleState; /* +0x018 */
		TIDString m_idsReactState; /* +0x01C */
		unsigned int m_reactState; /* +0x028 */
		TIDString m_idsDefaultState; /* +0x02C */
		unsigned int m_defaultState; /* +0x038 */
		TIDString m_idsAIClass; /* +0x03C */
		int m_AIClass; /* +0x048 */
		float m_reactRadiusSq; /* +0x04C */
		TArray<IVerminManager::TVermin::TMesh> m_dMesh; /* +0x050 */
		TArray<IVerminManager::TVermin::TState> m_dState; /* +0x070 */
		float reactRadius; /* +0x090 */
		TVermin(); // shv_iverminsystem.cpp:227
		// [compiler-generated] TVermin(const IVerminManager::TVermin&);
		void XML_Serialize(TXMLPropertyFormatter& f); // shv_iverminsystem.cpp:232
		bool Init(); // shv_iverminsystem.cpp:277
		void PreCache(); // shv_iverminsystem.cpp:268
		void Reset(); // shv_iverminsystem.cpp:259
		// [compiler-generated] ~TVermin();
		// [compiler-generated] IVerminManager::TVermin& operator=(const IVerminManager::TVermin&);
		// [compiler-generated] void* __vecDelDtor(unsigned int);
	}; // sizeof 0x94
	TArray<IVerminManager::TVermin> m_dVermin; /* +0x210 */
	bool m_bInited; /* +0x230 */
	IVerminManager(); // shv_iverminsystem.cpp:309
	// [compiler-generated] IVerminManager(const IVerminManager&);
	virtual void PreCache(); // override, shv_iverminsystem.cpp:316
	virtual bool Init(); // override, shv_iverminsystem.cpp:327
	bool InitXML(); // shv_iverminsystem.cpp:336
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_iverminsystem.cpp:350
	void PreCacheVerminTemplate(TIDString); // shv_iverminsystem.cpp:460
	bool InitVerminTemplate(TIDString); // shv_iverminsystem.cpp:467
	TArray<IVerminManager::TVermin>& GetVermin(); // shv_iverminsystem.cpp:452
	IVerminManager::TVermin* FindVermin(TIDString); // shv_iverminsystem.cpp:356
	IVerminManager::TVermin::TMesh* FindMesh(IVerminManager::TVermin* pVermin, TIDString); // shv_iverminsystem.cpp:368
	IVerminManager::TVermin::TMesh* FindMesh(TIDString, TIDString); // shv_iverminsystem.cpp:387
	IVerminManager::TVermin::TState* FindState(IVerminManager::TVermin* pVermin, TIDString); // shv_iverminsystem.cpp:410
	IVerminManager::TVermin::TState* FindState(TIDString, TIDString); // shv_iverminsystem.cpp:429
	virtual void CleanupSingleton(); // override, shv_iverminsystem.cpp:476
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags); // override, shv_iverminsystem.cpp:480
	// [compiler-generated] virtual ~IVerminManager(); // override
	// [compiler-generated] IVerminManager& operator=(const IVerminManager&);
	// [compiler-generated] void __local_vftable_ctor_closure();
	// [compiler-generated] virtual void* __vecDelDtor(unsigned int); // vtbl slot 4
}; // sizeof 0x240

struct TSplineCR;
struct IPointSpline;
struct TGMMesh;
struct TGMAnimMesh;
struct TGTickParams;
struct TResource_Base;
struct IBound;




struct IVerminSystem : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IVerminSystem, IEntity, true) // FUNCTION: SHH 0x10ecca30 // FUNCTION: SHH 0x10ecca60 // FUNCTION: SHH 0x10eccaf0 // FUNCTION: SHH 0x10eccb20 // FUNCTION: SHH 0x10eccb40
	struct TVerminTemplate {
		TArray<TIDString> unk000; /* +0x000 */
		TArray<IInstancePtr<IPointSpline> > m_dpSplines; /* +0x020 */
		TArray<int> m_dSplineID; /* +0x040 */
		TArray<TSplineCR *> m_dpSplineCR; /* +0x060 */
		unsigned int m_splineBehavior; /* +0x080 */
		unsigned int m_splineStart; /* +0x084 */
		TArray<IInstancePtr<IObject> > m_dpSpawnPoint; /* +0x088 */
		bool m_bStayAtSpawnPointUntilReact; /* +0x0A8 */
		TArray<IInstancePtr<IBound> > m_dpBounds; /* +0x0AC */
		TArray<IInstancePtr<IObject> > m_dpReactTo; /* +0x0CC */
		TIDString m_idsVerminName; /* +0x0EC */
		int m_numVermin; /* +0x0F8 */
		float m_spawnTime; /* +0x0FC */
		float m_minScale; /* +0x100 */
		float m_maxScale; /* +0x104 */
		float m_minSpeed; /* +0x108 */
		float m_maxSpeed; /* +0x10C */
		TVerminTemplate(); // shv_iverminsystem.cpp:1324
		// [compiler-generated] TVerminTemplate(const IVerminSystem::TVerminTemplate&);
		void Prop_Serialize(TScriptDef* pScriptDef); // shv_iverminsystem.cpp:1328
		void SlayEd_QueryDrawInfo(IVerminSystem* pSystem, TArray<TInstRenderData*>& dList);
		void PreCache(); // shv_iverminsystem.cpp:1405
		bool InitInLevel(); // shv_iverminsystem.cpp:1410
		void RenderSetup();
		void InBound(const TVector& position, TArray<IInstancePtr<IBound> >& dpBounds); // shv_iverminsystem.cpp:1428
		IBound* InBound(const TVector& position); // shv_iverminsystem.cpp:1438
		// [compiler-generated] ~TVerminTemplate();
		// [compiler-generated] IVerminSystem::TVerminTemplate& operator=(const IVerminSystem::TVerminTemplate&);
		// [compiler-generated] void* __vecDelDtor(unsigned int);
	}; // sizeof 0x110
	TArray<IVerminSystem::TVerminTemplate> m_dVerminTemplate; /* +0x220 */
	struct TVermin {
		IVerminSystem* m_pVerminSystem; /* +0x000 */
		IVerminManager::TVermin* m_pXMLVermin; /* +0x004 */
		IVerminManager::TVermin::TState* m_pXMLState; /* +0x008 */
		IVerminSystem::TVerminTemplate* m_pTemplate; /* +0x00C */
		TSplineCR* m_pPathSpline; /* +0x010 */
		IBound* m_pBound; /* +0x014 */
		IBound* m_pNextBound; /* +0x018 */
		float m_pathTimer; /* +0x01C */
		TVector m_path[4]; /* +0x020 */ // check alignment
		TVector m_up[4]; /* +0x060 */ // check alignment
		TArray<TGMMesh *> m_dpMesh; /* +0x0A0 */
		TGMMesh* m_pMesh; /* +0x0C0 */
		TGMAnimMesh* m_pAnimMesh; /* +0x0C4 */
		TMatrix4 m_matWorld; /* +0x0D0 */ // check alignment
		float m_boundRadius; /* +0x110 */
		float m_realScale; /* +0x114 */
		float m_realInverseScale; /* +0x118 */
		float m_scale; /* +0x11C */
		float m_animTimer; /* +0x120 */
		float m_speed; /* +0x124 */
		unsigned int m_state; /* +0x128 */
		float m_rand; /* +0x12C */
		float m_timer; /* +0x130 */
		bool m_bReact; /* +0x134 */
		bool m_bStayInStateUntilReact; /* +0x135 */
		bool m_bSkip; /* +0x136 */
		TArray<TSplineCR *> m_dAllocatedSplines; /* +0x138 */
		TVermin(); // shv_iverminsystem.cpp:517
		// [compiler-generated] TVermin(const IVerminSystem::TVermin&);
		~TVermin(); // shv_iverminsystem.cpp:522
		bool SetState(TIDString); // shv_iverminsystem.cpp:660
		void Tick(float elapsed); // shv_iverminsystem.cpp:693
		void GroundReact(); // shv_iverminsystem.cpp:1018
		void FlyingReact(); // shv_iverminsystem.cpp:1116
		bool Init(IVerminSystem* pVerminSystem, IVerminSystem::TVerminTemplate* pVerminTemplate); // shv_iverminsystem.cpp:540
		void StreamingCallbackLoad(); // shv_iverminsystem.cpp:1120
		// [compiler-generated] IVerminSystem::TVermin& operator=(const IVerminSystem::TVermin&);
		// [compiler-generated] void* __vecDelDtor(unsigned int);
	}; // sizeof 0x160
	TArray<IVerminSystem::TVermin> m_dVermin; /* +0x240 */
	bool m_bDone; /* +0x260 */
	TArray<IInstancePtr<IObject> > m_dpReactTo; /* +0x264 */
	IVerminSystem(); // shv_iverminsystem.cpp:1133
	// [compiler-generated] IVerminSystem(const IVerminSystem&);
	virtual ~IVerminSystem(); // override, shv_iverminsystem.cpp:1141
	// PC editor overrides.
	virtual void SlayEd_Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual int SlayEd_Tick(float fElapsed);
	virtual void Prop_Serialize(); // override, shv_iverminsystem.cpp:1195
	virtual void PreCache(); // override, shv_iverminsystem.cpp:1202
	virtual void InitInLevel(); // override, shv_iverminsystem.cpp:1213
	virtual void Tick(const TGTickParams& params); // override, shv_iverminsystem.cpp:1249
	virtual void Trigger(); // override, shv_iverminsystem.cpp:1283
	virtual void UnTrigger(); // override, shv_iverminsystem.cpp:1307
protected:
	void RegisterStreamingCallbacks(); // shv_iverminsystem.cpp:1448
	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // shv_iverminsystem.cpp:1482
	static void StreamingCallbackActivate(TResource_Base*, void*, void*);
	static void StreamingCallbackDeactivate(TResource_Base*, void*, void*);
	static void StreamingCallbackUnload(TResource_Base*, void*, void*);
	// [compiler-generated] IVerminSystem& operator=(const IVerminSystem&);
	// [compiler-generated] void __local_vftable_ctor_closure();
	// [compiler-generated] virtual void* __vecDelDtor(unsigned int); // vtbl slot 4
}; // sizeof 0x290

#endif
