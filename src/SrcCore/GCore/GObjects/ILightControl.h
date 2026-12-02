#ifndef ILIGHTCONTROL_H
#define ILIGHTCONTROL_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/Standard/StdIDString.hpp"
#include "../../../Slayer/Standard/StdDynArray.h"

struct IDynamicLight;
struct TRndLight;
struct TRndMeshStatic;
struct TRndSector;

struct ILightControl : public IEntity
{



	INSTANCE_DECLARE(ILightControl, IEntity, true) // FUNCTION: SHH 0x102a2ed0 // FUNCTION: SHH 0x102a2f00 // FUNCTION: SHH 0x102a2f90 // FUNCTION: SHH 0x102a2fc0 // FUNCTION: SHH 0x102a2fe0
	struct TControlledLight
	{
		TRndLight* m_pRndLight;
		IInstancePtr<IDynamicLight> m_LightInstance;
		TString m_LightName;
		TIDString m_LightNameId;
		TRGB m_SrcColor;
		TRGB m_LerpColor;
		TRGB m_DestColor;
		float m_DestIntensity;
		float m_LerpTime;
		float m_LerpTimeReverse;
		float m_Timer;
		int m_SectorIndex;
		bool m_IsChanging;
		bool m_IsReversed;
		bool m_bLightInitialized;
		TControlledLight(); // ilightcontrol.cpp:683
		void Prop_Serialize(TScriptDef* pScriptDef); // ilightcontrol.cpp:691
	};
	struct TControlledLightExclusion
	{
		bool m_ExcludeAllButThese;
		TArray<TString> m_dLightNames;
		TArray<TString> m_dModelNames;
		TArray<IInstancePtr<IObject> > m_dObjectsToExclude;
		TControlledLightExclusion(); // ilightcontrol.cpp:716
		void Prop_Serialize(TScriptDef* pScriptDef); // ilightcontrol.cpp:724
	};
protected:
	int m_LightControlMode;
	TArray<ILightControl::TControlledLight> m_dLights;
	TArray<ILightControl::TControlledLightExclusion> m_dLightsToExclude;
	static TRndLight* GetLight(const TString& LightName); // ilightcontrol.cpp:447
	static TRndLight* GetLight(const TIDString& LightName, TRndSector* pSector); // ilightcontrol.cpp:411
	TRndMeshStatic* GetMesh(const TString& MeshName); // ilightcontrol.cpp:369
	void LinkSectors(); // ilightcontrol.cpp:144
public:
	static void LinkSectors(ILightControl::TControlledLight& light, IObject* pCaller); // ilightcontrol.cpp:154
protected:
	void LinkResources(); // ilightcontrol.cpp:216
public:
	static void LinkResources(ILightControl::TControlledLight& light, IObject* pCaller, bool bActivate); // ilightcontrol.cpp:225
protected:
	void ProcessLightExclusion(); // ilightcontrol.cpp:273
public:
	ILightControl(); // ilightcontrol.cpp:59
	virtual ~ILightControl(); // ilightcontrol.cpp:67
	virtual void Prop_Serialize(); // ilightcontrol.cpp:97
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // ilightcontrol.cpp:84
	virtual const char* SlayEd_QueryDrawSpriteID(); // ilightcontrol.cpp:75
	virtual bool Init(); // ilightcontrol.cpp:121
	virtual void InitInLevel(); // ilightcontrol.cpp:133
	virtual void Tick(const TGTickParams& params); // ilightcontrol.cpp:513
	virtual void Trigger(); // ilightcontrol.cpp:596
	virtual void UnTrigger(); // ilightcontrol.cpp:635
};

struct ISectorControl : public IEntity
{




















	INSTANCE_DECLARE(ISectorControl, IEntity, true) // FUNCTION: SHH 0x102a3190 // FUNCTION: SHH 0x102a31c0 // FUNCTION: SHH 0x102a3250 // FUNCTION: SHH 0x102a3280 // FUNCTION: SHH 0x102a32a0
	ISectorControl(); // ilightcontrol.cpp:746
	virtual bool Init(); // ilightcontrol.cpp:756
	virtual void Prop_Serialize(); // ilightcontrol.cpp:750
	virtual void Trigger(); // ilightcontrol.cpp:798
	virtual void UnTrigger(); // ilightcontrol.cpp:810
	static TRndSector* GetSector(const char* name); // ilightcontrol.cpp:777
	struct TSector
	{





		TSector() {} // ilightcontrol.h:115
		void Prop_Serialize(TScriptDef* scriptDef); // ilightcontrol.cpp:822
		TString m_sectorName;
		TRGB m_ambientTint;
	};
private:
	TArray<ISectorControl::TSector> m_sectors;
};

#endif
