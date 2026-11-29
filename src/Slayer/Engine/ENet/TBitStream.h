#ifndef TBITSTREAM_H
#define TBITSTREAM_H

struct TBitStream;
struct TMatrix4;
struct TQuat;
struct TVector;

void WriteMatrix(TBitStream* bitStream, TMatrix4* mat);
bool ReadMatrix(TBitStream* bitStream, TMatrix4* mat);
void WriteVector(TBitStream* bitStream, TVector* vec);
bool ReadVector(TBitStream* bitStream, TVector* vec);
void WriteQuat(TBitStream* bitStream, TQuat* quat);
bool ReadQuat(TBitStream* bitStream, TQuat* quat);
void WriteBool(TBitStream* bitStream, bool value);
bool ReadBool(TBitStream* bitStream, bool& value);

#endif
