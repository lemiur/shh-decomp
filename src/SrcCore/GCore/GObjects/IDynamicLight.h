#ifndef IDYNAMICLIGHT_H
#define IDYNAMICLIGHT_H

#include "IEntity.h"
#include "GObjectBind.h"
#include "../../../Slayer/Standard/StdAssert.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.h"






struct TRndLight;
struct TRndPixelLight;
struct TRndTexture;
struct TRndProjectorLight;

struct IDynamicLight : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IDynamicLight, IEntity, false)
	IDynamicLight(); // idynamiclight.cpp:12
	virtual void Prop_Serialize(); // override, idynamiclight.cpp:26
	virtual bool Init(); // override, idynamiclight.cpp:40
	virtual void InitInLevel(); // override, idynamiclight.cpp:62
	virtual void RenderSetup(const TGTickParams& params); // override, idynamiclight.cpp:83
	virtual void Trigger(); // override, idynamiclight.cpp:88
	virtual void UnTrigger(); // override, idynamiclight.cpp:94
protected:
	virtual TRndLight* CreateLight() { ASSERT(0); return 0; }
public:
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // idynamiclight.cpp:100
	TRndLight* GetLight() { return m_light; }
	const TRndLight* GetLight() const { return m_light; }
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, idynamiclight.cpp:107
protected:
	TRGB m_color; /* +0x220 */
	float m_intensity; /* +0x22C */
	TRndLightAttenuationType m_attenuationType; /* +0x230 */
	TRndLight* m_light; /* +0x234 */
	IInstancePtr<IObject> m_attachTo; /* +0x238 */
	bool m_attachOrientation; /* +0x23C */
	TIDString m_attachmentName; /* +0x240 */
	TGObjectBind m_binding; /* +0x250 */
	TGMAttachment* m_attachment; /* +0x280 */
	TVector m_attachmentOffset; /* +0x290 */
}; // sizeof 0x2A0

struct IOmniLight : public IDynamicLight /* +0x0 */ {
	INSTANCE_DECLARE(IOmniLight, IDynamicLight, true)
	IOmniLight(); // idynamiclight.cpp:133
	virtual ~IOmniLight(); // override, idynamiclight.cpp:137
	virtual void Prop_Serialize(); // override, idynamiclight.cpp:144
	virtual bool Init(); // override, idynamiclight.cpp:150
	virtual void RenderSetup(const TGTickParams& params); // override, idynamiclight.cpp:160
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // override, idynamiclight.cpp:182
private:
	virtual TRndLight* CreateLight(); // override, idynamiclight.cpp:177
	TRndPixelLight* m_light; /* +0x2A0 */
	float m_range; /* +0x2A4 */
}; // sizeof 0x2B0

struct IProjectorLight : public IDynamicLight /* +0x0 */ {
	INSTANCE_DECLARE(IProjectorLight, IDynamicLight, true)
	IProjectorLight(); // idynamiclight.cpp:194
	virtual ~IProjectorLight(); // override, idynamiclight.cpp:199
	virtual void Prop_Serialize(); // override, idynamiclight.cpp:206
	virtual void PreCache(); // override, idynamiclight.cpp:217
	virtual bool Init(); // override, idynamiclight.cpp:228
	virtual void RenderSetup(const TGTickParams& params); // override, idynamiclight.cpp:255
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // override, idynamiclight.cpp:277
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, idynamiclight.cpp:285
private:
	virtual TRndLight* CreateLight(); // override, idynamiclight.cpp:272
	TResource<TRndTexture> m_resTexture; /* +0x2A0 */
	TRndProjectorLight* m_light; /* +0x2A4 */
	TString m_texturePath; /* +0x2A8 */
	float m_fov; /* +0x2AC */
	float m_nearClip; /* +0x2B0 */
	float m_farClip; /* +0x2B4 */
	bool m_castShadowsStatic; /* +0x2B8 */
	bool m_castShadowsDynamic; /* +0x2B9 */
}; // sizeof 0x2C0

#endif
