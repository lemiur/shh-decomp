#ifndef STDQUADTREE_H
#define STDQUADTREE_H

#include "StdMathBound.h"
#include "StdAssert.h"
#include "StdMem_Track.h"

union FloatInt
{
	float f;
	int i;
};

enum { NUM_QUADS_PER_NODE = 5000 };















inline unsigned int extractNumFaces(TVectorP* v) // FUNCTION: SHH 0x10092cd0
{
	FloatInt fi;
	unsigned int ret;

	fi.f = v->x;
	ret = fi.i & 7;
	fi.f = v->y;
	ret += fi.i & 7;
	fi.f = v->z;
	ret += fi.i & 7;
	ASSERT((ret > 2) && (ret<17));
	return ret;
}

struct TQuadTree
{
	enum
	{
		e_IndexOnly = 1,
		e_VectorList = 2,
		e_ColorList = 4,
		e_NormalList = 8,
		e_UVList = 16,
		e_DMAList = 32,
		e_Visible = 4096,
		e_DoNotDelete = 0x100000
	};

	// Names inferred from the tests in CreateNode and IsPointIn.
	enum { ROOT_NODE, BRANCH_NODE, LEAF_NODE };

	unsigned int m_Flags;
	unsigned int m_Type;
	TBoundSphere m_Sphere;
	TBoundBox m_Box;
	TBoundBox m_TBox;
	unsigned int m_Polys;
	void* m_DataPointer;
	TQuadTree* m_Nodes[4];

	TQuadTree();
	~TQuadTree();
	void ClearNodeFlags();
	void ClearNode();
	int CreateNode(int level, int max_level);
	static void RemoveEmptyNodes(TQuadTree* node);
	static void CalculateNodesPolys(TQuadTree* node);
	static void RecalculateNodesBBox(TQuadTree* node);
	void Cull();
	static TQuadTree* IsPointIn(TQuadTree* node, TVector& v);
	static TQuadTree* CreateFromList(TVectorP* pos, unsigned int numVerts, unsigned int numFaces, unsigned int numLevel);
	static void GetQuadCenter(TVector* pos, TVector& center);
};

inline TQuadTree::TQuadTree() // FUNCTION: SHH 0x10093d70
{
	m_Flags = 0;
	m_Polys = 0;
	m_DataPointer = 0;
	m_Type = ROOT_NODE;
	for (int i = 0; i < 4; ++i)
		m_Nodes[i] = 0;


}

inline TQuadTree::~TQuadTree() // FUNCTION: SHH 0x10092d60
{
	if (!(m_Flags & e_DoNotDelete) && m_DataPointer)
	{
		operator delete(m_DataPointer);
		m_DataPointer = 0;
	}
}

inline void TQuadTree::ClearNode() // FUNCTION: SHH 0x10093e10
{
	for (unsigned int i = 0; i < sizeof(m_Nodes) / sizeof(*m_Nodes); ++i)
	{
		if (m_Nodes[i])
		{
			m_Nodes[i]->ClearNode();
			delete m_Nodes[i];
			m_Nodes[i] = 0;
		}
	}
}

inline int TQuadTree::CreateNode(int level, int max_level) // STUB: SHH 0x10093e90 // Child construction and bounding-box initialization emit different instructions.
{
	TBoundBox boxes[4];
	m_Box.SplitQuad(boxes);
	if (level == 0)
		m_Type = ROOT_NODE;
	else if (level == max_level)
	{
		m_Type = LEAF_NODE;
		return 1;
	}
	else
		m_Type = BRANCH_NODE;

	int count = 0;
	for (unsigned int i = 0; i < sizeof(m_Nodes) / sizeof(*m_Nodes); ++i)
	{
		m_Nodes[i] = new TQuadTree;
		if (m_Nodes[i])
		{
			m_Nodes[i]->m_Box = boxes[i];
			m_Nodes[i]->m_TBox = m_Nodes[i]->m_Box;
			count += m_Nodes[i]->CreateNode(level + 1, max_level);
		}
	}
	return count;
}

inline void TQuadTree::RemoveEmptyNodes(TQuadTree* node) // FUNCTION: SHH 0x10094130
{
	if (node)
	{
		for (unsigned int i = 0; i < sizeof(node->m_Nodes) / sizeof(*node->m_Nodes); ++i)
		{
			if (node->m_Nodes[i])
			{
				if (node->m_Nodes[i]->m_Polys <= 0)
				{
					node->m_Nodes[i]->ClearNode();
					delete node->m_Nodes[i];
					node->m_Nodes[i] = 0;
				}
				else
					RemoveEmptyNodes(node->m_Nodes[i]);
			}
		}
	}
}

inline void TQuadTree::CalculateNodesPolys(TQuadTree* node) // FUNCTION: SHH 0x10092d90
{
	unsigned int nPolys = 0;
	if (node->m_Type != LEAF_NODE)
	{
		for (unsigned int i = 0; i < sizeof(node->m_Nodes) / sizeof(*node->m_Nodes); ++i)
		{
			if (node->m_Nodes[i])
			{
				if (node->m_Nodes[i]->m_Type != LEAF_NODE)
					CalculateNodesPolys(node->m_Nodes[i]);
				nPolys += node->m_Nodes[i]->m_Polys;
			}
		}
		node->m_Polys = nPolys;
	}
}

inline void TQuadTree::RecalculateNodesBBox(TQuadTree* node) // STUB: SHH 0x100941c0 // The per-branch sphere conversion and aggregate stores differ.
{
	TBoundBox boxes[4];
	if (node->m_Type == LEAF_NODE)
	{
		node->m_Box = node->m_TBox;
		node->m_Box.ToSphere(node->m_Sphere);
	}
	else
	{
		unsigned int count = 0;
		for (unsigned int i = 0; i < sizeof(node->m_Nodes) / sizeof(*node->m_Nodes); ++i)
		{
			TQuadTree* child = node->m_Nodes[i];
			if (child)
			{
				RecalculateNodesBBox(child);
				boxes[count++] = child->m_Box;
			}
		}
		node->m_Box.FromBoxes(boxes, count);
		node->m_Box.ToSphere(node->m_Sphere);
	}
}

void getPolyCenter(TVectorP* pos, unsigned int nside, TVector& center);

#endif
