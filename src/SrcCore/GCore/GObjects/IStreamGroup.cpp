#include "IStreamGroup.h"
#include "InstanceManager.h"
#include "IStreamBucket.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include <limits.h>
#include "IPoint.h"
INSTANCE_IMPLEMENT(IStreamGroup, IEntity) // FUNCTION: SHH 0x102b7460 // FUNCTION: SHH 0x102b7470 // FUNCTION: SHH 0x102b7480 // FUNCTION: SHH 0x102b7490 // FUNCTION: SHH 0x102b74a0
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"

// Starts without an index or a bucket, and is not loaded with the level.
IStreamGroup::IStreamGroup() // FUNCTION: SHH 0x102b74e0
{
	m_index = -1;
	m_bLoadAtLevelLoad = false;
	m_pStreamBucket = static_cast<IStreamBucket*>(0);
}


// Nothing to release beyond the members.
IStreamGroup::~IStreamGroup() // FUNCTION: SHH 0x102b75e0
{
}

// Triggers and untriggers the objects listed for the end of loading. Called for every group that finishes
// loading, but only acts on its own.
void IStreamGroup::StreamGroupLoadCallback(int groupIndex, void* pData) // FUNCTION: SHH 0x102b7670
{
	IStreamGroup* pGroup = static_cast<IStreamGroup*>(pData);
	ASSERT(pGroup);

	if (pGroup && groupIndex == pGroup->m_index)
	{
		for (unsigned int i = 0; i < pGroup->m_dTriggerOnLoad.Length(); i++)
		{


			IObject* pTrigger = pGroup->m_dTriggerOnLoad.At(i);
			if (pTrigger)
				GlobalSendTrigger(pTrigger, false, pGroup, false, 0, false);
		}

		for (unsigned int i = 0; i < pGroup->m_dUnTriggerOnLoad.Length(); i++)
		{
			IObject* pTrigger = pGroup->m_dUnTriggerOnLoad.At(i);
			if (pTrigger)
				GlobalSendTrigger(pTrigger, true, pGroup, false, 0, false);
		}
	}
}

// Looks up the group's index by its name and asks to be told when a group has loaded. Fails if no group has
// this name.
bool IStreamGroup::Init() // FUNCTION: SHH 0x102b77a0
{
	if (!Parent::Init())
		return false;


	m_index = IStandard->base.pIF->pStreamMgr->GetStreamGroupIndexFromGroupName(m_instanceName);


	if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->RegisterStreamingCallback(StreamGroupLoadCallback, this);

	return m_index != -1;
}


// Starts loading the group's assets.
void IStreamGroup::Trigger() // FUNCTION: SHH 0x102b7830
{
	Parent::Trigger();

	IStandard->base.pIF->pStreamMgr->LoadStreamGroup(m_index);
}

// Returns whether to load the group together with the level: if its old load option is set, which causes a
// warning, or if the player starts at one of its spawn points.
bool IStreamGroup::ShouldLoadAtLevelLoad() const // FUNCTION: SHH 0x102b7860
{
	if (m_bLoadAtLevelLoad)
	{
		Warning(WARNING_LevelDesign, TString("%s is still using the 'Trigger at LevelLoad' property.  It should be linking to an IPointSpawnPlayer.", m_instanceName.ToCharPtr()));
		return true;
	}



	for (int i = 0; i < m_dSpawnPointList.Length(); i++)
	{
		IPointSpawnPlayer* pSpawnPoint = static_cast<IPointSpawnPlayer*>(m_dSpawnPointList[i].GetPtr());

		ASSERTMSG(pSpawnPoint, TString("Invalid IPointSpawnPlayer linked in %s.", m_instanceName.ToCharPtr()));

		if (pSpawnPoint && pSpawnPoint->ShouldSpawnPlayer())
			return true;
	}

	return false;
}

// Exposes the bucket, the spawn points that load the group with the level, and the objects to trigger or
// untrigger once it has loaded.
void IStreamGroup::Prop_Serialize() // FUNCTION: SHH 0x102b7a70
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Stream Bucket", m_pStreamBucket, 0);
	GetClassScriptDef()->Prop_AddBool("Trigger at LevelLoad", m_bLoadAtLevelLoad, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Spawn Point Causing Trigger at LevelLoad", m_dSpawnPointList, 32, 0)->SetHelpText("These are the spawn points that will cause this Stream Group to load at level load, even if 'Trigger at Level Load' is false.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger On Load Complete", m_dTriggerOnLoad, 256, 0)->SetHelpText("These objects will be triggered when loading is complete.");
	GetClassScriptDef()->Prop_AddInstPtrList("UnTrigger On Load Complete", m_dUnTriggerOnLoad, 256, 0)->SetHelpText("These objects will be un-triggered when loading is complete.");
	GetClassScriptDef()->Prop_AddInt("__indexGroup", m_index, 2, INT_MIN, INT_MAX);
}



// Draws the group's icon in the editor, with lines to its bucket and its spawn points.
void IStreamGroup::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102b7bb0
{
	dList.Add(new TInstRenderDataSprite("StreamGroup", 32.0f));
	dList.Add(new TInstRenderDataLink(this, m_pStreamBucket, TRGB(0.5f, 1.0f, 1.0f), true, 1.0f, false));
	for (int i = 0; i < m_dSpawnPointList.Length(); i++)
		dList.Add(new TInstRenderDataLink(this, m_dSpawnPointList[i], TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
	Parent::SlayEd_QueryDrawInfo(dList);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x102b8380 ??_EIStreamGroup@@UAEPAXI@Z
// FUNCTION: SHH 0x102b87e0 ??_G?$TScriptDefTemplate@UIStreamGroup@@@@UAEPAXI@Z
