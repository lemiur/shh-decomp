#include "RenderAPI.h"
#include "RndMaterial_MoviePlayback.h"
#include "../MoviePlayer/RndMoviePlayer.h"
#include "Geometry/rndRenderable.h"
#include "RndMaterialShaders_DX9.hpp"











// Starts without a movie player. The material neither tests nor writes depth, so the movie covers whatever is
// behind it.
TRndMaterial_MoviePlayback::TRndMaterial_MoviePlayback() // FUNCTION: SHH 0x110b9d10
{
	m_pMoviePlayer = 0;
	bIsDirty = false;
	m_type = RND_MATERIAL_MOVIEPLAYBACK;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_zTest = false;
	m_zWrite = false;

}

// Leaves the movie player alone, because the material does not own it.
TRndMaterial_MoviePlayback::~TRndMaterial_MoviePlayback() // FUNCTION: SHH 0x110b9de0
{
}


// Does nothing; the movie player loads the shaders that draw the frames.
void TRndMaterial_MoviePlayback::LoadShaders() // FUNCTION: SHH 0x110b9e00
{


}


// Does nothing, because LoadShaders() loads nothing.
void TRndMaterial_MoviePlayback::UnloadShaders() // FUNCTION: SHH 0x110b9e10
{


}


// Does nothing; the material has no settings to read from a file.
void TRndMaterial_MoviePlayback::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b9e20
{


}


// Allows the next Render() call to draw the movie frame.
void TRndMaterial_MoviePlayback::Enable() // FUNCTION: SHH 0x110b9e30
{

	bIsDirty = true;
}


// Sets the material's render flags on the renderable and keeps it out of the depth pre-pass.
void TRndMaterial_MoviePlayback::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b9e50
{
	AttachCommonToRenderable(pRenderable);


	pRenderable->DisableZPrePass();
}


// Does nothing; attaching leaves no state that has to be undone.
void TRndMaterial_MoviePlayback::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b9e90
{

}







// Lets the movie player draw its current frame into the back buffer. This happens only once per Enable(), and
// not at all without a movie player; the renderable's own geometry is never drawn.
void TRndMaterial_MoviePlayback::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b9ea0
{
	if (bIsDirty && m_pMoviePlayer && pRenderable)
	{
		m_pMoviePlayer->RenderIntoBackBuffer();
		bIsDirty = false;
	}
}


// FUNCTION: SHH 0x110b9f90 ??_GTRndMaterial_MoviePlayback@@UAEPAXI@Z
