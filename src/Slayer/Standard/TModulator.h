#ifndef TMODULATOR_H
#define TMODULATOR_H
#include <exception>
#include "StdString.h"
struct TArchive;

enum ModFunction
{
	MF_PASSTHRU = 0,
	MF_ZERO = 1,
	MF_ONE = 2,
	MF_LINEAR = 3,
	MF_SIN = 4,
	MF_SINSQ = 5,
	MF_SQUARED = 6,
	MF_CUBED = 7,
	MF_ROOTSQ = 8,
	MF_ROOTCUBE = 9,
	MF_ONE_MINUS_INPUT = 10,
	MF_RANDOM = 11,
	MF_TRIANGLE = 12,
	MF_PROGRAM1 = 13,
	MF_PROGRAM2 = 14,
	MF_PROGRAM3 = 15,
	MF_PROGRAM4 = 16,
	MF_COLLISION = 17,
	MF_LAST = 18
};
// Turns an input value into an output value, through a fixed function or a curve in a table.
struct TModulator
{

	TModulator();

	virtual ~TModulator();
	virtual float GetValue(float) = 0;
	virtual void GetValueList(int count, float* list) {} // FUNCTION: SHH 0x100f69a0
	virtual void SetFunction(ModFunction newFunc) {} // FUNCTION: SHH 0x100f69b0
	virtual ModFunction GetFunction() { return MF_ZERO; } // FUNCTION: SHH 0x100f69c0
	virtual void SetProgramValue(float) = 0;
	virtual void GenerateTable() {} // FUNCTION: SHH 0x100f69d0
	virtual void AppendKnot(int nKnot, float x, float y) {} // FUNCTION: SHH 0x100f69e0
	virtual void ClearKnots() {} // FUNCTION: SHH 0x100f69f0
	virtual bool SetName(const char* pszName) { return false; } // FUNCTION: SHH 0x100f6a00
	virtual bool SetName(TString) { return false; } // FUNCTION: SHH 0x100f6a10
	virtual const char* GetName() = 0;
	virtual bool IsName(const char* isname) { return false; } // FUNCTION: SHH 0x100f6a30
	virtual int GetType() { return 0; } // FUNCTION: SHH 0x100f6a40
	virtual bool Serialize(TArchive&) = 0;



};

TArchive& operator<<(TArchive& aArchive, TModulator*& pMod);
// Returns where value lies between min (0) and max (1). It is not clamped, and min and max must differ.
inline float FindValuesWeight(float value, float min, float max) // FUNCTION: SHH 0x100f6df0
{
	return (value - min) / (max - min);
}

#endif
