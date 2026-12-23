#ifndef STDSEQUENCEOPTIMIZERS_HPP
#define STDSEQUENCEOPTIMIZERS_HPP

#include "IsPOD.h"
#include "StdPlacementNew.h"
#include "StdMem_Helper.h"

namespace opt {
namespace detail {
	// The element type behind a sequence position. Neither the trait nor its name is recorded; ValueOf is
	// invented. Retail only shows that the helpers know the element type of the positions they are given.
	template <class Iter> struct ValueOf;
	template <class T> struct ValueOf<T*> { typedef T Type; };
	// Copies a range into unused memory with the copy constructor, for types that need one.
	template <class In, class Out>
	inline void UninitializedCopyOpt(In first, In last, Out where, IsPODTag<false>) // FUNCTION: SHH 0x100974d0 // FUNCTION: SHH 0x1009e070
	{

		for (; first != last; ++first, ++where)
		{ placement_new<typename ValueOf<Out>::Type>(where, *first); }
	}



	template <class In, class Out>
	inline void UninitializedCopyOpt(In first, In last, Out where, IsPODTag<true>)
	{
		for (; first != last; ++first, ++where)
			*where = *first;
	}











	// Moves a range into unused memory: copy-constructs each element there and then destroys the original. The
	// version below copies the bytes of plain types in one go.
	template <class In, class Out>
	inline void MoveOpt(In first, In last, Out where, IsPODTag<false>) // FUNCTION: SHH 0x10097510
	{
		typedef typename ValueOf<In>::Type T;

		for (; first != last; ++first, ++where)
		{
			(void)placement_new<typename ValueOf<Out>::Type>(where, *first);
			first->~T();
		}
	}












	template <class T>
	inline void MoveOpt(T* first, T* last, T* where, IsPODTag<true>)
	{
		MemCpy(where, first, (last - first) * sizeof(T));
	}











































	// Calls the destructor of every element in the range. The version below does nothing, for plain types that
	// have no destructor to call.
	template <class In>
	inline void DestroyOpt(In first, In last, IsPODTag<false>) // FUNCTION: SHH 0x10097480 // FUNCTION: SHH 0x1009e040
	{
		typedef typename ValueOf<In>::Type T;
		for (; first != last; ++first)
			first->~T();
	}



	template <class In>
	inline void DestroyOpt(In, In, IsPODTag<true>)
	{
	}
}




	// Copies a range into unused memory. Uses the copy constructor, or plain assignment for types marked as
	// plain data (IsPOD).
	template <class In, class Out>
	inline void UninitializedCopy(In first, In last, Out where) // FUNCTION: SHH 0x100976f0
	{





		detail::UninitializedCopyOpt(first, last, where, detail::IsPODTag<IsPOD<typename detail::ValueOf<Out>::Type>::value>());
	}

	// Moves a range into unused memory, so that the source holds no live elements afterwards. The two must not
	// overlap.
	template <class In, class Out>
	inline void Move(In first, In last, Out where) // FUNCTION: SHH 0x10097730 // FUNCTION: SHH 0x1009e100
	{





		detail::MoveOpt(first, last, where, detail::IsPODTag<IsPOD<typename detail::ValueOf<Out>::Type>::value>());
	}














	// Destroys the elements of a range but keeps the memory. Does nothing for types marked as plain data
	// (IsPOD).
	template <class In>
	inline void Destroy(In first, In last) // FUNCTION: SHH 0x100974c0
	{





		detail::DestroyOpt(first, last, detail::IsPODTag<IsPOD<typename detail::ValueOf<In>::Type>::value>());
	}
}

namespace opt
{
	namespace detail
	{
		template <class In, class Out>
		inline void MoveBackwardsOpt(In first, In last, Out where, IsPODTag<false>)
		{
			typedef typename ValueOf<In>::Type T;
			while (first != last)
			{
				--where;
				--last;
				placement_new<typename ValueOf<Out>::Type>(where, *last);
				last->~T();
			}
		}

		template <class T>
		inline void MoveBackwardsOpt(T* first, T* last, T* where, IsPODTag<true>)
		{
			ptrdiff_t count = last - first;
			if (count)
				MemMove(where - count, first, count * sizeof(T));
		}
	}

	template <class In, class Out>
	inline void MoveBackwards(In first, In last, Out where)
	{
		detail::MoveBackwardsOpt(first, last, where, detail::IsPODTag<IsPOD<typename detail::ValueOf<Out>::Type>::value>());
	}
}

#endif
