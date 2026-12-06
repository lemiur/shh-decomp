#ifndef RNDMOVIE_BINK_H
#define RNDMOVIE_BINK_H

struct BINKRECT
{
	int Left;
	int Top;
	int Width;
	int Height;
};

// Public prefix of the Bink handle consumed by the renderer.
struct BINK
{
	unsigned int Width;
	unsigned int Height;
	unsigned int Frames;
	unsigned int FrameNum;
	unsigned int LastFrameNum;
	unsigned int FrameRate;
	unsigned int FrameRateDiv;
	unsigned int ReadError;
	unsigned int OpenFlags;
	unsigned int BinkType;
	unsigned int Size;
	unsigned int FrameSize;
	unsigned int SndSize;
	BINKRECT FrameRects[8];
};

struct BINKPLANE
{
	int Allocate;
	void* Buffer;
	unsigned int BufferPitch;
};

struct BINKFRAMEPLANESET
{
	BINKPLANE YPlane;
	BINKPLANE cRPlane;
	BINKPLANE cBPlane;
	BINKPLANE APlane;
};

struct BINKFRAMEBUFFERS
{
	int TotalFrames;
	unsigned int YABufferWidth;
	unsigned int YABufferHeight;
	unsigned int cRcBBufferWidth;
	unsigned int cRcBBufferHeight;
	unsigned int FrameNum;
	BINKFRAMEPLANESET Frames[2];
};

struct BINKREALTIME
{
	unsigned int FrameNum;
	unsigned int FrameRate;
	unsigned int FrameRateDiv;
	unsigned int Frames;
	unsigned int FramesTime;
	unsigned int FramesVideoDecompTime;
	unsigned int FramesAudioDecompTime;
	unsigned int FramesReadTime;
	unsigned int FramesIdleReadTime;
	unsigned int FramesThreadReadTime;
	unsigned int FramesBlitTime;
	unsigned int ReadBufferSize;
	unsigned int ReadBufferUsed;
	unsigned int FramesDataRate;
};

struct BINKSUMMARY
{
	unsigned int Width;
	unsigned int Height;
	unsigned int TotalTime;
	unsigned int FileFrameRate;
	unsigned int FileFrameRateDiv;
	unsigned int FrameRate;
	unsigned int FrameRateDiv;
	unsigned int TotalOpenTime;
	unsigned int TotalFrames;
	unsigned int TotalPlayedFrames;
	unsigned int SkippedFrames;
	unsigned int SkippedBlits;
	unsigned int SoundSkips;
	unsigned int TotalBlitTime;
	unsigned int TotalReadTime;
	unsigned int TotalVideoDecompTime;
	unsigned int TotalAudioDecompTime;
	unsigned int TotalIdleReadTime;
	unsigned int TotalBackReadTime;
	unsigned int TotalReadSpeed;
	unsigned int SlowestFrameTime;
	unsigned int Slowest2FrameTime;
	unsigned int SlowestFrameNum;
	unsigned int Slowest2FrameNum;
	unsigned int AverageDataRate;
	unsigned int AverageFrameSize;
	unsigned int HighestMemAmount;
	unsigned int TotalIOMemory;
	unsigned int HighestIOUsed;
	unsigned int Highest1SecRate;
	unsigned int Highest1SecFrame;
};

typedef void* (__stdcall *BINKMEMALLOC)(unsigned int);
typedef void (__stdcall *BINKMEMFREE)(void*);
typedef void* (__stdcall *BINKSNDSYSOPEN)(unsigned int);

extern "C"
{
	__declspec(dllimport) void __stdcall BinkSetMemory(BINKMEMALLOC allocate, BINKMEMFREE freeMemory);
	__declspec(dllimport) int __stdcall BinkPause(BINK* bink, int pause);
	__declspec(dllimport) void __stdcall BinkGoto(BINK* bink, unsigned int frame, unsigned int flags);
	__declspec(dllimport) void __stdcall BinkSetVolume(BINK* bink, unsigned int track, int volume);
	__declspec(dllimport) void __stdcall BinkClose(BINK* bink);
	__declspec(dllimport) int __stdcall BinkWait(BINK* bink);
	__declspec(dllimport) int __stdcall BinkDoFrame(BINK* bink);
	__declspec(dllimport) void __stdcall BinkNextFrame(BINK* bink);
	__declspec(dllimport) int __stdcall BinkShouldSkip(BINK* bink);
	__declspec(dllimport) void __stdcall BinkGetSummary(BINK* bink, BINKSUMMARY* summary);
	__declspec(dllimport) void __stdcall BinkGetRealtime(BINK* bink, BINKREALTIME* realtime, unsigned int frames);
	__declspec(dllimport) int __stdcall BinkControlBackgroundIO(BINK* bink, unsigned int command);
	__declspec(dllimport) void __stdcall BinkSetSoundTrack(unsigned int trackCount, unsigned int* tracks);
	__declspec(dllimport) BINK* __stdcall BinkOpen(const char* filename, unsigned int flags);
	__declspec(dllimport) int __stdcall BinkGetRects(BINK* bink, unsigned int flags);
	__declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned int param);
	__declspec(dllimport) int __stdcall BinkSetSoundSystem(BINKSNDSYSOPEN open, unsigned int param);
	__declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(BINK* bink, BINKFRAMEBUFFERS* fbset);
	__declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(BINK* bink, BINKFRAMEBUFFERS* fbset);
}

enum
{
	BINKFROMMEMORY = 0x04000000,
	BINKBGIOSUSPEND = 1,
	BINKBGIORESUME = 2
};

#endif
