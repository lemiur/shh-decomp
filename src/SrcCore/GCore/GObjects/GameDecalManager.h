#ifndef GAMEDECALMANAGER_H
#define GAMEDECALMANAGER_H

#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "IEntity.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TXMLPropertyFormatter;
struct TRndMaterial;
struct TString;
struct TDecalSurfaceParams {
	static const char* XML_GetName() { return "Surface"; } // gamedecalmanager.h:72
	const char* XML_GetInstName() const { return XML_GetName(); } // gamedecalmanager.h:72
	TDecalSurfaceParams(); // gamedecalmanager.cpp:37
	TDecalSurfaceParams(const TDecalSurfaceParams& DecalSurfaceParams); // gamedecalmanager.cpp:50
	~TDecalSurfaceParams(); // gamedecalmanager.cpp:55
	void Precache(); // gamedecalmanager.cpp:68
	void XML_Serialize(TXMLPropertyFormatter& f); // gamedecalmanager.cpp:80
	bool Init(); // gamedecalmanager.cpp:94
	bool m_bLeaveNoDecal; /* +0x000 */
	float m_minWidth; /* +0x004 */
	float m_maxWidth; /* +0x008 */
	float m_minHeight; /* +0x00C */
	float m_maxHeight; /* +0x010 */
	TIDString m_type; /* +0x014 */
	bool m_bWidthMustEqualHeight; /* +0x020 */
	bool m_bRandomRotation; /* +0x021 */
	TArray<TResource<TRndMaterial> > m_materials; /* +0x024 */
	TIDString m_impactParticleFXId; /* +0x044 */
	TArray<TString> m_materialFilenames; /* +0x050 */
}; // sizeof 0x70

struct TRndImmGeometry;
struct TVector;
struct TDecal {
	friend struct IGameDecalManager; friend struct TDecalTemplate;
	// vfptr /* +0x000 */, 4-slot vtable
	TDecal(); // gamedecalmanager.cpp:209
	virtual ~TDecal(); // vtbl slot 0, gamedecalmanager.cpp:214
	virtual void Render(); // vtbl slot 1, gamedecalmanager.cpp:223
	IObject* pOwner; /* +0x010 */
	bool m_bReadyToBeRendered; /* +0x014 */
	bool IsMaterialValid() const { return m_material.IsPtrValid(); } // gamedecalmanager.h:142
	bool IsAlive() const { return m_bIsAlive; } // gamedecalmanager.h:143
	void Reset(); // gamedecalmanager.cpp:422
protected:
	TRndImmGeometry* m_pDecalGeom; /* +0x018 */
	void CreateDecalGeom(const TDecalSurfaceParams* pParams, int sequenceNumber); // gamedecalmanager.cpp:441
	virtual bool Init(); // vtbl slot 2, gamedecalmanager.cpp:415
	virtual void Kill(); // vtbl slot 3, gamedecalmanager.cpp:436
	TResource<TRndMaterial> m_material; /* +0x01C */
	int m_texWidth; /* +0x020 */
	int m_texHeight; /* +0x024 */
	bool m_bIsAlive; /* +0x028 */
	TVector m_worldPos; /* +0x030 */ // check alignment
	TVector m_normal; /* +0x040 */ // check alignment
	float m_Width; /* +0x050 */
	float m_Height; /* +0x054 */
	TArray<TVector> m_Verts; /* +0x058 */
}; // sizeof 0x80

struct TDecalTemplate {
	friend struct TDecalSurfaceParamsController;
	// vfptr /* +0x000 */, 4-slot vtable
	TDecalTemplate(); // gamedecalmanager.cpp:122
	virtual ~TDecalTemplate(); // vtbl slot 0, gamedecalmanager.cpp:126
	static const char* XML_GetName() { return "GenericDecalTemplate"; } // gamedecalmanager.h:104
	const char* XML_GetInstName() const { return XML_GetName(); } // gamedecalmanager.h:104
	void PreCache(); // gamedecalmanager.cpp:159
	void XML_Serialize(TXMLPropertyFormatter& f); // gamedecalmanager.cpp:170
	bool Init(); // gamedecalmanager.cpp:190
	virtual TIDString GetTemplateName() const { return m_templateName; }
	virtual void SetTemplateName(TIDString name) { m_templateName = name; }
	virtual bool SetupDecal(TDecal& theDecal, int sequenceNumber, const TVector& worldPos, const TVector& normal, unsigned int surfaceMaterialId, const TVector& ownerFacing); // vtbl slot 3, gamedecalmanager.cpp:291
	const TDecalSurfaceParams* GetDecalSurfaceParamsBasedOnMaterial(unsigned int surfaceMaterialId); // gamedecalmanager.cpp:176
	const TDecalSurfaceParams* GetDefaultSurfaceParams() const { return &m_DefaultSurfaceParams; }
protected:
	TDecalSurfaceParams m_DefaultSurfaceParams; /* +0x004 */
	TArray<TDecalSurfaceParams *> m_SurfaceParams; /* +0x074 */
	TIDString m_templateName; /* +0x094 */
}; // sizeof 0xA0

struct TDecalSurfaceParamsController {
	TDecalSurfaceParamsController(TDecalTemplate* pDecalTemplate); // gamedecalmanager.cpp:137
	TDecalSurfaceParams* operator()(TXMLPropertyFormatter& f, const char* name) const; // gamedecalmanager.cpp:139
	TDecalTemplate* m_pDecalTemplate; /* +0x000 */
}; // sizeof 0x4

struct IGameDecalManager;
struct TDecalController {
	TDecalController(IGameDecalManager* pManager); // gamedecalmanager.cpp:696
	TDecalTemplate* operator()(TXMLPropertyFormatter& f, const char* name) const; // gamedecalmanager.cpp:698
	IGameDecalManager* m_pManager; /* +0x000 */
}; // sizeof 0x4

struct TGTickParams;
struct IGameDecalManager : public IEntity {
	INSTANCE_DECLARE(IGameDecalManager, IEntity, false) // FUNCTION: SHH 0x101b17c0 // FUNCTION: SHH 0x101b17f0 // FUNCTION: SHH 0x101b1880 // FUNCTION: SHH 0x101b18b0 // FUNCTION: SHH 0x101b18d0
	IGameDecalManager(); // gamedecalmanager.cpp:593
	virtual ~IGameDecalManager(); // override, gamedecalmanager.cpp:602
	virtual bool Init(); // override, gamedecalmanager.cpp:642
	virtual void PreCache(); // override, gamedecalmanager.cpp:606
	virtual unsigned int CreateDecal(TIDString, const TVector&, const TVector&, unsigned int, IObject*, const TVector&); // vtbl slot 130, gamedecalmanager.cpp:734
	virtual void DestroyDecal(const unsigned int decal); // vtbl slot 131, gamedecalmanager.cpp:787
	void RemoveDecalsFromObject(IObject* pObject); // gamedecalmanager.cpp:716
	void RepositionDecalsOnObject(IObject* pObject); // gamedecalmanager.cpp:727
	virtual void RenderSetup(const TGTickParams& params); // override, gamedecalmanager.cpp:796
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 132, gamedecalmanager.cpp:711
	virtual void CleanupSingleton(); // override, gamedecalmanager.cpp:807
protected:
	int m_ndxCurrentDecal; /* +0x220 */
	bool LoadXML(); // gamedecalmanager.cpp:676
	TArray<TDecalTemplate *> m_Templates; /* +0x224 */
	TArray<TDecal> m_Decals; /* +0x244 */
}; // sizeof 0x270

#endif
