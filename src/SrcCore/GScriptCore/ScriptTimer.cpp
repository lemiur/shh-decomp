#include "ScriptTimer.h"

// GLOBAL: SHH 0x11eb36cc
float ScriptTimer::elapsed;







ScriptTimer ScriptTimer::operator++(int __formal) // STUB: SHH 0x111ac2f0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return *this = ScriptTimer(time + elapsed);

}

ScriptTimer ScriptTimer::operator--(int __formal) // STUB: SHH 0x111ac360 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return *this = ScriptTimer(time - elapsed);

}




ScriptTimer ScriptTimer::operator=(int i) // FUNCTION: SHH 0x111ac3d0
{
	ScriptTimer t(i);
	return *this = t;
}

ScriptTimer ScriptTimer::operator=(float f) // STUB: SHH 0x111ac410 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return *this = ScriptTimer(f);

}

ScriptTimer ScriptTimer::operator=(ScriptTimer t) // STUB: SHH 0x111ac460 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer timer(t.time);
	ticks = timer.ticks;
	time = timer.time;
	return *this;
}




ScriptTimer ScriptTimer::operator+(int i) // STUB: SHH 0x111ac4c0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return result;
}

ScriptTimer ScriptTimer::operator+(float f) // STUB: SHH 0x111ac540 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time + f);
	return result;
}

ScriptTimer ScriptTimer::operator+(ScriptTimer t) // STUB: SHH 0x111ac5a0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time + t.time);
	return result;
}




ScriptTimer ScriptTimer::operator+=(int i) // STUB: SHH 0x111ac600 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return *this = result;
}

ScriptTimer ScriptTimer::operator+=(float f) // STUB: SHH 0x111ac690 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time + f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator+=(ScriptTimer t) // STUB: SHH 0x111ac700 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time + t.time);
	return *this = result;
}




ScriptTimer ScriptTimer::operator-(int i) // STUB: SHH 0x111ac770 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return result;
}

ScriptTimer ScriptTimer::operator-(float f) // STUB: SHH 0x111ac7f0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time - f);
	return result;
}

ScriptTimer ScriptTimer::operator-(ScriptTimer t) // STUB: SHH 0x111ac850 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time - t.time);
	return result;
}




ScriptTimer ScriptTimer::operator-=(int i) // STUB: SHH 0x111ac8b0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return *this = result;
}

ScriptTimer ScriptTimer::operator-=(float f) // STUB: SHH 0x111ac940 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time - f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator-=(ScriptTimer t) // STUB: SHH 0x111ac9b0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time - t.time);
	return *this = result;
}




ScriptTimer ScriptTimer::operator*(int i) // FUNCTION: SHH 0x111aca20
{
	ScriptTimer result(ticks * i);
	return result;
}

ScriptTimer ScriptTimer::operator*(float f) // STUB: SHH 0x111aca60 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time * f);
	return result;
}

ScriptTimer ScriptTimer::operator*(ScriptTimer t) // FUNCTION: SHH 0x111acac0
{
	ScriptTimer result(ticks * t.ticks);
	return result;
}




ScriptTimer ScriptTimer::operator*=(int i) // FUNCTION: SHH 0x111acb00
{
	ScriptTimer result(ticks * i);
	return *this = result;
}

ScriptTimer ScriptTimer::operator*=(float f) // STUB: SHH 0x111acb40 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time * f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator*=(ScriptTimer t) // FUNCTION: SHH 0x111acbb0
{
	ScriptTimer result(ticks * t.ticks);
	return *this = result;
}




ScriptTimer ScriptTimer::operator/(int i) // FUNCTION: SHH 0x111acbf0
{
	ScriptTimer result(ticks / i);
	return result;
}

ScriptTimer ScriptTimer::operator/(float f) // STUB: SHH 0x111acc30 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time / f);
	return result;
}

ScriptTimer ScriptTimer::operator/(ScriptTimer t) // FUNCTION: SHH 0x111acc90
{
	ScriptTimer result(ticks / t.ticks);
	return result;
}




ScriptTimer ScriptTimer::operator/=(int i) // FUNCTION: SHH 0x111accd0
{
	ScriptTimer result(ticks / i);
	return *this = result;
}

ScriptTimer ScriptTimer::operator/=(float f) // STUB: SHH 0x111acd10 // Float-to-tick conversion differs in SSE2 promotion order.
{
	ScriptTimer result(time / f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator/=(ScriptTimer t) // FUNCTION: SHH 0x111acd80
{
	ScriptTimer result(ticks / t.ticks);
	return *this = result;
}




bool ScriptTimer::operator!() // FUNCTION: SHH 0x111acdc0
{
	return !ticks;
}

bool ScriptTimer::operator!=(int i) // FUNCTION: SHH 0x111acde0
{
	ScriptTimer t(i);
	return ticks != t.ticks;
}

bool ScriptTimer::operator!=(float f) // STUB: SHH 0x111ace10 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return time != ScriptTimer(f).time;

}

bool ScriptTimer::operator!=(ScriptTimer t) // STUB: SHH 0x111ace70 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return ticks != ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator>(int i) // FUNCTION: SHH 0x111acec0
{
	ScriptTimer t(i);
	return ticks > t.ticks;
}

bool ScriptTimer::operator>(float f) // STUB: SHH 0x111acef0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return time > ScriptTimer(f).time;

}

bool ScriptTimer::operator>(ScriptTimer t) // STUB: SHH 0x111acf50 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return ticks > ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator<(int i) // FUNCTION: SHH 0x111acfa0
{
	ScriptTimer t(i);
	return ticks < t.ticks;
}

bool ScriptTimer::operator<(float f) // STUB: SHH 0x111acfd0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return time < ScriptTimer(f).time;

}

bool ScriptTimer::operator<(ScriptTimer t) // STUB: SHH 0x111ad030 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return ticks < ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator>=(int i) // FUNCTION: SHH 0x111ad080
{
	ScriptTimer t(i);
	return ticks >= t.ticks;
}

bool ScriptTimer::operator>=(float f) // STUB: SHH 0x111ad0b0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return time >= ScriptTimer(f).time;

}

bool ScriptTimer::operator>=(ScriptTimer t) // STUB: SHH 0x111ad110 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return ticks >= ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator<=(int i) // FUNCTION: SHH 0x111ad160
{
	ScriptTimer t(i);
	return ticks <= t.ticks;
}

bool ScriptTimer::operator<=(float f) // STUB: SHH 0x111ad190 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return time <= ScriptTimer(f).time;

}

bool ScriptTimer::operator<=(ScriptTimer t) // STUB: SHH 0x111ad1f0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return ticks <= ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator==(int i) // FUNCTION: SHH 0x111ad240
{
	ScriptTimer t(i);
	return ticks == t.ticks;
}

bool ScriptTimer::operator==(float f) // STUB: SHH 0x111ad270 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return time == ScriptTimer(f).time;

}

bool ScriptTimer::operator==(ScriptTimer t) // STUB: SHH 0x111ad2d0 // Float-to-tick conversion differs in SSE2 promotion order.
{
	return ticks == ScriptTimer(t.time).ticks;

}
