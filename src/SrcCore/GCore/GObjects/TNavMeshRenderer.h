#ifndef TNAVMESHRENDERER_H
#define TNAVMESHRENDERER_H

#include "../../../Slayer/Standard/StdBitField.h"
#include "../../../Slayer/Standard/StdColor.h"

struct TNavMesh;

enum ENMRenderFlags
{
	NMRENDER_SHOWEDGES = 1,
	NMRENDER_SHOWNODES = 2,
	NMRENDER_COSTCOLOR = 4,
	NMRENDER_SHOWBLOCKED = 8,
	NMRENDER_SHOWFACEIDS = 16,
	NMRENDER_SHOWSHADED = 32,
	NMRENDER_SHOWSECTORS = 64,
	NMRENDER_COUNT = 65,
};

struct TNavMeshRenderer
{
	TNavMeshRenderer(); // tnavmeshrenderer.cpp:29
	~TNavMeshRenderer(); // tnavmeshrenderer.cpp:41
	void Initialize(TNavMesh* pNavMesh); // tnavmeshrenderer.cpp:46
	void Render(); // tnavmeshrenderer.cpp:51
	void SetHighCostThreshold(unsigned int nCost) { m_nHighCostThreshold = nCost; } // tnavmeshrenderer.h:46
	unsigned int GetHighCostThreshold() { return m_nHighCostThreshold; }
	void RenderFlag_Set(ENMRenderFlags eFlag) { m_renderBits.Set(eFlag); } // tnavmeshrenderer.h:49
	void RenderFlag_Unset(ENMRenderFlags eFlag) { m_renderBits.Unset(eFlag); }

protected:
	void RenderEdges(); // tnavmeshrenderer.cpp:251
	void RenderNodes(); // tnavmeshrenderer.cpp:371
	void RenderFaces(); // tnavmeshrenderer.cpp:87
	void RenderSectors(); // tnavmeshrenderer.cpp:195

	TBitField<65> m_renderBits; /* +0x000 */
	TNavMesh* m_pNavMesh; /* +0x00C */
	unsigned int m_nHighCostThreshold; /* +0x010 */
	TRGB m_highCostNodeColor; /* +0x014 */
	TRGB m_lowCostNodeColor; /* +0x020 */
	TRGB m_edgeColor; /* +0x02C */
}; // sizeof 0x38

#endif
