#ifndef PROPERTIES_H
#define PROPERTIES_H

struct IInstance;

IInstance* RefLinkToInstCast(unsigned char* nRef);
unsigned char* InstToRefLinkCast(IInstance* pInstance);

#endif
