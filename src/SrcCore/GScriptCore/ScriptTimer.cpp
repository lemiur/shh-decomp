#include "ScriptTimer.h"

// GLOBAL: SHH 0x11eb36cc
float ScriptTimer::elapsed;







ScriptTimer ScriptTimer::operator++(int __formal) // FUNCTION: SHH 0x111ac2f0
{
	return *this = ScriptTimer(time + elapsed);

}

ScriptTimer ScriptTimer::operator--(int __formal) // FUNCTION: SHH 0x111ac360
{
	return *this = ScriptTimer(time - elapsed);

}




ScriptTimer ScriptTimer::operator=(int i) // FUNCTION: SHH 0x111ac3d0
{
	ScriptTimer t(i);
	return *this = t;
}

ScriptTimer ScriptTimer::operator=(float f) // FUNCTION: SHH 0x111ac410
{
	return *this = ScriptTimer(f);

}

ScriptTimer ScriptTimer::operator=(ScriptTimer t) // FUNCTION: SHH 0x111ac460
{
	ScriptTimer timer(t.time);
	ticks = timer.ticks;
	time = timer.time;
	return *this;
}




ScriptTimer ScriptTimer::operator+(int i) // FUNCTION: SHH 0x111ac4c0
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return result;
}

ScriptTimer ScriptTimer::operator+(float f) // FUNCTION: SHH 0x111ac540
{
	ScriptTimer result(time + f);
	return result;
}

ScriptTimer ScriptTimer::operator+(ScriptTimer t) // FUNCTION: SHH 0x111ac5a0
{
	ScriptTimer result(time + t.time);
	return result;
}




ScriptTimer ScriptTimer::operator+=(int i) // FUNCTION: SHH 0x111ac600
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return *this = result;
}

ScriptTimer ScriptTimer::operator+=(float f) // FUNCTION: SHH 0x111ac690
{
	ScriptTimer result(time + f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator+=(ScriptTimer t) // FUNCTION: SHH 0x111ac700
{
	ScriptTimer result(time + t.time);
	return *this = result;
}




ScriptTimer ScriptTimer::operator-(int i) // FUNCTION: SHH 0x111ac770
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return result;
}

ScriptTimer ScriptTimer::operator-(float f) // FUNCTION: SHH 0x111ac7f0
{
	ScriptTimer result(time - f);
	return result;
}

ScriptTimer ScriptTimer::operator-(ScriptTimer t) // FUNCTION: SHH 0x111ac850
{
	ScriptTimer result(time - t.time);
	return result;
}




ScriptTimer ScriptTimer::operator-=(int i) // FUNCTION: SHH 0x111ac8b0
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return *this = result;
}

ScriptTimer ScriptTimer::operator-=(float f) // FUNCTION: SHH 0x111ac940
{
	ScriptTimer result(time - f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator-=(ScriptTimer t) // FUNCTION: SHH 0x111ac9b0
{
	ScriptTimer result(time - t.time);
	return *this = result;
}




ScriptTimer ScriptTimer::operator*(int i) // FUNCTION: SHH 0x111aca20
{
	ScriptTimer result(ticks * i);
	return result;
}

ScriptTimer ScriptTimer::operator*(float f) // FUNCTION: SHH 0x111aca60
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

ScriptTimer ScriptTimer::operator*=(float f) // FUNCTION: SHH 0x111acb40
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

ScriptTimer ScriptTimer::operator/(float f) // FUNCTION: SHH 0x111acc30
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

ScriptTimer ScriptTimer::operator/=(float f) // FUNCTION: SHH 0x111acd10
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

bool ScriptTimer::operator!=(float f) // FUNCTION: SHH 0x111ace10
{
	return time != ScriptTimer(f).time;

}

bool ScriptTimer::operator!=(ScriptTimer t) // FUNCTION: SHH 0x111ace70
{
	return ticks != ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator>(int i) // FUNCTION: SHH 0x111acec0
{
	ScriptTimer t(i);
	return ticks > t.ticks;
}

bool ScriptTimer::operator>(float f) // FUNCTION: SHH 0x111acef0
{
	return time > ScriptTimer(f).time;

}

bool ScriptTimer::operator>(ScriptTimer t) // FUNCTION: SHH 0x111acf50
{
	return ticks > ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator<(int i) // FUNCTION: SHH 0x111acfa0
{
	ScriptTimer t(i);
	return ticks < t.ticks;
}

bool ScriptTimer::operator<(float f) // FUNCTION: SHH 0x111acfd0
{
	return time < ScriptTimer(f).time;

}

bool ScriptTimer::operator<(ScriptTimer t) // FUNCTION: SHH 0x111ad030
{
	return ticks < ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator>=(int i) // FUNCTION: SHH 0x111ad080
{
	ScriptTimer t(i);
	return ticks >= t.ticks;
}

bool ScriptTimer::operator>=(float f) // FUNCTION: SHH 0x111ad0b0
{
	return time >= ScriptTimer(f).time;

}

bool ScriptTimer::operator>=(ScriptTimer t) // FUNCTION: SHH 0x111ad110
{
	return ticks >= ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator<=(int i) // FUNCTION: SHH 0x111ad160
{
	ScriptTimer t(i);
	return ticks <= t.ticks;
}

bool ScriptTimer::operator<=(float f) // FUNCTION: SHH 0x111ad190
{
	return time <= ScriptTimer(f).time;

}

bool ScriptTimer::operator<=(ScriptTimer t) // FUNCTION: SHH 0x111ad1f0
{
	return ticks <= ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator==(int i) // FUNCTION: SHH 0x111ad240
{
	ScriptTimer t(i);
	return ticks == t.ticks;
}

bool ScriptTimer::operator==(float f) // FUNCTION: SHH 0x111ad270
{
	return time == ScriptTimer(f).time;

}

bool ScriptTimer::operator==(ScriptTimer t) // FUNCTION: SHH 0x111ad2d0
{
	return ticks == ScriptTimer(t.time).ticks;

}
