// StdTypes.h -- the engine's basic constants.
// guess: the header (stdtypes.h is among the Standard headers the X360 PDB lists). FALSE and TRUE are needed
// without windows.h: an assert's text is "FALSE", and windows.h would rename TGO::GetObject.
#ifndef STDTYPES_H
#define STDTYPES_H

typedef long Slong;
typedef unsigned long Ulong;
#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#endif
