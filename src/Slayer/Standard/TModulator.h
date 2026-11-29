#ifndef TMODULATOR_H
#define TMODULATOR_H

struct TString;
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

struct TModulator
{

	TModulator();

	virtual ~TModulator();
	virtual float GetValue(float) = 0;
	virtual void GetValueList(int count, float* list);
	virtual void SetFunction(ModFunction newFunc);
	virtual ModFunction GetFunction();
	virtual void SetProgramValue(float) = 0;
	virtual void GenerateTable();
	virtual void AppendKnot(int nKnot, float x, float y);
	virtual void ClearKnots();
	virtual bool SetName(const char* pszName);
	virtual bool SetName(TString);
	virtual const char* GetName() = 0;
	virtual bool IsName(const char* isname);
	virtual int GetType();
	virtual bool Serialize(TArchive&) = 0;



};

#endif
