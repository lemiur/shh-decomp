#ifndef IMORPHOBJECT_H
#define IMORPHOBJECT_H

#include "IAnimatedMesh.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IMaterialBlendControl;
struct TGMMesh;
struct TInstRenderData;
struct TGTickParams;

struct IMorphObject : public IAnimatedMesh
{



	INSTANCE_DECLARE(IMorphObject, IAnimatedMesh, true) // FUNCTION: SHH 0x102b0a20 // FUNCTION: SHH 0x102b0a50 // FUNCTION: SHH 0x102b0b90 // FUNCTION: SHH 0x102b0bc0 // FUNCTION: SHH 0x102b0be0
protected:
	IInstancePtr<IMaterialBlendControl> m_pMaterialBlendControl;
	TGMMeshSpec m_MorphedMeshSpec;
	TGMMesh* m_pMorphedMesh;
	bool m_IsMaterialBlendAutomatic;
public:
	IMorphObject(); // imorphobject.cpp:23
	virtual ~IMorphObject(); // override, imorphobject.cpp:32
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // imorphobject.cpp:40
	virtual void Prop_Serialize(); // override, imorphobject.cpp:51
	virtual bool Init(); // override, imorphobject.cpp:66
	virtual void Tick(const TGTickParams& params); // override, imorphobject.cpp:86
	virtual void Trigger(); // override, imorphobject.cpp:95
	virtual void UnTrigger(); // override, imorphobject.cpp:107
	virtual void Event_OnEnd(); // vtbl slot 153, imorphobject.cpp:119

};

#endif
