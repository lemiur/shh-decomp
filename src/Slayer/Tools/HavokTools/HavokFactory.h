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

template <class T, class A1> T* InstantiateHavokClass(A1& a1)
{
	return new T(a1);
}

template <class T, class A1, class A2, class A3> T* InstantiateHavokClass(A1& a1, A2& a2, A3& a3)
{
	return new T(a1, a2, a3);
}
}
}

#endif
