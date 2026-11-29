#ifndef HAVOKFACTORY_H
#define HAVOKFACTORY_H

namespace physics
{
namespace factory
{
template <class T> T* InstantiateHavokClass()
{
	return new T;
}

template <class T, class A1, class A2> T* InstantiateHavokClass(A1& a1, A2& a2)
{
	return new T(a1, a2);
}
}
}

#endif
