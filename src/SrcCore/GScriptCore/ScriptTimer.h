#ifndef SCRIPTTIMER_H
#define SCRIPTTIMER_H

#include "StdTime.h"


struct ScriptTimer
{
	int ticks;
	float time;
	static float elapsed;
	static void UpdateElapsed(float fElapsed) { elapsed = fElapsed; }
	static float GetElapsed() { return elapsed; }





	ScriptTimer() { time = 0.0f; ticks = 0; }
	ScriptTimer(int i) { time = TTickTime::TicksToTime(i); ticks = TTickTime::TimeToTicks(time); }
	ScriptTimer(float f) { time = f; ticks = TTickTime::TimeToTicks(f); }
	operator int();
	operator float();
	ScriptTimer operator++(int __formal);
	ScriptTimer operator--(int __formal);
	ScriptTimer operator=(int i);
	ScriptTimer operator=(float f);
	ScriptTimer operator=(ScriptTimer);
	ScriptTimer operator+(int i);
	ScriptTimer operator+(float f);
	ScriptTimer operator+(ScriptTimer);
	ScriptTimer operator+=(int i);
	ScriptTimer operator+=(float f);
	ScriptTimer operator+=(ScriptTimer);
	ScriptTimer operator-(int i);
	ScriptTimer operator-(float f);
	ScriptTimer operator-(ScriptTimer);
	ScriptTimer operator-=(int i);
	ScriptTimer operator-=(float f);
	ScriptTimer operator-=(ScriptTimer);
	ScriptTimer operator*(int i);
	ScriptTimer operator*(float f);
	ScriptTimer operator*(ScriptTimer);
	ScriptTimer operator*=(int i);
	ScriptTimer operator*=(float f);
	ScriptTimer operator*=(ScriptTimer);
	ScriptTimer operator/(int i);
	ScriptTimer operator/(float f);
	ScriptTimer operator/(ScriptTimer);
	ScriptTimer operator/=(int i);
	ScriptTimer operator/=(float f);
	ScriptTimer operator/=(ScriptTimer);
	bool operator!();
	bool operator!=(int i);
	bool operator!=(float f);
	bool operator!=(ScriptTimer);
	bool operator>(int i);
	bool operator>(float f);
	bool operator>(ScriptTimer);
	bool operator<(int i);
	bool operator<(float f);
	bool operator<(ScriptTimer);
	bool operator>=(int i);
	bool operator>=(float f);
	bool operator>=(ScriptTimer);
	bool operator<=(int i);
	bool operator<=(float f);
	bool operator<=(ScriptTimer);
	bool operator==(int i);
	bool operator==(float f);
	bool operator==(ScriptTimer);
};

#endif
