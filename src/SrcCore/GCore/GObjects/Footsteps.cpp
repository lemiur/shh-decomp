#include "Footsteps.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "IFXHandleManager.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>

















void TFootstepManager::TFootstepRules::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10593c10
{

	f.XML_ElementList("RuleSet", m_ruleSets, INT_MAX);
	if (f.XML_IsReading())
	{
		for (int i = 0; i < m_ruleSets.Length(); ++i)
		{
			if (m_ruleSets.At(i).ContainsMaterial(TIDString("Default")))
			{
				m_pDefaultRuleSet = &m_ruleSets.At(i);
				break;
			}
		}
	}
}



void TFootstepManager::TFootstepRules::Init(TFootstepManager* pManager) // STUB: SHH 0x10593d50
{
	if (!m_initialized)
	{

		m_initialized = true;
		for (int i = 0; i < m_ruleSets.Length(); ++i)
			m_ruleSets.At(i).Init(pManager);
	}
}





























void TFootstepManager::TFootstepRules::TRuleSet::Init(TFootstepManager* pManager) // FUNCTION: SHH 0x10593ec0
{
	for (int i = 0; i < m_rules.Length(); ++i)
		m_rules.At(i).Init(pManager);
}





















void TFootstepManager::TFootstepRules::TRuleSet::TRule::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x105940b0
{
	f.XML_Attr("Sound", m_soundCueName);
	f.XML_Attr("FX", m_fxId);
	f.XML_Attr("Type", m_type);
	f.XML_Attr("Option", m_option);
	f.XML_Attr("Platform", m_platform);
}

















void TFootstepManager::TFootstepRules::TRuleSet::TMaterial::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x105941d0
{
	f.XML_Attr("Name", mName);
}















































































































































































void TFootstepManager::StopLooping(const char* id) // FUNCTION: SHH 0x10594f20
{
}













































































struct TFXHandle;

// FUNCTION: SHH 0x105962b0 ?Clear@?$TArray@PAUTFXHandle@@@@QAEXXZ
// FUNCTION: SHH 0x10597220 ??Eiterator@?$THash@PAUTFXHandle@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10597290 ??Eiterator@?$THash@PAUTFXHandle@@@@QAEAAU01@XZ

template void TArray<TFXHandle*>::Clear();
template THash<TFXHandle*>::iterator THash<TFXHandle*>::iterator::operator++(int);
template THash<TFXHandle*>::iterator& THash<TFXHandle*>::iterator::operator++();
// FUNCTION: SHH 0x105960a0 ??1?$THash@PAUTFXHandle@@@@QAE@XZ
template THash<TFXHandle*>::~THash();
// FUNCTION: SHH 0x10596210 ?Clear@?$THash@PAUTFXHandle@@@@QAEXXZ
template void THash<TFXHandle*>::Clear();
// FUNCTION: SHH 0x105971d0 ??0iterator@?$THash@PAUTFXHandle@@@@QAE@PBU1@@Z
template THash<TFXHandle*>::iterator::iterator(THash<TFXHandle*> const*);
// FUNCTION: SHH 0x10598040 ?FreeNode@?$THash@PAUTFXHandle@@@@IAEXPAUTHashNode@1@@Z
template void THash<TFXHandle*>::FreeNode(THash<TFXHandle*>::THashNode*);

// FUNCTION: SHH 0x10596020 ??0?$THash@PAUTFXHandle@@@@QAE@I@Z
template THash<TFXHandle*>::THash(unsigned int);

struct TFXHandle;
// STUB: SHH 0x105960f0 ?Insert@?$THash@PAUTFXHandle@@@@QAE_NIPAUTFXHandle@@@Z
template bool THash<TFXHandle*>::Insert(unsigned int, TFXHandle*);
// STUB: SHH 0x10597d20 ?SetDivisor@?$THash@PAUTFXHandle@@@@QAEXI@Z
template void THash<TFXHandle*>::SetDivisor(unsigned int);


// FUNCTION: SHH 0x10595d20 ?Remove@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE_NH@Z
template bool TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Remove(int);
// FUNCTION: SHH 0x10595d90 ??0?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet>::TArray();
// FUNCTION: SHH 0x10595e10 ??1?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet>::~TArray();
// FUNCTION: SHH 0x10595f10 ?OnHeapSwitch@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::OnHeapSwitch();
// FUNCTION: SHH 0x10595f50 ?OnHeapReset@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::OnHeapReset();
// FUNCTION: SHH 0x10597360 ?At@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TRule& TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::At(int);
// FUNCTION: SHH 0x10597450 ?Erase@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Erase(TFootstepManager::TFootstepRules::TRuleSet::TRule*, TFootstepManager::TFootstepRules::TRuleSet::TRule*);
// FUNCTION: SHH 0x10597530 ??$Destroy@PAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@opt@@YAXPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void opt::Destroy<TFootstepManager::TFootstepRules::TRuleSet::TRule*>(TFootstepManager::TFootstepRules::TRuleSet::TRule*, TFootstepManager::TFootstepRules::TRuleSet::TRule*);
// FUNCTION: SHH 0x10597590 ?At@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QBEABUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TMaterial const& TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::At(int)const ;
// FUNCTION: SHH 0x10597680 ?At@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAUTRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet& TArray<TFootstepManager::TFootstepRules::TRuleSet>::At(int);
// FUNCTION: SHH 0x10597770 ??$Destroy@PAUTRuleSet@TFootstepRules@TFootstepManager@@@opt@@YAXPAUTRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void opt::Destroy<TFootstepManager::TFootstepRules::TRuleSet*>(TFootstepManager::TFootstepRules::TRuleSet*, TFootstepManager::TFootstepRules::TRuleSet*);
// FUNCTION: SHH 0x10597820 ??1?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::~TArray();
// FUNCTION: SHH 0x10597920 ?OnHeapSwitch@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::OnHeapSwitch();
// FUNCTION: SHH 0x10597960 ?OnHeapReset@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::OnHeapReset();
// FUNCTION: SHH 0x10597a30 ??1?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::~TArray();
// FUNCTION: SHH 0x10597b30 ?OnHeapSwitch@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::OnHeapSwitch();
// FUNCTION: SHH 0x10597b70 ?OnHeapReset@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::OnHeapReset();
// FUNCTION: SHH 0x10597cc0 ??$Destroy@PAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@opt@@YAXPAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void opt::Destroy<TFootstepManager::TFootstepRules::TRuleSet::TMaterial*>(TFootstepManager::TFootstepRules::TRuleSet::TMaterial*, TFootstepManager::TFootstepRules::TRuleSet::TMaterial*);
// FUNCTION: SHH 0x105980d0 ??$XML_ElementList@UTRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet>&, int);
// FUNCTION: SHH 0x105982a0 ??$XML_ElementList@UTRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet>&, int);
// FUNCTION: SHH 0x10598410 ??$XML_ElementList@UTRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet>&, int);
// FUNCTION: SHH 0x105985e0 ??$XML_ElementList@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TRule>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>&, int);
// FUNCTION: SHH 0x10598820 ??$XML_ElementList@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TRule>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>&, int);
// FUNCTION: SHH 0x10598940 ??$XML_ElementList@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TRule>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>&, int);
// FUNCTION: SHH 0x10598b10 ??$XML_ElementList@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>&, int);
// FUNCTION: SHH 0x10598ca0 ??$XML_ElementList@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>&, int);
// FUNCTION: SHH 0x10598dc0 ??$XML_ElementList@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>(TXMLPropertyFormatter&, char const*, TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>&, int);
// FUNCTION: SHH 0x10599830 ??0?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::TArray();
// FUNCTION: SHH 0x105998b0 ?SetLength@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXHABUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::SetLength(int, TFootstepManager::TFootstepRules::TRuleSet::TRule const&);
// FUNCTION: SHH 0x105999f0 ??0?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@XZ
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::TArray();
// FUNCTION: SHH 0x10599a70 ?SetLength@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXHABUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::SetLength(int, TFootstepManager::TFootstepRules::TRuleSet::TMaterial const&);
// FUNCTION: SHH 0x10599b80 ?SetLength@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEXHABUTRuleSet@TFootstepRules@TFootstepManager@@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::SetLength(int, TFootstepManager::TFootstepRules::TRuleSet const&);
// FUNCTION: SHH 0x1059a0d0 ??0?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::TArray(TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule> const&);
// FUNCTION: SHH 0x1059a1a0 ?Add@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEHABUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template int TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Add(TFootstepManager::TFootstepRules::TRuleSet::TRule const&);
// FUNCTION: SHH 0x1059a360 ?SetAllocLength@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::SetAllocLength(int);
// FUNCTION: SHH 0x1059a4d0 ?Expand@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Expand(int);
// FUNCTION: SHH 0x1059a570 ??0?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAE@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::TArray(TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial> const&);
// FUNCTION: SHH 0x1059a640 ?At@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TMaterial& TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::At(int);
// FUNCTION: SHH 0x1059a730 ?Add@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEHABUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@Z
template int TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Add(TFootstepManager::TFootstepRules::TRuleSet::TMaterial const&);
// FUNCTION: SHH 0x1059a8e0 ?Erase@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Erase(TFootstepManager::TFootstepRules::TRuleSet::TMaterial*, TFootstepManager::TFootstepRules::TRuleSet::TMaterial*);
// FUNCTION: SHH 0x1059a9d0 ?SetAllocLength@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::SetAllocLength(int);
// FUNCTION: SHH 0x1059aba0 ?Expand@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Expand(int);
// FUNCTION: SHH 0x1059ac40 ?Add@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEHABUTRuleSet@TFootstepRules@TFootstepManager@@@Z
template int TArray<TFootstepManager::TFootstepRules::TRuleSet>::Add(TFootstepManager::TFootstepRules::TRuleSet const&);
// FUNCTION: SHH 0x1059aee0 ?Erase@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPAUTRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::Erase(TFootstepManager::TFootstepRules::TRuleSet*, TFootstepManager::TFootstepRules::TRuleSet*);
// FUNCTION: SHH 0x1059afe0 ?SetAllocLength@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@QAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::SetAllocLength(int);
// FUNCTION: SHH 0x1059b190 ?Expand@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@AAEXH@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::Expand(int);
// FUNCTION: SHH 0x1059b570 ??4?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAU0@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>& TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::operator=(TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule> const&);
// FUNCTION: SHH 0x1059b650 ?Add@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXABU1@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Add(TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule> const&);
// FUNCTION: SHH 0x1059b6e0 ?Allocate@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@CAPAUTRule@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TRule* TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Allocate(int);
// FUNCTION: SHH 0x1059b730 ?MoveToNewBuffer@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::MoveToNewBuffer();
// FUNCTION: SHH 0x1059b870 ??4?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEAAU0@ABU0@@Z
template TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>& TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::operator=(TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial> const&);
// FUNCTION: SHH 0x1059b950 ?Add@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXABU1@@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Add(TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial> const&);
// FUNCTION: SHH 0x1059b9e0 ?Allocate@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@CAPAUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet::TMaterial* TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Allocate(int);
// FUNCTION: SHH 0x1059ba30 ?MoveToNewBuffer@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@AAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::MoveToNewBuffer();
// FUNCTION: SHH 0x1059bbc0 ?Allocate@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@CAPAUTRuleSet@TFootstepRules@TFootstepManager@@H@Z
template TFootstepManager::TFootstepRules::TRuleSet* TArray<TFootstepManager::TFootstepRules::TRuleSet>::Allocate(int);
// FUNCTION: SHH 0x1059bc10 ?MoveToNewBuffer@?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@AAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x1059bd70 ?Reset@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Reset();
// FUNCTION: SHH 0x1059be30 ??$Add@PBUTRule@TRuleSet@TFootstepRules@TFootstepManager@@@?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPBUTRule@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TRule>::Add<TFootstepManager::TFootstepRules::TRuleSet::TRule const*>(TFootstepManager::TFootstepRules::TRuleSet::TRule const*, TFootstepManager::TFootstepRules::TRuleSet::TRule const*);
// FUNCTION: SHH 0x1059bf30 ?Reset@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXXZ
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Reset();
// FUNCTION: SHH 0x1059bff0 ??$Add@PBUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@QAEXPBUTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@0@Z
template void TArray<TFootstepManager::TFootstepRules::TRuleSet::TMaterial>::Add<TFootstepManager::TFootstepRules::TRuleSet::TMaterial const*>(TFootstepManager::TFootstepRules::TRuleSet::TMaterial const*, TFootstepManager::TFootstepRules::TRuleSet::TMaterial const*);
// FUNCTION: SHH 0x10597190 ??_G?$TArray@UTRuleSet@TFootstepRules@TFootstepManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10597c40 ??_G?$TArray@UTRule@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10597c80 ??_E?$TArray@UTMaterial@TRuleSet@TFootstepRules@TFootstepManager@@@@UAEPAXI@Z
