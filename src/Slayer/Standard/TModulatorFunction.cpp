// flags: /O2 /Ob2
#include "TModulatorFunction.h"
#include "StdString.h"



// GLOBAL: SHH 0x11de5050
float TModulatorFunction::m_fCollision;
// GLOBAL: SHH 0x11de5054
float* TModulatorFunction::m_fCollisionList = 0;


// Starts with a program value of 1 and no program list. The function itself is not set; that is up to
// SetFunction().
TModulatorFunction::TModulatorFunction() // FUNCTION: SHH 0x10cad090
{
	m_fProgram = 1.0f;
	m_fProgramList = 0;
}
// Nothing is released; the program list is not freed here.
TModulatorFunction::~TModulatorFunction() // FUNCTION: SHH 0x10cad2d0
{

}
// Replaces each input in the list with its result. Unlike in GetValue(), sine squared really is squared.
void TModulatorFunction::GetValueList(int count, float* list) // FUNCTION: SHH 0x10cad2e0
{
	switch (m_Function)
	{


	case MF_ZERO:
		for (int i = 0; i < count; ++i) list[i] = 0.0f;
		break;




	case MF_ONE:
		for (int i = 0; i < count; ++i) list[i] = 1.0f;
		break;




	case MF_SIN:
		for (int i = 0; i < count; ++i) list[i] = sinf(list[i]);
		break;



	case MF_SINSQ:

		for (int i = 0; i < count; ++i)
		{
			double sine = sinf(list[i]);
			list[i] = (float)(sine * sine);
		}
		break;




	case MF_SQUARED:
		for (int i = 0; i < count; ++i) list[i] *= list[i];
		break;



	case MF_CUBED:
		for (int i = 0; i < count; ++i) list[i] = list[i] * list[i] * list[i];
		break;



	case MF_ROOTSQ:
		for (int i = 0; i < count; ++i) list[i] = (sqrtf(list[i]));
		break;



	case MF_ROOTCUBE:
		for (int i = 0; i < count; ++i) list[i] = (sqrtf(sqrtf(list[i])));
		break;



	case MF_ONE_MINUS_INPUT:
		for (int i = 0; i < count; ++i) list[i] = 1.0f - list[i];
		break;



	case MF_RANDOM:
		for (int i = 0; i < count; ++i) list[i] = rand() * (1.0f / RAND_MAX);
		break;



	case MF_TRIANGLE:

		for (int i = 0; i < count; ++i)
		{
			if (list[i] < 0.5f)
			{
				list[i] *= 2.0f;
			}
			else
			{
				list[i] = 2.0f - list[i] * 2.0f;
			}
		}
		break;







	case MF_PROGRAM1:
	case MF_PROGRAM2:
	case MF_PROGRAM3:
	case MF_PROGRAM4:
		if (m_fProgramList)
		{
			for (int i = 0; i < count; ++i)
				list[i] = m_fProgramList[i];
		}
		else
		{
			for (int i = 0; i < count; ++i)
				list[i] = m_fProgram;
		}

		break;




	case MF_COLLISION:
		if (m_fCollisionList)
		{
			for (int i = 0; i < count; ++i)
				list[i] = m_fCollisionList[i];
		}
		else
		{
			for (int i = 0; i < count; ++i)
				list[i] = m_fCollision;
		}

		break;
	}


}
// Returns the name of the function for display, such as "f(Sine)", or null for an unknown function.
const char* TModulatorFunction::GetName() // FUNCTION: SHH 0x10cadc20
{
	switch (m_Function)
	{

	case MF_PASSTHRU: return "None";

	case MF_ZERO: return "f(Zero)";

	case MF_ONE: return "f(One)";

	case MF_LINEAR: return "f(Linear)";

	case MF_SIN: return "f(Sine)";

	case MF_SINSQ: return "f(Sine Squared)";

	case MF_SQUARED: return "f(Squared)";

	case MF_CUBED: return "f(Cubed)";

	case MF_ROOTSQ: return "f(Root Square)";

	case MF_ROOTCUBE: return "f(Root Cube)";

	case MF_ONE_MINUS_INPUT: return "f(1-input)";

	case MF_RANDOM: return "f(Random)";

	case MF_TRIANGLE: return "f(Triangle)";

	case MF_PROGRAM1: return "f(Program1)";

	case MF_PROGRAM2: return "f(Program2)";

	case MF_PROGRAM3: return "f(Program3)";

	case MF_PROGRAM4: return "f(Program4)";

	case MF_COLLISION: return "f(Collision)";

	}
	return 0;
}
// Sets the value that all four "program" functions return, whatever their input is.
void TModulatorFunction::SetProgramValue(float fValue) // FUNCTION: SHH 0x10cadd20
{
	m_fProgram = fValue;
}
// Returns true if isname is the display name of the current function; upper and lower case matter.
bool TModulatorFunction::IsName(const char* isname) // FUNCTION: SHH 0x10cadd40
{
	if (StrCmp(GetName(), isname) == 0) return true;
	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cadd70 ??_GTModulatorFunction@@UAEPAXI@Z
