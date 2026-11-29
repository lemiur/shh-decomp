#ifndef STDTIME_H
#define STDTIME_H

struct TTickTime
{
	static float m_tickTime;
	static int m_tps;

	static void Set(float time);
	static void SetTPS(int ticksPerSecond);
	static float TicksToTime(int ticks);
	static int TimeToTicks(float time)
	{
		float ticks = time * static_cast<float>(m_tps) + 0.5;
		int wholeTicks = static_cast<int>(ticks);
		return wholeTicks > ticks ? wholeTicks - 1 : wholeTicks;
	}
};

#endif
