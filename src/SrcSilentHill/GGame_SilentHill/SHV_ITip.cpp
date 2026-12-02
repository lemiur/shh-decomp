#include "SHV_ITip.h"
#include "TXMLPropertyFormatter.h"
#include "StdDynArray.hpp"

namespace _UI { struct TTipIcon; }
namespace _UI { struct TImbeddedTipIcon; }

// FUNCTION: SHH 0x10d6d4c0 ??0?$TArray@PAUTTipIcon@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10d6d540 ??1?$TArray@PAUTTipIcon@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d6d630 ?OnHeapSwitch@?$TArray@PAUTTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d670 ?OnHeapReset@?$TArray@PAUTTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d730 ??0?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10d6d7b0 ??1?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d6d8a0 ?OnHeapSwitch@?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d8e0 ?OnHeapReset@?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d9a0 ?Add@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEHABQAUTImbeddedTipIcon@_UI@@@Z
// FUNCTION: SHH 0x10d6db00 ?Remove@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10d6ded0 ?Clear@?$TArray@PAUTTipIcon@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10d6df50 ?At@?$TArray@PAUTTipIcon@_UI@@@@QAEAAPAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6e040 ?At@?$TArray@PAUTTipIcon@_UI@@@@QBEABQAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6e130 ?Clear@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10d6e1b0 ?At@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEAAPAUTImbeddedTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6e2a0 ?Erase@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXPAPAUTImbeddedTipIcon@_UI@@0@Z
// FUNCTION: SHH 0x10d6e380 ?Expand@?$TArray@PAUTImbeddedTipIcon@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d6e420 ?MoveToNewBuffer@?$TArray@PAUTImbeddedTipIcon@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d6e9f0 ?Add@?$TArray@PAUTTipIcon@_UI@@@@QAEHABQAUTTipIcon@_UI@@@Z
// FUNCTION: SHH 0x10d6eb50 ?SetAllocLength@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d6ed00 ?Allocate@?$TArray@PAUTImbeddedTipIcon@_UI@@@@CAPAPAUTImbeddedTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6ed50 ?Expand@?$TArray@PAUTTipIcon@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d6edf0 ?MoveToNewBuffer@?$TArray@PAUTTipIcon@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d6eea0 ?SetAllocLength@?$TArray@PAUTTipIcon@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d6f050 ?Allocate@?$TArray@PAUTTipIcon@_UI@@@@CAPAPAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6f0a0 ?Erase@?$TArray@PAUTTipIcon@_UI@@@@QAEXPAPAUTTipIcon@_UI@@0@Z

template TArray<_UI::TTipIcon*>::TArray();
template TArray<_UI::TTipIcon*>::~TArray();
template void TArray<_UI::TTipIcon*>::OnHeapSwitch();
template void TArray<_UI::TTipIcon*>::OnHeapReset();
template TArray<_UI::TImbeddedTipIcon*>::TArray();
template TArray<_UI::TImbeddedTipIcon*>::~TArray();
template void TArray<_UI::TImbeddedTipIcon*>::OnHeapSwitch();
template void TArray<_UI::TImbeddedTipIcon*>::OnHeapReset();
template int TArray<_UI::TImbeddedTipIcon*>::Add(_UI::TImbeddedTipIcon* const&);
template bool TArray<_UI::TImbeddedTipIcon*>::Remove(int);
template void TArray<_UI::TTipIcon*>::Clear();
template _UI::TTipIcon*& TArray<_UI::TTipIcon*>::At(int);
template _UI::TTipIcon* const& TArray<_UI::TTipIcon*>::At(int)const ;
template void TArray<_UI::TImbeddedTipIcon*>::Clear();
template _UI::TImbeddedTipIcon*& TArray<_UI::TImbeddedTipIcon*>::At(int);
template void TArray<_UI::TImbeddedTipIcon*>::Erase(_UI::TImbeddedTipIcon**, _UI::TImbeddedTipIcon**);
template void TArray<_UI::TImbeddedTipIcon*>::Expand(int);
template void TArray<_UI::TImbeddedTipIcon*>::MoveToNewBuffer();
template int TArray<_UI::TTipIcon*>::Add(_UI::TTipIcon* const&);
template void TArray<_UI::TImbeddedTipIcon*>::SetAllocLength(int);
template _UI::TImbeddedTipIcon** TArray<_UI::TImbeddedTipIcon*>::Allocate(int);
template void TArray<_UI::TTipIcon*>::Expand(int);
template void TArray<_UI::TTipIcon*>::MoveToNewBuffer();
template void TArray<_UI::TTipIcon*>::SetAllocLength(int);
template _UI::TTipIcon** TArray<_UI::TTipIcon*>::Allocate(int);
template void TArray<_UI::TTipIcon*>::Erase(_UI::TTipIcon**, _UI::TTipIcon**);
// FUNCTION: SHH 0x10d6de50 ??_G?$TArray@PAUTTipIcon@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d6de90 ??_E?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEPAXI@Z

_UI::TTipIcon::TTipIcon() // FUNCTION: SHH 0x10d6b410
{
	m_numberOfSpaces = 0;
	m_xOffset = 0;
	m_yOffset = 0;
}

_UI::TTipIcon::~TTipIcon() // STUB: SHH 0x10d6b470
{
}

void _UI::TTipIcon::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d6b530
{
	f.XML_Attr("IconFileName", m_IconFileName);
	f.XML_Attr("IconXOFfset", m_xOffset);
	f.XML_Attr("IconYOffset", m_yOffset);
	f.XML_Attr("NumberOfSpaces", m_numberOfSpaces);
}
