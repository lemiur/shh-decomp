#ifndef IPARTICLESYNTHEFFECT_H
#define IPARTICLESYNTHEFFECT_H

#include "IFXGroup.h"
#include "../GSound.h"
#include "../../../Slayer/Standard/TProperty.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndParticleInstAttr.h"

struct TFXHandle;

struct TFXDataTrait : public TRTTI
{
	// FUNCTION: SHH 0x1073fb70 ?GetTypeInfo@TFXDataTrait@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x1073fba0 ?IsTypeOf@TFXDataTrait@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x1073fc40 ?GetParentTypeInfo@TFXDataTrait@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x1073fc70 ?GetTypeName@TFXDataTrait@@UAEPBDXZ
	RTTI_DECLARE(TFXDataTrait, TRTTI)
	virtual void Prop_Serialize(TScriptDef*) = 0;
};

struct TFXKeyTrait : public TFXDataTrait, public TControllerItemInterface<TFXKeyTrait>
{
	// FUNCTION: SHH 0x1073fc90 ?GetTypeInfo@TFXKeyTrait@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x1073fcc0 ?IsTypeOf@TFXKeyTrait@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x1073fd40 ?GetParentTypeInfo@TFXKeyTrait@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x1073fd70 ?GetTypeName@TFXKeyTrait@@UAEPBDXZ
	RTTI_DECLARE(TFXKeyTrait, TFXDataTrait)
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	const TIDString& GetFXData() const { return m_data; }
private:
	TIDString m_data; /* +0x004 */
}; // sizeof 0x10

struct TFXFileTrait : public TFXDataTrait, public TControllerItemInterface<TFXFileTrait>
{
	// FUNCTION: SHH 0x1073fd90 ?GetTypeInfo@TFXFileTrait@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x1073fdc0 ?IsTypeOf@TFXFileTrait@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x1073fe40 ?GetParentTypeInfo@TFXFileTrait@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x1073fe70 ?GetTypeName@TFXFileTrait@@UAEPBDXZ
	RTTI_DECLARE(TFXFileTrait, TFXDataTrait)
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	const TString& GetFXData() const { return m_data; }
private:
	TString m_data; /* +0x004 */
}; // sizeof 0x8

struct TFXDataController : public TControllerInterface<unsigned int, TFXDataTrait>
{
	TFXDataController();
	TFXDataController(const TFXDataController& copy);
	~TFXDataController();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SetTrait(unsigned int trait);
	void CopyTrait(unsigned int trait, TFXDataTrait* pTrait);
	TFXDataController& operator=(const TFXDataController& copy);

	enum EFXDataTrait
	{
		FX_Key = 0,
		FX_File = 1,
		FX_Count = 2
	};
}; // sizeof 0x8

struct IParticleSynthEffect : public IFXGroup /* +0x0 */
{
	// FUNCTION: SHH 0x10740290 ?GetTypeInfo@IParticleSynthEffect@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x107402c0 ?IsTypeOf@IParticleSynthEffect@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x10740490 ?GetParentTypeInfo@IParticleSynthEffect@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x107404c0 ?GetTypeName@IParticleSynthEffect@@UAEPBDXZ
	// FUNCTION: SHH 0x107404e0 ?IsEditorType@IParticleSynthEffect@@UBE_NXZ
	INSTANCE_DECLARE(IParticleSynthEffect, IFXGroup, true)

	IParticleSynthEffect();
	virtual ~IParticleSynthEffect();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies);
	TFXHandle* GetFX() const { return m_pFX; }
	virtual void RenderSetup(const TGTickParams& params);
	virtual void SlayEd_Init();
	virtual int SlayEd_Tick(float elapsed);
	virtual void SlayEd_Trigger();
	virtual void SlayEd_Select(bool selected);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin);
protected:
	void CalcPosition();
	bool m_ghostWhenInactive; /* +0x3F0 */
	bool m_glowEffect; /* +0x3F1 */
	bool m_usePlacedWorldToCreateLocalOffset; /* +0x3F2 */
	IInstancePtr<IObject> m_pChildOf; /* +0x3F4 */
	TMatrix4 m_localParentOffset; /* +0x400 */
	TIDString m_parentAttachmentName; /* +0x440 */
	TFXDataController m_fxDataController; /* +0x44C */
	GSound mSound; /* +0x454 */
	TRndParticleInstanceAttributes m_instanceAttributes; /* +0x480 */
	bool m_triggered; /* +0x4E0 */
	TFXHandle* m_pFX; /* +0x4E4 */
	TGMAttachment* m_pAttachment; /* +0x4E8 */
	bool m_updateDraw; /* +0x4EC */
	bool m_selected; /* +0x4ED */
private:
	bool m_loaded; /* +0x4EE */
	bool m_triggerOnlyEffect; /* +0x4EF */
	bool m_hasLocalParentOffset; /* +0x4F0 */
	float m_effectActiveCheckDelay; /* +0x4F4 */
}; // sizeof 0x500 (X360: 0x4F0)

#endif
