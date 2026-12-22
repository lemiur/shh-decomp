#ifndef IMESH_H
#define IMESH_H

#include "IEntity.h"
#include "GPhysicsData.h"
#include "MeshProperties.h"
#include "../../GMesh/GMMeshSpec.h"
#include "TXMLPropertyFormatter.hpp"
#include "BreakProperties.h"
struct TGMMesh;
struct TRndMeshRef;
namespace physics { struct TRigidBody; }
struct TGTickParams;
struct TMatrix4;
struct TEventParams_Die;
struct TDebugDrawOptions;
struct TRGBA;
struct TRGB;
struct TResource_Base;
namespace InstanceTemplates { struct TXMLPropertyTemplate; }
struct TArchive;
struct TEventParams_TakeDamage;
struct IStreamedCinematicManager;
namespace ChunkSystem { struct TChunk; }
struct TGTargetProspect;
struct IObject;
struct TGTargeterTransform;
struct TBaseProperty;
struct TInstRenderDataMesh;
struct IMesh;

struct IMeshVariationManager : public IObject /* +0x0 */ {
	INSTANCE_DECLARE(IMeshVariationManager, IObject, false)
	struct TXML {
		struct TMesh {
			struct TVariation {
				TIDString m_idsVariationName; /* +0x000 */
				TArray<TIDString> m_dPartOn; /* +0x00C */
				TArray<TIDString> m_dPartOff; /* +0x02C */
				TArray<TIDString> m_dRandomPart; /* +0x04C */
				void XML_Serialize(TXMLPropertyFormatter& f) {
					f.XML_Attr("Name", m_idsVariationName);
					f.XML_ChildValueList("TurnPartOn", m_dPartOn);
					f.XML_ChildValueList("TurnPartOff", m_dPartOff);
					f.XML_ChildValueList("RandomPart", m_dRandomPart);
				}
			}; // sizeof 0x6C
			TIDString m_idsMeshName; /* +0x000 */
			TArray<IMeshVariationManager::TXML::TMesh::TVariation> m_dVariation; /* +0x00C */
			void XML_Serialize(TXMLPropertyFormatter& f) {
				f.XML_Attr("Name", m_idsMeshName);
				f.XML_ElementList("MeshVariation", m_dVariation, 0x7fffffff);
			}
		}; // sizeof 0x2C
		TArray<IMeshVariationManager::TXML::TMesh> m_dMesh; /* +0x000 */
		void XML_Serialize(TXMLPropertyFormatter& f) {
			f.XML_ElementList("Mesh", m_dMesh, 0x7fffffff);
		}
	}; // sizeof 0x20
private:
	IMeshVariationManager::TXML m_XML; /* +0x220 */
	bool m_bInited; /* +0x240 */
public:
	IMeshVariationManager(); // imesh.cpp:1569
	virtual ~IMeshVariationManager(); // override, imesh.cpp:1575
	bool InitXML(); // imesh.cpp:1622
	virtual bool Init(); // override, imesh.cpp:1579
	virtual void PreCache(); // override, imesh.cpp:1588
	void SlayEd_SetVariation(IMesh* pIMesh, TInstRenderDataMesh* pMesh, TIDString idsVariation); // imesh.cpp:1717
	void InitMeshVariation(IMesh* pIMesh); // imesh.cpp:1722
	void GetVariationNamesForMesh(IMesh* pIMesh, TArray<TIDString>& dVariatonNames); // imesh.cpp:1789
}; // sizeof 0x250 (X360: 0x240)

// The members' offsets in the comments are the PC ones (the X360 ones are 0x10 lower).
struct IMesh : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IMesh, IEntity, false)
	ChunkSystem::TBreakController m_breakController; /* +0x220 */
	// The breakable state of a mesh: its trait and damage threshold (breakproperties.h).

	TGMMeshSpec mesh; /* +0x234 */
	TGMMesh* m_pMesh; /* +0x28C */
	struct TSubMeshLink {
		TRndMeshRef* m_ref; /* +0x000 */
		physics::TRigidBody* m_physicsRep; /* +0x004 */
	}; // sizeof 0x8
	TArray<IMesh::TSubMeshLink> m_meshLinks; /* +0x290 */
	unsigned int m_textureVariationIndex; /* +0x2B0 */
	TString m_textureVariationOverride; /* +0x2B4 */
	TIDString m_idsVariationName; /* +0x2B8 */
	TArray<TIDString> m_dVariationNames; /* +0x2C4 */
	bool m_bApplyOnlyAmbientLighting; /* +0x2E4 */
	bool m_bAllowBreak; /* +0x2E5 */
	bool m_IsCameraFacing; /* +0x2E6 */
	bool m_IsVisible; /* +0x2E7 */
	bool m_AutoGenerateBounds; /* +0x2E8 */
	bool m_keepCollisionAfterDeath; /* +0x2E9 */
	bool m_bHasCollision; /* +0x2EA */
	bool m_alphaFadeWhenCharIsNear; /* +0x2EB */
	bool m_overridePhysicsProps; /* +0x2EC */
	bool m_UseHiResShadows; /* +0x2ED */
	physics::TRigidBodyData m_physicsProps; /* +0x2F0 */
	float m_thisFrameAlpha; /* +0x320 */
	TArray<IInstancePtr<IObject> > m_triggerWhenDestroyed; /* +0x324 */
	unsigned int m_triggerAction; /* +0x344 */
	TVector m_vRndBoundOffset; /* +0x350 */
	const TVector& Render_GetBoundOffset(); // imesh.h:160
	void Render_SetBoundOffset(const TVector& vOffset); // imesh.h:161
	virtual void Tick(const TGTickParams& params); // override, imesh.cpp:1262
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, imesh.cpp:895
	virtual TGMMesh* Mesh(); // override, imesh.cpp:503
	virtual bool Mesh_Get(TGMMeshSpec*& _spec, TGMMesh*& _mesh) { _spec = &mesh; _mesh = m_pMesh; return true; } // override, imesh.h:297
	virtual bool LoadMesh(); // vtbl slot 130, imesh.cpp:589
	virtual void SetupMeshes(); // vtbl slot 131, imesh.cpp:1004
	virtual void UpdateMeshes(); // vtbl slot 132, imesh.cpp:1070
	virtual void DeleteMeshes(); // vtbl slot 133, imesh.cpp:1059
	virtual void Ghost(); // override, imesh.cpp:878
	virtual void UnGhost(); // override, imesh.cpp:885
	void Teleport(const TMatrix4& mWorld); // imesh.cpp:1816
	virtual void Event_Die(TEventParams_Die& params); // override, imesh.cpp:1399
	virtual void Event_Delete(); // override, imesh.cpp:517
	virtual void Object_Remove(); // override, imesh.cpp:525
	virtual void Render_Debug(const TDebugDrawOptions& options); // override, imesh.cpp:1211
	virtual TRGBA Render_QueryDebugColor() const; // override, imesh.cpp:1252
	virtual TRGB QueryWireColor() const; // vtbl slot 134, imesh.cpp:1257
	virtual void Trigger(); // override, imesh.cpp:1473
	IMesh(); // imesh.cpp:164
	virtual ~IMesh(); // override, imesh.cpp:489
	virtual void PreCache(); // override, imesh.cpp:673
	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // imesh.cpp:694
	static void StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // imesh.cpp:711
	static void StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // imesh.cpp:779
	static void StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // imesh.cpp:817
	virtual bool Init(); // override, imesh.cpp:326
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, imesh.cpp:558
	virtual void Prop_Serialize(); // override, imesh.cpp:215
	virtual void XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t); // override, imesh.cpp:1115
	virtual void SerializeProperties(TArchive& aArchive); // override, imesh.cpp:307
	virtual void InitProperties(); // vtbl slot 135, imesh.cpp:545
	virtual bool IsMeshNamed(const char* pName); // vtbl slot 136, imesh.cpp:508
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // override, imesh.cpp:1319
	virtual void Event_CineStart(IStreamedCinematicManager* s); // override, imesh.cpp:1340
	virtual void Event_CineEnd(); // override, imesh.cpp:1358
	virtual void Event_ActivatedByPhysics(); // override, imesh.cpp:1376
	virtual void Event_DeactivatedByPhysics(); // override, imesh.cpp:1384
	void SlayEd_Init(); // imesh.cpp:658
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // imesh.cpp:1121
	bool SlayEd_GetFlipState(bool& bFlipX, bool& bFlipY, bool& bFlipZ); // imesh.cpp:1154
	void SlayEd_SetFlipState(bool bFlipX, bool bFlipY, bool bFlipZ); // imesh.cpp:1163
	// Virtual on PC; the X360 build declares them plain.
	virtual bool SlayEd_InitPhysics(); // imesh.cpp:1170
	virtual bool SlayEd_DeInitPhysics(); // imesh.cpp:1191
	virtual const TMatrix4& GetRenderPosition() const { return Mtx_GetWorld(); } // vtbl slot 137, imesh.h:224
	virtual bool Cine_IsEventTypeSupported(int nType); // override, imesh.cpp:1452
	virtual void SpawnExplosion(unsigned int eExplosion); // vtbl slot 138, imesh.cpp:1458
	virtual bool Breakable(); // vtbl slot 139, imesh.cpp:1468
	void SetVisible(bool Enable); // imesh.cpp:855
	virtual void Event_ChunkDamage(ChunkSystem::TChunk* chunk, TEventParams_TakeDamage& params); // override, imesh.cpp:1392
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const; // override, imesh.cpp:645
protected:
	public: static physics::TRigidBody* InitBounds(IObject* inst, TGMMesh* mesh, PHYSICS_CLASS physicsFlags, unsigned int collisionMode, bool alwaysAllowResize, bool autoGenBounds); // imesh.cpp:396
 protected:
public:
	protected: virtual void InitBounds(); // vtbl slot 140, imesh.cpp:386
 public:
protected:
	virtual void RegisterStreamingMesh(); // vtbl slot 141, imesh.cpp:832
	virtual float GetAlphaFadeConvergenceFactor() { return 0.05f; } // vtbl slot 142, imesh.h:246
	virtual float GetInitialHealth(); // vtbl slot 143, imesh.cpp:553
	unsigned int m_eExplosion; /* +0x360 */
	PHYSICS_CLASS m_myClass; /* +0x364 */
	TString m_MyClassName; /* +0x368 */
	TString m_SurfaceMaterialName; /* +0x36C */
	const TBaseProperty* m_pSurfaceMaterial; /* +0x370 */
	virtual bool ModifiesPath(const unsigned char& flags, const TVector& v1, const TVector& v2); // vtbl slot 144, imesh.cpp:1487
	virtual void HandleExplosion(); // vtbl slot 145, imesh.cpp:1446
	virtual void PostLoadMesh(); // vtbl slot 146, imesh.cpp:640
	virtual void MeshIsLoaded() {} // vtbl slot 147, imesh.h:261
	virtual void SetTextureSuffix(); // vtbl slot 148, imesh.cpp:573
public:
	const TBaseProperty* GetSurfaceMaterial() { return m_pSurfaceMaterial; } // imesh.h:265
	const mesh::TPropertiesBase& GetMeshProps() const;
	virtual mesh::TPropertiesBaseContainer* ConstructContainer(const char* name); // vtbl slot 149, imesh.cpp:481
protected:
	virtual bool UsesPropertyType(mesh::TPropertiesBaseContainer* container) const; // vtbl slot 150, imesh.cpp:476
	virtual void SetMeshProperties(int index); // vtbl slot 151, imesh.cpp:1086
	static mesh::TPropertyList m_meshProperties;
	enum TMeshPropertyMode {
		MESHPROP_UseDefault = 0,
		MESHPROP_Custom = 1,
	}; // sizeof 0x4
private:
	int FindMeshPropertiesIndex(); // imesh.cpp:1095
	unsigned int m_meshPropertiesIndex; /* +0x374 */
	IMesh::TMeshPropertyMode m_meshPropertyMode; /* +0x378 */
	bool m_overrideMeshProperties; /* +0x37C */
	mesh::TPropertiesBase m_props; /* +0x380 */
	unsigned int unk384; /* +0x384: PC SlayEd last m_meshPropertiesIndex */
}; // sizeof 0x390 (X360: 0x380)

#endif
