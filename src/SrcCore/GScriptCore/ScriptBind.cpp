#include "ScriptBind.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../GCore/TGCoreInterface.h"
#include <limits.h>
#include "Scripting.h"
#include "XMLDataLoader.hpp"
#include "Style.h"
#include "../GCore/GObjects/TWeaponManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"











TScriptBind::TScriptBind() // FUNCTION: SHH 0x1118ee00
{
	m_bExclude = false;
	m_bLoadSequence = true;
	m_lType = -1;
}


void TScriptBind::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1118ee80
{
	formatter.XML_Attr("Name", m_strBindName);
	formatter.XML_Attr("BindType", m_strBindType);
	formatter.XML_Attr("BindString", m_strBindString);
	formatter.XML_Attr("Exclude", m_bExclude);
}




void TScriptBindList::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1118eee0
{
	formatter.XML_ElementList("ScriptBind", m_Binds, INT_MAX);
}


const TScriptBind* TScriptBindList::FindScriptBind(const char* pszBindName) const // FUNCTION: SHH 0x1118ef20
{
	if (pszBindName)
	{

		const TScriptBind* pBind = m_Binds.Begin();
		const TScriptBind* pEnd = m_Binds.End();
		for (; pBind != pEnd; ++pBind)
		{
			if (StrICmp(pBind->m_strBindName.GetBufPtr(), pszBindName) == 0)

				return pBind;
		}
	}


	return 0;
}

void TScriptBindSystem::Deserialize() // STUB: SHH 0x1118ef90 // The deserialization helper scopes reserve 180 fewer bytes in the frame.
{
	TFileName IMSSequenceBindsFilename;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath("SequenceBindsIMS", RESOURCETYPE_BINARY_XML, IMSSequenceBindsFilename))
	{
		IStandard->base.pIF->pRes->PreCache(IMSSequenceBindsFilename, RESOURCETYPE_BINARY_XML, 0);
		TXMLDataLoader::XML_Deserialize("SequenceBindsIMS", m_bindsXML, IMSSequenceBindsFilename, true);
	}
	else if (IStandard->base.pIF->pRes->QueryPath("SequenceBindsIMS", RESOURCETYPE_XML, IMSSequenceBindsFilename))
	{
		IStandard->base.pIF->pRes->PreCache(IMSSequenceBindsFilename, RESOURCETYPE_XML, 0);
		TXMLDataLoader::XML_Deserialize("SequenceBindsIMS", m_bindsXML, IMSSequenceBindsFilename, true);
	}
	bool bBinarySerializeSucess = false; bool bCharacterBindsDeserialized = false; bool bIMSBindsDeserialized = false; bool bNeedsGen = false;
	TFileName GameBindsFilename("gameinfo\\ScriptBinds.xml");
	TFileName IMSBindsFileName("gameinfo\\ScriptBindsIMS.xml");
	TFileName finalFile("gameinfo\\FinalScriptBinds.xmb");
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		bNeedsGen = IStandard->base.pIF->pStaticParams->forceGenBinaryXML;
		if (!bNeedsGen && IStandard->base.pIF->pStaticParams->genBinaryXML)
		{
			unsigned int xmbTimestamp = 0;
			if (const TStdFileHandle* xmbfile = StdFile::Open(ReadAccess, finalFile.GetFullFilePath(), false)) { xmbTimestamp = StdFile::TimeAndDate(xmbfile); StdFile::Close(xmbfile); }
			unsigned int gameXmlTimestamp = 0;
			if (const TStdFileHandle* xmlfile = StdFile::Open(ReadAccess, GameBindsFilename.GetFullFilePath(), false)) { gameXmlTimestamp = StdFile::TimeAndDate(xmlfile); if (gameXmlTimestamp > xmbTimestamp) bNeedsGen = true; StdFile::Close(xmlfile); }
			unsigned int imsXmlTimestamp = 0;
			if (const TStdFileHandle* xmlfile = StdFile::Open(ReadAccess, IMSBindsFileName.GetFullFilePath(), false)) { imsXmlTimestamp = StdFile::TimeAndDate(xmlfile); if (imsXmlTimestamp > xmbTimestamp) bNeedsGen = true; StdFile::Close(xmlfile); }
		}
		if (!bNeedsGen && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(finalFile, RESOURCETYPE_BINARY_XML, 0);
			if (!TXMLDataLoader::XML_Deserialize("ScriptBindSystem", *this, finalFile, true))
				Warning(WARNING_Scripting, TString("ScriptBinds: Parse failed for %s file", finalFile));
			else { bBinarySerializeSucess = true; bCharacterBindsDeserialized = true; bIMSBindsDeserialized = true; }
		}
	}
	if (!bBinarySerializeSucess)
	{
		IStandard->base.pIF->pRes->PreCache(GameBindsFilename, RESOURCETYPE_XML, 0);
		bCharacterBindsDeserialized = TXMLDataLoader::XML_Deserialize("ScriptBindSystem", *this, GameBindsFilename, false);
		if (!bCharacterBindsDeserialized)
			Warning(WARNING_Scripting, TString("ScriptBinds: Parse failed for %s file", GameBindsFilename));
		IStandard->base.pIF->pRes->PreCache(IMSBindsFileName, RESOURCETYPE_XML, 0);
		bIMSBindsDeserialized = TXMLDataLoader::XML_Deserialize("ScriptBindSystem", *this, IMSBindsFileName, false);
		if (!bIMSBindsDeserialized)
			Warning(WARNING_Scripting, TString("ScriptBinds: Parse failed for %s file", IMSBindsFileName));
		if (bNeedsGen)
			TXMLDataLoader::XML_SerializeBinary(*this, finalFile);
	}
	if (bCharacterBindsDeserialized || bIMSBindsDeserialized)
	{
		const char** ppszTypeNames; int lNumTypes;
		TGCoreInterface::GetGCoreInterface()->GetScriptBindTypeNames(ppszTypeNames, lNumTypes);
		TScriptBind* itBind = m_BindList.m_Binds.Begin();
		TScriptBind* itEnd = m_BindList.m_Binds.End();
		for (; itBind != itEnd; ++itBind)
		{
			itBind->m_lType = -1;
			const char* pszTypeString = itBind->m_strBindType.GetBufPtr();
			for (int lType = 0; lType < lNumTypes; ++lType)
				if (StrICmp(ppszTypeNames[lType], pszTypeString) == 0) { itBind->m_lType = lType; break; }
			if (itBind->m_lType < 0)
				Warning(WARNING_Scripting, TString("ScriptBind \"%s\" has unrecognized type \"%s\"!", itBind->m_strBindName.GetBufPtr(), itBind->m_strBindType.GetBufPtr()));
		}
	}
}
void TScriptBindSystem::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1118f890
{
	formatter.XML_Element("ScriptBindListVersion1", m_BindList, 0, "id");
}



void TScriptBindSystem::LevelInit() // FUNCTION: SHH 0x1118f8c0
{
	TScriptBind* pBind = m_BindList.m_Binds.Begin();
	TScriptBind* pEnd = m_BindList.m_Binds.End();
	for (; pBind != pEnd; ++pBind)
	{
		if (pBind->m_lType >= 0)
		{

			if (pBind->m_lType < GlobalScriptBindType_Count)

				LevelInitScriptBind(*pBind);
			else
				TGCoreInterface::GetGCoreInterface()->LevelInitScriptBind(*pBind);
		}

	}
}

void TScriptBindSystem::FlagScriptBoundResources() // FUNCTION: SHH 0x1118f940
{
	if (!IStandard->base.pIF->pStaticParams || IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
		return;

	TArray<TString> animNames;
	IStandard->base.pIF->pRes->BeginDebugLock();
	int numSequences = scripting::TSequenceTable::GetNumSequences();
	scripting::TSequence** aSequences = scripting::TSequenceTable::GetSequences();
	for (int i = 0; i < numSequences; ++i)
	{
		scripting::TSequence* pSeq = aSequences[i];
		bool hasBind = pSeq->GetScriptBinds().Length() > 0;
		if (!hasBind)
		{
			hasBind = GetIMSScriptBind(pSeq->GetIdsName()) != 0;
		}
		if (!pSeq || !hasBind)
			continue;

		scripting::TStyle::GenerateNames(pSeq->GetAnimName(), animNames);
		for (unsigned int j = 0; j < animNames.Length(); ++j)
		{
			TIDString strAnim(animNames[j]);
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(strAnim, RESOURCETYPE_SKELETON_ANIM);
			if (pRes)
				pRes->m_flags |= 0x40;
		}
	}
	IStandard->base.pIF->pRes->EndDebugLock();
}


























































































































inline TAnimBind::TAnimBind()
{
	m_refCount = 0;
}

void TScriptBindSystem::ExcludeSequences(TArray<unsigned int>* pCategoryArray) // FUNCTION: SHH 0x1118fb70
{
	TArray<TAnimBind> dAnimBind;
	TArray<TString> dAnimNames;
	int lNumSequences = scripting::TSequenceTable::GetNumSequences();
	scripting::TSequence** ppSeqTable = scripting::TSequenceTable::GetSequences();

	for (int lSeq = 0; lSeq < lNumSequences; ++lSeq)
	{
		scripting::TSequence* pSequence = ppSeqTable[lSeq];
		bool bExcluded = false;
		if (pCategoryArray)
		{
			int lNumCategories = pCategoryArray->Length();
			for (int lIndex = 0; lIndex < lNumCategories; ++lIndex)
			{
				if (pSequence->GetDefaultSequenceCategory().IsSet(pCategoryArray->At(lIndex)))
				{
					bExcluded = true;
					break;
				}
			}
		}

		if (!bExcluded)
			bExcluded = !CheckScriptBind(pSequence);

		dAnimNames.Clear();
		scripting::TStyle::GenerateNames(pSequence->GetAnimName(), dAnimNames);
		for (unsigned int iAnim = 0; iAnim < dAnimNames.Length(); ++iAnim)
		{
			TIDString idsAnimName(dAnimNames[iAnim]);
			bool bFound = false;
			for (unsigned int i = 0, num = dAnimBind.Length(); i < num; ++i)
			{
				if (idsAnimName == dAnimBind[i].m_idsAnimName)
				{
					bFound = true;
					if (!bExcluded)
						dAnimBind[i].m_refCount++;
				}
			}
			if (!bFound)
			{
				TAnimBind& animBind = dAnimBind.AddAndGet(TAnimBind());
				animBind.m_idsAnimName = idsAnimName;
				if (bExcluded)
					animBind.m_refCount = 0;
				else
					animBind.m_refCount = 1;
			}
		}
	}

	for (int lSeq = 0; lSeq < lNumSequences; ++lSeq)
	{
		scripting::TSequence* pSequence = ppSeqTable[lSeq];
		dAnimNames.Clear();
		scripting::TStyle::GenerateNames(pSequence->GetAnimName(), dAnimNames);
		bool bFound = false;
		bool bWasExcluded = pSequence->m_bExcluded; // QUIRK: Original dead store preserved under /Od.
		pSequence->m_bExcluded = false;
		for (unsigned int iAnim = 0; iAnim < dAnimNames.Length(); ++iAnim)
		{
			TIDString idsAnimName(dAnimNames[iAnim]);
			bFound = false;
			for (unsigned int i = 0, num = dAnimBind.Length(); !bFound && i < num; ++i)
			{
				if (idsAnimName == dAnimBind[i].m_idsAnimName)
				{
					bFound = true;
					if (dAnimBind[i].m_refCount == 0)
					{
						IStandard->base.pIF->pRes->BeginDebugLock();
						TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(idsAnimName, RESOURCETYPE_SKELETON_ANIM);
						if (pRes)
							pRes->m_flags |= RESOURCEFLAG_DISABLED;
						IStandard->base.pIF->pRes->EndDebugLock();
						pSequence->m_bExcluded = true;
						break;
					}
				}
			}
		}
	}
}

void TScriptBindSystem::ExcludeAllScriptBindSequences() // FUNCTION: SHH 0x111901d0
{
	int numSequences = scripting::TSequenceTable::GetNumSequences();
	scripting::TSequence** aSequences = scripting::TSequenceTable::GetSequences();
	for (int i = 0; i < numSequences; ++i)
	{
		scripting::TSequence* sequence = aSequences[i];
		sequence->m_bExcluded = sequence->GetScriptBinds().Length() > 0;
	}
}

void TScriptBindSystem::LevelInitScriptBind(TScriptBind& rBind) // FUNCTION: SHH 0x11190230
{
	bool bMatched = false;
	unsigned int ulWildcardLength = 0;
	bool bNotBind = false;
	TString bindString = rBind.m_strBindString;
	if (bindString.Length() != 0 && bindString[0] == '!')
	{
		bNotBind = true;
		bindString = rBind.m_strBindString.Mid(1, rBind.m_strBindString.Length() - 1);
	}
	if (bindString.GetLastChar() == '*')
		ulWildcardLength = bindString.Length() - 1;

	const char* bindPtr = bindString.GetBufPtr();
	switch (rBind.m_lType)
	{
	case ScriptBindType_Level:
		{
			const char* pszLevelName = IStandard->base.pIF->pStaticParams->levelName.GetBufPtr();
			bMatched = bNotBind
				? !((ulWildcardLength > 0 && StrNICmp(bindPtr, pszLevelName, ulWildcardLength) == 0) || StrICmp(bindPtr, pszLevelName) == 0)
				: ((ulWildcardLength > 0 && StrNICmp(bindPtr, pszLevelName, ulWildcardLength) == 0) || StrICmp(bindPtr, pszLevelName) == 0);

			TFileName mapFilename;
			if (IStandard->base.pIF->pRes->QueryPath(pszLevelName, RESOURCETYPE_SLAYEDSCENE, mapFilename))
			{
				const char* pFullPath = mapFilename.GetFullFilePath();
				if (!StrIStr(pFullPath, "shell") && StrIStr(pFullPath, "test_levels"))
					bMatched = true;
			}
		}
		break;
	case ScriptBindType_Character:
		{
			TScriptBindInstanceCounter* pCounter = m_pInstanceCounter;
			if (pCounter)
				bMatched = pCounter->m_CharacterNames.ContainsName(rBind.m_strBindString.GetBufPtr(), ulWildcardLength);
		}
		break;
	case ScriptBindType_IMS:
		if (ulWildcardLength > 0)
		{
			Warning(WARNING_Scripting, TString("'*' is not supported for IMS scriptbinds.  Bind \"%s\" will be ignored.", rBind.m_strBindName.GetBufPtr()));
			bMatched = !rBind.m_bExclude;
		}
		else
		{
			TScriptBindInstanceCounter* pCounter = m_pInstanceCounter;
			if (pCounter)
				bMatched = pCounter->m_IMSNames.ContainsName(TIDString(rBind.m_strBindString));
		}
		break;
	case ScriptBindType_Weapon:
		bMatched = TWeaponManager::GetInstance()->IsWeaponLoaded(rBind.m_strBindString);
		break;
	}
	rBind.m_bLoadSequence = bMatched ^ rBind.m_bExclude;
}

bool TScriptBindSystem::CheckScriptBind(scripting::TSequence* pSequence) // FUNCTION: SHH 0x11190670
{
	bool bLoadSequence = true;
	bool bHasSequenceBinds = false;
	bool bHasNegativeBind = false;
	bool bThisIsNegativeBind = false;
	ASSERT(pSequence != NULL);
	if (pSequence)
	{
		const TArray<TString>& ScriptBinds = pSequence->GetScriptBinds();
		if (StrICmp(pSequence->GetAnimName(), "lil_dialog_rockch_idle") == 0)
		{
			int a = 1; // QUIRK: Original debug breakpoint stub preserved under /Od.
		}

		const TString* itScriptBind = ScriptBinds.Begin();
		const TString* itScriptBindEnd = ScriptBinds.End();
		for (; itScriptBind != itScriptBindEnd; ++itScriptBind)
		{
			bHasSequenceBinds = true;
			bLoadSequence = true;
			bThisIsNegativeBind = false;

			TString strBindString(itScriptBind->GetBufPtr());
			strBindString.RemoveCharacter(' ');
			strBindString.RemoveCharacter('\t');

			TArray<TString> BindStringArray;
			strBindString.GetDelimited(BindStringArray, '&', false);

			TString* itSubString = BindStringArray.Begin();
			TString* itEndString = BindStringArray.End();
			for (; itSubString != itEndString; ++itSubString)
			{
				const TScriptBind* pBind = m_BindList.FindScriptBind(itSubString->GetBufPtr());
				if (pBind)
				{
					if (pBind->m_strBindString.Length() != 0 && pBind->m_strBindString.GetBufPtr()[0] == '!')
						bThisIsNegativeBind = true;

					if (!pBind->m_bLoadSequence || (bThisIsNegativeBind && bHasNegativeBind))
					{
						bLoadSequence = false;
						if (bThisIsNegativeBind)
							bHasNegativeBind = true;
						break;
					}
				}
				else
				{
					Warning(WARNING_Scripting, TString("scriptbind substring \"%s\" for sequence \"%s\" is not found in ScriptBinds.xml and will be ignored!", itSubString->GetBufPtr(), pSequence->GetName()));
				}
			}

			if (bLoadSequence && !bThisIsNegativeBind)
				break;
		}

		if (!bHasSequenceBinds || !bLoadSequence)
		{
			TInteractiveMeshScriptBind* pBindIMS = GetIMSScriptBind(pSequence->GetIdsName());
			if (pBindIMS)
			{
				const TString* itScriptBind = pBindIMS->m_dBindName.Begin();
				const TString* itScriptBindEnd = pBindIMS->m_dBindName.End();
				for (; itScriptBind != itScriptBindEnd; ++itScriptBind)
				{
					bLoadSequence = true;

					TString strBindString(itScriptBind->GetBufPtr());
					strBindString.RemoveCharacter(' ');
					strBindString.RemoveCharacter('\t');

					TArray<TString> BindStringArray;
					strBindString.GetDelimited(BindStringArray, '&', false);

					TString* itSubString = BindStringArray.Begin();
					TString* itEndString = BindStringArray.End();
					for (; itSubString != itEndString; ++itSubString)
					{
						const TScriptBind* pBind = m_BindList.FindScriptBind(itSubString->GetBufPtr());
						if (pBind)
						{
							if (!pBind->m_bLoadSequence)
							{
								bLoadSequence = false;
								break;
							}
						}
						else
						{
							Warning(WARNING_Scripting, TString("scriptbind substring \"%s\" for sequence \"%s\" is not found in ScriptBinds.xml and will be ignored!", itSubString->GetBufPtr(), pSequence->GetName()));
						}
					}

					if (bLoadSequence)
						break;
				}
			}
		}
	}

	return bLoadSequence;
}



















































































































































































































void TScriptBindNameList::AddName(const char* pszName) // FUNCTION: SHH 0x11190ca0
{
	TString strName(pszName);
	strName.ToLower();
	m_NameList.AddUnique(strName);
}


bool TScriptBindNameList::ContainsName(const char* pszName, unsigned int ulTestLength) const // FUNCTION: SHH 0x11190d30
{
	TString strName(pszName);
	strName.ToLower();


	if (ulTestLength > 0)
	{
		// BUG: The original treats a differing prefix as a match.
		for (const TString* pName = m_NameList.Begin(); pName != m_NameList.End(); ++pName)
		{
			if (StrNCmp(pName->GetBufPtr(), strName.GetBufPtr(), ulTestLength))
				return true;
		}
		return false;
	}
	else
		return m_NameList.Contains(strName);
}




void TScriptBindNameIDList::AddName(const TIDString& idName) // FUNCTION: SHH 0x11190e40
{
	m_NameList.AddUnique(idName);
}


bool TScriptBindNameIDList::ContainsName(const TIDString& idName) const // FUNCTION: SHH 0x11190e80
{
	return m_NameList.Contains(idName);
}






TInteractiveMeshScriptBind::TInteractiveMeshScriptBind() // FUNCTION: SHH 0x11190ea0
{

}

void TInteractiveMeshScriptBind::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x11190ef0
{
	f.XML_Attr("SequenceName", m_idsSequenceName);
	f.XML_ChildValueList("BindName", m_dBindName);
}




TInteractiveMeshScriptBindsXML::TInteractiveMeshScriptBindsXML() // FUNCTION: SHH 0x11190f40
{

}

void TInteractiveMeshScriptBindsXML::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x11190f60
{
	f.XML_ElementList("SequenceBindsIMS", m_dBind, INT_MAX);
}

TInteractiveMeshScriptBind* TInteractiveMeshScriptBindsXML::FindScriptBind(const TIDString& idsSequence) // FUNCTION: SHH 0x11190fa0
{
	for (unsigned int i = 0, nBinds = m_dBind.Length(); i < nBinds; ++i)
	{
		if (m_dBind[i].m_idsSequenceName == idsSequence)
			return &m_dBind[i];
	}

	TInteractiveMeshScriptBind* pBind = &m_dBind.AddAndGet(TInteractiveMeshScriptBind());
	pBind->m_idsSequenceName = idsSequence;
	return pBind;
}

TInteractiveMeshScriptBind* TScriptBindSystem::GetIMSScriptBind(const TIDString& idsSequenceName) // FUNCTION: SHH 0x11191140
{
	for (unsigned int i = 0, nBinds = m_bindsXML.m_dBind.Length(); i < nBinds; ++i)
	{
		TInteractiveMeshScriptBind* pBind = &m_bindsXML.m_dBind[i];

		if (pBind->m_idsSequenceName == idsSequenceName)
			return pBind;
	}

	return 0;
}


// FUNCTION: SHH 0x11191c90 ??0?$TArray@UTInteractiveMeshScriptBind@@@@QAE@XZ
template TArray<TInteractiveMeshScriptBind>::TArray();
// FUNCTION: SHH 0x11193c80 ??1?$TArray@UTAnimBind@@@@UAE@XZ
template TArray<TAnimBind>::~TArray();
// FUNCTION: SHH 0x11193d80 ?OnHeapSwitch@?$TArray@UTAnimBind@@@@UAEXXZ
template void TArray<TAnimBind>::OnHeapSwitch();
// FUNCTION: SHH 0x11193dc0 ?OnHeapReset@?$TArray@UTAnimBind@@@@UAEXXZ
template void TArray<TAnimBind>::OnHeapReset();
// FUNCTION: SHH 0x111940d0 ?At@?$TArray@UTInteractiveMeshScriptBind@@@@QAEAAUTInteractiveMeshScriptBind@@H@Z
template TInteractiveMeshScriptBind& TArray<TInteractiveMeshScriptBind>::At(int);
// FUNCTION: SHH 0x111941c0 ?Add@?$TArray@UTInteractiveMeshScriptBind@@@@QAEHABUTInteractiveMeshScriptBind@@@Z
template int TArray<TInteractiveMeshScriptBind>::Add(TInteractiveMeshScriptBind const&);
// FUNCTION: SHH 0x11195ec0 ?At@?$TArray@UTAnimBind@@@@QAEAAUTAnimBind@@H@Z
template TAnimBind& TArray<TAnimBind>::At(int);
// FUNCTION: SHH 0x11195fb0 ?Add@?$TArray@UTAnimBind@@@@QAEHABUTAnimBind@@@Z
template int TArray<TAnimBind>::Add(TAnimBind const&);
// FUNCTION: SHH 0x11196170 ??$Destroy@PAUTAnimBind@@@opt@@YAXPAUTAnimBind@@0@Z
template void opt::Destroy<TAnimBind*>(TAnimBind*, TAnimBind*);
// FUNCTION: SHH 0x11196770 ?SetLength@?$TArray@UTScriptBind@@@@QAEXHABUTScriptBind@@@Z
template void TArray<TScriptBind>::SetLength(int, TScriptBind const&);
// FUNCTION: SHH 0x11196990 ?SetLength@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXHABUTInteractiveMeshScriptBind@@@Z
template void TArray<TInteractiveMeshScriptBind>::SetLength(int, TInteractiveMeshScriptBind const&);
// FUNCTION: SHH 0x11196b10 ?Expand@?$TArray@UTInteractiveMeshScriptBind@@@@AAEXH@Z
template void TArray<TInteractiveMeshScriptBind>::Expand(int);
// FUNCTION: SHH 0x11196bb0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshScriptBind@@@@AAEXXZ
template void TArray<TInteractiveMeshScriptBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x11197440 ?Expand@?$TArray@UTAnimBind@@@@AAEXH@Z
template void TArray<TAnimBind>::Expand(int);
// FUNCTION: SHH 0x111974e0 ?MoveToNewBuffer@?$TArray@UTAnimBind@@@@AAEXXZ
template void TArray<TAnimBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x111975d0 ?Reset@?$TArray@UTScriptBind@@@@QAEXXZ
template void TArray<TScriptBind>::Reset();
// FUNCTION: SHH 0x11197740 ?Reset@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXXZ
template void TArray<TInteractiveMeshScriptBind>::Reset();
// FUNCTION: SHH 0x11197890 ?Erase@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXPAUTInteractiveMeshScriptBind@@0@Z
template void TArray<TInteractiveMeshScriptBind>::Erase(TInteractiveMeshScriptBind*, TInteractiveMeshScriptBind*);
// FUNCTION: SHH 0x11197990 ?SetAllocLength@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXH@Z
template void TArray<TInteractiveMeshScriptBind>::SetAllocLength(int);
// FUNCTION: SHH 0x11197b00 ?Allocate@?$TArray@UTInteractiveMeshScriptBind@@@@CAPAUTInteractiveMeshScriptBind@@H@Z
template TInteractiveMeshScriptBind* TArray<TInteractiveMeshScriptBind>::Allocate(int);
// FUNCTION: SHH 0x11197f80 ?SetAllocLength@?$TArray@UTAnimBind@@@@QAEXH@Z
template void TArray<TAnimBind>::SetAllocLength(int);
// FUNCTION: SHH 0x11198160 ?Allocate@?$TArray@UTAnimBind@@@@CAPAUTAnimBind@@H@Z
template TAnimBind* TArray<TAnimBind>::Allocate(int);
// FUNCTION: SHH 0x111981b0 ??$Add@PBUTScriptBind@@@?$TArray@UTScriptBind@@@@QAEXPBUTScriptBind@@0@Z
template void TArray<TScriptBind>::Add<TScriptBind const*>(TScriptBind const*, TScriptBind const*);
// FUNCTION: SHH 0x111981f0 ??$Add@PBUTInteractiveMeshScriptBind@@@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXPBUTInteractiveMeshScriptBind@@0@Z
template void TArray<TInteractiveMeshScriptBind>::Add<TInteractiveMeshScriptBind const*>(TInteractiveMeshScriptBind const*, TInteractiveMeshScriptBind const*);
// FUNCTION: SHH 0x111985f0 ?Erase@?$TArray@UTAnimBind@@@@QAEXPAUTAnimBind@@0@Z
template void TArray<TAnimBind>::Erase(TAnimBind*, TAnimBind*);
// FUNCTION: SHH 0x11194090 ??_E?$TArray@UTAnimBind@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111976b0 ?Add@?$TArray@UTScriptBind@@@@QAEXABU1@@Z
template void TArray<TScriptBind>::Add(TArray<TScriptBind> const&);
// FUNCTION: SHH 0x11197800 ?Add@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshScriptBind>::Add(TArray<TInteractiveMeshScriptBind> const&);
// FUNCTION: SHH 0x11196690 ??4?$TArray@UTScriptBind@@@@QAEAAU0@ABU0@@Z
template TArray<TScriptBind>& TArray<TScriptBind>::operator=(TArray<TScriptBind> const&);
// FUNCTION: SHH 0x111968b0 ??4?$TArray@UTInteractiveMeshScriptBind@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshScriptBind>& TArray<TInteractiveMeshScriptBind>::operator=(TArray<TInteractiveMeshScriptBind> const&);
// FUNCTION: SHH 0x11194420 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x111945d0 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x11194710 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x111961d0 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x11196390 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x111964c0 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x11191c10 ??1TAnimBind@@QAE@XZ
// FUNCTION: SHH 0x11191c30 ??1TInteractiveMeshScriptBind@@QAE@XZ
// FUNCTION: SHH 0x11191d10 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTScriptBind@@@@H@Z
// FUNCTION: SHH 0x11193e90 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z






// FUNCTION: SHH 0x11194a80 ??$XML_DeserializeDelegate@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TInteractiveMeshScriptBindsXML>(const char*, TInteractiveMeshScriptBindsXML&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x11194fc0 ??$XML_SerializeBinaryOnlyIfNeeded@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SAXAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TInteractiveMeshScriptBindsXML>(TInteractiveMeshScriptBindsXML&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x111954d0 ??$XML_DeserializeDelegate@UTScriptBindSystem@@@TXMLDataLoader@@SA_NPBDAAUTScriptBindSystem@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TScriptBindSystem>(const char*, TScriptBindSystem&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x11195a50 ??$XML_SerializeBinaryOnlyIfNeeded@UTScriptBindSystem@@@TXMLDataLoader@@SAXAAUTScriptBindSystem@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TScriptBindSystem>(TScriptBindSystem&, const TFileName&, unsigned int);





// FUNCTION: SHH 0x11197330 ??$Serialize@UTScriptBindSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTScriptBindSystem@@AAUTArchive@@@Z
// FUNCTION: SHH 0x11197b50 ??$UninitializedCopy@PAUTInteractiveMeshScriptBind@@PAU1@@opt@@YAXPAUTInteractiveMeshScriptBind@@00@Z


// FUNCTION: SHH 0x11197e20 ??$Serialize@UTScriptBindSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@AAUTArchive@@@Z
// FUNCTION: SHH 0x11198230 ??$Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyFormatter@@AAEXPBDAAUTInteractiveMeshScriptBindsXML@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH 0x11198410 ??$Deserialize@UTScriptBindSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTScriptBindSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH 0x111986e0 ??$Move@PAUTAnimBind@@PAU1@@opt@@YAXPAUTAnimBind@@00@Z
// FUNCTION: SHH 0x111987a0 ??$MoveOpt@PAUTInteractiveMeshScriptBind@@PAU1@@detail@opt@@YAXPAUTInteractiveMeshScriptBind@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x11191f10 ??$XML_Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TInteractiveMeshScriptBindsXML>(const char*, TInteractiveMeshScriptBindsXML&, const TFileName&, bool);
// FUNCTION: SHH 0x11192cd0 ??$XML_Deserialize@UTScriptBindSystem@@@TXMLDataLoader@@SA_NPBDAAUTScriptBindSystem@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TScriptBindSystem>(const char*, TScriptBindSystem&, const TFileName&, bool);
// FUNCTION: SHH 0x11193a90 ??$XML_SerializeBinary@UTScriptBindSystem@@@TXMLDataLoader@@SA_NAAUTScriptBindSystem@@ABUTFileName@@@Z
template bool TXMLDataLoader::XML_SerializeBinary<TScriptBindSystem>(TScriptBindSystem&, const TFileName&);
// FUNCTION: SHH 0x111948e0 ??$Res_DeserializeBinary@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TInteractiveMeshScriptBindsXML>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x11194e00 ??$Res_DeserializeText@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The current XML templates do not emit the retail symbol.
template void* TXMLDataLoader::Res_DeserializeText<TInteractiveMeshScriptBindsXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x11195330 ??$Res_DeserializeBinary@UTScriptBindSystem@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TScriptBindSystem>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x11195890 ??$Res_DeserializeText@UTScriptBindSystem@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The current XML templates do not emit the retail symbol.
template void* TXMLDataLoader::Res_DeserializeText<TScriptBindSystem>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x11195dc0 ??$XML_SerializeBinary@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTScriptBindSystem@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TScriptBindSystem>(TScriptBindSystem&, TArchive&);
// FUNCTION: SHH 0x11196c30 ??$XML_DeserializeBinary@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInteractiveMeshScriptBindsXML@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TInteractiveMeshScriptBindsXML>(TInteractiveMeshScriptBindsXML&, TArchive&);
// FUNCTION: SHH 0x11196e80 ??$XML_DeserializeText@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInteractiveMeshScriptBindsXML@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // The current XML templates do not emit the retail symbol.
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TInteractiveMeshScriptBindsXML>(char const*, TInteractiveMeshScriptBindsXML&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x11196fb0 ??$XML_DeserializeBinary@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTScriptBindSystem@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TScriptBindSystem>(TScriptBindSystem&, TArchive&);
// FUNCTION: SHH 0x11197200 ??$XML_DeserializeText@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTScriptBindSystem@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // The current XML templates do not emit the retail symbol.
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TScriptBindSystem>(char const*, TScriptBindSystem&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x11197c40 ??$XML_DeserializeText@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInteractiveMeshScriptBindsXML@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // The shared XML template still differs in its inlined serialization and frame.
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TInteractiveMeshScriptBindsXML>(const char*, TInteractiveMeshScriptBindsXML&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x11197d30 ??$XML_DeserializeText@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTScriptBindSystem@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TScriptBindSystem>(const char*, TScriptBindSystem&, TTextReader&, TSaxParserInterface*);
