#ifndef IMOVIETRIGGER_H
#define IMOVIETRIGGER_H

#include "IInstancePtr.hpp"
#include "StdString.h"
#include "StdDynArray.h"

struct TScriptDef;
struct IMesh;
struct TRndRenderable;
struct TMovieMesh {
	TMovieMesh(); // imovietrigger.cpp:32
	bool Setup(); // imovietrigger.cpp:96
	void SlayEd_QueryDrawInfo(); // imovietrigger.cpp:40
	void Prop_Serialize(TScriptDef* pScriptDef); // imovietrigger.cpp:71
	IInstancePtr<IMesh> m_pMesh; /* +0x000 */
	TString m_SceneMeshName; /* +0x004 */
	TArray<TString> m_dSubMeshList; /* +0x008 */
	TArray<TRndRenderable *> m_dSubMesh; /* +0x028 */
	TArray<TString> m_dMeshNameList; /* +0x048 */
	int m_textureIndex; /* +0x068 */
}; // sizeof 0x6C

#endif
