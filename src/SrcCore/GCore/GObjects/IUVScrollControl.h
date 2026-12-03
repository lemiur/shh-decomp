#ifndef IUVSCROLLCONTROL_H
#define IUVSCROLLCONTROL_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "StdString.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdDynArray.h"
#include "StdMathVector.h"

struct IObject;
struct TRndModel;
struct TRndMeshStatic;
struct TScriptDef;
struct TUVScrollMesh {
	IInstancePtr<IObject> m_pObject; /* +0x000 */
	TString m_SceneMeshName; /* +0x004 */
	TResource<TRndModel> m_Model; /* +0x008 */
	TArray<TString> m_dSubMeshList; /* +0x00C */
	TArray<TRndMeshStatic *> m_dSubMesh; /* +0x02C */
	TArray<TString> m_dMeshNameList; /* +0x04C */
	TVector2 m_CenterPoint; /* +0x06C */
	bool m_IsScrolling; /* +0x074 */
	TUVScrollMesh(); // iuvscrollcontrol.cpp:513
	void Prop_Serialize(TScriptDef* pScriptDef); // iuvscrollcontrol.cpp:523
}; // sizeof 0x78

struct TCineList;
struct TCine_Event;

struct IUVScrollControl : public IEntity
{
	INSTANCE_DECLARE(IUVScrollControl, IEntity, true) // FUNCTION: SHH 0x102bad40 // FUNCTION: SHH 0x102bad70 // FUNCTION: SHH 0x102bae00 // FUNCTION: SHH 0x102bae30 // FUNCTION: SHH 0x102bae50

protected:
	TArray<TUVScrollMesh> m_dUVScrollMesh;
	float m_Timer;
public:
	IUVScrollControl();
	virtual ~IUVScrollControl();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool Cine_IsEventTypeSupported(int nType);
	void StartScroll();
	void EndScroll();
	typedef void (*ProcessEvent)(float, TCine_Event*, TCine_Event*, TMatrix3&);
	static void ProcessPositionEvent(float Scale, TCine_Event* pPrevEvent, TCine_Event* pEvent, TMatrix3& Matrix);
	static void ProcessRotationEvent(float Scale, TCine_Event* pPrevEvent, TCine_Event* pEvent, TMatrix3& Matrix);
	static void ProcessScaleEvent(float Scale, TCine_Event* pPrevEvent, TCine_Event* pEvent, TMatrix3& Matrix);
	void ProcessEvents(TCineList& List, TMatrix3& Matrix, void (*ProcessEventFunction)(float, TCine_Event*, TCine_Event*, TMatrix3&));
	void ControlTexture(TUVScrollMesh& UVScrollMesh, int TextureIndex, TCineList& PositionList, TCineList& RotationList, TCineList& ScaleList);
}; // sizeof 0x250 (PC)

#endif
