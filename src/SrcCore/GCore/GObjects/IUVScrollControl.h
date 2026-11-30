#ifndef IUVSCROLLCONTROL_H
#define IUVSCROLLCONTROL_H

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

#endif
