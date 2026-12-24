#include "ScriptTimer.h"

// GLOBAL: SHH 0x11eb36cc
float ScriptTimer::elapsed;





// Adds the time since the last update, so that a script can count up with timer++. Unlike a normal postfix
// operator, it returns the new value.
ScriptTimer ScriptTimer::operator++(int __formal) // FUNCTION: SHH 0x111ac2f0
{
	return *this = ScriptTimer(time + elapsed);

}
// Subtracts the time since the last update, to count down with timer--. The timer can go below 0.
ScriptTimer ScriptTimer::operator--(int __formal) // FUNCTION: SHH 0x111ac360
{
	return *this = ScriptTimer(time - elapsed);

}


// Sets the timer to a number of ticks. The operators here take an integer as ticks and a float as seconds,
// except for * and /, where the number is a plain factor.
ScriptTimer ScriptTimer::operator=(int i) // FUNCTION: SHH 0x111ac3d0
{
	ScriptTimer t(i);
	return *this = t;
}
// Sets the timer to a number of seconds.
ScriptTimer ScriptTimer::operator=(float f) // FUNCTION: SHH 0x111ac410
{
	return *this = ScriptTimer(f);

}
// Copies the time of another timer and works out the ticks from it again.
ScriptTimer ScriptTimer::operator=(ScriptTimer t) // FUNCTION: SHH 0x111ac460
{
	ScriptTimer timer(t.time);
	ticks = timer.ticks;
	time = timer.time;
	return *this;
}



// Returns the timer's value plus a number of ticks. The timer itself does not change.
ScriptTimer ScriptTimer::operator+(int i) // FUNCTION: SHH 0x111ac4c0
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return result;
}
// Returns the timer's value plus a number of seconds.
ScriptTimer ScriptTimer::operator+(float f) // FUNCTION: SHH 0x111ac540
{
	ScriptTimer result(time + f);
	return result;
}
// Returns the sum of two timers.
ScriptTimer ScriptTimer::operator+(ScriptTimer t) // FUNCTION: SHH 0x111ac5a0
{
	ScriptTimer result(time + t.time);
	return result;
}



// Moves the timer forward by a number of ticks.
ScriptTimer ScriptTimer::operator+=(int i) // FUNCTION: SHH 0x111ac600
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return *this = result;
}
// Moves the timer forward by a number of seconds.
ScriptTimer ScriptTimer::operator+=(float f) // FUNCTION: SHH 0x111ac690
{
	ScriptTimer result(time + f);
	return *this = result;
}
// Adds the value of another timer to this one.
ScriptTimer ScriptTimer::operator+=(ScriptTimer t) // FUNCTION: SHH 0x111ac700
{
	ScriptTimer result(time + t.time);
	return *this = result;
}



// Returns the timer's value minus a number of ticks. The timer itself does not change.
ScriptTimer ScriptTimer::operator-(int i) // FUNCTION: SHH 0x111ac770
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return result;
}
// Returns the timer's value minus a number of seconds.
ScriptTimer ScriptTimer::operator-(float f) // FUNCTION: SHH 0x111ac7f0
{
	ScriptTimer result(time - f);
	return result;
}
// Returns the difference between two timers, which can be negative.
ScriptTimer ScriptTimer::operator-(ScriptTimer t) // FUNCTION: SHH 0x111ac850
{
	ScriptTimer result(time - t.time);
	return result;
}



// Moves the timer back by a number of ticks.
ScriptTimer ScriptTimer::operator-=(int i) // FUNCTION: SHH 0x111ac8b0
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return *this = result;
}
// Moves the timer back by a number of seconds.
ScriptTimer ScriptTimer::operator-=(float f) // FUNCTION: SHH 0x111ac940
{
	ScriptTimer result(time - f);
	return *this = result;
}
// Subtracts the value of another timer from this one.
ScriptTimer ScriptTimer::operator-=(ScriptTimer t) // FUNCTION: SHH 0x111ac9b0
{
	ScriptTimer result(time - t.time);
	return *this = result;
}



// Returns the timer's whole ticks multiplied by a number. Fractions of a tick are lost.
ScriptTimer ScriptTimer::operator*(int i) // FUNCTION: SHH 0x111aca20
{
	ScriptTimer result(ticks * i);
	return result;
}
// Returns the timer's value multiplied by a factor. Fractions of a tick are kept.
ScriptTimer ScriptTimer::operator*(float f) // FUNCTION: SHH 0x111aca60
{
	ScriptTimer result(time * f);
	return result;
}
// Returns a timer whose tick count is the product of both tick counts.
ScriptTimer ScriptTimer::operator*(ScriptTimer t) // FUNCTION: SHH 0x111acac0
{
	ScriptTimer result(ticks * t.ticks);
	return result;
}



// Multiplies the timer's whole ticks by a number. Fractions of a tick are lost.
ScriptTimer ScriptTimer::operator*=(int i) // FUNCTION: SHH 0x111acb00
{
	ScriptTimer result(ticks * i);
	return *this = result;
}
// Scales the timer by a factor and keeps fractions of a tick.
ScriptTimer ScriptTimer::operator*=(float f) // FUNCTION: SHH 0x111acb40
{
	ScriptTimer result(time * f);
	return *this = result;
}
// Multiplies the timer's tick count by that of another timer.
ScriptTimer ScriptTimer::operator*=(ScriptTimer t) // FUNCTION: SHH 0x111acbb0
{
	ScriptTimer result(ticks * t.ticks);
	return *this = result;
}



// Returns the timer's ticks divided by a number, cut down to whole ticks.
ScriptTimer ScriptTimer::operator/(int i) // FUNCTION: SHH 0x111acbf0
{
	ScriptTimer result(ticks / i);
	return result;
}
// Returns the timer's value divided by a number. Fractions of a tick are kept.
ScriptTimer ScriptTimer::operator/(float f) // FUNCTION: SHH 0x111acc30
{
	ScriptTimer result(time / f);
	return result;
}
// Returns a timer whose tick count is the quotient of both tick counts. The other must not be at 0.
ScriptTimer ScriptTimer::operator/(ScriptTimer t) // FUNCTION: SHH 0x111acc90
{
	ScriptTimer result(ticks / t.ticks);
	return result;
}



// Divides the timer's ticks by a number and drops any fraction of a tick.
ScriptTimer ScriptTimer::operator/=(int i) // FUNCTION: SHH 0x111accd0
{
	ScriptTimer result(ticks / i);
	return *this = result;
}
// Divides the timer by a number and keeps fractions of a tick.
ScriptTimer ScriptTimer::operator/=(float f) // FUNCTION: SHH 0x111acd10
{
	ScriptTimer result(time / f);
	return *this = result;
}
// Divides the timer's tick count by that of another timer, which must not be at 0.
ScriptTimer ScriptTimer::operator/=(ScriptTimer t) // FUNCTION: SHH 0x111acd80
{
	ScriptTimer result(ticks / t.ticks);
	return *this = result;
}



// Returns true if the timer is at 0, or less than one tick away from it.
bool ScriptTimer::operator!() // FUNCTION: SHH 0x111acdc0
{
	return !ticks;
}
// Returns true if the timer is not at the given tick.
bool ScriptTimer::operator!=(int i) // FUNCTION: SHH 0x111acde0
{
	ScriptTimer t(i);
	return ticks != t.ticks;
}
// Returns true unless the timer shows exactly the given number of seconds.
bool ScriptTimer::operator!=(float f) // FUNCTION: SHH 0x111ace10
{
	return time != ScriptTimer(f).time;

}
// Returns true if the two timers are at different ticks.
bool ScriptTimer::operator!=(ScriptTimer t) // FUNCTION: SHH 0x111ace70
{
	return ticks != ScriptTimer(t.time).ticks;

}



// Returns true once the timer is past the given tick.
bool ScriptTimer::operator>(int i) // FUNCTION: SHH 0x111acec0
{
	ScriptTimer t(i);
	return ticks > t.ticks;
}
// Returns true once the timer shows more than the given number of seconds.
bool ScriptTimer::operator>(float f) // FUNCTION: SHH 0x111acef0
{
	return time > ScriptTimer(f).time;

}
// Returns true if this timer is at a later tick than the other.
bool ScriptTimer::operator>(ScriptTimer t) // FUNCTION: SHH 0x111acf50
{
	return ticks > ScriptTimer(t.time).ticks;

}



// Returns true as long as the timer has not reached the given tick.
bool ScriptTimer::operator<(int i) // FUNCTION: SHH 0x111acfa0
{
	ScriptTimer t(i);
	return ticks < t.ticks;
}
// Returns true as long as the timer shows less than the given number of seconds.
bool ScriptTimer::operator<(float f) // FUNCTION: SHH 0x111acfd0
{
	return time < ScriptTimer(f).time;

}
// Returns true if this timer is at an earlier tick than the other.
bool ScriptTimer::operator<(ScriptTimer t) // FUNCTION: SHH 0x111ad030
{
	return ticks < ScriptTimer(t.time).ticks;

}



// Returns true once the timer has reached the given tick.
bool ScriptTimer::operator>=(int i) // FUNCTION: SHH 0x111ad080
{
	ScriptTimer t(i);
	return ticks >= t.ticks;
}
// Returns true once the timer has reached the given number of seconds.
bool ScriptTimer::operator>=(float f) // FUNCTION: SHH 0x111ad0b0
{
	return time >= ScriptTimer(f).time;

}
// Returns true if this timer is at the same tick as the other, or ahead of it.
bool ScriptTimer::operator>=(ScriptTimer t) // FUNCTION: SHH 0x111ad110
{
	return ticks >= ScriptTimer(t.time).ticks;

}



// Returns true as long as the timer is not past the given tick.
bool ScriptTimer::operator<=(int i) // FUNCTION: SHH 0x111ad160
{
	ScriptTimer t(i);
	return ticks <= t.ticks;
}
// Returns true as long as the timer does not show more than the given number of seconds.
bool ScriptTimer::operator<=(float f) // FUNCTION: SHH 0x111ad190
{
	return time <= ScriptTimer(f).time;

}
// Returns true if this timer is at the same tick as the other, or behind it.
bool ScriptTimer::operator<=(ScriptTimer t) // FUNCTION: SHH 0x111ad1f0
{
	return ticks <= ScriptTimer(t.time).ticks;

}



// Returns true if the timer is at the given tick.
bool ScriptTimer::operator==(int i) // FUNCTION: SHH 0x111ad240
{
	ScriptTimer t(i);
	return ticks == t.ticks;
}
// Returns true only if the timer shows exactly the given number of seconds, which is rarely the case.
bool ScriptTimer::operator==(float f) // FUNCTION: SHH 0x111ad270
{
	return time == ScriptTimer(f).time;

}
// Returns true if both timers are at the same tick.
bool ScriptTimer::operator==(ScriptTimer t) // FUNCTION: SHH 0x111ad2d0
{
	return ticks == ScriptTimer(t.time).ticks;

}
