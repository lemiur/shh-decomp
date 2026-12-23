// StdSystemTime.cpp -- read and format the system clock.
// flags: /O2 /Ob2
#include "StdSystemTime.h"
#include "StdString.h"
#include <time.h>
#include <exception>















TSystemTime::TSystemTime() // FUNCTION: SHH 0x10c9a9a0
{
	Get();
}


void TSystemTime::Get() // FUNCTION: SHH 0x10c9a9c0
{
	systime = static_cast<unsigned int>(time(0));
}


void TSystemTime::ToString(TString& dst) // FUNCTION: SHH 0x10c9a9e0
{

	time_t t = systime;
	char buffer[256];

	strftime(buffer, sizeof(buffer), "%m-%d-%y %H:%M", gmtime(&t));
	dst.Set(buffer);
}
