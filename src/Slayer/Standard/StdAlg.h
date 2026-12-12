#ifndef STDALG_H
#define STDALG_H

#include <algorithm>

namespace Std
{
	template <class InIt, class OutIt>
	inline OutIt Copy(InIt first, InIt last, OutIt dest) // stdalg.h:92
	{
		return std::copy(first, last, dest);
	}

	template <class FwdIt, class Ty>
	inline FwdIt LowerBound(FwdIt first, FwdIt last, const Ty& val) // stdalg.h:591
	{
		return std::lower_bound(first, last, val);
	}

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

	template <class Container>
	class insert_iterator
	{
	public:
		struct tarray_iterator_tag {};
		typedef tarray_iterator_tag iterator_category;
		typedef Container container_type;
		typedef typename Container::reference reference;
		typedef typename Container::value_type value_type;
		typedef typename Container::difference_type difference_type;
		typedef typename Container::pointer pointer;

		insert_iterator(Container& c, pointer where) : container(&c), iter(where) {} // stdalg.h:926

		insert_iterator& operator=(const value_type& val) // stdalg.h:930
		{
			iter = container->Insert(iter, val);
			++iter;
			return *this;
		}

		insert_iterator& operator*() { return *this; } // stdalg.h:937
		insert_iterator& operator++() { return *this; } // stdalg.h:942
		insert_iterator& operator++(int) { return *this; }

	private:
		Container* container;
		pointer iter;
	};

	template <class Container, class Iter>
	inline insert_iterator<Container> Inserter(Container& c, Iter where) // stdalg.h:959
	{
		return insert_iterator<Container>(c, where);
	}
}

#endif
