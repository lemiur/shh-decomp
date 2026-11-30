#ifndef GAMEDECALMANAGER_H
#define GAMEDECALMANAGER_H

#include "StdIDString.hpp"
#include "StdDynArray.h"

struct TXMLPropertyFormatter;
template <class T> struct TResource;
struct TRndMaterial;
struct TString;
struct TDecalSurfaceParams {
	static const char* XML_GetName(); // gamedecalmanager.h:72
	const char* XML_GetInstName() const; // gamedecalmanager.h:72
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

struct TDecal;
struct TVector;
struct TDecalTemplate {
	// vfptr /* +0x000 */, 4-slot vtable
	TDecalTemplate(); // gamedecalmanager.cpp:122
	virtual ~TDecalTemplate(); // vtbl slot 0, gamedecalmanager.cpp:126
	static const char* XML_GetName(); // gamedecalmanager.h:104
	const char* XML_GetInstName() const; // gamedecalmanager.h:104
	void PreCache(); // gamedecalmanager.cpp:159
	void XML_Serialize(TXMLPropertyFormatter& f); // gamedecalmanager.cpp:170
	bool Init(); // gamedecalmanager.cpp:190
	virtual TIDString GetTemplateName() const; // vtbl slot 1, gamedecalmanager.h:111
	virtual void SetTemplateName(TIDString); // vtbl slot 2, gamedecalmanager.h:112
	virtual bool SetupDecal(TDecal& theDecal, int sequenceNumber, const TVector& worldPos, const TVector& normal, unsigned int surfaceMaterialId, const TVector& ownerFacing); // vtbl slot 3, gamedecalmanager.cpp:291
	const TDecalSurfaceParams* GetDecalSurfaceParamsBasedOnMaterial(unsigned int surfaceMaterialId); // gamedecalmanager.cpp:176
	const TDecalSurfaceParams* GetDefaultSurfaceParams() const;
protected:
	TDecalSurfaceParams m_DefaultSurfaceParams; /* +0x004 */
	TArray<TDecalSurfaceParams *> m_SurfaceParams; /* +0x074 */
	TIDString m_templateName; /* +0x094 */
}; // sizeof 0xA0

#endif
