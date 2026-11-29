#ifndef RNDPROFILE_DX9_HPP
#define RNDPROFILE_DX9_HPP

struct TRndProfile
{
private:
	static TRndProfile* s_pNodes;
	static TRndProfile* s_pCurrent;
	static TRndProfile* s_pGPUNodes;
	static unsigned int s_bIsGPU;
	unsigned __int64 m_accumulatedTicks;
	unsigned __int64 m_ticks;
	TRndProfile* m_pParent;
	unsigned short m_hits;
	unsigned char m_bIsGPU;
	unsigned char m_bHasChildren;
	TRndProfile* m_pNext;
	const char* m_name;
	float GetTimeMS();
	void QueryTicks();
public:
	void BeginSample();
	void EndSample();
	void Reset();
	static void OutputStats();
	void ActivateNode();
	static void DeactivateNode();
	TRndProfile(const char*, bool);
	static void BeginGPUSample(const char* name);
	static void EndGPUSample();
	static void BeginGPUSampleCallback(unsigned int context);
	static void EndGPUSampleCallback(unsigned int context);
	static void SubtractChildTime(TRndProfile* pChild);
};

#endif
