#include "StdDynArray.hpp"

namespace mesh { struct TPropertiesBaseContainer; }

// FUNCTION: SHH 0x10308b80 ?At@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEAAPAUTPropertiesBaseContainer@mesh@@H@Z
// FUNCTION: SHH 0x10309580 ?Add@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEHABQAUTPropertiesBaseContainer@mesh@@@Z
// FUNCTION: SHH 0x103096e0 ?Expand@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@AAEXH@Z
// FUNCTION: SHH 0x10309780 ?MoveToNewBuffer@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@AAEXXZ
// FUNCTION: SHH 0x10309830 ?SetAllocLength@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEXH@Z
// FUNCTION: SHH 0x103099e0 ?Allocate@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@CAPAPAUTPropertiesBaseContainer@mesh@@H@Z
// FUNCTION: SHH 0x10309a30 ?Erase@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEXPAPAUTPropertiesBaseContainer@mesh@@0@Z

template mesh::TPropertiesBaseContainer*& TArray<mesh::TPropertiesBaseContainer*>::At(int);
template int TArray<mesh::TPropertiesBaseContainer*>::Add(mesh::TPropertiesBaseContainer* const&);
template void TArray<mesh::TPropertiesBaseContainer*>::Expand(int);
template void TArray<mesh::TPropertiesBaseContainer*>::MoveToNewBuffer();
template void TArray<mesh::TPropertiesBaseContainer*>::SetAllocLength(int);
template mesh::TPropertiesBaseContainer** TArray<mesh::TPropertiesBaseContainer*>::Allocate(int);
template void TArray<mesh::TPropertiesBaseContainer*>::Erase(mesh::TPropertiesBaseContainer**, mesh::TPropertiesBaseContainer**);
// STUB: SHH 0x10308a20 ??$XML_ElementInstanceList@UTPropertiesBaseContainer@mesh@@UTPropertyController@2@@TXMLPropertyFormatter@@QAEXABUTPropertyController@mesh@@AAU?$TArray@PAUTPropertiesBaseContainer@mesh@@@@H@Z
#include "XMLDataLoader.hpp"
