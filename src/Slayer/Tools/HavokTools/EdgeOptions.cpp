#include "EdgeOptions.h"
#include "SurfaceMaterial.h"
#include "../../Standard/StdSimple.h"
#include "StdDynArray.hpp"
// Starts with an empty option list that is not for a scene; call Init() to fill it.
TEdgeOptions::TEdgeOptions() // FUNCTION: SHH 0x108af5c0
{
	m_bScene = false;
}


// Closes the "Nav Edge Flags" group once the property type changes from flags to something else. The check
// boxes are only added here, because they point into the flag array, which must have stopped growing.
void TEdgeOptions::CloseLastPropGroup(unsigned int nPropType, TArray<TString>& dFlagNames) // FUNCTION: SHH 0x108af630
{
	CRASH_TRACE();
	static unsigned int s_lastType = (unsigned int)-1;
	if (s_lastType == nPropType)
	{
		s_lastType = nPropType;
		return;
	}

	switch (s_lastType)
	{
	case PROPERTY_EDGE_NAVMESH_FLAGS1:
		for (int i = 0; i < m_NavEdgeFlags.Length(); i++)
		{
			Opt_AddBool(dFlagNames[i], m_NavEdgeFlags[i], 0);
		}
		Opt_AddGroupPop("Nav Edge Flags", 0);
		break;
	}

	s_lastType = nPropType;
}
// Opens the "Nav Edge Flags" group when the first flag property of a run is reached.
void TEdgeOptions::OpenNewPropGroup(unsigned int nPropType) // FUNCTION: SHH 0x108af770
{
	CRASH_TRACE();
	static unsigned int s_lastType = (unsigned int)-1;
	if (s_lastType != nPropType)
	{
		switch (nPropType)
		{
		case PROPERTY_EDGE_NAVMESH_FLAGS1:
			Opt_AddGroupPush("Nav Edge Flags", 0);
			break;
		}
	}

	s_lastType = nPropType;
}

// Rebuilds the option list for a navigation mesh edge: its cost, its association text and one check box per
// flag, all taken from the edge property definitions.
void TEdgeOptions::Init(bool bScene) // FUNCTION: SHH 0x108af820
{
	CRASH_TRACE();
	m_bScene = bScene;
	CleanUp();




	CRASH_TRACE();
	TArray<TString> dFlagNames;
	TSurfaceEdgePropertyManager* pMgr = TSurfaceEdgePropertyManager::GetToolInstance();



	CRASH_TRACE();
	for (int i = 0; i < pMgr->m_SurfaceMaterials.m_dGroups.Length(); i++)
	{

		CRASH_TRACE();
		TBasePropertyGroup* pGroup = pMgr->m_SurfaceMaterials.m_dGroups[i];
		switch (pGroup->GetType())
		{
		case EDGE_PROP_GROUP_NAVMESH:
			{

				CRASH_TRACE();
				Opt_AddGroupPush("Nav Edge Props", 0);
				dFlagNames.Clear();
				m_NavEdgeFlags.Clear();


				CRASH_TRACE();
				for (int j = 0; j < pGroup->m_properties.Length(); j++)
				{

					CRASH_TRACE();
					TBaseProperty* prop = pGroup->m_properties[j];
					unsigned int propType = prop->GetType();
					CloseLastPropGroup(propType, dFlagNames);
					OpenNewPropGroup(propType);


					CRASH_TRACE();
					switch (propType)
					{
					case PROPERTY_EDGE_NAVMESH_COST1:
						{

							CRASH_TRACE();
							TNavMeshEdgeCost1* pCost = (TNavMeshEdgeCost1*)prop;
							m_fCost = pCost->m_fVal;
							Opt_AddFloat(prop->m_name.ToString(), m_fCost, 0.000001f, 100000.0f, "%0.2f", 0);
						}
						break;
					case PROPERTY_EDGE_NAVMESH_ASSOC1:
						{
							CRASH_TRACE();
							TNavMeshEdgeAssoc1* pAssoc = (TNavMeshEdgeAssoc1*)prop;
							m_link1 = pAssoc->m_String;
							Opt_AddString(prop->m_name.ToString(), m_link1, 0);
						}
						break;
					case PROPERTY_EDGE_NAVMESH_FLAGS1:
						{
							CRASH_TRACE();
							dFlagNames.Add(prop->m_name.ToString());
							m_NavEdgeFlags.Add(false);
						}
						break;
					}
				}



				CRASH_TRACE();
				CloseLastPropGroup(-1, dFlagNames);
				OpenNewPropGroup(-1);
				Opt_AddGroupPop("Nav Edge Props", 0);
			}
			break;
		}
	}
}


// Appends the names of all navigation mesh edge flags, in the order in which the flags are numbered.
void TEdgeOptions::GetNavMeshEdgeFlagNames(TArray<TIDString>& dNames) // FUNCTION: SHH 0x108afe90
{
	CRASH_TRACE();
	TSurfaceEdgePropertyManager* pPropMgr = TSurfaceEdgePropertyManager::GetToolInstance();
	for (int i = 0; i < pPropMgr->m_SurfaceMaterials.m_dGroups.Length(); i++)
	{
		TBasePropertyGroup* pGroup = pPropMgr->m_SurfaceMaterials.m_dGroups[i];
		switch (pGroup->GetType())
		{
		case EDGE_PROP_GROUP_NAVMESH:
			for (int j = 0; j < pGroup->m_properties.Length(); j++)
			{
				TBaseProperty* pProp = pGroup->m_properties[j];
				if (pProp->GetType() == PROPERTY_EDGE_NAVMESH_FLAGS1)
				{
					dNames.Add(pProp->m_name);
				}
			}
			break;
		}
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x108b0230 ??_GTEdgeOptions@@UAEPAXI@Z
