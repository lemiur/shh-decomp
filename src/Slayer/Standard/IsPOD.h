// IsPOD.h -- which element types the sequence helpers (StdSequenceOptimizers) may copy as raw memory.
#ifndef ISPOD_H
#define ISPOD_H

namespace opt
{
	namespace detail
	{
		struct IsPODTrue {
			static const bool value = true;
		protected:
			IsPODTrue();
			~IsPODTrue();
		}; // sizeof 0x1

		struct IsPODFalse {
			static const bool value = false;
		protected:
			IsPODFalse();
			~IsPODFalse();
		}; // sizeof 0x1

		// The overload selector of the ...Opt helpers.
		template <bool> struct IsPODTag {
		}; // sizeof 0x1
	}

	// IsPOD is not recorded (it never has an object); its name follows IsPODTrue, IsPODFalse and IsPODTag.
	// The list is the element types whose TArray code is the POD variant in retail; unsigned __int64 is not
	// among them.
	template <class T> struct IsPOD : public detail::IsPODFalse {};
	template <class T> struct IsPOD<T*> : public detail::IsPODTrue {};
	template <> struct IsPOD<char> : public detail::IsPODTrue {};
	template <> struct IsPOD<unsigned char> : public detail::IsPODTrue {};
	template <> struct IsPOD<bool> : public detail::IsPODTrue {};
	template <> struct IsPOD<short> : public detail::IsPODTrue {};
	template <> struct IsPOD<unsigned short> : public detail::IsPODTrue {};
	template <> struct IsPOD<int> : public detail::IsPODTrue {};
	template <> struct IsPOD<unsigned int> : public detail::IsPODTrue {};
	template <> struct IsPOD<float> : public detail::IsPODTrue {};
}

#endif
