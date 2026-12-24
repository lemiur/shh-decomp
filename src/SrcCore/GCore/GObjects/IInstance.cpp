#include "StdIDString.hpp"
#include "XMLHeader.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdSimple.h"
#include "TProperty.h"
#include "InstanceProperties.h"
#include "IInstance.h"
#include "InstanceManager.h"

struct TScriptDef;
namespace InstanceTemplates { struct TXMLPropertyTemplate; }
int IInstance::sm_nLastID = 0;
unsigned int IInstance::sm_nSceneArchiveVersion = Version_GetTech();
const TMatrix4* IInstance::sm_pCameraTransform = 0;
const TMatrix4* IInstance::sm_pPlayerTransform = 0;

static const char* NO_TEMPLATE_NAME = "[None]";

INSTANCE_IMPLEMENT_ROOT(IInstance) // FUNCTION: SHH 0x10334840 // FUNCTION: SHH 0x10334850 // FUNCTION: SHH 0x10334860 // FUNCTION: SHH 0x10334870 // FUNCTION: SHH 0x10334880
























// Starts without a valid ID and without a property template.
IInstance::IInstance() // FUNCTION: SHH 0x103348c0
{
	id = -1;
	managerFlags = 0;
	m_templateName = TIDStringLiteral(NO_TEMPLATE_NAME);
	unk24 = 0;
}
// Nothing to release beyond the members.
IInstance::~IInstance() // FUNCTION: SHH 0x103349b0
{
}
// Replaces all manager flags at once.
void IInstance::SetManagerFlags(unsigned int newManagerFlags) // FUNCTION: SHH 0x10334a30
{
	managerFlags = newManagerFlags;
}
// Returns the address that the properties' offsets count from, which is the instance itself.
void* IInstance::Prop_GetPropertyDataPtr() // FUNCTION: SHH 0x10334a50
{
	return this;
}
// Returns the default instance of this class, which holds the default values of the properties.
void* IInstance::Prop_GetPropertyDataPtrDefault() // FUNCTION: SHH 0x10334a60
{
	return GetScriptDef()->GetDefaultInstance();
}
// Returns the property descriptions that all instances of this class share.
TArray<TProperty *>& IInstance::Prop_GetPropertyArray() // FUNCTION: SHH 0x10334a90
{
	return GetScriptDef()->GetPropertyArray();
}
// Finds a property of this class by its name.
TProperty* IInstance::Prop_FindProperty(const char* pszDesc) // FUNCTION: SHH 0x10334ac0
{
	return GetScriptDef()->FindProperty(pszDesc, false);
}
// Gives the instance the next free ID and the default name that goes with it. Returns the ID.
int IInstance::NewID() // FUNCTION: SHH 0x10334b00
{
	SetID(sm_nLastID + 1);
	ResetNameToDefault();
	return id;
}
// Sets the ID and remembers the highest one so far, from which NewID() continues.
void IInstance::SetID(int nID) // FUNCTION: SHH 0x10334b40
{
	id = nID;
	if (sm_nLastID < id)
	{
		sm_nLastID = id;
	}
}

#include "GO.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdGlobalResource.h"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.hpp"


// Names the instance after its class and ID.
void IInstance::ResetNameToDefault() // FUNCTION: SHH 0x10334b70
{
	m_instanceName = GetDefaultName();
}
// Builds the default name from the name of the class and the ID.
TIDString IInstance::GetDefaultName() // FUNCTION: SHH 0x10334be0
{
	return GetScriptDef()->BuildDefaultName(id);
}
// Does nothing. Derived classes can override it.
void IInstance::OnNew() // FUNCTION: SHH 0x10334c30
{
}
// Exposes the ID, the name and a choice of property templates, which it loads from the class's XML file.
void IInstance::Prop_Serialize() // FUNCTION: SHH 0x10334c40 // MATCH-PENDING: R17, XML_Deserialize uses !StrICmp and nested tests. X360 separates the tests but does not establish the comparison spelling.
{
	GetClassScriptDef()->Prop_AddInt("ID", id, 0x18, -1, 2000000000);
	GetClassScriptDef()->Prop_AddIDStr("Name", m_instanceName, 8);

	const char* scriptName = GetScriptName();
	InstanceTemplates::TXMLPropertyTemplateContainer& container = GetScriptDef()->GetPropertyTemplateContainer();
	container.m_instance = this;

	TString templateFilename;
	templateFilename.Set("gameinfo\\templates\\%sProperties.xml", scriptName);
	TFileName xmlFile(templateFilename, LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
		if (TXMLDataLoader::XML_Deserialize(*TString("%sTemplates", scriptName), container, xmlFile, true))
		{
			container.XML_PostSerialize();
			Log(TString("Loaded XML Templates for %s", scriptName));
		}
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
		if (TXMLDataLoader::XML_Deserialize(*TString("%sTemplates", scriptName), container, xmlFile, true))
		{
			container.XML_PostSerialize();
			Log(TString("Loaded XML Templates for %s", scriptName));
		}
	}

	static TArray<TIDString> templateNames;
	static TIDString none_id = TIDStringLiteral(NO_TEMPLATE_NAME);
	templateNames.Clear();
	templateNames.Add(none_id);

	static TArray<TScriptDef*> scriptDefs;
	scriptDefs.Clear();
	for (TScriptDef* pDef = GetScriptDef(); pDef; pDef = pDef->m_pScriptDefParent)
	{
		scriptDefs.Add(pDef);
	}
	for (int i = scriptDefs.Length() - 1; i >= 0; --i)
	{
		const InstanceTemplates::TXMLPropertyTemplateContainer& c = scriptDefs[i]->GetPropertyTemplateContainer();
		for (int j = 0; j < c.m_templates.Length(); ++j)
		{
			templateNames.Add(c.m_templates.At(j).GetName());
		}
	}

	GetClassScriptDef()->Prop_AddDrpIDStr("Template", m_templateName, 0x40, templateNames)->nSlayEdPropType = 2;
}
// Copies the chosen template's values into the instance. With no template, resets what templates can set.
void IInstance::AssignTemplateProperties() // FUNCTION: SHH 0x10335230
{
	static TIDString none_id = TIDStringLiteral(NO_TEMPLATE_NAME);
	if (m_templateName == none_id)
	{
		IInstance* pDefault = GetScriptDef()->GetDefaultInstance();
		for (TScriptDef* pDef = GetScriptDef(); pDef; pDef = pDef->m_pScriptDefParent)
		{
			pDef->GetPropertyTemplateContainer().SetDefaults(this, pDefault);
		}
	}
	if (const InstanceTemplates::TXMLPropertyTemplate* pTemplate = FindPropertyTemplate(m_templateName))
	{
		pTemplate->SetData(Prop_GetPropertyDataPtr());
	}
}
// Finds a template by name in this class or its parents. Returns null for "[None]" or an unknown name.
const InstanceTemplates::TXMLPropertyTemplate* IInstance::FindPropertyTemplate(const TIDString& name) // FUNCTION: SHH 0x103353c0
{
	static TIDString none_id = TIDStringLiteral(NO_TEMPLATE_NAME);
	if (name == none_id)
		return 0;
	for (TScriptDef* pDef = GetScriptDef(); pDef; pDef = pDef->m_pScriptDefParent)
	{
		const InstanceTemplates::TXMLPropertyTemplate* pTemplate = pDef->GetPropertyTemplateContainer().FindTemplate(name);
		if (pTemplate)
			return pTemplate;
	}
	return 0;
}
// Returns true if the property still has the value the chosen template gives it. Parent templates do not count.
bool IInstance::IsDefaultTemplateProperty(const TProperty* prop) // FUNCTION: SHH 0x10335500
{
	const InstanceTemplates::TXMLPropertyTemplate* pTemplate = FindPropertyTemplate(m_templateName);
	if (pTemplate)
	{
		return pTemplate->IsDefaultProperty(prop, Prop_GetPropertyDataPtr());
	}
	return false;
}
// Loads or saves the properties, followed by the data that a derived class adds in SerializeClass().
void IInstance::Serialize(TArchive& aArchive) { // FUNCTION: SHH 0x10335550
	CRASH_TRACE();

	TPropertyHandler::Serialize(aArchive);
	SerializeClass(aArchive);
}

// Loads or saves the properties. After loading, the values of the chosen template replace theirs.
void IInstance::SerializeProperties(TArchive& aArchive) { // FUNCTION: SHH 0x103355e0
	CRASH_TRACE();

	TPropertyHandler::SerializeProperties(aArchive);

	if (aArchive.IsReading())
	{
		CRASH_TRACE();

		SetID(GetID());
		AssignTemplateProperties();
	}
}

// Does nothing. Derived classes load or save their own data here.
void IInstance::SerializeClass(TArchive& aArchive) // FUNCTION: SHH 0x103356d0
{
}
// Does nothing. IObject loads or saves its children here.
void IInstance::SerializeHierarchy(TArchive& aArchive) // FUNCTION: SHH 0x103356e0
{
}
// Makes a copy with a new ID, by saving the instance to memory and loading it into a new one.
IInstance* IInstance::Duplicate() // FUNCTION: SHH 0x103356f0
{
	IInstance* pDuplicate = 0;

	const TStdFileHandle* fileHandle1 = StdFile::MemoryFileOpen(WriteAccess, 0, 0);
	TArchiveWriteFile tempWrite(fileHandle1, false);
	Serialize(tempWrite);

	pDuplicate = GetDuplicationScriptDef()->CreateInstance();

	const TStdFileHandle* fileHandle2 = StdFile::MemoryFileOpen(ReadAccess, StdFile::MemoryFileQueryData(fileHandle1), StdFile::Length(fileHandle1));
	TArchiveReadFile tempRead(fileHandle2, false);
	pDuplicate->Serialize(tempRead);
	pDuplicate->NewID();

	StdFile::MemoryFileClose(fileHandle2);
	StdFile::MemoryFileClose(fileHandle1);

	return pDuplicate;
}
// Replaces the IDs in the instance's properties with pointers, if the update includes properties.
void IInstance::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10335870
{
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				aPropertyArray[ii]->UpdateRefLinks(this, (THash<unsigned char*>&)aIDLinkHash, 1);
			}
		}
	}
}
// Does nothing. Derived classes can override it.
void IInstance::FixupInstancePtrs() // FUNCTION: SHH 0x10335920
{
}
// Returns true if one of the properties refers to the given instance, if the search includes properties.
bool IInstance::IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10335930
{
	bool bFound = false;
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				if (aPropertyArray[ii]->IsRef(this, (unsigned char*)pInstance, 1))
				{
					bFound = true;
					break;
				}
			}
		}
	}
	return bFound;
}
// Makes the properties that refer to the old instance refer to the new one.
void IInstance::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes) // FUNCTION: SHH 0x103359f0
{
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				aPropertyArray[ii]->UpdateRef(this, (unsigned char*)pInstanceOld, (unsigned char*)pInstanceNew, 1);
			}
		}
	}
}
// Appends the instances that the properties refer to, if the update includes properties.
void IInstance::AccumulateInstanceRef(TArray<IInstance *>& aInstanceArray, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10335aa0
{
	if (nUpdateTypes & 0x10000000)
	{
		if (GetScriptDef()->m_bMayContainPropertyInstances)
		{
			TArray<TProperty*>& aPropertyArray = GetScriptDef()->GetPropertyArray();
			for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
			{
				aPropertyArray[ii]->AccumulateRef(this, (TArray<unsigned char*>&)aInstanceArray, 1);
			}
		}
	}
}
// Orders instances by their ID.
bool operator<(const IInstance& lhs, const IInstance& rhs) // FUNCTION: SHH 0x10335b50
{
	return lhs.id < rhs.id;
}


















































































// Loads or saves an instance: the name of its class, then its data. Loading creates the instance, or warns and
// leaves the pointer null if its class is unknown. On a dedicated multiplayer client, dynamic multiplayer
// instances are not created either.
TArchive& operator<<(TArchive& aArchive, IInstance*& pInstance) // FUNCTION: SHH 0x10335b70
{	CRASH_TRACE();
	TString strName;
	TString strOrig;

	IInstance::SetSceneArchiveVersion(aArchive.version);
	if (aArchive.IsReading())
	{
		aArchive << strName;
		if (TGO::MPDedicatedClient())
		{
			TScriptDef* pDef = TInstanceManager::FindScriptDef(*strName);
			if (pDef && pDef->IsDynamicMultiplayerInstance())
				pInstance = 0;
			else
				pInstance = TInstanceManager::CreateInstance(*strName);
		}
		else
		{
			pInstance = TInstanceManager::CreateInstance(*strName);
		}
		if (!pInstance)
		{
			Warning(WARNING_LevelDesign, TString("Instance type '%s' could not be created. It may be removed from the code base. Tell DaveB or Nathan.", *strName));
		}
	}
	else
	{
		TString temp(pInstance->GetScriptName());
		aArchive << temp;
	}

	if (aArchive.version > 0x20010)
		aArchive.SizePush();























































	if (pInstance)
	{	CRASH_TRACE(); CRASH_TRACE_LABEL(pInstance->GetTypeName());
		pInstance->Serialize(aArchive);
		if (aArchive.IsReading() && pInstance && !strOrig.IsEmpty())
		{
			if (TInstanceManager::BuildName(*strOrig, pInstance->GetID()) == pInstance->m_instanceName)
			{
				pInstance->ResetNameToDefault();
			}
			Log(TString("ID[%d]: Class %s has been changed to %s", pInstance->GetID(), *strOrig, *strName));
		}
	}

	if (aArchive.version > 0x20010)
		aArchive.SizePop();

	return aArchive;
}











// FUNCTION: SHH 0x10336770 ?GetTypeInfo@TDataInterface@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103367a0 ?GetParentTypeInfo@TDataInterface@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103367d0 ?GetTypeName@TDataInterface@@UAEPBDXZ
// FUNCTION: SHH 0x103367f0 ?GetTypeInfo@TPropertyHandler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10336820 ?GetParentTypeInfo@TPropertyHandler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10336850 ?GetTypeName@TPropertyHandler@@UAEPBDXZ
// FUNCTION: SHH 0x10336870 ?IsDefaultTemplateProperty@TPropertyHandler@@UAE_NPBUTProperty@@@Z
// FUNCTION: SHH 0x10336890 ?GetTypeInfo@IInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103368c0 ?GetParentTypeInfo@IInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103368f0 ?GetTypeName@IInstance@@UAEPBDXZ
// FUNCTION: SHH 0x10336910 ?IsEditorType@IInstance@@UBE_NXZ
// FUNCTION: SHH 0x10336920 ?XML_Serialize@IInstance@@UAEXAAUTXMLPropertyTemplate@InstanceTemplates@@@Z
// FUNCTION: SHH 0x10336930 ?Script_Setup@IInstance@@UAEXXZ
// FUNCTION: SHH 0x10336940 ?Init@IInstance@@UAE_NXZ
// FUNCTION: SHH 0x10336950 ?IsExportable@IInstance@@UBE_NXZ
// FUNCTION: SHH 0x10336960 ??_EIInstance@@UAEPAXI@Z
// FUNCTION: SHH 0x103369a0 ??1TPropertyHandler@@UAE@XZ
// FUNCTION: SHH 0x103369c0 ??_GTPropertyHandler@@UAEPAXI@Z
// FUNCTION: SHH 0x10336a00 ??_GTDataInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10336a40 ?Clear@?$TArray@UTIDString@@@@QAEXXZ
// FUNCTION: SHH 0x10337890 ?Clear@?$TArray@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x103388e0 ?Reset@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXXZ
// FUNCTION: SHH 0x10338c50 ??$Add@PBUTXMLPropertyTemplate@InstanceTemplates@@@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXPBUTXMLPropertyTemplate@InstanceTemplates@@0@Z
// FUNCTION: SHH 0x10338fd0 ?CreateInstance@?$TScriptDefTemplate@UIInstance@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10339150 ?GetTypeInfo@?$TScriptDefTemplate@UIInstance@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10339180 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInstance@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x103389c0 ?Add@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10338380 ??4?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10339320 ??_G?$TScriptDefTemplate@UIInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10338c90 ??$Serialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10337910 ??$Res_DeserializeBinary@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10337e50 ??$Res_DeserializeText@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10338460 ??$XML_DeserializeBinary@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z
// FUNCTION: SHH 0x103386b0 ??$XML_DeserializeText@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x103387e0 ??$XML_SerializeBinary@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10338a50 ??$Serialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10338b60 ??$XML_DeserializeText@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10338df0 ??$Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH 0x10336ad0 ??$XML_Deserialize@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SA_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@ABUTFileName@@_N@Z
int IInstance::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x103360c0
{
	return 0;
}
// FUNCTION: SHH 0x10337ab0 ??$XML_DeserializeDelegate@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SA_NPBDAAUTXMLPropertyTemplateContainer@InstanceTemplates@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
void IInstance::SlayEd_PropertyChanged(unsigned int propType) // FUNCTION: SHH 0x103360d0
{
	if (propType == 2 && m_templateName != unk28)
	{
		AssignTemplateProperties();
		unk28 = m_templateName;
	}
}
// FUNCTION: SHH 0x10338010 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLPropertyTemplateContainer@InstanceTemplates@@@TXMLDataLoader@@SAXAAUTXMLPropertyTemplateContainer@InstanceTemplates@@ABUTFileName@@I@Z
void IInstance::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10336120
{
}