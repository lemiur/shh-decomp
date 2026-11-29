#ifndef STDSTATISTICS_H
#define STDSTATISTICS_H

#include "StdIDString.hpp"

enum EStatCategory
{
	ESTATCATEGORY_FRAMERATE,
	ESTATCATEGORY_TESTING,
	ESTATCATEGORY_RENDER_SCENE_MANAGEMENT,
	ESTATCATEGORY_RENDER_LIGHTING,
	ESTATCATEGORY_RENDER_MATERIALS,
	ESTATCATEGORY_RENDER_IMM,
	ESTATCATEGORY_RENDER_GEOMETRY,
	ESTATCATEGORY_RENDER_DECALS,
	ESTATCATEGORY_RENDER_WATERSIMULATIONS,
	ESTATCATEGORY_COUNT
};

enum
{
	MAX_STAT_NAMELEN = 32,
	MAX_STAT_POOL_NODE = 256
};

struct TStatisticsManager
{
	struct TStatisticsNode
	{
		TStatisticsNode* pNext;
		EStatCategory category;
		TIDString name;
		int value;
	};

	char m_dCategoryName[ESTATCATEGORY_COUNT][MAX_STAT_NAMELEN];
	bool m_dCategoryReset[ESTATCATEGORY_COUNT];

	TStatisticsManager();
	~TStatisticsManager();
	static void SetupCategory(EStatCategory category, const char* pDescription, bool resetManually);
	static void ResetStandard();
	static void ResetCategory(EStatCategory category);
	static TStatisticsNode* Increment(TStatisticsNode* pStatNode, const TIDString& str, EStatCategory category, int addValue);
	static TStatisticsManager* Instance();
	static void MergeRenderThreadStatistics();
	static const TStatisticsNode* Query(EStatCategory category);

protected:
	TStatisticsNode* m_dList[ESTATCATEGORY_COUNT];
	TStatisticsNode m_dPool[MAX_STAT_POOL_NODE];
	int m_nPool;
};

#endif
