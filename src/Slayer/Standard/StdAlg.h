#ifndef STDALG_H
#define STDALG_H

#include <algorithm>

namespace Std
{
	template <class RanIt>
	inline void Sort(RanIt first, RanIt last) // stdalg.h:687
	{
		std::sort(first, last);
	}

	template <class RanIt, class Pr>
	inline void Sort(RanIt first, RanIt last, Pr pred) // stdalg.h:695
	{
		std::sort(first, last, pred);
	}
}

#endif
