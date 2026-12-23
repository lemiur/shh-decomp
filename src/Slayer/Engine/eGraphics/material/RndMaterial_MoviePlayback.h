#ifndef RNDMATERIAL_MOVIEPLAYBACK_H
#define RNDMATERIAL_MOVIEPLAYBACK_H

#include "Material/RndMaterial.h"

struct TRndMoviePlayer;
// Draws the full-screen movie when the quad that uses this material is rendered.
struct TRndMaterial_MoviePlayback : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable*, bool&, unsigned int&, unsigned int&, bool&, bool&);
public:
	TRndMaterial_MoviePlayback();
	virtual ~TRndMaterial_MoviePlayback();
	TRndMoviePlayer* m_pMoviePlayer;
	bool bIsDirty;
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	virtual unsigned int GetVersion();
	void SetMoviePlayer(TRndMoviePlayer* pMoviePlayer);
};










// Returns 1, the version number of this material class.
inline unsigned int TRndMaterial_MoviePlayback::GetVersion() { return 1; } // FUNCTION: SHH 0x110b9f70
// Sets the movie player whose frames are drawn, or 0 for none. The material does not take ownership.
inline void TRndMaterial_MoviePlayback::SetMoviePlayer(TRndMoviePlayer* pMoviePlayer) { m_pMoviePlayer = pMoviePlayer; }

#endif
