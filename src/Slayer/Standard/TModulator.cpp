// flags: /O2 /Ob2
#include "TModulator.h"
#include "TModulatorFunction.h"
#include "TModulatorCos.h"
#include "TModulatorCubic.h"
#include "TModulatorLinear.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdMem_Track.h"





// Nothing to set up; the base class has no data of its own.
TModulator::TModulator() // FUNCTION: SHH 0x100f6990
{
}
// Nothing to release in the base class.
TModulator::~TModulator() // FUNCTION: SHH 0x100f6a50
{
}



// Reads or writes a modulator with its type number in front. Reading creates a function, cosine, cubic or
// linear modulator, which the caller owns; any other type gives null and an assert. Function modulators always
// assert here, because they cannot be stored.
TArchive& operator<<(TArchive& aArchive, TModulator*& pMod) // FUNCTION: SHH 0x100f6a60
{
	int nType;
	if (aArchive.IsReading())
	{
		aArchive << nType;
		switch (nType)
		{
		case 2:
			pMod = new TModulatorFunction;
			break;


		case 3:

			pMod = new TModulatorCos;
			break;


		case 4:

			pMod = new TModulatorCubic;
			break;


		case 5:


			pMod = new TModulatorLinear;
			break;

		default:
			pMod = 0;
			break;
		}
	}



	else
	{
		nType = pMod->GetType();
		aArchive << nType;
	}

	if (pMod)
	{
		bool bSuccess = pMod->Serialize(aArchive);
		ASSERTMSG(bSuccess, TErrorString("Failed to serialize modulator %s -DAM", pMod->GetName()));
	}
	else
	{
		ASSERTMSG(0, "Failed to create Modulator! -DAM");
	}

	return aArchive;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x100f6d60 ??_ETModulator@@UAEPAXI@Z
