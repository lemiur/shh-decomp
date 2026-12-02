#include "StdDynArray.hpp"
#include "IUIManager.h"
#include "StdRTTI.h"
#include "InstanceManager.h"
#include "UIControllers.h"
#include "UIScreenItems.h"
namespace _UI { struct TUIInputTrigger; }
namespace _UI { struct TUIControllerInputListener; }
struct TRTTI;

namespace _UI { struct TUIController; }
namespace _UI { struct TUIScreenItem; }
namespace _UI { struct TUIScreen; }
namespace _UI { struct TUITextColor; }
namespace _UI { struct TUIFont; }

// FUNCTION: SHH 0x107d6270 ??0?$TArray@PAUTUIController@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d62f0 ??1?$TArray@PAUTUIController@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d63e0 ?OnHeapSwitch@?$TArray@PAUTUIController@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6420 ?OnHeapReset@?$TArray@PAUTUIController@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d64e0 ?Remove@?$TArray@PAUTUIController@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x107d6550 ??0?$TArray@PAUTUIScreenItem@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d65d0 ??1?$TArray@PAUTUIScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d66c0 ?OnHeapSwitch@?$TArray@PAUTUIScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6700 ?OnHeapReset@?$TArray@PAUTUIScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d67c0 ?Remove@?$TArray@PAUTUIScreenItem@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x107d6830 ??0?$TArray@PAUTUIScreen@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d68b0 ??1?$TArray@PAUTUIScreen@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d69a0 ?OnHeapSwitch@?$TArray@PAUTUIScreen@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d69e0 ?OnHeapReset@?$TArray@PAUTUIScreen@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6aa0 ?Add@?$TArray@PAUTUIScreen@_UI@@@@QAEHABQAUTUIScreen@_UI@@@Z
// FUNCTION: SHH 0x107d6c00 ?Remove@?$TArray@PAUTUIScreen@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x107d6c70 ??0?$TArray@PAUTUITextColor@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d6cf0 ??1?$TArray@PAUTUITextColor@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d6de0 ?OnHeapSwitch@?$TArray@PAUTUITextColor@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6e20 ?OnHeapReset@?$TArray@PAUTUITextColor@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6ee0 ??0?$TArray@PAUTUIFont@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d6f60 ??1?$TArray@PAUTUIFont@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d7050 ?OnHeapSwitch@?$TArray@PAUTUIFont@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d7090 ?OnHeapReset@?$TArray@PAUTUIFont@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d7230 ??$rtti_cast@UTUIInputTrigger@_UI@@@@YAPAUTUIInputTrigger@_UI@@PAUTRTTI@@@Z
template _UI::TUIInputTrigger* rtti_cast<_UI::TUIInputTrigger>(TRTTI*);
// FUNCTION: SHH 0x107d72a0 ??$ClearAndDelete@U?$TArray@PAUTUIController@_UI@@@@@@YAXAAU?$TArray@PAUTUIController@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIController*> >(TArray<_UI::TUIController*>&);
// FUNCTION: SHH 0x107d7360 ??$ClearAndDelete@U?$TArray@PAUTUIScreenItem@_UI@@@@@@YAXAAU?$TArray@PAUTUIScreenItem@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIScreenItem*> >(TArray<_UI::TUIScreenItem*>&);
// FUNCTION: SHH 0x107d76e0 ??$rtti_cast@UTUIController@_UI@@@@YAPAUTUIController@_UI@@PAUTRTTI@@@Z
template _UI::TUIController* rtti_cast<_UI::TUIController>(TRTTI*);
// FUNCTION: SHH 0x107d7750 ??$rtti_cast@UTUIScreenItem@_UI@@@@YAPAUTUIScreenItem@_UI@@PAUTRTTI@@@Z
template _UI::TUIScreenItem* rtti_cast<_UI::TUIScreenItem>(TRTTI*);
// FUNCTION: SHH 0x107d77c0 ??$rtti_cast@UTUIControllerInputListener@_UI@@@@YAPAUTUIControllerInputListener@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerInputListener* rtti_cast<_UI::TUIControllerInputListener>(TRTTI*);
// FUNCTION: SHH 0x107d7830 ??$ClearAndDelete@U?$TArray@PAUTUIScreen@_UI@@@@@@YAXAAU?$TArray@PAUTUIScreen@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIScreen*> >(TArray<_UI::TUIScreen*>&);
// FUNCTION: SHH 0x107d98b0 ??_G?$TArray@PAUTUIController@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d98f0 ??_E?$TArray@PAUTUIScreenItem@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d9930 ??_G?$TArray@PAUTUIScreen@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d9970 ??_G?$TArray@PAUTUITextColor@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d99b0 ??_G?$TArray@PAUTUIFont@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d99f0 ?Clear@?$TArray@PAUTUIController@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107d9a70 ?At@?$TArray@PAUTUIController@_UI@@@@QAEAAPAUTUIController@_UI@@H@Z
// FUNCTION: SHH 0x107d9b60 ?At@?$TArray@PAUTUIController@_UI@@@@QBEABQAUTUIController@_UI@@H@Z
// FUNCTION: SHH 0x107d9c50 ?Erase@?$TArray@PAUTUIController@_UI@@@@QAEXPAPAUTUIController@_UI@@0@Z
// FUNCTION: SHH 0x107d9d30 ?Clear@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107d9db0 ?At@?$TArray@PAUTUIScreenItem@_UI@@@@QAEAAPAUTUIScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107d9ea0 ?At@?$TArray@PAUTUIScreenItem@_UI@@@@QBEABQAUTUIScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107d9f90 ?Erase@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXPAPAUTUIScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x107da070 ?Clear@?$TArray@PAUTUIScreen@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107da0f0 ?At@?$TArray@PAUTUIScreen@_UI@@@@QAEAAPAUTUIScreen@_UI@@H@Z
// FUNCTION: SHH 0x107da1e0 ?At@?$TArray@PAUTUIScreen@_UI@@@@QBEABQAUTUIScreen@_UI@@H@Z
// FUNCTION: SHH 0x107da2d0 ?Erase@?$TArray@PAUTUIScreen@_UI@@@@QAEXPAPAUTUIScreen@_UI@@0@Z
// FUNCTION: SHH 0x107da3b0 ?Expand@?$TArray@PAUTUIScreen@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107da450 ?MoveToNewBuffer@?$TArray@PAUTUIScreen@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107da500 ?Clear@?$TArray@PAUTUITextColor@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107da580 ?At@?$TArray@PAUTUITextColor@_UI@@@@QBEABQAUTUITextColor@_UI@@H@Z
// FUNCTION: SHH 0x107da670 ?Clear@?$TArray@PAUTUIFont@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107da6f0 ?At@?$TArray@PAUTUIFont@_UI@@@@QAEAAPAUTUIFont@_UI@@H@Z
// FUNCTION: SHH 0x107dd350 ??4?$TArray@PAUTUIController@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIController*>& TArray<_UI::TUIController*>::operator=(TArray<_UI::TUIController*> const&);
// FUNCTION: SHH 0x107dd430 ?Add@?$TArray@PAUTUIController@_UI@@@@QAEHABQAUTUIController@_UI@@@Z
// FUNCTION: SHH 0x107dd590 ??4?$TArray@PAUTUIScreenItem@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIScreenItem*>& TArray<_UI::TUIScreenItem*>::operator=(TArray<_UI::TUIScreenItem*> const&);
// FUNCTION: SHH 0x107dd670 ?Add@?$TArray@PAUTUIScreenItem@_UI@@@@QAEHABQAUTUIScreenItem@_UI@@@Z
// FUNCTION: SHH 0x107dd7d0 ??4?$TArray@PAUTUIScreen@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIScreen*>& TArray<_UI::TUIScreen*>::operator=(TArray<_UI::TUIScreen*> const&);
// FUNCTION: SHH 0x107dd8b0 ?SetAllocLength@?$TArray@PAUTUIScreen@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107dda60 ?Allocate@?$TArray@PAUTUIScreen@_UI@@@@CAPAPAUTUIScreen@_UI@@H@Z
// FUNCTION: SHH 0x107ddab0 ??4?$TArray@PAUTUITextColor@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUITextColor*>& TArray<_UI::TUITextColor*>::operator=(TArray<_UI::TUITextColor*> const&);
// FUNCTION: SHH 0x107ddb90 ?At@?$TArray@PAUTUITextColor@_UI@@@@QAEAAPAUTUITextColor@_UI@@H@Z
// FUNCTION: SHH 0x107ddc80 ?Add@?$TArray@PAUTUITextColor@_UI@@@@QAEHABQAUTUITextColor@_UI@@@Z
// FUNCTION: SHH 0x107ddde0 ??4?$TArray@PAUTUIFont@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIFont*>& TArray<_UI::TUIFont*>::operator=(TArray<_UI::TUIFont*> const&);
// FUNCTION: SHH 0x107ddec0 ?Add@?$TArray@PAUTUIFont@_UI@@@@QAEHABQAUTUIFont@_UI@@@Z
// FUNCTION: SHH 0x107de920 ?Reset@?$TArray@PAUTUIController@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107de9d0 ?Add@?$TArray@PAUTUIController@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIController*>::Add(TArray<_UI::TUIController*> const&);
// FUNCTION: SHH 0x107dea60 ?Expand@?$TArray@PAUTUIController@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107deb00 ?MoveToNewBuffer@?$TArray@PAUTUIController@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107debb0 ?Reset@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107dec60 ?Add@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIScreenItem*>::Add(TArray<_UI::TUIScreenItem*> const&);
// FUNCTION: SHH 0x107decf0 ?Expand@?$TArray@PAUTUIScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107ded90 ?MoveToNewBuffer@?$TArray@PAUTUIScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107dee40 ?Reset@?$TArray@PAUTUIScreen@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107deef0 ?Add@?$TArray@PAUTUIScreen@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIScreen*>::Add(TArray<_UI::TUIScreen*> const&);
// FUNCTION: SHH 0x107def80 ?Reset@?$TArray@PAUTUITextColor@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107df030 ?Add@?$TArray@PAUTUITextColor@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUITextColor*>::Add(TArray<_UI::TUITextColor*> const&);
// FUNCTION: SHH 0x107df0c0 ?Erase@?$TArray@PAUTUITextColor@_UI@@@@QAEXPAPAUTUITextColor@_UI@@0@Z
// FUNCTION: SHH 0x107df1a0 ?Expand@?$TArray@PAUTUITextColor@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107df240 ?MoveToNewBuffer@?$TArray@PAUTUITextColor@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107df2f0 ?Reset@?$TArray@PAUTUIFont@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107df3a0 ?Add@?$TArray@PAUTUIFont@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIFont*>::Add(TArray<_UI::TUIFont*> const&);
// FUNCTION: SHH 0x107df430 ?Erase@?$TArray@PAUTUIFont@_UI@@@@QAEXPAPAUTUIFont@_UI@@0@Z
// FUNCTION: SHH 0x107df510 ?Expand@?$TArray@PAUTUIFont@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107df5b0 ?MoveToNewBuffer@?$TArray@PAUTUIFont@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107dfa70 ?SetAllocLength@?$TArray@PAUTUIController@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107dfc20 ?Allocate@?$TArray@PAUTUIController@_UI@@@@CAPAPAUTUIController@_UI@@H@Z
// FUNCTION: SHH 0x107dfc70 ??$Add@PBQAUTUIController@_UI@@@?$TArray@PAUTUIController@_UI@@@@QAEXPBQAUTUIController@_UI@@0@Z
// FUNCTION: SHH 0x107dfcb0 ?SetAllocLength@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107dfe60 ?Allocate@?$TArray@PAUTUIScreenItem@_UI@@@@CAPAPAUTUIScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107dfeb0 ??$Add@PBQAUTUIScreenItem@_UI@@@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXPBQAUTUIScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x107dfef0 ??$Add@PBQAUTUIScreen@_UI@@@?$TArray@PAUTUIScreen@_UI@@@@QAEXPBQAUTUIScreen@_UI@@0@Z
// FUNCTION: SHH 0x107dff30 ?SetAllocLength@?$TArray@PAUTUITextColor@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107e00e0 ?Allocate@?$TArray@PAUTUITextColor@_UI@@@@CAPAPAUTUITextColor@_UI@@H@Z
// FUNCTION: SHH 0x107e0130 ??$Add@PBQAUTUITextColor@_UI@@@?$TArray@PAUTUITextColor@_UI@@@@QAEXPBQAUTUITextColor@_UI@@0@Z
// FUNCTION: SHH 0x107e0170 ?SetAllocLength@?$TArray@PAUTUIFont@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107e0320 ?Allocate@?$TArray@PAUTUIFont@_UI@@@@CAPAPAUTUIFont@_UI@@H@Z
// FUNCTION: SHH 0x107e0370 ??$Add@PBQAUTUIFont@_UI@@@?$TArray@PAUTUIFont@_UI@@@@QAEXPBQAUTUIFont@_UI@@0@Z

template TArray<_UI::TUIController*>::TArray();
template TArray<_UI::TUIController*>::~TArray();
template void TArray<_UI::TUIController*>::OnHeapSwitch();
template void TArray<_UI::TUIController*>::OnHeapReset();
template bool TArray<_UI::TUIController*>::Remove(int);
template TArray<_UI::TUIScreenItem*>::TArray();
template TArray<_UI::TUIScreenItem*>::~TArray();
template void TArray<_UI::TUIScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUIScreenItem*>::OnHeapReset();
template bool TArray<_UI::TUIScreenItem*>::Remove(int);
template TArray<_UI::TUIScreen*>::TArray();
template TArray<_UI::TUIScreen*>::~TArray();
template void TArray<_UI::TUIScreen*>::OnHeapSwitch();
template void TArray<_UI::TUIScreen*>::OnHeapReset();
template int TArray<_UI::TUIScreen*>::Add(_UI::TUIScreen* const&);
template bool TArray<_UI::TUIScreen*>::Remove(int);
template TArray<_UI::TUITextColor*>::TArray();
template TArray<_UI::TUITextColor*>::~TArray();
template void TArray<_UI::TUITextColor*>::OnHeapSwitch();
template void TArray<_UI::TUITextColor*>::OnHeapReset();
template TArray<_UI::TUIFont*>::TArray();
template TArray<_UI::TUIFont*>::~TArray();
template void TArray<_UI::TUIFont*>::OnHeapSwitch();
template void TArray<_UI::TUIFont*>::OnHeapReset();
template void TArray<_UI::TUIController*>::Clear();
template _UI::TUIController*& TArray<_UI::TUIController*>::At(int);
template _UI::TUIController* const& TArray<_UI::TUIController*>::At(int)const ;
template void TArray<_UI::TUIController*>::Erase(_UI::TUIController**, _UI::TUIController**);
template void TArray<_UI::TUIScreenItem*>::Clear();
template _UI::TUIScreenItem*& TArray<_UI::TUIScreenItem*>::At(int);
template _UI::TUIScreenItem* const& TArray<_UI::TUIScreenItem*>::At(int)const ;
template void TArray<_UI::TUIScreenItem*>::Erase(_UI::TUIScreenItem**, _UI::TUIScreenItem**);
template void TArray<_UI::TUIScreen*>::Clear();
template _UI::TUIScreen*& TArray<_UI::TUIScreen*>::At(int);
template _UI::TUIScreen* const& TArray<_UI::TUIScreen*>::At(int)const ;
template void TArray<_UI::TUIScreen*>::Erase(_UI::TUIScreen**, _UI::TUIScreen**);
template void TArray<_UI::TUIScreen*>::Expand(int);
template void TArray<_UI::TUIScreen*>::MoveToNewBuffer();
template void TArray<_UI::TUITextColor*>::Clear();
template _UI::TUITextColor* const& TArray<_UI::TUITextColor*>::At(int)const ;
template void TArray<_UI::TUIFont*>::Clear();
template _UI::TUIFont*& TArray<_UI::TUIFont*>::At(int);
template int TArray<_UI::TUIController*>::Add(_UI::TUIController* const&);
template int TArray<_UI::TUIScreenItem*>::Add(_UI::TUIScreenItem* const&);
template void TArray<_UI::TUIScreen*>::SetAllocLength(int);
template _UI::TUIScreen** TArray<_UI::TUIScreen*>::Allocate(int);
template _UI::TUITextColor*& TArray<_UI::TUITextColor*>::At(int);
template int TArray<_UI::TUITextColor*>::Add(_UI::TUITextColor* const&);
template int TArray<_UI::TUIFont*>::Add(_UI::TUIFont* const&);
template void TArray<_UI::TUIController*>::Reset();
template void TArray<_UI::TUIController*>::Expand(int);
template void TArray<_UI::TUIController*>::MoveToNewBuffer();
template void TArray<_UI::TUIScreenItem*>::Reset();
template void TArray<_UI::TUIScreenItem*>::Expand(int);
template void TArray<_UI::TUIScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUIScreen*>::Reset();
template void TArray<_UI::TUITextColor*>::Reset();
template void TArray<_UI::TUITextColor*>::Erase(_UI::TUITextColor**, _UI::TUITextColor**);
template void TArray<_UI::TUITextColor*>::Expand(int);
template void TArray<_UI::TUITextColor*>::MoveToNewBuffer();
template void TArray<_UI::TUIFont*>::Reset();
template void TArray<_UI::TUIFont*>::Erase(_UI::TUIFont**, _UI::TUIFont**);
template void TArray<_UI::TUIFont*>::Expand(int);
template void TArray<_UI::TUIFont*>::MoveToNewBuffer();
template void TArray<_UI::TUIController*>::SetAllocLength(int);
template _UI::TUIController** TArray<_UI::TUIController*>::Allocate(int);
template void TArray<_UI::TUIController*>::Add<_UI::TUIController* const*>(_UI::TUIController* const*, _UI::TUIController* const*);
template void TArray<_UI::TUIScreenItem*>::SetAllocLength(int);
template _UI::TUIScreenItem** TArray<_UI::TUIScreenItem*>::Allocate(int);
template void TArray<_UI::TUIScreenItem*>::Add<_UI::TUIScreenItem* const*>(_UI::TUIScreenItem* const*, _UI::TUIScreenItem* const*);
template void TArray<_UI::TUIScreen*>::Add<_UI::TUIScreen* const*>(_UI::TUIScreen* const*, _UI::TUIScreen* const*);
template void TArray<_UI::TUITextColor*>::SetAllocLength(int);
template _UI::TUITextColor** TArray<_UI::TUITextColor*>::Allocate(int);
template void TArray<_UI::TUITextColor*>::Add<_UI::TUITextColor* const*>(_UI::TUITextColor* const*, _UI::TUITextColor* const*);
template void TArray<_UI::TUIFont*>::SetAllocLength(int);
template _UI::TUIFont** TArray<_UI::TUIFont*>::Allocate(int);
template void TArray<_UI::TUIFont*>::Add<_UI::TUIFont* const*>(_UI::TUIFont* const*, _UI::TUIFont* const*);
// FUNCTION: SHH 0x107e0a30 ?CreateInstance@?$TScriptDefTemplate@UIUIManager@_UI@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::IUIManager>::CreateInstance();
// FUNCTION: SHH 0x107e0bb0 ?GetTypeInfo@?$TScriptDefTemplate@UIUIManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<_UI::IUIManager>::GetTypeInfo();
// FUNCTION: SHH 0x107e0be0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIUIManager@_UI@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::IUIManager>::CreateDefaultInstance();
