#include "ICollisionSoundManager.h"
#include "IDynamicMesh.h"
#include "InstanceManager.h"
#include "GO.h"
#include "GOTypes.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.h"
#include "StdMathTrig.h"
#include "StdMathInclude.h"
#include "StdMathMatrix.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#undef PlaySound // windows.h (TXMLPropertyFormatter.hpp) maps PlaySound to PlaySoundA; the member keeps its name

INSTANCE_IMPLEMENT(ICollisionSoundManager, IEntity) // FUNCTION: SHH 0x1083b320 // FUNCTION: SHH 0x1083b330 // FUNCTION: SHH 0x1083b340 // FUNCTION: SHH 0x1083b350 // FUNCTION: SHH 0x1083b360

// GLOBAL: SHH 0x118e9298
const char* COLLISION_EVENT_TYPES[] = {
	"None",
	"Bounce",
	"Slide",
	"Crash",
	"Roll",
	0
};




// Prepares a sound cue for one object and one kind of collision. Play starts it.
TActiveCollisionSound::TActiveCollisionSound(int objectID, TCollisionEventType eEventType, const TString& soundBankName, const TString& soundCueName) // FUNCTION: SHH 0x1083b3a0
{
	m_sound.Init(*soundBankName, *soundCueName);
	m_objectID = objectID;
	m_eEventType = eEventType;
}
// Plays the sound attached to the object, at a volume kept from 0.25 to 0.75. The position is not used.
void TActiveCollisionSound::Play(const TMatrix4& position, float volume, int objectID) // FUNCTION: SHH 0x1083b420 // The clamp expansion needs original-path comparison.
{
	m_sound.LinkToObject(objectID);
	m_sound.Play(MMin(MMax(volume, 0.25), 0.75));
}

// Returns true until the sound has finished.
bool TActiveCollisionSound::IsPlaying() // FUNCTION: SHH 0x1083b4b0
{
	return m_sound.IsPlaying();
}




// Reads the sound bank and cue names of one possible collision sound.
void TCollisionSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b4d0 // The shared XML formatter helpers leave different inline stack reservations.
{
	f.XML_Attr("SoundBankName", m_soundBankName);
	f.XML_Attr("SoundCueName", m_soundCueName);
}
// Returns the sound bank and cue names of this sound.
void TCollisionSound::DetermineSoundName(TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b510
{
	soundBankName = m_soundBankName;
	soundCueName = m_soundCueName;
}




// Reads the kind of collision (bounce, slide, crash or roll) and the sounds to choose from for it.
void TCollisionEvent::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b540
{
	f.XML_EnumAttr("EventName", reinterpret_cast<int&>(m_eEventType), COLLISION_EVENT_TYPES);
	f.XML_ElementList("CollisionSound", m_dSoundList, 0x7fffffff);
}
// Picks one of the event's sounds at random. The list must not be empty.
void TCollisionEvent::DetermineSoundName(TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b5a0
{
	int index = TGO::RandInt(m_dSoundList.Length());
	m_dSoundList[index].DetermineSoundName(soundBankName, soundCueName);
}



// Reads the name of a surface material and the sounds for each kind of collision with it.
void TCollisionMaterial::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b5f0
{
	f.XML_Attr("MaterialName", m_materialName);
	f.XML_ElementList("CollisionEvent", m_dEventList, 0x7fffffff);
}
// Picks a sound for this kind of collision. Leaves the names unchanged if the material has none for it.
void TCollisionMaterial::DetermineSoundName(TCollisionEventType eEventType, TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b640
{
	for (int i = 0, numEvents = m_dEventList.Length(); i < numEvents; ++i)
	{
		if (m_dEventList[i].GetEventType() == eEventType)
			m_dEventList[i].DetermineSoundName(soundBankName, soundCueName);
	}
}



// Reads the list of surface materials that this kind of object has sounds for.
void TCollisionSoundEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b6b0
{
	f.XML_ElementList("CollisionMaterial", m_dMaterialList, 0x7fffffff);
}
// Picks a sound for the surface that was hit. An unnamed surface uses the "default" material.
void TCollisionSoundEntry::DetermineSoundName(const TIDString& materialName, TCollisionEventType eEventType, TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b6f0 // The material-name comparison emits more instructions than retail.
{
	for (int i = 0, numMaterials = m_dMaterialList.Length(); i < numMaterials; ++i)
	{
		if (m_dMaterialList[i].GetMaterialName() == materialName || (materialName.IsEmpty() && m_dMaterialList[i].GetMaterialName() == TIDStringLiteral("default")))
		{
			m_dMaterialList[i].DetermineSoundName(eEventType, soundBankName, soundCueName);
			break;
		}
	}
}




// Starts with no sounds loaded and no idle countdown running.
ICollisionSoundManager::ICollisionSoundManager() // FUNCTION: SHH 0x1083b930
{
	m_TimeActive = 0.0f;
	managerFlags |= MANAGERFLAG_SINGLETON;
}
// Frees the loaded sound tables.
ICollisionSoundManager::~ICollisionSoundManager() // FUNCTION: SHH 0x1083b9c0
{
	CleanupSingleton();
}
// Deletes the sounds that have finished and every loaded sound table.
void ICollisionSoundManager::CleanupSingleton() // FUNCTION: SHH 0x1083ba40
{
	CleanupStoppedSounds();
	ClearAndDelete(m_dEntryList);
}
// Finds a loaded sound table by name, ignoring case. Returns null if it is not loaded.
TCollisionSoundEntry* ICollisionSoundManager::FindEntry(const TString& entryName) const // FUNCTION: SHH 0x1083ba70
{
	for (int i = 0, numEntries = m_dEntryList.Length(); i < numEntries; ++i)
	{
		if (StrICmp(m_dEntryList[i]->GetName(), *entryName) == 0)
		{
			return m_dEntryList[i];
		}
	}

	return 0;
}
// Finds the sound an object is already playing for this kind of collision. Returns null if there is none.
TActiveCollisionSound* ICollisionSoundManager::FindActiveSound(int objectID, TCollisionEventType eEventType) const // FUNCTION: SHH 0x1083bb00
{
	for (int i = 0, numActive = m_dActiveSoundList.Length(); i < numActive; ++i)
	{
		if (m_dActiveSoundList[i]->GetObjectID() == objectID &&
			m_dActiveSoundList[i]->GetCollisionEventType() == eEventType)
			return m_dActiveSoundList[i];
	}

	return 0;
}
// Precaches a sound table's XML file, as binary if enabled and found, and adds an empty table for it.
void ICollisionSoundManager::PreCacheSoundEntry(const TString& entryName) // FUNCTION: SHH 0x1083bbb0
{
	if (FindEntry(entryName))
		return;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(entryName, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(entryName, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(entryName, RESOURCETYPE_XML, 0);

	TCollisionSoundEntry* pSoundEntry = new TCollisionSoundEntry(entryName);
	m_dEntryList.Add(pSoundEntry);
}
// Fills every listed sound table from its XML file. Always returns true.
bool ICollisionSoundManager::LoadCollisionEntryList() // FUNCTION: SHH 0x1083bdd0
{
	for (int i = 0, num = m_dEntryList.Length(); i < num; ++i)
	{
		TCollisionSoundEntry* pEntry = m_dEntryList[i];
		TXMLDataLoader::XML_Deserialize("CollisionSoundEntry", *pEntry, pEntry->GetName(), true);
	}

	return true;
}
// Does only the normal entity start-up. The sound tables are loaded later, by InitInLevel.
bool ICollisionSoundManager::Init() // FUNCTION: SHH 0x1083be80
{
	if (!IEntity::Init())
		return false;

	return true;
}

// Loads the sound table of every dynamic mesh in the level that names one.
void ICollisionSoundManager::InitInLevel() // FUNCTION: SHH 0x1083bea0
{
	TArray<IDynamicMesh*> dList;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dList), TProximity(),
		IDynamicMesh::GetClassScriptDef(), true, -1, true);

	for (int i = 0, count = dList.Length(); i < count; ++i)
	{
		IDynamicMesh* pMesh = dList[i];
		if (!pMesh->GetCollisionSoundEntry().IsEmpty())
			PreCacheSoundEntry(pMesh->GetCollisionSoundEntry());
	}

	if (!LoadCollisionEntryList())
		return;
}
// Deletes finished sounds, and stops ticking once no sound has played for about two seconds.
void ICollisionSoundManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1083bff0 // The active-list check and time update need original-path comparison.
{
	CleanupStoppedSounds();

	if (m_dActiveSoundList.IsEmpty())
	{
		m_TimeActive -= params.elapsed;
		if (m_TimeActive <= 0.0)
			SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}
// Deletes every collision sound that has finished playing.
void ICollisionSoundManager::CleanupStoppedSounds() // FUNCTION: SHH 0x1083c080
{
	for (int i = m_dActiveSoundList.Length() - 1; i >= 0; --i)
	{
		if (!m_dActiveSoundList[i]->IsPlaying())
		{
			TActiveCollisionSound* pSound = m_dActiveSoundList[i];
			m_dActiveSoundList.Remove(i);
			delete pSound;
		}
	}
}
// Sorts a bump by its speed into the surface: over 40 crash, 100 and up bounce; a fast graze is a slide.
void ICollisionSoundManager::DetermineEventType(const TEventParams_Bump& params, TCollisionEventType& eEventType) // FUNCTION: SHH 0x1083c150
{
	eEventType = CollisionEventType_None;

	if (params.m_incomingVelocity.Length() < 2.0)
		return;

	float fNormalSpeed = MAbs(params.m_incomingVelocity ^ params.m_normal);

	if (fNormalSpeed > 40.0)
	{
		if (fNormalSpeed < 100.0)
		{
			eEventType = CollisionEventType_Crash;
			return;
		}
		else
		{
			eEventType = CollisionEventType_Bounce;
			return;
		}
	}

	float fNormal = MAbs(params.m_incomingVelocity ^ params.m_normal);
	float fTangent = (params.m_incomingVelocity - params.m_normal * fNormal).Length();

	if (fNormal < 5.0 && fTangent > 5.0)
	{
		eEventType = CollisionEventType_Slide;
		return;
	}

	// Original dead store (kept under /Od; retail writes 1 to [esp+0xb]).
	bool bNoEvent = true;
}
// Places the sound at the contact point, without any rotation.
void ICollisionSoundManager::DetermineSoundPosition(const TEventParams_Bump& params, TMatrix4& matrix) // FUNCTION: SHH 0x1083c2f0
{
	matrix.Identity();
	matrix.rl = params.m_contactPoint;
}
// Sets the volume to the impact speed divided by 200; Play() later limits it to between 0.25 and 0.75.
void ICollisionSoundManager::DetermineSoundVolume(const TEventParams_Bump& params, float& volume) // FUNCTION: SHH 0x1083c330
{
	volume = params.m_incomingVelocity.Length() / 200.0;
}
// Plays the sound for a bump, except in the first 5 seconds, in cutscenes or if one of that kind is playing.
void ICollisionSoundManager::PlaySound(int objectID, const TEventParams_Bump& params, const TString& entryName) // FUNCTION: SHH 0x1083c360
{
	if (TGO::GetTotalElapsedGameTime() < 5.0f)
		return;

	if (TGO::Cine_IsCutsceneRunning())
		return;

	TCollisionEventType eEventType;
	DetermineEventType(params, eEventType);

	if (eEventType == CollisionEventType_None)
		return;

	TString soundBankName;
	TString soundCueName;

	TMatrix4 position;
	DetermineSoundPosition(params, position);

	float volume;
	DetermineSoundVolume(params, volume);

	TCollisionSoundEntry* pEntry = FindEntry(entryName);
	if (!pEntry)
		return;

	const TBaseProperty* pProp = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(params.m_surfaceMaterialId);
	pEntry->DetermineSoundName(pProp->m_name, eEventType, soundBankName, soundCueName);

	TActiveCollisionSound* pActiveSound = FindActiveSound(objectID, eEventType);
	if (pActiveSound)
		return;

	if (!soundCueName.Length())
		return;

	pActiveSound = new TActiveCollisionSound(objectID, eEventType, soundBankName, soundCueName);
	pActiveSound->Play(position, volume, objectID);
	m_dActiveSoundList.Add(pActiveSound);

	m_TimeActive = 2.0f;
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}

// Header-owned RTTI and compiler-generated functions in ICollisionSoundManager.obj:
// FUNCTION: SHH 0x1083cc00 ?GetTypeInfo@ICollisionSoundManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1083cc30 ?IsTypeOf@ICollisionSoundManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1083ccc0 ?GetParentTypeInfo@ICollisionSoundManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1083ccf0 ?GetTypeName@ICollisionSoundManager@@UAEPBDXZ
// FUNCTION: SHH 0x1083cd10 ?IsEditorType@ICollisionSoundManager@@UBE_NXZ
// FUNCTION: SHH 0x1083cd20 ??_GICollisionSoundManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10841730 ??1TCollisionSound@@QAE@XZ
// FUNCTION: SHH 0x10841790 ??1TCollisionEvent@@QAE@XZ
// FUNCTION: SHH 0x108417b0 ??1TCollisionMaterial@@QAE@XZ
// FUNCTION: SHH 0x10844ff0 ??_G?$TScriptDefTemplate@UICollisionSoundManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1083cff0 ??0?$TArray@PAUTCollisionSoundEntry@@@@QAE@XZ
// FUNCTION: SHH 0x1083d070 ??1?$TArray@PAUTCollisionSoundEntry@@@@UAE@XZ
// FUNCTION: SHH 0x1083d160 ?OnHeapSwitch@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ
// FUNCTION: SHH 0x1083d1a0 ?OnHeapReset@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ
// FUNCTION: SHH 0x1083d260 ?Add@?$TArray@PAUTCollisionSoundEntry@@@@QAEHABQAUTCollisionSoundEntry@@@Z
// FUNCTION: SHH 0x1083d3c0 ??0?$TArray@PAUTActiveCollisionSound@@@@QAE@XZ
// FUNCTION: SHH 0x1083d440 ??1?$TArray@PAUTActiveCollisionSound@@@@UAE@XZ
// FUNCTION: SHH 0x1083d530 ?OnHeapSwitch@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ
// FUNCTION: SHH 0x1083d570 ?OnHeapReset@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ
// FUNCTION: SHH 0x1083d630 ?Add@?$TArray@PAUTActiveCollisionSound@@@@QAEHABQAUTActiveCollisionSound@@@Z
// FUNCTION: SHH 0x1083d790 ?Remove@?$TArray@PAUTActiveCollisionSound@@@@QAE_NH@Z
// FUNCTION: SHH 0x1083ed00 ??_G?$TArray@PAUTCollisionSoundEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1083ed40 ??_G?$TArray@PAUTActiveCollisionSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1083f6b0 ?Clear@?$TArray@PAUTCollisionSoundEntry@@@@QAEXXZ
// FUNCTION: SHH 0x1083f730 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QAEAAPAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x1083f820 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QBEABQAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x1083f910 ?Expand@?$TArray@PAUTCollisionSoundEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x1083f9b0 ?MoveToNewBuffer@?$TArray@PAUTCollisionSoundEntry@@@@AAEXXZ
// FUNCTION: SHH 0x1083fa60 ?At@?$TArray@PAUTActiveCollisionSound@@@@QAEAAPAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x1083fb50 ?At@?$TArray@PAUTActiveCollisionSound@@@@QBEABQAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x1083fc40 ?Erase@?$TArray@PAUTActiveCollisionSound@@@@QAEXPAPAUTActiveCollisionSound@@0@Z
// FUNCTION: SHH 0x1083fd20 ?Expand@?$TArray@PAUTActiveCollisionSound@@@@AAEXH@Z
// FUNCTION: SHH 0x1083fdc0 ?MoveToNewBuffer@?$TArray@PAUTActiveCollisionSound@@@@AAEXXZ
// FUNCTION: SHH 0x10841e30 ?SetAllocLength@?$TArray@PAUTCollisionSoundEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x10841fe0 ?Allocate@?$TArray@PAUTCollisionSoundEntry@@@@CAPAPAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x10842030 ?SetAllocLength@?$TArray@PAUTActiveCollisionSound@@@@QAEXH@Z
// FUNCTION: SHH 0x108421e0 ?Allocate@?$TArray@PAUTActiveCollisionSound@@@@CAPAPAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x10843950 ?Erase@?$TArray@PAUTCollisionSoundEntry@@@@QAEXPAPAUTCollisionSoundEntry@@0@Z



























// FUNCTION: SHH 0x1083ed80 ?At@?$TArray@UTCollisionSound@@@@QAEAAUTCollisionSound@@H@Z

// FUNCTION: SHH 0x1083f3b0 ??1?$TArray@UTCollisionSound@@@@UAE@XZ

// FUNCTION: SHH 0x1083f4b0 ?OnHeapSwitch@?$TArray@UTCollisionSound@@@@UAEXXZ

// FUNCTION: SHH 0x1083f4f0 ?OnHeapReset@?$TArray@UTCollisionSound@@@@UAEXXZ

// FUNCTION: SHH 0x1083f600 ??$Destroy@PAUTCollisionSound@@@opt@@YAXPAUTCollisionSound@@0@Z

// FUNCTION: SHH 0x10841810 ??0?$TArray@UTCollisionSound@@@@QAE@XZ

// FUNCTION: SHH 0x10841890 ?SetLength@?$TArray@UTCollisionSound@@@@QAEXHABUTCollisionSound@@@Z

// FUNCTION: SHH 0x108426b0 ??0?$TArray@UTCollisionSound@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10842780 ?Add@?$TArray@UTCollisionSound@@@@QAEHABUTCollisionSound@@@Z

// FUNCTION: SHH 0x108429c0 ?Erase@?$TArray@UTCollisionSound@@@@QAEXPAUTCollisionSound@@0@Z

// FUNCTION: SHH 0x10842ac0 ?SetAllocLength@?$TArray@UTCollisionSound@@@@QAEXH@Z

// FUNCTION: SHH 0x10842c30 ?Expand@?$TArray@UTCollisionSound@@@@AAEXH@Z

// FUNCTION: SHH 0x10843da0 ?Allocate@?$TArray@UTCollisionSound@@@@CAPAUTCollisionSound@@H@Z

// FUNCTION: SHH 0x10843df0 ?MoveToNewBuffer@?$TArray@UTCollisionSound@@@@AAEXXZ

// FUNCTION: SHH 0x108447a0 ?Reset@?$TArray@UTCollisionSound@@@@QAEXXZ

// FUNCTION: SHH 0x10844860 ??$Add@PBUTCollisionSound@@@?$TArray@UTCollisionSound@@@@QAEXPBUTCollisionSound@@0@Z

// FUNCTION: SHH 0x1083f5c0 ??_E?$TArray@UTCollisionSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10843d10 ?Add@?$TArray@UTCollisionSound@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10843c30 ??4?$TArray@UTCollisionSound@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1083fe70 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z

// FUNCTION: SHH 0x10840030 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z

// FUNCTION: SHH 0x10840180 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z


// FUNCTION: SHH 0x1083cd60 ??0?$TArray@UTCollisionMaterial@@@@QAE@XZ

// FUNCTION: SHH 0x1083cde0 ??1?$TArray@UTCollisionMaterial@@@@UAE@XZ

// FUNCTION: SHH 0x1083cee0 ?OnHeapSwitch@?$TArray@UTCollisionMaterial@@@@UAEXXZ

// FUNCTION: SHH 0x1083cf20 ?OnHeapReset@?$TArray@UTCollisionMaterial@@@@UAEXXZ

// FUNCTION: SHH 0x1083dde0 ??$ClearAndDelete@U?$TArray@PAUTCollisionSoundEntry@@@@@@YAXAAU?$TArray@PAUTCollisionSoundEntry@@@@@Z

// FUNCTION: SHH 0x1083ee70 ?At@?$TArray@UTCollisionEvent@@@@QAEAAUTCollisionEvent@@H@Z

// FUNCTION: SHH 0x1083ef60 ?At@?$TArray@UTCollisionMaterial@@@@QAEAAUTCollisionMaterial@@H@Z

// FUNCTION: SHH 0x1083f050 ??$Destroy@PAUTCollisionMaterial@@@opt@@YAXPAUTCollisionMaterial@@0@Z

// FUNCTION: SHH 0x1083f100 ??1?$TArray@UTCollisionEvent@@@@UAE@XZ

// FUNCTION: SHH 0x1083f200 ?OnHeapSwitch@?$TArray@UTCollisionEvent@@@@UAEXXZ

// FUNCTION: SHH 0x1083f240 ?OnHeapReset@?$TArray@UTCollisionEvent@@@@UAEXXZ

// FUNCTION: SHH 0x1083f350 ??$Destroy@PAUTCollisionEvent@@@opt@@YAXPAUTCollisionEvent@@0@Z

// FUNCTION: SHH 0x10840350 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionEvent@@@@H@Z

// FUNCTION: SHH 0x108404e0 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionEvent@@@@H@Z

// FUNCTION: SHH 0x10840600 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionEvent@@@@H@Z

// FUNCTION: SHH 0x108407d0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionMaterial@@@@H@Z

// FUNCTION: SHH 0x108409a0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionMaterial@@@@H@Z

// FUNCTION: SHH 0x10840af0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionMaterial@@@@H@Z

// FUNCTION: SHH 0x10841a00 ??0?$TArray@UTCollisionEvent@@@@QAE@XZ

// FUNCTION: SHH 0x10841a80 ?SetLength@?$TArray@UTCollisionEvent@@@@QAEXHABUTCollisionEvent@@@Z

// FUNCTION: SHH 0x10841be0 ??4?$TArray@UTCollisionMaterial@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10841cc0 ?SetLength@?$TArray@UTCollisionMaterial@@@@QAEXHABUTCollisionMaterial@@@Z

// FUNCTION: SHH 0x10842cd0 ??0?$TArray@UTCollisionEvent@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10842da0 ?Add@?$TArray@UTCollisionEvent@@@@QAEHABUTCollisionEvent@@@Z

// FUNCTION: SHH 0x10842f90 ?Erase@?$TArray@UTCollisionEvent@@@@QAEXPAUTCollisionEvent@@0@Z

// FUNCTION: SHH 0x10843090 ?SetAllocLength@?$TArray@UTCollisionEvent@@@@QAEXH@Z

// FUNCTION: SHH 0x10843200 ?Expand@?$TArray@UTCollisionEvent@@@@AAEXH@Z

// FUNCTION: SHH 0x108432a0 ?Reset@?$TArray@UTCollisionMaterial@@@@QAEXXZ

// FUNCTION: SHH 0x10843360 ?Add@?$TArray@UTCollisionMaterial@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x108433f0 ?Add@?$TArray@UTCollisionMaterial@@@@QAEHABUTCollisionMaterial@@@Z

// FUNCTION: SHH 0x10843640 ?Erase@?$TArray@UTCollisionMaterial@@@@QAEXPAUTCollisionMaterial@@0@Z

// FUNCTION: SHH 0x10843740 ?SetAllocLength@?$TArray@UTCollisionMaterial@@@@QAEXH@Z

// FUNCTION: SHH 0x108438b0 ?Expand@?$TArray@UTCollisionMaterial@@@@AAEXH@Z

// FUNCTION: SHH 0x10843f50 ??4?$TArray@UTCollisionEvent@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10844030 ?Add@?$TArray@UTCollisionEvent@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x108440c0 ?Allocate@?$TArray@UTCollisionEvent@@@@CAPAUTCollisionEvent@@H@Z

// FUNCTION: SHH 0x10844110 ?MoveToNewBuffer@?$TArray@UTCollisionEvent@@@@AAEXXZ

// FUNCTION: SHH 0x10844260 ?Allocate@?$TArray@UTCollisionMaterial@@@@CAPAUTCollisionMaterial@@H@Z

// FUNCTION: SHH 0x108442b0 ?MoveToNewBuffer@?$TArray@UTCollisionMaterial@@@@AAEXXZ

// FUNCTION: SHH 0x10844330 ??$Add@PBUTCollisionMaterial@@@?$TArray@UTCollisionMaterial@@@@QAEXPBUTCollisionMaterial@@0@Z

// FUNCTION: SHH 0x108449b0 ?Reset@?$TArray@UTCollisionEvent@@@@QAEXXZ

// FUNCTION: SHH 0x10844a70 ??$Add@PBUTCollisionEvent@@@?$TArray@UTCollisionEvent@@@@QAEXPBUTCollisionEvent@@0@Z

// FUNCTION: SHH 0x10844ca0 ?CreateInstance@?$TScriptDefTemplate@UICollisionSoundManager@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10844e20 ?GetTypeInfo@?$TScriptDefTemplate@UICollisionSoundManager@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10844e50 ?CreateDefaultInstance@?$TScriptDefTemplate@UICollisionSoundManager@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1083ecc0 ??_E?$TArray@UTCollisionMaterial@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1083f310 ??_G?$TArray@UTCollisionEvent@@@@UAEPAXI@Z

// Template instances and helpers this unit emits (claimed by their names; they match only with their owners' headers).
// FUNCTION: SHH 0x10843e70 ??$UninitializedCopy@PAUTCollisionSound@@PAU1@@opt@@YAXPAUTCollisionSound@@00@Z
// FUNCTION: SHH 0x10844190 ??$UninitializedCopy@PAUTCollisionEvent@@PAU1@@opt@@YAXPAUTCollisionEvent@@00@Z
// FUNCTION: SHH 0x10844370 ??$UninitializedCopy@PAUTCollisionMaterial@@PAU1@@opt@@YAXPAUTCollisionMaterial@@00@Z
// FUNCTION: SHH 0x108448a0 ??$MoveOpt@PAUTCollisionSound@@PAU1@@detail@opt@@YAXPAUTCollisionSound@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10844ab0 ??$MoveOpt@PAUTCollisionEvent@@PAU1@@detail@opt@@YAXPAUTCollisionEvent@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10844b90 ??$MoveOpt@PAUTCollisionMaterial@@PAU1@@detail@opt@@YAXPAUTCollisionMaterial@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x10844460 ??$Serialize@UTCollisionSoundEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1083d800 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCollisionSound@@@@H@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x1083d9e0 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCollisionEvent@@@@H@Z

// FUNCTION: SHH 0x1083dbe0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCollisionMaterial@@@@H@Z

// FUNCTION: SHH 0x10840cc0 ??$Res_DeserializeBinary@UTCollisionSoundEntry@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10841200 ??$Res_DeserializeText@UTCollisionSoundEntry@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10842230 ??$XML_DeserializeBinary@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCollisionSoundEntry@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10842480 ??$XML_DeserializeText@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCollisionSoundEntry@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x108425b0 ??$XML_SerializeBinary@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCollisionSoundEntry@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10843a30 ??$Serialize@UTCollisionSoundEntry@@@TXMLPropertyFormatter@@AAEXPBDAAUTCollisionSoundEntry@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10843b40 ??$XML_DeserializeText@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCollisionSoundEntry@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x108445c0 ??$Deserialize@UTCollisionSoundEntry@@@TXMLPropertyFormatter@@AAEXPBDAAUTCollisionSoundEntry@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1083df00 ??$XML_Deserialize@UTCollisionSoundEntry@@@TXMLDataLoader@@SA_NPBDAAUTCollisionSoundEntry@@ABUTFileName@@_N@Z

// FUNCTION: SHH 0x10840e60 ??$XML_DeserializeDelegate@UTCollisionSoundEntry@@@TXMLDataLoader@@SA_NPBDAAUTCollisionSoundEntry@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z

// FUNCTION: SHH 0x108413c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTCollisionSoundEntry@@@TXMLDataLoader@@SAXAAUTCollisionSoundEntry@@ABUTFileName@@I@Z

