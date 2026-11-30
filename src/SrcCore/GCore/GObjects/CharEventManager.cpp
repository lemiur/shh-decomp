#include "StdContainerManager.h"
#include "StdHashString.h"
#include "StdDynArray.hpp"
#include "../GSound.h"
#include "IFXHandleManager.h"

struct GSound;
struct TCharEvent_Sequence;
struct TFXHandle;
struct TCharEventNode;
struct TCharEventTree;

// FUNCTION: SHH 0x107184c0 ?Free@?$THashAllocator@PAUGSound@@@@QAEPAU?$THashNode@PAUGSound@@@@PAU2@@Z
// FUNCTION: SHH 0x10718610 ?Free@?$THashAllocator@PAUTCharEvent_Sequence@@@@QAEPAU?$THashNode@PAUTCharEvent_Sequence@@@@PAU2@@Z
// FUNCTION: SHH 0x10718690 ?Free@?$THashAllocator@PAUTFXHandle@@@@QAEPAU?$THashNode@PAUTFXHandle@@@@PAU2@@Z
// FUNCTION: SHH 0x10718710 ??0?$TArray@PAUTCharEventNode@@@@QAE@XZ
// FUNCTION: SHH 0x10718790 ??1?$TArray@PAUTCharEventNode@@@@UAE@XZ
// FUNCTION: SHH 0x10718880 ?Clear@?$TArray@PAUTCharEventNode@@@@QAEXXZ
// FUNCTION: SHH 0x10718900 ?OnHeapSwitch@?$TArray@PAUTCharEventNode@@@@UAEXXZ
// FUNCTION: SHH 0x10718940 ?OnHeapReset@?$TArray@PAUTCharEventNode@@@@UAEXXZ
// FUNCTION: SHH 0x10718a00 ?Add@?$TArray@PAUTCharEventNode@@@@QAEHABQAUTCharEventNode@@@Z
// FUNCTION: SHH 0x10718b60 ?Add@?$TArray@PAUTCharEventTree@@@@QAEHABQAUTCharEventTree@@@Z
// FUNCTION: SHH 0x10718cc0 ?Remove@?$TArray@PAUTCharEventTree@@@@QAE_NH@Z
// FUNCTION: SHH 0x1071aff0 ??0?$TArray@PAPAUTFXHandle@@@@QAE@XZ
// FUNCTION: SHH 0x1071b070 ??1?$TArray@PAPAUTFXHandle@@@@UAE@XZ
// FUNCTION: SHH 0x1071b160 ?OnHeapSwitch@?$TArray@PAPAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x1071b1a0 ?OnHeapReset@?$TArray@PAPAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x1071b260 ?Add@?$TArray@PAPAUTFXHandle@@@@QAEHABQAPAUTFXHandle@@@Z
// FUNCTION: SHH 0x1071bf30 ??_E?$TArray@PAUTCharEventNode@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071c030 ??_G?$TArray@PAPAUTFXHandle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071ce30 ?At@?$TArray@PAUTCharEventNode@@@@QAEAAPAUTCharEventNode@@H@Z
// FUNCTION: SHH 0x1071cf20 ?Expand@?$TArray@PAUTCharEventNode@@@@AAEXH@Z
// FUNCTION: SHH 0x1071cfc0 ?MoveToNewBuffer@?$TArray@PAUTCharEventNode@@@@AAEXXZ
// FUNCTION: SHH 0x1071d070 ?At@?$TArray@PAUTCharEventTree@@@@QAEAAPAUTCharEventTree@@H@Z
// FUNCTION: SHH 0x1071d160 ?Erase@?$TArray@PAUTCharEventTree@@@@QAEXPAPAUTCharEventTree@@0@Z
// FUNCTION: SHH 0x1071d240 ?Expand@?$TArray@PAUTCharEventTree@@@@AAEXH@Z
// FUNCTION: SHH 0x1071d2e0 ?MoveToNewBuffer@?$TArray@PAUTCharEventTree@@@@AAEXXZ
// FUNCTION: SHH 0x1071f8e0 ?At@?$TArray@PAPAUTFXHandle@@@@QAEAAPAPAUTFXHandle@@H@Z
// FUNCTION: SHH 0x1071f9d0 ?SetAllocLength@?$TArray@PAPAUTFXHandle@@@@QAEXH@Z
// FUNCTION: SHH 0x1071fb80 ?Expand@?$TArray@PAPAUTFXHandle@@@@AAEXH@Z
// FUNCTION: SHH 0x1071fc20 ?MoveToNewBuffer@?$TArray@PAPAUTFXHandle@@@@AAEXXZ
// FUNCTION: SHH 0x107208e0 ?SetAllocLength@?$TArray@PAUTCharEventNode@@@@QAEXH@Z
// FUNCTION: SHH 0x10720a90 ?Allocate@?$TArray@PAUTCharEventNode@@@@CAPAPAUTCharEventNode@@H@Z
// FUNCTION: SHH 0x10720ae0 ?SetAllocLength@?$TArray@PAUTCharEventTree@@@@QAEXH@Z
// FUNCTION: SHH 0x10720c90 ?Allocate@?$TArray@PAUTCharEventTree@@@@CAPAPAUTCharEventTree@@H@Z
// FUNCTION: SHH 0x10721640 ?Erase@?$TArray@PAPAUTFXHandle@@@@QAEXPAPAPAUTFXHandle@@0@Z
// FUNCTION: SHH 0x10721720 ?Allocate@?$TArray@PAPAUTFXHandle@@@@CAPAPAPAUTFXHandle@@H@Z
// FUNCTION: SHH 0x10721be0 ?Reset@?$TArray@PAUTCharEventNode@@@@QAEXXZ
// FUNCTION: SHH 0x10721d20 ?Erase@?$TArray@PAUTCharEventNode@@@@QAEXPAPAUTCharEventNode@@0@Z
// FUNCTION: SHH 0x10722800 ??$Add@PBQAUTCharEventNode@@@?$TArray@PAUTCharEventNode@@@@QAEXPBQAUTCharEventNode@@0@Z
// FUNCTION: SHH 0x10722e90 ??0?$TArray@PAUTCharEventTree@@@@QAE@XZ
// FUNCTION: SHH 0x10722f10 ?OnHeapSwitch@?$TArray@PAUTCharEventTree@@@@UAEXXZ
// FUNCTION: SHH 0x10722f50 ?OnHeapReset@?$TArray@PAUTCharEventTree@@@@UAEXXZ
// FUNCTION: SHH 0x10723010 ??_E?$TArray@PAUTCharEventTree@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10723050 ??1?$TArray@PAUTCharEventTree@@@@UAE@XZ

template THashNode<GSound*>* THashAllocator<GSound*>::Free(THashNode<GSound*>*);
template THashNode<TCharEvent_Sequence*>* THashAllocator<TCharEvent_Sequence*>::Free(THashNode<TCharEvent_Sequence*>*);
template THashNode<TFXHandle*>* THashAllocator<TFXHandle*>::Free(THashNode<TFXHandle*>*);
template TArray<TCharEventNode*>::TArray();
template TArray<TCharEventNode*>::~TArray();
template void TArray<TCharEventNode*>::Clear();
template void TArray<TCharEventNode*>::OnHeapSwitch();
template void TArray<TCharEventNode*>::OnHeapReset();
template int TArray<TCharEventNode*>::Add(TCharEventNode* const&);
template int TArray<TCharEventTree*>::Add(TCharEventTree* const&);
template bool TArray<TCharEventTree*>::Remove(int);
template TArray<TFXHandle**>::TArray();
template TArray<TFXHandle**>::~TArray();
template void TArray<TFXHandle**>::OnHeapSwitch();
template void TArray<TFXHandle**>::OnHeapReset();
template int TArray<TFXHandle**>::Add(TFXHandle** const&);
template TCharEventNode*& TArray<TCharEventNode*>::At(int);
template void TArray<TCharEventNode*>::Expand(int);
template void TArray<TCharEventNode*>::MoveToNewBuffer();
template TCharEventTree*& TArray<TCharEventTree*>::At(int);
template void TArray<TCharEventTree*>::Erase(TCharEventTree**, TCharEventTree**);
template void TArray<TCharEventTree*>::Expand(int);
template void TArray<TCharEventTree*>::MoveToNewBuffer();
template TFXHandle**& TArray<TFXHandle**>::At(int);
template void TArray<TFXHandle**>::SetAllocLength(int);
template void TArray<TFXHandle**>::Expand(int);
template void TArray<TFXHandle**>::MoveToNewBuffer();
template void TArray<TCharEventNode*>::SetAllocLength(int);
template TCharEventNode** TArray<TCharEventNode*>::Allocate(int);
template void TArray<TCharEventTree*>::SetAllocLength(int);
template TCharEventTree** TArray<TCharEventTree*>::Allocate(int);
template void TArray<TFXHandle**>::Erase(TFXHandle***, TFXHandle***);
template TFXHandle*** TArray<TFXHandle**>::Allocate(int);
template void TArray<TCharEventNode*>::Reset();
template void TArray<TCharEventNode*>::Erase(TCharEventNode**, TCharEventNode**);
template void TArray<TCharEventNode*>::Add<TCharEventNode* const*>(TCharEventNode* const*, TCharEventNode* const*);
template TArray<TCharEventTree*>::TArray();
template void TArray<TCharEventTree*>::OnHeapSwitch();
template void TArray<TCharEventTree*>::OnHeapReset();
template TArray<TCharEventTree*>::~TArray();
// FUNCTION: SHH 0x10717760 ??1?$THashString@PAUGSound@@$0GF@@@UAE@XZ
template THashString<GSound*, 101>::~THashString();
// FUNCTION: SHH 0x10717820 ?Find@?$THashString@PAUGSound@@$0GF@@@QBEPAUGSound@@PBD@Z
template GSound* THashString<GSound*, 101>::Find(char const*)const ;
// FUNCTION: SHH 0x107178e0 ?Clear@?$THashString@PAUGSound@@$0GF@@@QAEXXZ
template void THashString<GSound*, 101>::Clear();
// FUNCTION: SHH 0x10717b70 ??1?$THashString@PAUTFXHandle@@$0GF@@@UAE@XZ
template THashString<TFXHandle*, 101>::~THashString();
// FUNCTION: SHH 0x10717ca0 ?Find@?$THashString@PAUTFXHandle@@$0GF@@@QBEPAUTFXHandle@@PBD@Z
template TFXHandle* THashString<TFXHandle*, 101>::Find(char const*)const ;
// FUNCTION: SHH 0x10718110 ?HashKey@?$THashString@PAUGSound@@$0GF@@@QBEIPBD@Z
template unsigned int THashString<GSound*, 101>::HashKey(char const*)const ;
// FUNCTION: SHH 0x107181e0 ?HashKey@?$THashString@PAUTFXHandle@@$0GF@@@QBEIPBD@Z
template unsigned int THashString<TFXHandle*, 101>::HashKey(char const*)const ;
// FUNCTION: SHH 0x107182b0 ?Clear@?$THashString@PAUTFXHandle@@$0GF@@@QAEXXZ
template void THashString<TFXHandle*, 101>::Clear();
// FUNCTION: SHH 0x10718460 ??1?$THashAllocator@PAUGSound@@@@QAE@XZ
template THashAllocator<GSound*>::~THashAllocator();
// FUNCTION: SHH 0x10718540 ??1?$THashAllocator@PAUTFXHandle@@@@QAE@XZ
template THashAllocator<TFXHandle*>::~THashAllocator();
// FUNCTION: SHH 0x10717e70 ??_G?$THashString@PAUGSound@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10717eb0 ??_E?$THashString@PAUTFXHandle@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10721c90 ?Add@?$TArray@PAUTCharEventNode@@@@QAEXABU1@@Z
template void TArray<TCharEventNode*>::Add(TArray<TCharEventNode*> const&);
// FUNCTION: SHH 0x10720800 ??4?$TArray@PAUTCharEventNode@@@@QAEAAU0@ABU0@@Z
template TArray<TCharEventNode*>& TArray<TCharEventNode*>::operator=(TArray<TCharEventNode*> const&);
