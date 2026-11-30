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

#endif
