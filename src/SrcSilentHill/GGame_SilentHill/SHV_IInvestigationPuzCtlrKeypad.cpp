#include "SHV_IInvestigationPuzCtlrKeypad.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"





INSTANCE_IMPLEMENT(IInvestigationPuzzle_Keypad, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e82ef0 // FUNCTION: SHH 0x10e82f00 // FUNCTION: SHH 0x10e82f10 // FUNCTION: SHH 0x10e82f20 // FUNCTION: SHH 0x10e82f30



// GLOBAL: SHH 0x11def83c
TArray<TString> IInvestigationPuzzle_Keypad::s_dVariableArray;









IInvestigationPuzzle_Keypad::IInvestigationPuzzle_Keypad() // STUB: SHH 0x10e82f70 // Open. The current body emits different instructions or relocation targets.
	: m_textOffset(0.0f, 0.0f, 0.0f), m_textHeightScale(1.0f), m_textWidthScale(1.0f),
	  m_solutionEntered(""), m_pHighlightedButton(0), m_pButton(0), m_bButtonDown(false), m_timer(0.0f),
	  m_bSolutionTimerStarted(false), m_bInAction(false), m_bColorTextForFailure(false), m_ActionTimer(0.0f)
{
	m_pXMLData = new TXMLKeypadPuzzleControllerData;
	m_pXMLData->SetFocusPointType(TYPE_PUZZLE_KEYPAD);
	unk331 = true;
	if (TGO::RunningEditor() && s_dVariableArray.IsEmpty())
		s_dVariableArray.Add(TString("None"));
}




IInvestigationPuzzle_Keypad::~IInvestigationPuzzle_Keypad() // FUNCTION: SHH 0x10e831c0
{
	delete m_pXMLData;
	m_pXMLData = 0;
}


















































































































































































bool IInvestigationPuzzle_Keypad::TestForSolution() // FUNCTION: SHH 0x10e843d0
{
	return m_bSolved;
}





























void IInvestigationPuzzle_Keypad::Start() // FUNCTION: SHH 0x10e844c0
{
	if (m_bSolved)
		return;
	Parent::Start();
}





































































































































































































































































































































































































void IInvestigationPuzzle_Keypad::Ghost() // FUNCTION: SHH 0x10e86010
{
	GhostButtons(true);
}

void IInvestigationPuzzle_Keypad::UnGhost() // FUNCTION: SHH 0x10e86030
{
	GhostButtons(false);
}


























































void TXMLKeypadPuzzleControllerData::Clear() // STUB: SHH 0x10e86770 // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
{
	TXMLPuzzleControllerData::Clear();
	m_buttons.Clear();
}
























































































































bool TXMLKeypadPuzzleControllerData::ValidatePuzzleData() // STUB: SHH 0x10e87300 // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
{
	for (int i = m_buttons.Length() - 1; i >= 0; --i)
	{
		if (!m_buttons.At(i).ValidateData())
			return false;
	}
	return TXMLPuzzleControllerData::ValidatePuzzleData();
}












































TXMLKeypadButton* TXMLKeypadPuzzleControllerData::GetButton(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e87a40
{
	for (int i = m_buttons.Length() - 1; i >= 0; --i)
	{
		if (m_buttons.At(i).m_location == location)
			return &m_buttons.At(i);
	}
	return 0;
}









void TXMLKeypadButton::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e87ae0 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("ButtonValue", m_buttonValue);
	f.XML_Attr("SoundName", m_soundName);
	f.XML_Element("puzzles:Location", m_location, 0, "id");
}

// FUNCTION: SHH 0x10e89b60 ??0?$TArray@UTXMLKeypadButton@@@@QAE@XZ
template TArray<TXMLKeypadButton>::TArray();
// STUB: SHH 0x10e89be0 ??1?$TArray@UTXMLKeypadButton@@@@UAE@XZ // Open. The inline keypad-button destructor body is needed for the retail template expansion.
template TArray<TXMLKeypadButton>::~TArray();
// STUB: SHH 0x10e89ce0 ?Clear@?$TArray@UTXMLKeypadButton@@@@QAEXXZ // Open. The inline keypad-button destructor body is needed for the retail template expansion.
template void TArray<TXMLKeypadButton>::Clear();
// FUNCTION: SHH 0x10e89d70 ?OnHeapSwitch@?$TArray@UTXMLKeypadButton@@@@UAEXXZ
template void TArray<TXMLKeypadButton>::OnHeapSwitch();
// STUB: SHH 0x10e89db0 ?OnHeapReset@?$TArray@UTXMLKeypadButton@@@@UAEXXZ // Open. The inline keypad-button destructor body is needed for the retail template expansion.
template void TArray<TXMLKeypadButton>::OnHeapReset();
// FUNCTION: SHH 0x10e8a210 ?At@?$TArray@UTXMLKeypadButton@@@@QAEAAUTXMLKeypadButton@@H@Z
template TXMLKeypadButton& TArray<TXMLKeypadButton>::At(int);
// STUB: SHH 0x10e8a310 ??$Destroy@PAUTXMLKeypadButton@@@opt@@YAXPAUTXMLKeypadButton@@0@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
template void opt::Destroy<TXMLKeypadButton*>(TXMLKeypadButton*, TXMLKeypadButton*);
// STUB: SHH 0x10e8a460 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLKeypadButton>(TXMLPropertyFormatter&, char const*, TArray<TXMLKeypadButton>&, int);
// STUB: SHH 0x10e8a700 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLKeypadButton>(TXMLPropertyFormatter&, char const*, TArray<TXMLKeypadButton>&, int);
// FUNCTION: SHH 0x10e8a860 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLKeypadButton>(TXMLPropertyFormatter&, char const*, TArray<TXMLKeypadButton>&, int);
// STUB: SHH 0x10e8aa30 ?SetLength@?$TArray@UTXMLKeypadButton@@@@QAEXHABUTXMLKeypadButton@@@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
template void TArray<TXMLKeypadButton>::SetLength(int, TXMLKeypadButton const&);
// STUB: SHH 0x10e8ac80 ?Add@?$TArray@UTXMLKeypadButton@@@@QAEHABUTXMLKeypadButton@@@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
template int TArray<TXMLKeypadButton>::Add(TXMLKeypadButton const&);
// STUB: SHH 0x10e8aef0 ?Erase@?$TArray@UTXMLKeypadButton@@@@QAEXPAUTXMLKeypadButton@@0@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
template void TArray<TXMLKeypadButton>::Erase(TXMLKeypadButton*, TXMLKeypadButton*);
// STUB: SHH 0x10e8aff0 ?SetAllocLength@?$TArray@UTXMLKeypadButton@@@@QAEXH@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
template void TArray<TXMLKeypadButton>::SetAllocLength(int);
// FUNCTION: SHH 0x10e8b170 ?Expand@?$TArray@UTXMLKeypadButton@@@@AAEXH@Z
template void TArray<TXMLKeypadButton>::Expand(int);
// FUNCTION: SHH 0x10e8b2f0 ?Allocate@?$TArray@UTXMLKeypadButton@@@@CAPAUTXMLKeypadButton@@H@Z
template TXMLKeypadButton* TArray<TXMLKeypadButton>::Allocate(int);
// STUB: SHH 0x10e8b340 ?MoveToNewBuffer@?$TArray@UTXMLKeypadButton@@@@AAEXXZ // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
template void TArray<TXMLKeypadButton>::MoveToNewBuffer();
// STUB: SHH 0x10e8a1d0 ??_G?$TArray@UTXMLKeypadButton@@@@UAEPAXI@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.

// STUB: SHH 0x10e8a370 ??1TXMLKeypadButton@@QAE@XZ // Open. The owning mesh pointer requires the full TGMMesh declaration for virtual deletion.
// FUNCTION: SHH 0x10e8a630 ??0TXMLKeypadButton@@QAE@XZ
// STUB: SHH 0x10e8ab80 ??0TXMLKeypadButton@@QAE@ABU0@@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e8b210 ??4TXMLKeypadButton@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10e89370 ??0TXMLKeypadPuzzleControllerData@@QAE@XZ // Requires a construction site in the script object.
// STUB: SHH 0x10e89610 ??_ETXMLKeypadPuzzleControllerData@@UAEPAXI@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// STUB: SHH 0x10e89650 ??1TXMLKeypadPuzzleControllerData@@UAE@XZ // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.

// FUNCTION: SHH 0x10e89920 ??_EIInvestigationPuzzle_Keypad@@UAEPAXI@Z
// FUNCTION: SHH 0x10e8b560 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e8b6e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e8b710 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e8b8b0 ??_G?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@UAEPAXI@Z


// STUB: SHH 0x10e89fd0 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z // Open. The keypad controller XML serializer must emit this formatter instantiation.
// STUB: SHH 0x10e8b3c0 ??$UninitializedCopy@PAUTXMLKeypadButton@@PAU1@@opt@@YAXPAUTXMLKeypadButton@@00@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// STUB: SHH 0x10e8b490 ??$MoveOpt@PAUTXMLKeypadButton@@PAU1@@detail@opt@@YAXPAUTXMLKeypadButton@@00U?$IsPODTag@$0A@@01@@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
