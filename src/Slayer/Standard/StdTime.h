#ifndef STDTIME_H
#define STDTIME_H
#include <exception>
struct TTickTime
{
	static float m_tickTime;
	static int m_tps;

	static void Set(float time);
	static void SetTPS(int ticksPerSecond);
	static float TicksToTime(int ticks)
	{
		return (static_cast<float>(ticks) / static_cast<float>(m_tps));
	}
	static int TimeToTicks(float time)
	{
		return static_cast<int>(time * static_cast<float>(m_tps));
	}
};

#endif
