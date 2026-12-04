#include "TWeaponManager.h"
#include "IWeapon.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdAssert.h"
// GLOBAL: SHH 0x11a9845c
TWeaponManager* TWeaponManager::m_instance;




















TWeaponManager::TWeaponManager() : m_precachedAll(false) // FUNCTION: SHH 0x1044ed80
{
}


TWeaponManager::TWeaponManager(const TWeaponManager& copyWpn) // FUNCTION: SHH 0x1044ee10
{
	// NOTE: Retail constructs fresh members and leaves m_precachedAll unset.
}

TWeaponManager::~TWeaponManager() // FUNCTION: SHH 0x1044ee90
{
}


void TWeaponManager::CreateInstance() // FUNCTION: SHH 0x1044ef10
{
	ASSERT(!m_instance);
	m_instance = new TWeaponManager;
}


TWeaponManager* TWeaponManager::GetInstance() // FUNCTION: SHH 0x1044efc0
{
	ASSERT(m_instance);
	return m_instance;
}


void TWeaponManager::DeleteInstance() // FUNCTION: SHH 0x1044f000
{
	if (m_instance)
	{
		delete m_instance;
		m_instance = 0;
	}
}
























void TWeaponManager::PreCache(const char* weaponName) // FUNCTION: SHH 0x1044f1c0
{
	if (!weaponName)
		return;

	IWeapon::PreCache(weaponName);
}







void TWeaponManager::CleanupSingleton() // FUNCTION: SHH 0x1044f1f0
{
	m_CurrentLevelWeapons.Reset();
	m_WeaponsFoundInDirScan.Reset();
	m_CreatedWeapons.Reset();
}













































































































bool TWeaponManager::IsWeaponLoaded(const TString& WeaponName) // FUNCTION: SHH 0x1044f8a0
{
	for (int i = 0; i < m_WeaponsFoundInDirScan.Length(); ++i)
	{
		if (StrICmp(*m_WeaponsFoundInDirScan[i], *WeaponName) == 0)
			return true;
	}
	return false;
}



































int TWeaponManager::GetWeaponEquipType(int idx) // FUNCTION: SHH 0x1044fa80
{
	if (idx == -1)
		return 0;

	if (idx < 0 || idx >= m_CurrentLevelWeapons.Length())
		return 0;

	return m_CurrentLevelWeapons[idx].m_equipType;
}

































TString TWeaponManager::GetWeaponName(int idx) // FUNCTION: SHH 0x1044fd20
{
	TString unk1("");
	if (idx > -1 && idx < m_CurrentLevelWeapons.Length())
		unk1 = m_CurrentLevelWeapons.At(idx).m_name;
	return unk1;
}

































































inline void TPickupLoadRules::TLevelPickups::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("Name", levelName);
	f.XML_ChildValueList("PickupFile", dPickupFilenames);
}





inline void TPickupLoadRules::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementList("Level", dLevelPickups, 256);
}


































int TWeaponManager::GetNumWeapons() const // FUNCTION: SHH 0x104503e0
{
	return m_CurrentLevelWeapons.Length();
}

// FUNCTION: SHH 0x10451cd0 ?Reset@?$TArray@UTWeaponAnimationData@@@@QAEXXZ
template void TArray<TWeaponAnimationData>::Reset();

// FUNCTION: SHH 0x10451520 ??0?$TArray@UTWeaponInfo@@@@QAE@XZ
template TArray<TWeaponInfo>::TArray();
// FUNCTION: SHH 0x104515a0 ??1?$TArray@UTWeaponInfo@@@@UAE@XZ
template TArray<TWeaponInfo>::~TArray();
// FUNCTION: SHH 0x104516a0 ?Clear@?$TArray@UTWeaponInfo@@@@QAEXXZ
template void TArray<TWeaponInfo>::Clear();
// FUNCTION: SHH 0x10451730 ?Reset@?$TArray@UTWeaponInfo@@@@QAEXXZ
template void TArray<TWeaponInfo>::Reset();
// FUNCTION: SHH 0x104517f0 ?OnHeapSwitch@?$TArray@UTWeaponInfo@@@@UAEXXZ
template void TArray<TWeaponInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x10451830 ?OnHeapReset@?$TArray@UTWeaponInfo@@@@UAEXXZ
template void TArray<TWeaponInfo>::OnHeapReset();
// FUNCTION: SHH 0x10451900 ?Add@?$TArray@UTWeaponInfo@@@@QAEHABUTWeaponInfo@@@Z
template int TArray<TWeaponInfo>::Add(TWeaponInfo const&);
// FUNCTION: SHH 0x10451b60 ?InsertAtIndex@?$TArray@UTWeaponInfo@@@@QAEXHABUTWeaponInfo@@@Z
template void TArray<TWeaponInfo>::InsertAtIndex(int, TWeaponInfo const&);
// FUNCTION: SHH 0x10451c60 ?Remove@?$TArray@UTWeaponInfo@@@@QAE_NH@Z
template bool TArray<TWeaponInfo>::Remove(int);
// FUNCTION: SHH 0x10451d90 ??1?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAE@XZ
template TArray<TPickupLoadRules::TLevelPickups>::~TArray();
// FUNCTION: SHH 0x10451e90 ?OnHeapSwitch@?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAEXXZ
template void TArray<TPickupLoadRules::TLevelPickups>::OnHeapSwitch();
// FUNCTION: SHH 0x10451ed0 ?OnHeapReset@?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAEXXZ
template void TArray<TPickupLoadRules::TLevelPickups>::OnHeapReset();
// FUNCTION: SHH 0x10452de0 ?At@?$TArray@UTWeaponInfo@@@@QAEAAUTWeaponInfo@@H@Z
template TWeaponInfo& TArray<TWeaponInfo>::At(int);
// FUNCTION: SHH 0x10453200 ?Erase@?$TArray@UTWeaponInfo@@@@QAEXPAUTWeaponInfo@@0@Z
template void TArray<TWeaponInfo>::Erase(TWeaponInfo*, TWeaponInfo*);
// FUNCTION: SHH 0x10453310 ?Expand@?$TArray@UTWeaponInfo@@@@AAEXH@Z
template void TArray<TWeaponInfo>::Expand(int);
// FUNCTION: SHH 0x104533b0 ?MoveToNewBuffer@?$TArray@UTWeaponInfo@@@@AAEXXZ
template void TArray<TWeaponInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10453470 ??$Destroy@PAUTWeaponInfo@@@opt@@YAXPAUTWeaponInfo@@0@Z
template void opt::Destroy<TWeaponInfo*>(TWeaponInfo*, TWeaponInfo*);
// FUNCTION: SHH 0x10453520 ?At@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEAAUTLevelPickups@TPickupLoadRules@@H@Z
template TPickupLoadRules::TLevelPickups& TArray<TPickupLoadRules::TLevelPickups>::At(int);
// FUNCTION: SHH 0x10453610 ??$Destroy@PAUTLevelPickups@TPickupLoadRules@@@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@0@Z
template void opt::Destroy<TPickupLoadRules::TLevelPickups*>(TPickupLoadRules::TLevelPickups*, TPickupLoadRules::TLevelPickups*);
// FUNCTION: SHH 0x10454110 ?SetAllocLength@?$TArray@UTWeaponInfo@@@@QAEXH@Z
template void TArray<TWeaponInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x104542b0 ?Allocate@?$TArray@UTWeaponInfo@@@@CAPAUTWeaponInfo@@H@Z
template TWeaponInfo* TArray<TWeaponInfo>::Allocate(int);
// FUNCTION: SHH 0x10454300 ??4?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEAAU0@ABU0@@Z
template TArray<TPickupLoadRules::TLevelPickups>& TArray<TPickupLoadRules::TLevelPickups>::operator=(TArray<TPickupLoadRules::TLevelPickups> const&);
// FUNCTION: SHH 0x10454a00 ?Reset@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXXZ
template void TArray<TPickupLoadRules::TLevelPickups>::Reset();
// FUNCTION: SHH 0x10454ac0 ?Add@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXABU1@@Z
template void TArray<TPickupLoadRules::TLevelPickups>::Add(TArray<TPickupLoadRules::TLevelPickups> const&);
// FUNCTION: SHH 0x10454b50 ?Add@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEHABUTLevelPickups@TPickupLoadRules@@@Z
template int TArray<TPickupLoadRules::TLevelPickups>::Add(TPickupLoadRules::TLevelPickups const&);
// FUNCTION: SHH 0x10454df0 ?Erase@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXPAUTLevelPickups@TPickupLoadRules@@0@Z
template void TArray<TPickupLoadRules::TLevelPickups>::Erase(TPickupLoadRules::TLevelPickups*, TPickupLoadRules::TLevelPickups*);
// FUNCTION: SHH 0x10454ef0 ?SetAllocLength@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXH@Z
template void TArray<TPickupLoadRules::TLevelPickups>::SetAllocLength(int);
// FUNCTION: SHH 0x10455060 ?Expand@?$TArray@UTLevelPickups@TPickupLoadRules@@@@AAEXH@Z
template void TArray<TPickupLoadRules::TLevelPickups>::Expand(int);
// FUNCTION: SHH 0x104553d0 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z
// blocked: TXMLPropertyTextStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups> at 13.7% (352 vs 395 bytes)
template void TXMLPropertyTextStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// FUNCTION: SHH 0x104555c0 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z
// blocked: TXMLPropertyBinaryStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups> at 9.3% (259 vs 311 bytes)
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// STUB: SHH 0x10455750 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z
// blocked: TXMLPropertyTextStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups> at 8.7% (362 vs 423 bytes)
template void TXMLPropertyTextStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// STUB: SHH 0x10455960 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z
// blocked: TXMLPropertyBinaryStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups> at 4.4% (106 vs 159 bytes)
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TPickupLoadRules::TLevelPickups>(TXMLPropertyFormatter&, char const*, TArray<TPickupLoadRules::TLevelPickups>&, int);
// FUNCTION: SHH 0x10455a30 ?SetLength@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXHABUTLevelPickups@TPickupLoadRules@@@Z
template void TArray<TPickupLoadRules::TLevelPickups>::SetLength(int, TPickupLoadRules::TLevelPickups const&);
// FUNCTION: SHH 0x10455d40 ?Allocate@?$TArray@UTLevelPickups@TPickupLoadRules@@@@CAPAUTLevelPickups@TPickupLoadRules@@H@Z
template TPickupLoadRules::TLevelPickups* TArray<TPickupLoadRules::TLevelPickups>::Allocate(int);
// FUNCTION: SHH 0x10455d90 ?MoveToNewBuffer@?$TArray@UTLevelPickups@TPickupLoadRules@@@@AAEXXZ
template void TArray<TPickupLoadRules::TLevelPickups>::MoveToNewBuffer();
// FUNCTION: SHH 0x10455e10 ??$Add@PBUTLevelPickups@TPickupLoadRules@@@?$TArray@UTLevelPickups@TPickupLoadRules@@@@QAEXPBUTLevelPickups@TPickupLoadRules@@0@Z
template void TArray<TPickupLoadRules::TLevelPickups>::Add<TPickupLoadRules::TLevelPickups const*>(TPickupLoadRules::TLevelPickups const*, TPickupLoadRules::TLevelPickups const*);
// FUNCTION: SHH 0x10452d60 ??_G?$TArray@UTWeaponInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10452da0 ??_G?$TArray@UTLevelPickups@TPickupLoadRules@@@@UAEPAXI@Z

// STUB: SHH 0x10455f30 ??$Serialize@UTPickupLoadRules@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPickupLoadRules@@AAUTArchive@@@Z // The inlined record serializer has different temporary slots.
template void TXMLPropertyTextStreamWriter::Serialize<TPickupLoadRules>(TXMLPropertyFormatter&, char const*, TPickupLoadRules&, TArchive&);

// FUNCTION: SHH 0x104514a0 ??1TWeaponInfo@@QAE@XZ
// FUNCTION: SHH 0x10454880 ??$Move@PAUTWeaponInfo@@PAU1@@opt@@YAXPAUTWeaponInfo@@00@Z
// FUNCTION: SHH 0x10454d90 ??1TLevelPickups@TPickupLoadRules@@QAE@XZ
// FUNCTION: SHH 0x10455c90 ??$placement_new@UTWeaponInfo@@U1@@@YAPAUTWeaponInfo@@PAXABU0@@Z
// FUNCTION: SHH 0x10455e50 ??$UninitializedCopy@PAUTLevelPickups@TPickupLoadRules@@PAU12@@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@00@Z
// FUNCTION: SHH 0x10456290 ??$MoveOpt@PAUTLevelPickups@TPickupLoadRules@@PAU12@@detail@opt@@YAXPAUTLevelPickups@TPickupLoadRules@@00U?$IsPODTag@$0A@@01@@Z

// STUB: SHH 0x10455260 ??$XML_ElementList@UTLevelPickups@TPickupLoadRules@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTLevelPickups@TPickupLoadRules@@@@H@Z // The formatter dispatcher differs in its assertion path and frame.
template void TXMLPropertyFormatter::XML_ElementList<TPickupLoadRules::TLevelPickups>(const char*, TArray<TPickupLoadRules::TLevelPickups>&, int);

struct TWeaponInfo;
// FUNCTION: SHH 0x10452ed0 ?Insert@?$TArray@UTWeaponInfo@@@@QAEPAUTWeaponInfo@@PAU2@ABU2@@Z
template TWeaponInfo* TArray<TWeaponInfo>::Insert(TWeaponInfo*, TWeaponInfo const&);
// STUB: SHH 0x104536c0 ??$Res_DeserializeBinary@UTPickupLoadRules@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TPickupLoadRules>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10453be0 ??$Res_DeserializeText@UTPickupLoadRules@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TPickupLoadRules>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x104543e0 ??$XML_DeserializeBinary@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPickupLoadRules@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TPickupLoadRules>(TPickupLoadRules&, TArchive&);
// FUNCTION: SHH 0x10454640 ??$XML_DeserializeText@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPickupLoadRules@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TPickupLoadRules>(char const*, TPickupLoadRules&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10454770 ??$XML_SerializeBinary@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPickupLoadRules@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TPickupLoadRules>(TPickupLoadRules&, TArchive&);
// STUB: SHH 0x10455100 ??$Serialize@UTPickupLoadRules@@@TXMLPropertyFormatter@@AAEXPBDAAUTPickupLoadRules@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TPickupLoadRules>(char const*, TPickupLoadRules&, TArchive&);
// FUNCTION: SHH 0x10455ba0 ??$XML_DeserializeText@UTPickupLoadRules@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPickupLoadRules@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TPickupLoadRules>(char const*, TPickupLoadRules&, TTextReader&, TSaxParserInterface*);
// STUB: SHH 0x104560b0 ??$Deserialize@UTPickupLoadRules@@@TXMLPropertyFormatter@@AAEXPBDAAUTPickupLoadRules@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TPickupLoadRules>(char const*, TPickupLoadRules&, TXMLPropNodeLink const*);
