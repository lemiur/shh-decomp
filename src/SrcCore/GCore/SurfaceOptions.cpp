#include "StdDynArray.hpp"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/Tools/HavokTools/SurfaceOptions.h"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"

TSurfaceOptions::TSurfaceOptions() // STUB: SHH 0x10076260 // frame 0xdc vs 0xd4 (two 4-byte slots after At(i)/At(j))
	: m_bScene(false), m_bCollisionMesh(true), m_bNavMesh(false)
{
	TArray<TString> propList;
	TSurfaceEdgePropertyManager* pMgr = TSurfaceEdgePropertyManager::GetToolInstance();
	for (int i = 0; i < pMgr->m_SurfaceMaterials.m_dGroups.Length(); ++i)
	{
		TBasePropertyGroup* pGroup = pMgr->m_SurfaceMaterials.m_dGroups.At(i);
		switch (pGroup->GetType())
		{
		case GROUP_BASE:
			{
				for (int j = 0; j < pGroup->m_properties.Length(); ++j)
				{
					TBaseProperty* pProp = pGroup->m_properties.At(j);
					switch (pProp->GetType())
					{
					case PROPERTY_FACE_BASE:
					case PROPERTY_FACE_HAVOK:
					case PROPERTY_FACE_GAME:
					case PROPERTY_FACE_SPECIAL:
						propList.Add(pProp->m_name.ToString());
						break;
					}
				}
				if (propList.IsEmpty())
					continue;
				m_groupNames.Add(pGroup->m_name.ToString());
				m_surfSelection.Add(propList.At(0));
				bool bDefault = false;
				m_NavFaceFlags.Add(bDefault);
				m_surfProps.Add(propList);
				propList.Clear();
			}
			break;
		case FACE_GROUP_NAVMESH:
			{
				bool bDefault = false;
				for (int j = 0; j < pGroup->m_properties.Length(); ++j)
				{
					m_NavFaceFlags.Add(bDefault);
				}
			}
			break;
		case FACE_GROUP_NAVMESH_DISALLOWCHARS:
			for (int j = 0; j < pGroup->m_properties.Length(); ++j)
			{
				m_dCharacterDisallowFlags.Add(false);
			}
			break;
		}
	}
}

void TSurfaceOptions::GetNavMeshSurfaceFlagNames(TArray<TIDString>& flagNames) // FUNCTION: SHH 0x100766d0
{
	TSurfaceEdgePropertyManager* pMgr = TSurfaceEdgePropertyManager::GetToolInstance();
	for (int i = 0; i < pMgr->m_SurfaceMaterials.m_dGroups.Length(); ++i)
	{
		TBasePropertyGroup* pGroup = pMgr->m_SurfaceMaterials.m_dGroups.At(i);
		switch (pGroup->GetType())
		{
		case FACE_GROUP_NAVMESH:
			for (int j = 0; j < pGroup->m_properties.Length(); ++j)
			{
				TBaseProperty* pProp = pGroup->m_properties.At(j);
				flagNames.Add(pProp->m_name);
			}
			break;
		}
	}
}

void TSurfaceOptions::Init(bool bScene) // FUNCTION: SHH 0x10076780
{
	m_bScene = bScene;
	CleanUp();
	TSurfaceEdgePropertyManager* pMgr = TSurfaceEdgePropertyManager::GetToolInstance();
	Opt_AddBool("Collision Mesh", m_bCollisionMesh, 0);
	int nFlags = m_bCollisionMesh ? 0 : 4;
	Opt_AddGroupPush("Collision Face Props", nFlags);
	for (int i = 0; i < m_groupNames.Length(); ++i)
	{
		TBasePropertyGroup* pGroup = pMgr->m_SurfaceMaterials.m_dGroups.At(i);
		switch (pGroup->GetType())
		{
		case GROUP_BASE:
			Opt_AddDropList(m_groupNames[i], m_surfSelection.At(i), m_surfProps.At(i), nFlags);
			break;
		}
	}
	Opt_AddGroupPop("Collision Face Props", nFlags);
	if (m_bScene)
	{
		Opt_AddBool("Nav Mesh", m_bNavMesh, 0);
		int navFlags = m_bNavMesh ? 0 : 4;
		for (int i = 0; i < pMgr->m_SurfaceMaterials.m_dGroups.Length(); ++i)
		{
			TBasePropertyGroup* pGroup = pMgr->m_SurfaceMaterials.m_dGroups.At(i);
			switch (pGroup->GetType())
			{
			case FACE_GROUP_NAVMESH:
				Opt_AddGroupPush("Nav Face Props", navFlags);
				Opt_AddGroupPush("Nav Face Flags", navFlags);
				for (int j = 0; j < pGroup->m_properties.Length(); ++j)
				{
					Opt_AddBool(pGroup->m_properties[j]->m_name.ToString(), m_NavFaceFlags.At(j), navFlags);
				}
				Opt_AddGroupPop("Nav Face Flags", navFlags);
				Opt_AddGroupPop("Nav Face Props", navFlags);
				break;
			case FACE_GROUP_NAVMESH_DISALLOWCHARS:
				Opt_AddGroupPush("Disallow Characters", navFlags);
				for (int j = 0; j < pGroup->m_properties.Length(); ++j)
				{
					Opt_AddBool(pGroup->m_properties[j]->m_name.ToString(), m_dCharacterDisallowFlags.At(j), navFlags);
				}
				Opt_AddGroupPop("Disallow Characters", navFlags);
				break;
			}
		}
	}
}

// FUNCTION: SHH 0x10076eb0 ??0TArrayManaged@@QAE@XZ
// FUNCTION: SHH 0x10076f00 ??_GTSurfaceOptions@@UAEPAXI@Z
// FUNCTION: SHH 0x10076f40 ??1TSurfaceOptions@@UAE@XZ
// FUNCTION: SHH 0x10078ed0 ??$UninitializedCopy@PAUTString@@PAU1@@opt@@YAXPAUTString@@00@Z
// FUNCTION: SHH 0x100798d0 ??$Move@PAUTIDString@@PAU1@@opt@@YAXPAUTIDString@@00@Z
// FUNCTION: SHH 0x10079a60 ??$MoveOpt@PAUTString@@PAU1@@detail@opt@@YAXPAUTString@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x10077010 ?OnHeapSwitch@?$TArray@PAUTOption@@@@UAEXXZ
// FUNCTION: SHH 0x10077050 ?OnHeapReset@?$TArray@PAUTOption@@@@UAEXXZ
// FUNCTION: SHH 0x10077110 ??1?$TArray@U?$TArray@UTString@@@@@@UAE@XZ
// FUNCTION: SHH 0x10077240 ?OnHeapSwitch@?$TArray@U?$TArray@UTString@@@@@@UAEXXZ
// FUNCTION: SHH 0x10077280 ?OnHeapReset@?$TArray@U?$TArray@UTString@@@@@@UAEXXZ
// FUNCTION: SHH 0x10077380 ?Add@?$TArray@U?$TArray@UTString@@@@@@QAEHABU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x10077540 ??1?$TArray@UTString@@@@UAE@XZ
// FUNCTION: SHH 0x10077640 ?Clear@?$TArray@UTString@@@@QAEXXZ
// FUNCTION: SHH 0x100776d0 ?OnHeapSwitch@?$TArray@UTString@@@@UAEXXZ
// FUNCTION: SHH 0x10077710 ?OnHeapReset@?$TArray@UTString@@@@UAEXXZ
// FUNCTION: SHH 0x100777e0 ?Add@?$TArray@UTString@@@@QAEHABUTString@@@Z
// FUNCTION: SHH 0x100779a0 ??1?$TArray@_N@@UAE@XZ
// FUNCTION: SHH 0x10077a90 ?OnHeapSwitch@?$TArray@_N@@UAEXXZ
// FUNCTION: SHH 0x10077ad0 ?OnHeapReset@?$TArray@_N@@UAEXXZ
// FUNCTION: SHH 0x10077b80 ?Add@?$TArray@_N@@QAEHAB_N@Z
// FUNCTION: SHH 0x10077cb0 ?Add@?$TArray@UTIDString@@@@QAEHABUTIDString@@@Z
// FUNCTION: SHH 0x10077e60 ??_E?$TArray@U?$TArray@UTString@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10077ea0 ??_G?$TArray@UTString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10077ee0 ??_G?$TArray@_N@@UAEPAXI@Z
// FUNCTION: SHH 0x10077f20 ?At@?$TArray@PAUTBaseProperty@@@@QAEAAPAUTBaseProperty@@H@Z
// FUNCTION: SHH 0x10078010 ?At@?$TArray@PAUTBasePropertyGroup@@@@QAEAAPAUTBasePropertyGroup@@H@Z
// FUNCTION: SHH 0x10078100 ?At@?$TArray@U?$TArray@UTString@@@@@@QAEAAU?$TArray@UTString@@@@H@Z
// FUNCTION: SHH 0x100781f0 ?Expand@?$TArray@U?$TArray@UTString@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10078290 ?MoveToNewBuffer@?$TArray@U?$TArray@UTString@@@@@@AAEXXZ
// FUNCTION: SHH 0x10078310 ??0?$TArray@UTString@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x100783e0 ?At@?$TArray@UTString@@@@QAEAAUTString@@H@Z
// FUNCTION: SHH 0x100784d0 ?Expand@?$TArray@UTString@@@@AAEXH@Z
// FUNCTION: SHH 0x10078570 ?MoveToNewBuffer@?$TArray@UTString@@@@AAEXXZ
// FUNCTION: SHH 0x100785f0 ??$Destroy@PAUTString@@@opt@@YAXPAUTString@@0@Z
// FUNCTION: SHH 0x10078650 ?At@?$TArray@_N@@QAEAA_NH@Z
// FUNCTION: SHH 0x10078740 ?Expand@?$TArray@_N@@AAEXH@Z
// FUNCTION: SHH 0x100787e0 ?MoveToNewBuffer@?$TArray@_N@@AAEXXZ
// FUNCTION: SHH 0x10078890 ?Expand@?$TArray@UTIDString@@@@AAEXH@Z
// FUNCTION: SHH 0x10078930 ?MoveToNewBuffer@?$TArray@UTIDString@@@@AAEXXZ
// FUNCTION: SHH 0x10078a10 ?SetAllocLength@?$TArray@U?$TArray@UTString@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10078b70 ?Allocate@?$TArray@U?$TArray@UTString@@@@@@CAPAU?$TArray@UTString@@@@H@Z
// FUNCTION: SHH 0x10078bc0 ??$UninitializedCopy@PAU?$TArray@UTString@@@@PAU1@@opt@@YAXPAU?$TArray@UTString@@@@00@Z
// FUNCTION: SHH 0x10078d10 ?SetAllocLength@?$TArray@UTString@@@@QAEXH@Z
// FUNCTION: SHH 0x10078e80 ?Allocate@?$TArray@UTString@@@@CAPAUTString@@H@Z
// FUNCTION: SHH 0x10078f90 ?SetAllocLength@?$TArray@_N@@QAEXH@Z
// FUNCTION: SHH 0x10079130 ?Allocate@?$TArray@_N@@CAPA_NH@Z
// FUNCTION: SHH 0x10079180 ?SetAllocLength@?$TArray@UTIDString@@@@QAEXH@Z
// FUNCTION: SHH 0x10079350 ?Allocate@?$TArray@UTIDString@@@@CAPAUTIDString@@H@Z
// FUNCTION: SHH 0x100793a0 ?Erase@?$TArray@U?$TArray@UTString@@@@@@QAEXPAU?$TArray@UTString@@@@0@Z
// FUNCTION: SHH 0x100794c0 ??$Move@PAU?$TArray@UTString@@@@PAU1@@opt@@YAXPAU?$TArray@UTString@@@@00@Z
// FUNCTION: SHH 0x10079590 ?Erase@?$TArray@UTString@@@@QAEXPAUTString@@0@Z
// FUNCTION: SHH 0x10079670 ??$Add@PBUTString@@@?$TArray@UTString@@@@QAEXPBUTString@@0@Z
// FUNCTION: SHH 0x100796b0 ?Erase@?$TArray@_N@@QAEXPA_N0@Z
// FUNCTION: SHH 0x10079780 ?Erase@?$TArray@UTIDString@@@@QAEXPAUTIDString@@0@Z
// FUNCTION: SHH 0x10079870 ??$Destroy@PAUTIDString@@@opt@@YAXPAUTIDString@@0@Z
// FUNCTION: SHH 0x10079b20 ?Reset@?$TArray@UTString@@@@QAEXXZ

template void TArray<TOption*>::OnHeapSwitch();
template void TArray<TOption*>::OnHeapReset();
template TArray<TArray<TString> >::~TArray();
template void TArray<TArray<TString> >::OnHeapSwitch();
template void TArray<TArray<TString> >::OnHeapReset();
template int TArray<TArray<TString> >::Add(TArray<TString> const&);
template TArray<TString>::~TArray();
template void TArray<TString>::Clear();
template void TArray<TString>::OnHeapSwitch();
template void TArray<TString>::OnHeapReset();
template int TArray<TString>::Add(TString const&);
template TArray<bool>::~TArray();
template void TArray<bool>::OnHeapSwitch();
template void TArray<bool>::OnHeapReset();
template int TArray<bool>::Add(bool const&);
template int TArray<TIDString>::Add(TIDString const&);
template TBaseProperty*& TArray<TBaseProperty*>::At(int);
template TBasePropertyGroup*& TArray<TBasePropertyGroup*>::At(int);
template TArray<TString>& TArray<TArray<TString> >::At(int);
template void TArray<TArray<TString> >::Expand(int);
template void TArray<TArray<TString> >::MoveToNewBuffer();
template TArray<TString>::TArray(TArray<TString> const&);
template TString& TArray<TString>::At(int);
template void TArray<TString>::Expand(int);
template void TArray<TString>::MoveToNewBuffer();
template void opt::Destroy<TString*>(TString*, TString*);
template bool& TArray<bool>::At(int);
template void TArray<bool>::Expand(int);
template void TArray<bool>::MoveToNewBuffer();
template void TArray<TIDString>::Expand(int);
template void TArray<TIDString>::MoveToNewBuffer();
template void TArray<TArray<TString> >::SetAllocLength(int);
template TArray<TString>* TArray<TArray<TString> >::Allocate(int);
template void opt::UninitializedCopy<TArray<TString>*, TArray<TString>*>(TArray<TString>*, TArray<TString>*, TArray<TString>*);
template void TArray<TString>::SetAllocLength(int);
template TString* TArray<TString>::Allocate(int);
template void TArray<bool>::SetAllocLength(int);
template bool* TArray<bool>::Allocate(int);
template void TArray<TIDString>::SetAllocLength(int);
template TIDString* TArray<TIDString>::Allocate(int);
template void TArray<TArray<TString> >::Erase(TArray<TString>*, TArray<TString>*);
template void opt::Move<TArray<TString>*, TArray<TString>*>(TArray<TString>*, TArray<TString>*, TArray<TString>*);
template void TArray<TString>::Erase(TString*, TString*);
template void TArray<TString>::Add<TString const*>(TString const*, TString const*);
template void TArray<bool>::Erase(bool*, bool*);
template void TArray<TIDString>::Erase(TIDString*, TIDString*);
template void opt::Destroy<TIDString*>(TIDString*, TIDString*);
template void TArray<TString>::Reset();
// FUNCTION: SHH 0x10078c80 ?Add@?$TArray@UTString@@@@QAEXABU1@@Z
template void TArray<TString>::Add(TArray<TString> const&);
// FUNCTION: SHH 0x10079980 ??4?$TArray@UTString@@@@QAEAAU0@ABU0@@Z
template TArray<TString>& TArray<TString>::operator=(TArray<TString> const&);
