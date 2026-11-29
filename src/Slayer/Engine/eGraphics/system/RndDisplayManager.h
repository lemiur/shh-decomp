#ifndef RNDDISPLAYMANAGER_H
#define RNDDISPLAYMANAGER_H

template <class T>
struct TRndMergeableFlags
{
	T m_sumFlags;

	TRndMergeableFlags() { m_sumFlags = 0; }
	TRndMergeableFlags& operator+=(const T val) { m_sumFlags |= val; return *this; }
};

template <class T>
struct TRndThreadSafeMergeableFlags
{
	// The PC renderer has one render thread.
	TRndMergeableFlags<T> m_flags[1];

	T operator&(const T val) const { return m_flags[0].m_sumFlags & val; }
	TRndThreadSafeMergeableFlags& operator+=(const T val) { m_flags[0] += val; return *this; }
};

struct TRndThreadSafeFlags32
{
	unsigned int m_flags[1];
	unsigned int operator&(const unsigned int val) const;
	bool operator==(const unsigned int val) const;
	bool operator==(const TRndThreadSafeFlags32&) const;
	TRndThreadSafeFlags32& operator|=(const unsigned int val);
	TRndThreadSafeFlags32& operator|=(const TRndThreadSafeFlags32&);
	TRndThreadSafeFlags32& operator&=(const unsigned int val);
	TRndThreadSafeFlags32& operator&=(const TRndThreadSafeFlags32& other);
	unsigned int operator[](const unsigned int);
	unsigned int Flags() const;
	TRndThreadSafeFlags32();
};

struct TRndTexture;

struct TRndDisplayManager
{
private:
	static bool s_bRequestedBlurredBackBufferBands[1];
	static TRndTexture* m_pBackBufferRenderTarget;

public:
	static TRndTexture* GetBackBufferRenderTarget() { return m_pBackBufferRenderTarget; }

	static void RequestBlurredBackBufferBands()
	{
		s_bRequestedBlurredBackBufferBands[0] = true;
	}
};

#endif
