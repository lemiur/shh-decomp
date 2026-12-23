#ifndef TMODULATORFUNCTION_H
#define TMODULATORFUNCTION_H

#include "TModulator.h"
#include "StdString.h"
#include <math.h>
#include <stdlib.h>
// A modulator that applies one of the fixed ModFunction formulas to its input.
struct TModulatorFunction : public TModulator
{
private:
	ModFunction m_Function;
	float m_fProgram;
	static float m_fCollision;
	float* m_fProgramList;
	static float* m_fCollisionList;

public:
	TModulatorFunction();
	virtual ~TModulatorFunction();
	void SetProgramList(float* list) { m_fProgramList = list; }
	static void SetCollisionList(float* list) { m_fCollisionList = list; }
	virtual bool SetName(const char*) { return false; } // FUNCTION: SHH 0x10cad0c0
	virtual bool SetName(TString) { return false; } // FUNCTION: SHH 0x10cad0d0
	virtual const char* GetName();
	virtual void SetFunction(ModFunction newFunc) { m_Function = newFunc; } // FUNCTION: SHH 0x10cad0f0
	virtual ModFunction GetFunction() { return m_Function; } // FUNCTION: SHH 0x10cad100
	virtual int GetType() { return 2; } // FUNCTION: SHH 0x10cad110
	virtual bool IsName(const char* isname);
	virtual void SetProgramValue(float fValue);
	static void SetCollisionValue(float fValue) { m_fCollision = fValue; }
	virtual float GetValue(float input);
	virtual void GetValueList(int count, float* list);
	virtual bool Serialize(TArchive&) { return false; } // FUNCTION: SHH 0x10cad2c0
};
// Applies the function to one input. Sine squared gives the plain sine here, and root cube the fourth root.
inline float TModulatorFunction::GetValue(float input) // FUNCTION: SHH 0x10cad120
{
	switch (m_Function)
	{
	case MF_ZERO: return 0.0f;
	case MF_ONE: return 1.0f;
	case MF_SIN:
	case MF_SINSQ: return sinf(input);
	case MF_SQUARED: return input * input;
	case MF_CUBED: return input * input * input;
	case MF_ROOTSQ: return sqrtf(input);
	case MF_ROOTCUBE: return sqrtf(sqrtf(input));
	case MF_ONE_MINUS_INPUT: return 1.0f - input;
	case MF_RANDOM: return rand() * (1.0f / RAND_MAX);
	case MF_TRIANGLE:
		if (input < 0.5f)
		{
			return input * 2.0f;
		}
		return (1.0f - input) * 2.0f;
	case MF_PROGRAM1:
	case MF_PROGRAM2:
	case MF_PROGRAM3:
	case MF_PROGRAM4: return m_fProgram;
	case MF_COLLISION: return m_fCollision;
	default: return input;
	}
}

#endif
