// flags: /O2 /Ob2
#include "stdQuadTree.h"













void getPolyCenter(TVectorP* pos, unsigned int nside, TVector& center) // FUNCTION: SHH 0x10092e30
{
	center.Zero();

	for (unsigned int i = 0; i < nside; ++i)
	{
		center.x += pos[i].x;
		center.y += pos[i].y;
		center.z += pos[i].z;
	}
	float inverse = 1.0f / nside;
	center.x *= inverse;
	center.y *= inverse;
	center.z *= inverse;

}


void TQuadTree::GetQuadCenter(TVector* pos, TVector& center) // FUNCTION: SHH 0x10093110
{
	center.x = (pos[0].x + pos[1].x + pos[2].x + pos[3].x) * 0.25f;
	center.y = (pos[0].y + pos[1].y + pos[2].y + pos[3].y) * 0.25f;
	center.z = (pos[0].z + pos[1].z + pos[2].z + pos[3].z) * 0.25f;
}


TQuadTree* TQuadTree::IsPointIn(TQuadTree* node, TVector& v) // FUNCTION: SHH 0x10093200
{
	if (node->m_Type != LEAF_NODE)
	{
		for (unsigned int i = 0; i < sizeof(node->m_Nodes) / sizeof(*node->m_Nodes); ++i)
		{
			if (node->m_Nodes[i])
			{
				TQuadTree* result = IsPointIn(node->m_Nodes[i], v);
				if (result)
					return result;
			}
		}
	}
	else if (node->m_Box.Contains(v, 0.001f))
		return node;
	return 0;




}























































TQuadTree* TQuadTree::CreateFromList(TVectorP* pos, unsigned int numVerts, unsigned int numFaces, unsigned int numLevel) // STUB: SHH 0x100945c0 // 1423/1423. The only diff is the line immediate at +306. If permitted, put ASSERT(node!=NULL) on PC/X360 r 140 and the one-line loop on 141, leaving 142 fixed.
{
	TVector center;
	TBoundBox box(pos[0], pos[0]);
	for (unsigned int i = 1; i < numVerts; ++i)
		box.AddPoint(TVector(pos[i]));
	TQuadTree* root = new TQuadTree;
	if (!root)
		return 0;
	root->m_Box = box;
	root->CreateNode(0, numLevel);
	unsigned int iVert = 0;
	for (unsigned int i = 0; i < numFaces; ++i)
	{
		TVectorP* pFace = &pos[iVert];
		unsigned int count = extractNumFaces(pFace);
		getPolyCenter(pFace, count, center);
		TQuadTree* node = IsPointIn(root, center);


		ASSERT(node!=NULL);
		for (unsigned int j = 0; j < count; ++j)
			node->m_TBox.AddPoint(TVector(pos[iVert + j]));
		ASSERT(node->m_Polys+1<NUM_QUADS_PER_NODE);
		if (!node->m_DataPointer)
		{
			node->m_Flags |= e_IndexOnly;
			node->m_DataPointer = new unsigned int[NUM_QUADS_PER_NODE];
		}
		static_cast<unsigned int*>(node->m_DataPointer)[node->m_Polys] = iVert;
		++node->m_Polys;
		iVert += count;
	}
	CalculateNodesPolys(root);
	RemoveEmptyNodes(root);
	RecalculateNodesBBox(root);
	return root;
}

// FUNCTION: SHH 0x10092930 ?Set@TVectorP@@QAEXMMM@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x10092de0 ??_GTQuadTree@@QAEPAXI@Z
