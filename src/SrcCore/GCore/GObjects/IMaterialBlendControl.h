#ifndef IMATERIALBLENDCONTROL_H
#define IMATERIALBLENDCONTROL_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IMesh;
struct TRndRenderable;

struct TMaterialBlendMesh {
	float m_Timer; /* +0x000 */
	float m_BlendTime; /* +0x004 */
	int m_SectorIndex; /* +0x008 */
	IInstancePtr<IMesh> m_pMesh; /* +0x00C */
	TString m_SceneMeshName; /* +0x010 */
	TIDString m_SceneMeshNameId; /* +0x014 */
	TArray<TString> m_dSubMeshList; /* +0x020 */
	TArray<TRndRenderable *> m_dSubMesh; /* +0x040 */
	TArray<TString> m_dMeshNameList; /* +0x060 */
	IInstancePtr<IObject> m_pTriggerWhenDone; /* +0x080 */
	IInstancePtr<IObject> m_pTriggerWhenReversed; /* +0x084 */
	bool m_SentTrigger; /* +0x088 */
	bool m_IsBlending; /* +0x089 */
	bool m_BlendingReversed; /* +0x08A */
	bool m_HoldOnLastFrame; /* +0x08B */
	TMaterialBlendMesh(); // imaterialblendcontrol.cpp:484
	void Prop_Serialize(TScriptDef* pScriptDef); // imaterialblendcontrol.cpp:494
}; // sizeof 0x8C
struct TInstRenderData;
struct TGTickParams;

struct IMaterialBlendControl : public IEntity
{
	INSTANCE_DECLARE(IMaterialBlendControl, IEntity, true) // FUNCTION: SHH 0x102ac970 // FUNCTION: SHH 0x102ac9a0 // FUNCTION: SHH 0x102aca30 // FUNCTION: SHH 0x102aca60 // FUNCTION: SHH 0x102aca80
private:
	void FindMeshes(); // imaterialblendcontrol.cpp:162
	void ForgetMeshes(); // imaterialblendcontrol.cpp:253
protected:
	TArray<TMaterialBlendMesh> m_dMaterialBlendMesh;
public:
	IMaterialBlendControl(); // imaterialblendcontrol.cpp:26
	virtual ~IMaterialBlendControl(); // override, imaterialblendcontrol.cpp:34
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // imaterialblendcontrol.cpp:52
	virtual const char* SlayEd_QueryDrawSpriteID(); // imaterialblendcontrol.cpp:43
	virtual void Prop_Serialize(); // override, imaterialblendcontrol.cpp:98
	virtual void InitInLevel(); // override, imaterialblendcontrol.cpp:109
	virtual void Tick(const TGTickParams& params); // override, imaterialblendcontrol.cpp:267
	virtual void Trigger(); // override, imaterialblendcontrol.cpp:404
	virtual void UnTrigger(); // override, imaterialblendcontrol.cpp:414
	void StartBlend(); // imaterialblendcontrol.cpp:424
	void ReverseBlend(); // imaterialblendcontrol.cpp:445

};

#endif
