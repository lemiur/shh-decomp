#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "ILightControl.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "IDynamicLight.h"
#include "GO.h"
#include "../../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
// include: c:\slayer\PC
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "StdMathInclude.h"

INSTANCE_IMPLEMENT(ILightControl, IEntity) // FUNCTION: SHH 0x1029ef20 // FUNCTION: SHH 0x1029ef30 // FUNCTION: SHH 0x1029ef40 // FUNCTION: SHH 0x1029ef50 // FUNCTION: SHH 0x1029ef60





#include "TInstRenderData.h"

// GLOBAL: SHH 0x118e3dc4
const char* g_LightControlString[2] = { "Light Control", "Light Projector Exclusion" };









TResource<TRndWorld> GetRndWorld() // FUNCTION: SHH 0x1029efa0
{
	if (TGO::RunningEditor())
		return TRndWorld::GetWorld();

	return TRndWorld::GetWorld(); // NOTE: both PC branches use the renderer's world.
}

















ILightControl::ILightControl() // FUNCTION: SHH 0x1029efd0
	: m_LightControlMode(0)
{
}




ILightControl::~ILightControl() // FUNCTION: SHH 0x1029f050
{
}





const char* ILightControl::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1029f0c0
{
	return "lightcolormod";
}





void ILightControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x1029f0d0
{
	IEntity::SlayEd_QueryDrawInfo(renderList);
	for (int i = 0; i < m_dLights.Length(); ++i)
	{
		renderList.Add(new TInstRenderDataLink(this, m_dLights[i].m_LightInstance, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
}





void ILightControl::Prop_Serialize() // STUB: SHH 0x1029f270 // 0x10 fewer frame bytes than retail (0x1c4 vs 0x1d4).
{
	IObject::Prop_Serialize();

	TProperty* pProperty = 0; // R36: unused local recorded in Slayer_d.pdb at line 100

	if (GetScriptDef()->Prop_AddFltrGrpBegin_("Light Control Type", m_LightControlMode, 0, __FILE__, __LINE__))
	{
		GetScriptDef()->Prop_AddFltrGrp_Label(g_LightControlString[0]);

		GetScriptDef()->Prop_AddGrpList_("Lights to control", m_dLights, 256, 0, __FILE__, __LINE__);

		GetScriptDef()->Prop_AddFltrGrp_Label(g_LightControlString[1]);

		GetScriptDef()->Prop_AddGrpList_("Lights to exclude", m_dLightsToExclude, 256, 0, __FILE__, __LINE__);

		GetScriptDef()->Prop_AddFltrGrp_End();
	}
}





bool ILightControl::Init() // FUNCTION: SHH 0x1029f410
{
	if (!IEntity::Init())
		return false;

	return true;
}





void ILightControl::InitInLevel() // FUNCTION: SHH 0x1029f430
{
	IEntity::InitInLevel();
	LinkSectors();
}






void ILightControl::LinkSectors() // FUNCTION: SHH 0x1029f450
{
	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		LinkSectors(Light, this);
	}
}



void ILightControl::LinkSectors(TControlledLight& light, IObject* pCaller) // FUNCTION: SHH 0x1029f4b0
{
	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;
	TRndWorld& world = *World;
	const TArray<TString>& dSectorNames = world.GetSectorFileNames();
	TIDString SectorString;
	enum { SECTOR_NAME_LENGTH = 256 };
	char SectorName[SECTOR_NAME_LENGTH];

	if (light.m_LightInstance)
	{
		return;
	}
	else
	{
		char* pColon = StrChr(*light.m_LightName, ':');
		if (!pColon)
		{
			Warning(WARNING_LevelDesign, TString("ILightControl %s is trying to use a light that is named incorrectly. Light name: \"%s\".", *pCaller->m_instanceName.ToString(), *light.m_LightName));
			return;
		}
		int SectorNameLength = pColon - *light.m_LightName;


		ASSERT(SectorNameLength < SECTOR_NAME_LENGTH);
		StrNCpy(SectorName, *light.m_LightName, SectorNameLength);
		SectorName[SectorNameLength] = '\0';
		SectorString = TIDString(SectorName);

		for (unsigned int i = 0; i < world.GetNumOfSectors(); i++)
		{
			if (SectorString == TIDString(*dSectorNames[i]))
			{
				light.m_LightNameId = TIDString(pColon + 1);
				light.m_SectorIndex = i;
				break;
			}
		}

		if (light.m_SectorIndex == -1)
		{
			for (unsigned int i = 0; i < world.GetNumOfSectors(); i++)
			{
				if (StrIStr(*dSectorNames[i], SectorName) == *dSectorNames[i])
				{
					light.m_LightNameId = TIDString(pColon + 1);
					light.m_SectorIndex = i;
					break;
				}
			}
		}
	}
}






void ILightControl::LinkResources() // FUNCTION: SHH 0x1029fa50
{
	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		LinkResources(Light, this, true);
	}
}


void ILightControl::LinkResources(TControlledLight& light, IObject* pCaller, bool bActivate) // FUNCTION: SHH 0x1029fab0
{
	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;
	TRndWorld& world = *World;

	if (light.m_LightInstance)
	{
		light.m_pRndLight = light.m_LightInstance->GetLight();
	}
	else
	{
		light.m_pRndLight = 0;
		if (light.m_SectorIndex == -1)
			return;
		TResource<TRndSector> Sector = world.GetSector(light.m_SectorIndex, false);
		if (!Sector.IsPtrValid())
			return;
		light.m_pRndLight = GetLight(light.m_LightNameId, Sector.GetPtr());
	}

	if (light.m_pRndLight && !light.m_bLightInitialized)
	{
		const TRndColor& Color = light.m_pRndLight->GetColor();
		light.m_SrcColor.Set(Color.r, Color.g, Color.b);
		light.m_bLightInitialized = true;
		if (bActivate)
			light.m_pRndLight->SetActive(Color.r != 0.0f || Color.g != 0.0f || Color.b != 0.0f);
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("ILightControl %s could not find light \"%s\".", *pCaller->m_instanceName.ToString(), *light.m_LightName));
	}
}













void ILightControl::ProcessLightExclusion() // FUNCTION: SHH 0x1029fdd0
{
	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &(*World);

	for (int i = 0, Count = m_dLightsToExclude.Length(); i < Count; ++i)
	{
		TControlledLightExclusion& Light = m_dLightsToExclude[i];

		if (!Light.m_ExcludeAllButThese)
		{
			if (Light.m_dObjectsToExclude.IsEmpty())
				continue;

			for (int k = 0, kCount = Light.m_dLightNames.Length(); k < kCount; ++k)
			{
				TRndLight* pRndLight = GetLight(Light.m_dLightNames[k]);
				if (!pRndLight)
				{
					Warning(WARNING_LevelDesign, TString("ILightControl %s could not find light %s.", *m_instanceName.ToString(), *Light.m_dLightNames[k]));
					continue;
				}

				for (int j = 0, jCount = Light.m_dObjectsToExclude.Length(); j < jCount; ++j)
					Light.m_dObjectsToExclude[j]->AddLightExclusion(pRndLight);

				for (int j = 0, jCount = Light.m_dModelNames.Length(); j < jCount; ++j)
				{
					TRndMeshStatic* pRndMeshStatic = GetMesh(Light.m_dModelNames[j]);
					if (!pRndMeshStatic)
					{
						Warning(WARNING_LevelDesign, TString("ILightControl %s could not find mesh %s.", *m_instanceName.ToString(), *Light.m_dModelNames[j]));
						continue;
					}
				}
			}
		}
		else
		{
			if (!Light.m_dObjectsToExclude.IsEmpty())
			{
				for (int j = 0, jCount = Light.m_dObjectsToExclude.Length(); j < jCount; ++j)
				{
					TArray<TRndLight*> dLights;

					for (int s = 0, sCount = pWorld->GetNumOfSectors(); s < sCount; ++s)
					{
						// R36: original passes outer index i instead of s
						TResource<TRndSector> Sector = pWorld->GetSector(i, false);
						if (!Sector.IsPtrValid())
							continue;

						TRndSector* pSector = Sector.GetPtr();

						for (int l = 0, lCount = pSector->GetNumProjectors(); l < lCount; ++l)
						{
							TRndProjectorLight* pLight = pSector->GetProjectorLight(l);
							dLights.Add(pLight);
						}
					}

					// R36: original increments l instead of decrementing in reverse loop
					for (int l = dLights.Length() - 1; l >= 0; ++l)
					{
						for (int k = 0, kCount = Light.m_dLightNames.Length(); k < kCount; ++k)
						{
							TRndLight* pRndLight = GetLight(Light.m_dLightNames[k]);
							if (!pRndLight)
							{
								Warning(WARNING_LevelDesign, TString("ILightControl %s could not find light %s.", *m_instanceName.ToString(), *Light.m_dLightNames[k]));
								continue;
							}

							if (pRndLight == dLights[l])
								dLights.Remove(l);
						}
					}

					for (int l = 0, lCount = dLights.Length(); l < lCount; ++l)
						Light.m_dObjectsToExclude[l]->AddLightExclusion(dLights[l]);
				}
			}
		}
	}
}







TRndMeshStatic* ILightControl::GetMesh(const TString& MeshName) // FUNCTION: SHH 0x102a06c0
{
	char* pName = StrChr(*MeshName, ':');
	TResource<TRndWorld> World = GetRndWorld();
	if (pName && World.IsPtrValid())
	{
		pName++;
		TRndWorld& rWorld = *World;
		for (int i = 0, sectorCount = rWorld.GetNumOfSectors(); i < sectorCount; i++)
		{
			TResource<TRndSector> Sector = rWorld.GetSector(i, false);
			if (!Sector.IsPtrValid())
				continue;
			TRndSector* pSector = Sector.GetPtr();
			for (int j = 0, modelCount = pSector->GetModelCount(); j < modelCount; j++)
			{
				TResource<TRndModel>& Model = pSector->GetModel(j);
				if (!Model.IsPtrValid())
					continue;
				TRndModel& rModel = *Model;
				unsigned short MeshIndex;
				if (!rModel.GetMesh(TIDString(pName), MeshIndex))
					continue;
				return rModel.GetMesh(MeshIndex);
			}
		}
	}
	return 0;
}












TRndLight* ILightControl::GetLight(const TIDString& LightName, TRndSector* pSector) // FUNCTION: SHH 0x102a0930
{
	TRndLight* pRndLight = 0;

	for (int j = 0, CountJ = pSector->GetNumProjectors(); j < CountJ; ++j)
	{
		TRndProjectorLight* pLight = pSector->GetProjectorLight(j);

		if (LightName == pLight->Name())
		{
			pRndLight = pLight;
			break;
		}
	}

	if (!pRndLight)
	{
		for (int j = 0, CountJ = pSector->GetNumPixelLights(); j < CountJ; ++j)
		{
			TRndPixelLight* pLight = pSector->GetPixelLight(j);

			if (LightName == pLight->Name())
			{
				pRndLight = pLight;
				break;
			}
		}
	}

	return pRndLight;
}







TRndLight* ILightControl::GetLight(const TString& LightName) // FUNCTION: SHH 0x102a0a00
{
	TRndLight* pResult = 0;
	char* pColon = StrChr(*LightName, ':');
	TIDString LightNameId;
	if (pColon)
		LightNameId = TIDString(pColon + 1);
	else
		LightNameId = TIDString(LightName);

	TResource<TRndWorld> World = GetRndWorld();
	if (World.IsPtrValid())
	{
		TRndWorld& rWorld = *World;
		for (int i = 0, sectorCount = rWorld.GetNumOfSectors(); i < sectorCount; i++)
		{
			TResource<TRndSector> Sector = rWorld.GetSector(i, false);
			if (!Sector.IsPtrValid())
				continue;
			TRndSector* pSector = Sector.GetPtr();

			for (int j = 0, CountJ = pSector->GetNumProjectors(); j < CountJ; ++j)
			{
				TRndProjectorLight* pLight = pSector->GetProjectorLight(j);
				if (LightNameId == pLight->Name())
				{
					pResult = pLight;
					break;
				}
			}

			if (!pResult)
			{
				for (int j = 0, CountJ = pSector->GetNumPixelLights(); j < CountJ; ++j)
				{
					TRndPixelLight* pLight = pSector->GetPixelLight(j);
					if (LightNameId == pLight->Name())
					{
						pResult = pLight;
						break;
					}
				}
			}

			if (pResult)
				break;
		}
	}
	return pResult;
}
















void ILightControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102a0df0
{
	IObject::Tick(params);

	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;
	TRndWorld& rWorld = *World;

	bool bAnyChanging = false;
	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		if (!Light.m_IsChanging)
			continue;

		if (Light.m_SectorIndex != -1)
		{
			TResource<TRndSector> Sector = rWorld.GetSector(Light.m_SectorIndex, false);
			if (!Sector.IsPtrValid())
			{
				Light.m_IsChanging = false;
				continue;
			}
		}

		bAnyChanging = true;
		float Scale = 0.0f;

		if (!Light.m_IsReversed)
		{
			float Time = Light.m_Timer + params.elapsed;
			if (Time >= Light.m_LerpTime)
				Light.m_IsChanging = false;
			Light.m_Timer = MathRange(Time, 0.0f, Light.m_LerpTime);
			if (0.0f != Light.m_LerpTime)
				Scale = Light.m_Timer / Light.m_LerpTime;
			else
				Scale = 1.0f;
			Light.m_LerpColor = Light.m_SrcColor + ((Light.m_DestColor * Light.m_DestIntensity) - Light.m_SrcColor) * Scale;
		}
		else
		{
			float Time = Light.m_Timer + params.elapsed;
			if (Time >= Light.m_LerpTimeReverse)
				Light.m_IsChanging = false;
			Light.m_Timer = MathRange(Time, 0.0f, Light.m_LerpTimeReverse);
			if (0.0f != Light.m_LerpTimeReverse)
				Scale = Light.m_Timer / Light.m_LerpTimeReverse;
			else
				Scale = 1.0f;
			Light.m_LerpColor = (Light.m_DestColor * Light.m_DestIntensity) + (Light.m_SrcColor - (Light.m_DestColor * Light.m_DestIntensity)) * Scale;
		}

		Light.m_pRndLight->SetColor(Light.m_LerpColor);

		if (!Light.m_IsChanging && 0.0f == Light.m_LerpColor.r && 0.0f == Light.m_LerpColor.g && 0.0f == Light.m_LerpColor.b)
			Light.m_pRndLight->SetActive(false);
	}

	if (!bAnyChanging)
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}





















void ILightControl::Trigger() // FUNCTION: SHH 0x102a1450
{
	IObject::Trigger();
	LinkResources();
	ProcessLightExclusion();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		if (!Light.m_pRndLight)
		{
			Light.m_IsChanging = false;
			continue;
		}
		Light.m_Timer = 0.0f;
		Light.m_IsChanging = true;
		Light.m_IsReversed = false;
		const TRndColor& Color = Light.m_pRndLight->GetColor();
		Light.m_LerpColor.Set(Color.r, Color.g, Color.b);
		if (!Light.m_pRndLight->IsActive())
			Light.m_pRndLight->SetActive(true);
		if (Light.m_LightInstance)
			Light.m_LightInstance->Trigger();
	}
}

void ILightControl::UnTrigger() // FUNCTION: SHH 0x102a15c0
{
	IObject::UnTrigger();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		if (!Light.m_pRndLight)
		{
			Light.m_IsChanging = false;
			continue;
		}
		Light.m_Timer = 0.0f;
		Light.m_IsChanging = true;
		Light.m_IsReversed = true;
		if (!Light.m_pRndLight->IsActive())
			Light.m_pRndLight->SetActive(true);
		const TRndColor& Color = Light.m_pRndLight->GetColor();
		Light.m_LerpColor.Set(Color.r, Color.g, Color.b);
	}
}





































ILightControl::TControlledLight::TControlledLight() // FUNCTION: SHH 0x102a16e0
	: m_pRndLight(0), m_DestIntensity(1.0f), m_LerpTime(0.0f),
	  m_LerpTimeReverse(0.0f), m_Timer(0.0f), m_SectorIndex(-1), m_IsChanging(false), m_bLightInitialized(false)
{
}



void ILightControl::TControlledLight::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102a1860
{
	TProperty* pProp = 0; // The original assigns the returned properties to this local without reading it.

	pProp = pScriptDef->Prop_AddComp("Light", m_LightName, 0, esctLight);
	pScriptDef->Prop_AddInstPtr("Instanced Light", m_LightInstance, 0)->nSlayEdPropType = 2;
	pProp = pScriptDef->Prop_AddClr("Destination Color", m_DestColor, 0);
	pProp = pScriptDef->Prop_AddFlt("Destination Intensity", m_DestIntensity, 0, -1e38f, 1e38f);
	pProp = pScriptDef->Prop_AddFlt("Forward Time", m_LerpTime, 0, -1e38f, 1e38f);
	pProp = pScriptDef->Prop_AddFlt("Reverse Time", m_LerpTimeReverse, 0, -1e38f, 1e38f);
}














ILightControl::TControlledLightExclusion::TControlledLightExclusion() // FUNCTION: SHH 0x102a1970
	: m_ExcludeAllButThese(false)
{
}




void ILightControl::TControlledLightExclusion::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102a19e0
{
	TProperty* pProperty = 0;
	pProperty = pScriptDef->Prop_AddBool("Exclude all but these", m_ExcludeAllButThese, 0);
	pProperty->SetHelpText("When TRUE all lights are excluded except the lights listed.");
	pProperty = pScriptDef->Prop_AddCompList("Light", m_dLightNames, 256, 0, esctLight);
	pProperty->SetHelpText("Lights to be excluded.");
	pProperty = pScriptDef->Prop_AddInstPtrList("Object to exclude", m_dObjectsToExclude, 256, 0);
	pProperty->SetHelpText("SlayEd object to add to the lights exclusion list.");
}











INSTANCE_IMPLEMENT(ISectorControl, IEntity) // FUNCTION: SHH 0x102a1a80 // FUNCTION: SHH 0x102a1a90 // FUNCTION: SHH 0x102a1aa0 // FUNCTION: SHH 0x102a1ab0 // FUNCTION: SHH 0x102a1ac0
ISectorControl::ISectorControl() // FUNCTION: SHH 0x102a1b00
{
}
void ISectorControl::Prop_Serialize() // FUNCTION: SHH 0x102a1b60
{
	IObject::Prop_Serialize();
	GetScriptDef()->Prop_AddGrpList_("Sectors", m_sectors, 16, 0, __FILE__, __LINE__);
}


bool ISectorControl::Init() // FUNCTION: SHH 0x102a1bd0
{
	if (!IObject::Init())
		return false;

	for (int i = 0; i < m_sectors.Length(); ++i)
	{
		TString& name = m_sectors[i].m_sectorName;
		if (name.Contains(':'))
		{
			TArray<TString> tokens;
			name.GetDelimited(tokens, ':', false);
			if (!tokens.IsEmpty())
				name = tokens[0];
		}
	}
	return true;
}



TRndSector* ISectorControl::GetSector(const char* name) // FUNCTION: SHH 0x102a1d00
{
	TString lowerName(name);
	lowerName.ToLower();
	TResource<TRndWorld> world = TRndWorld::GetWorld();
	if (world.IsPtrValid())
	{
		TRndWorld* w = world.GetPtr();
		for (unsigned int i = 0; i < w->GetNumOfSectors(); ++i)
		{
			if (EqualsI(*w->GetSectorFileName(i), name) || TIDString(lowerName) == w->GetSectorName(i))
			{
				ASSERT(w->GetSector(i).IsPtrValid());
				return w->GetSector(i).GetPtr();
			}
		}
	}
	return 0;
}


void ISectorControl::Trigger() // FUNCTION: SHH 0x102a2030
{
	IObject::Trigger();

	for (int i = 0; i < m_sectors.Length(); ++i)
	{
		TSector& aSector = m_sectors[i];
		TRndSector* pRndSector = GetSector(*aSector.m_sectorName);
		if (pRndSector)
			pRndSector->AdjustAmbientLight(aSector.m_ambientTint, TRGB(0.0f, 0.0f, 0.0f));
	}
}
void ISectorControl::UnTrigger() // FUNCTION: SHH 0x102a20e0
{
	IObject::UnTrigger();

	for (int i = 0; i < m_sectors.Length(); ++i)
	{
		TSector& aSector = m_sectors[i];
		TRndSector* pRndSector = GetSector(*aSector.m_sectorName);
		if (pRndSector)
			pRndSector->AdjustAmbientLight(TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f));
	}
}
void ISectorControl::TSector::Prop_Serialize(TScriptDef* scriptDef) // FUNCTION: SHH 0x102a21c0
{
	scriptDef->Prop_AddComp("Name", m_sectorName, 0, esctSector);
	scriptDef->Prop_AddClr("Ambient Tint", m_ambientTint, 0);
}



// FUNCTION: SHH 0x102a2ff0
// FUNCTION: SHH 0x102a32b0
// FUNCTION: SHH 0x102a5260
// FUNCTION: SHH 0x102a52f0
// FUNCTION: SHH 0x102a8880
// FUNCTION: SHH 0x102a8a70
// FUNCTION: SHH 0x102a8b20

// FUNCTION: SHH 0x102a3b40 ??0?$TArray@PAUTRndLight@@@@QAE@XZ
// FUNCTION: SHH 0x102a3bc0 ??1?$TArray@PAUTRndLight@@@@UAE@XZ
// FUNCTION: SHH 0x102a3cb0 ?OnHeapSwitch@?$TArray@PAUTRndLight@@@@UAEXXZ
// FUNCTION: SHH 0x102a3cf0 ?OnHeapReset@?$TArray@PAUTRndLight@@@@UAEXXZ
// FUNCTION: SHH 0x102a3db0 ?Add@?$TArray@PAUTRndLight@@@@QAEHABQAUTRndLight@@@Z
// FUNCTION: SHH 0x102a3f10 ?Remove@?$TArray@PAUTRndLight@@@@QAE_NH@Z
// FUNCTION: SHH 0x102a4100 ??_E?$TArray@PAUTRndLight@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a4520 ?At@?$TArray@PAUTRndLight@@@@QAEAAPAUTRndLight@@H@Z
// FUNCTION: SHH 0x102a4610 ?Erase@?$TArray@PAUTRndLight@@@@QAEXPAPAUTRndLight@@0@Z
// FUNCTION: SHH 0x102a46f0 ?Expand@?$TArray@PAUTRndLight@@@@AAEXH@Z
// FUNCTION: SHH 0x102a4790 ?MoveToNewBuffer@?$TArray@PAUTRndLight@@@@AAEXXZ
// FUNCTION: SHH 0x102a8530 ?SetAllocLength@?$TArray@PAUTRndLight@@@@QAEXH@Z
// FUNCTION: SHH 0x102a86e0 ?Allocate@?$TArray@PAUTRndLight@@@@CAPAPAUTRndLight@@H@Z

template TArray<TRndLight*>::TArray();
template TArray<TRndLight*>::~TArray();
template void TArray<TRndLight*>::OnHeapSwitch();
template void TArray<TRndLight*>::OnHeapReset();
template int TArray<TRndLight*>::Add(TRndLight* const&);
template bool TArray<TRndLight*>::Remove(int);
template TRndLight*& TArray<TRndLight*>::At(int);
template void TArray<TRndLight*>::Erase(TRndLight**, TRndLight**);
template void TArray<TRndLight*>::Expand(int);
template void TArray<TRndLight*>::MoveToNewBuffer();
template void TArray<TRndLight*>::SetAllocLength(int);
template TRndLight** TArray<TRndLight*>::Allocate(int);
// FUNCTION: SHH 0x102a3340 ??1?$IInstancePtr@UIDynamicLight@@@@QAE@XZ
template IInstancePtr<IDynamicLight>::~IInstancePtr();

// FUNCTION: SHH 0x102a3350 ??0?$TArray@UTControlledLight@ILightControl@@@@QAE@XZ
template TArray<ILightControl::TControlledLight>::TArray();
// FUNCTION: SHH 0x102a33d0 ??1?$TArray@UTControlledLight@ILightControl@@@@UAE@XZ
template TArray<ILightControl::TControlledLight>::~TArray();
// FUNCTION: SHH 0x102a34d0 ?OnHeapSwitch@?$TArray@UTControlledLight@ILightControl@@@@UAEXXZ
template void TArray<ILightControl::TControlledLight>::OnHeapSwitch();
// FUNCTION: SHH 0x102a3510 ?OnHeapReset@?$TArray@UTControlledLight@ILightControl@@@@UAEXXZ
template void TArray<ILightControl::TControlledLight>::OnHeapReset();
// FUNCTION: SHH 0x102a35e0 ??0?$TArray@UTControlledLightExclusion@ILightControl@@@@QAE@XZ
template TArray<ILightControl::TControlledLightExclusion>::TArray();
// FUNCTION: SHH 0x102a3660 ??1?$TArray@UTControlledLightExclusion@ILightControl@@@@UAE@XZ
template TArray<ILightControl::TControlledLightExclusion>::~TArray();
// FUNCTION: SHH 0x102a3780 ?OnHeapSwitch@?$TArray@UTControlledLightExclusion@ILightControl@@@@UAEXXZ
template void TArray<ILightControl::TControlledLightExclusion>::OnHeapSwitch();
// FUNCTION: SHH 0x102a37c0 ?OnHeapReset@?$TArray@UTControlledLightExclusion@ILightControl@@@@UAEXXZ
template void TArray<ILightControl::TControlledLightExclusion>::OnHeapReset();
// FUNCTION: SHH 0x102a38b0 ??0?$TArray@UTSector@ISectorControl@@@@QAE@XZ
template TArray<ISectorControl::TSector>::TArray();
// FUNCTION: SHH 0x102a3930 ??1?$TArray@UTSector@ISectorControl@@@@UAE@XZ
template TArray<ISectorControl::TSector>::~TArray();
// FUNCTION: SHH 0x102a3a30 ?OnHeapSwitch@?$TArray@UTSector@ISectorControl@@@@UAEXXZ
template void TArray<ISectorControl::TSector>::OnHeapSwitch();
// FUNCTION: SHH 0x102a3a70 ?OnHeapReset@?$TArray@UTSector@ISectorControl@@@@UAEXXZ
template void TArray<ISectorControl::TSector>::OnHeapReset();
// FUNCTION: SHH 0x102a4040 ??_G?$TArray@UTControlledLight@ILightControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a4080 ??_G?$TArray@UTControlledLightExclusion@ILightControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a40c0 ??_E?$TArray@UTSector@ISectorControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a4140 ?At@?$TArray@UTControlledLight@ILightControl@@@@QAEAAUTControlledLight@ILightControl@@H@Z
template ILightControl::TControlledLight& TArray<ILightControl::TControlledLight>::At(int);
// FUNCTION: SHH 0x102a4230 ??$Destroy@PAUTControlledLight@ILightControl@@@opt@@YAXPAUTControlledLight@ILightControl@@0@Z
template void opt::Destroy<ILightControl::TControlledLight*>(ILightControl::TControlledLight*, ILightControl::TControlledLight*);
// FUNCTION: SHH 0x102a42e0 ?At@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEAAUTControlledLightExclusion@ILightControl@@H@Z
template ILightControl::TControlledLightExclusion& TArray<ILightControl::TControlledLightExclusion>::At(int);
// FUNCTION: SHH 0x102a43d0 ?At@?$TArray@UTSector@ISectorControl@@@@QAEAAUTSector@ISectorControl@@H@Z
template ISectorControl::TSector& TArray<ISectorControl::TSector>::At(int);
// FUNCTION: SHH 0x102a44c0 ??$Destroy@PAUTSector@ISectorControl@@@opt@@YAXPAUTSector@ISectorControl@@0@Z
template void opt::Destroy<ISectorControl::TSector*>(ISectorControl::TSector*, ISectorControl::TSector*);
// FUNCTION: SHH 0x102a5240 ??1?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAE@XZ
template TProperty_GroupList<ILightControl::TControlledLight>::~TProperty_GroupList();
// FUNCTION: SHH 0x102a52d0 ??1?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAE@XZ
template TProperty_GroupList<ILightControl::TControlledLightExclusion>::~TProperty_GroupList();
// FUNCTION: SHH 0x102a5370 ??1?$TProperty_GroupList@UTSector@ISectorControl@@@@UAE@XZ
template TProperty_GroupList<ISectorControl::TSector>::~TProperty_GroupList();
// FUNCTION: SHH 0x102a53b0 ?GetTypeInfo@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLight>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102a53e0 ?IsTypeOf@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ILightControl::TControlledLight>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102a5460 ?GetParentTypeInfo@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLight>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102a5490 ?GetTypeName@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAEPBDXZ
template char const* TProperty_GroupList<ILightControl::TControlledLight>::GetTypeName();
// FUNCTION: SHH 0x102a54b0 ?NewProperty@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ILightControl::TControlledLight>::NewProperty()const ;
// FUNCTION: SHH 0x102a5590 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ILightControl::TControlledLight>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102a55c0 ?GetValue@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBEPAUTControlledLight@ILightControl@@QAXF@Z
template ILightControl::TControlledLight* TProperty_GroupList<ILightControl::TControlledLight>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102a5660 ?SetValue@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAEXPAXABQAUTControlledLight@ILightControl@@F@Z
template void TProperty_GroupList<ILightControl::TControlledLight>::SetValue(void*, ILightControl::TControlledLight* const&, short);
// FUNCTION: SHH 0x102a5760 ?SerializeList@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ILightControl::TControlledLight>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102a58b0 ?SerializeItem@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ILightControl::TControlledLight>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a5910 ?ConstrainItem@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@MAEXPAXF@Z
template void TProperty_GroupList<ILightControl::TControlledLight>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102a5950 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::NewProperty()const ;
// FUNCTION: SHH 0x102a5a00 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102a5ad0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102a5b10 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102a5b50 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102a5bb0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a5c30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::Constrain(void*, short);
// FUNCTION: SHH 0x102a5ce0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTControlledLight@ILightControl@@@@QAX@Z
template TArray<ILightControl::TControlledLight>& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102a5d40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTControlledLight@ILightControl@@QAXF@Z
template ILightControl::TControlledLight& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102a5e00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102a5e80 ?GetTypeInfo@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102a5eb0 ?IsTypeOf@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ILightControl::TControlledLightExclusion>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102a5f30 ?GetParentTypeInfo@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102a5f60 ?GetTypeName@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAEPBDXZ
template char const* TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetTypeName();
// FUNCTION: SHH 0x102a5f80 ?NewProperty@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ILightControl::TControlledLightExclusion>::NewProperty()const ;
// FUNCTION: SHH 0x102a6060 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102a6090 ?GetValue@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBEPAUTControlledLightExclusion@ILightControl@@QAXF@Z
template ILightControl::TControlledLightExclusion* TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102a6130 ?SetValue@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAEXPAXABQAUTControlledLightExclusion@ILightControl@@F@Z
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::SetValue(void*, ILightControl::TControlledLightExclusion* const&, short);
// FUNCTION: SHH 0x102a6270 ?SerializeList@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102a63f0 ?SerializeItem@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a6450 ?ConstrainItem@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@MAEXPAXF@Z
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102a6490 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::NewProperty()const ;
// FUNCTION: SHH 0x102a6540 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102a6640 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102a6680 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102a66c0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102a6720 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a67a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::Constrain(void*, short);
// FUNCTION: SHH 0x102a6850 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTControlledLightExclusion@ILightControl@@@@QAX@Z
template TArray<ILightControl::TControlledLightExclusion>& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102a68b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTControlledLightExclusion@ILightControl@@QAXF@Z
template ILightControl::TControlledLightExclusion& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102a6970 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102a69f0 ?GetTypeInfo@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ISectorControl::TSector>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102a6a20 ?IsTypeOf@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ISectorControl::TSector>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102a6aa0 ?GetParentTypeInfo@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ISectorControl::TSector>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102a6ad0 ?GetTypeName@?$TProperty_GroupList@UTSector@ISectorControl@@@@UAEPBDXZ
template char const* TProperty_GroupList<ISectorControl::TSector>::GetTypeName();
// FUNCTION: SHH 0x102a6af0 ?NewProperty@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ISectorControl::TSector>::NewProperty()const ;
// FUNCTION: SHH 0x102a6bd0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ISectorControl::TSector>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102a6c00 ?GetValue@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBEPAUTSector@ISectorControl@@QAXF@Z
template ISectorControl::TSector* TProperty_GroupList<ISectorControl::TSector>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102a6ca0 ?SetValue@?$TProperty_GroupList@UTSector@ISectorControl@@@@UAEXPAXABQAUTSector@ISectorControl@@F@Z
template void TProperty_GroupList<ISectorControl::TSector>::SetValue(void*, ISectorControl::TSector* const&, short);
// FUNCTION: SHH 0x102a6df0 ?SerializeList@?$TProperty_GroupList@UTSector@ISectorControl@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ISectorControl::TSector>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102a6f60 ?SerializeItem@?$TProperty_GroupList@UTSector@ISectorControl@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ISectorControl::TSector>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a6fc0 ?ConstrainItem@?$TProperty_GroupList@UTSector@ISectorControl@@@@MAEXPAXF@Z
template void TProperty_GroupList<ISectorControl::TSector>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102a7000 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::NewProperty()const ;
// FUNCTION: SHH 0x102a70b0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102a71b0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102a71f0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102a7230 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102a7290 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a7310 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::Constrain(void*, short);
// FUNCTION: SHH 0x102a73c0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTSector@ISectorControl@@@@QAX@Z
template TArray<ISectorControl::TSector>& TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102a7420 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTSector@ISectorControl@@QAXF@Z
template ISectorControl::TSector& TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102a74e0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102a7560 ??_E?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a76f0 ??_E?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a77a0 ??_E?$TProperty_GroupList@UTSector@ISectorControl@@@@UAEPAXI@Z// FUNCTION: SHH 0x102a78a0 ?SetLength@?$TArray@UTControlledLight@ILightControl@@@@QAEXHABUTControlledLight@ILightControl@@@Z
template void TArray<ILightControl::TControlledLight>::SetLength(int, ILightControl::TControlledLight const&);
// FUNCTION: SHH 0x102a79e0 ?Add@?$TArray@UTControlledLight@ILightControl@@@@QAEHABUTControlledLight@ILightControl@@@Z
template int TArray<ILightControl::TControlledLight>::Add(ILightControl::TControlledLight const&);
// FUNCTION: SHH 0x102a7c20 ?Remove@?$TArray@UTControlledLight@ILightControl@@@@QAE_NH@Z
template bool TArray<ILightControl::TControlledLight>::Remove(int);
// FUNCTION: SHH 0x102a7c90 ?SetLength@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEXHABUTControlledLightExclusion@ILightControl@@@Z
template void TArray<ILightControl::TControlledLightExclusion>::SetLength(int, ILightControl::TControlledLightExclusion const&);
// FUNCTION: SHH 0x102a7dd0 ?Add@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEHABUTControlledLightExclusion@ILightControl@@@Z
template int TArray<ILightControl::TControlledLightExclusion>::Add(ILightControl::TControlledLightExclusion const&);
// FUNCTION: SHH 0x102a8030 ?Remove@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAE_NH@Z
template bool TArray<ILightControl::TControlledLightExclusion>::Remove(int);
// FUNCTION: SHH 0x102a80a0 ?SetLength@?$TArray@UTSector@ISectorControl@@@@QAEXHABUTSector@ISectorControl@@@Z
template void TArray<ISectorControl::TSector>::SetLength(int, ISectorControl::TSector const&);
// FUNCTION: SHH 0x102a8230 ?Add@?$TArray@UTSector@ISectorControl@@@@QAEHABUTSector@ISectorControl@@@Z
template int TArray<ISectorControl::TSector>::Add(ISectorControl::TSector const&);
// FUNCTION: SHH 0x102a84c0 ?Remove@?$TArray@UTSector@ISectorControl@@@@QAE_NH@Z
template bool TArray<ISectorControl::TSector>::Remove(int);
// FUNCTION: SHH 0x102a8730 ??$rtti_cast@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@@@YAPAU?$TProperty_GroupList@UTControlledLight@ILightControl@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ILightControl::TControlledLight>* rtti_cast<TProperty_GroupList<ILightControl::TControlledLight> >(TRTTI*);
// FUNCTION: SHH 0x102a87a0 ??$rtti_cast@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@@@YAPAU?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ILightControl::TControlledLightExclusion>* rtti_cast<TProperty_GroupList<ILightControl::TControlledLightExclusion> >(TRTTI*);
// FUNCTION: SHH 0x102a8810 ??$rtti_cast@U?$TProperty_GroupList@UTSector@ISectorControl@@@@@@YAPAU?$TProperty_GroupList@UTSector@ISectorControl@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ISectorControl::TSector>* rtti_cast<TProperty_GroupList<ISectorControl::TSector> >(TRTTI*);
// FUNCTION: SHH 0x102a8bc0 ?Erase@?$TArray@UTControlledLight@ILightControl@@@@QAEXPAUTControlledLight@ILightControl@@0@Z
template void TArray<ILightControl::TControlledLight>::Erase(ILightControl::TControlledLight*, ILightControl::TControlledLight*);
// FUNCTION: SHH 0x102a8cb0 ?Expand@?$TArray@UTControlledLight@ILightControl@@@@AAEXH@Z
template void TArray<ILightControl::TControlledLight>::Expand(int);
// FUNCTION: SHH 0x102a8d50 ?MoveToNewBuffer@?$TArray@UTControlledLight@ILightControl@@@@AAEXXZ
template void TArray<ILightControl::TControlledLight>::MoveToNewBuffer();
// FUNCTION: SHH 0x102a8dd0 ?Erase@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEXPAUTControlledLightExclusion@ILightControl@@0@Z
template void TArray<ILightControl::TControlledLightExclusion>::Erase(ILightControl::TControlledLightExclusion*, ILightControl::TControlledLightExclusion*);
// FUNCTION: SHH 0x102a8ef0 ?Expand@?$TArray@UTControlledLightExclusion@ILightControl@@@@AAEXH@Z
template void TArray<ILightControl::TControlledLightExclusion>::Expand(int);
// FUNCTION: SHH 0x102a8f90 ?MoveToNewBuffer@?$TArray@UTControlledLightExclusion@ILightControl@@@@AAEXXZ
template void TArray<ILightControl::TControlledLightExclusion>::MoveToNewBuffer();
// FUNCTION: SHH 0x102a9010 ?Erase@?$TArray@UTSector@ISectorControl@@@@QAEXPAUTSector@ISectorControl@@0@Z
template void TArray<ISectorControl::TSector>::Erase(ISectorControl::TSector*, ISectorControl::TSector*);
// FUNCTION: SHH 0x102a9110 ?Expand@?$TArray@UTSector@ISectorControl@@@@AAEXH@Z
template void TArray<ISectorControl::TSector>::Expand(int);
// FUNCTION: SHH 0x102a91b0 ?MoveToNewBuffer@?$TArray@UTSector@ISectorControl@@@@AAEXXZ
template void TArray<ISectorControl::TSector>::MoveToNewBuffer();
// FUNCTION: SHH 0x102a9270 ?SetAllocLength@?$TArray@UTControlledLight@ILightControl@@@@QAEXH@Z
template void TArray<ILightControl::TControlledLight>::SetAllocLength(int);
// FUNCTION: SHH 0x102a93e0 ?Allocate@?$TArray@UTControlledLight@ILightControl@@@@CAPAUTControlledLight@ILightControl@@H@Z
template ILightControl::TControlledLight* TArray<ILightControl::TControlledLight>::Allocate(int);
// FUNCTION: SHH 0x102a94f0 ?SetAllocLength@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEXH@Z
template void TArray<ILightControl::TControlledLightExclusion>::SetAllocLength(int);
// FUNCTION: SHH 0x102a96a0 ?Allocate@?$TArray@UTControlledLightExclusion@ILightControl@@@@CAPAUTControlledLightExclusion@ILightControl@@H@Z
template ILightControl::TControlledLightExclusion* TArray<ILightControl::TControlledLightExclusion>::Allocate(int);
// FUNCTION: SHH 0x102a97b0 ?SetAllocLength@?$TArray@UTSector@ISectorControl@@@@QAEXH@Z
template void TArray<ISectorControl::TSector>::SetAllocLength(int);
// FUNCTION: SHH 0x102a9910 ?Allocate@?$TArray@UTSector@ISectorControl@@@@CAPAUTSector@ISectorControl@@H@Z
template ISectorControl::TSector* TArray<ISectorControl::TSector>::Allocate(int);
// FUNCTION: SHH 0x102a9cf0 ?CreateInstance@?$TScriptDefTemplate@UILightControl@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightControl>::CreateInstance();
// FUNCTION: SHH 0x102a9e70 ?GetTypeInfo@?$TScriptDefTemplate@UILightControl@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILightControl>::GetTypeInfo();
// FUNCTION: SHH 0x102a9ea0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILightControl@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightControl>::CreateDefaultInstance();
// FUNCTION: SHH 0x102aa090 ?CreateInstance@?$TScriptDefTemplate@UISectorControl@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISectorControl>::CreateInstance();
// FUNCTION: SHH 0x102aa210 ?GetTypeInfo@?$TScriptDefTemplate@UISectorControl@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISectorControl>::GetTypeInfo();
// FUNCTION: SHH 0x102aa240 ?CreateDefaultInstance@?$TScriptDefTemplate@UISectorControl@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISectorControl>::CreateDefaultInstance();

// Remaining functions owned by this object.










// FUNCTION: SHH 0x102a3030 ??HTRGB@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x102a30e0 ??GTRGB@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x102a3f80 ??$Prop_AddInstPtr@UIDynamicLight@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIDynamicLight@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IDynamicLight>(const char*, IInstancePtr<IDynamicLight>&, unsigned short);
// FUNCTION: SHH 0x102a4840 ??$Prop_AddGrpList__@UTControlledLight@ILightControl@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTControlledLight@ILightControl@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<ILightControl::TControlledLight, TScriptDef>(const char*, TArray<ILightControl::TControlledLight>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x102a4b80 ??$Prop_AddGrpList__@UTControlledLightExclusion@ILightControl@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTControlledLightExclusion@ILightControl@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<ILightControl::TControlledLightExclusion, TScriptDef>(const char*, TArray<ILightControl::TControlledLightExclusion>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x102a4ed0 ??$Prop_AddGrpList__@UTSector@ISectorControl@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSector@ISectorControl@@@@FG0H@Z
// FUNCTION: SHH 0x102a5390 ??1TSector@ISectorControl@@QAE@XZ
// FUNCTION: SHH 0x102a75a0 ??4TControlledLight@ILightControl@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x102a7730 ??4TControlledLightExclusion@ILightControl@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x102a77e0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a7820 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a7860 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x102a9430 ??$UninitializedCopy@PAUTControlledLight@ILightControl@@PAU12@@opt@@YAXPAUTControlledLight@ILightControl@@00@Z
// FUNCTION: SHH 0x102a96f0 ??$UninitializedCopy@PAUTControlledLightExclusion@ILightControl@@PAU12@@opt@@YAXPAUTControlledLightExclusion@ILightControl@@00@Z
// FUNCTION: SHH 0x102a9960 ??$UninitializedCopy@PAUTSector@ISectorControl@@PAU12@@opt@@YAXPAUTSector@ISectorControl@@00@Z
// FUNCTION: SHH 0x102a99d0 ??$Move@PAUTControlledLightExclusion@ILightControl@@PAU12@@opt@@YAXPAUTControlledLightExclusion@ILightControl@@00@Z
// FUNCTION: SHH 0x102a9aa0 ??$Move@PAUTSector@ISectorControl@@PAU12@@opt@@YAXPAUTSector@ISectorControl@@00@Z
// FUNCTION: SHH 0x102a9b30 ??$MoveOpt@PAUTControlledLight@ILightControl@@PAU12@@detail@opt@@YAXPAUTControlledLight@ILightControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x102a9c20 ??$placement_new@UTSector@ISectorControl@@U12@@@YAPAUTSector@ISectorControl@@PAXABU01@@Z
// FUNCTION: SHH 0x102aa040 ??_G?$TScriptDefTemplate@UILightControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102aa3e0 ??_E?$TScriptDefTemplate@UISectorControl@@@@UAEPAXI@Z
