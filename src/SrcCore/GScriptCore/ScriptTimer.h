#ifndef SCRIPTTIMER_H
#define SCRIPTTIMER_H


struct ScriptTimer
{
	int ticks;
	float time;
	static float elapsed;
	static void UpdateElapsed(float fElapsed);
	static float GetElapsed() { return elapsed; }
	ScriptTimer() { time = 0.0f; ticks = 0; }
	ScriptTimer(int i);
	ScriptTimer(float f);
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
