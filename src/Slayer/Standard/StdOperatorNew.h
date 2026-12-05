// StdOperatorNew.h -- heap construction and destruction helpers (X360 PDB: slayer\standard\stdoperatornew.h).
#ifndef STDOPERATORNEW_H
#define STDOPERATORNEW_H

namespace operator_new
{














































template <class T> T* Instantiate() { return new T(); }
template <class T, class A> T* Instantiate(A& a) { return new T(a); }
template <class T, class A, class B> T* Instantiate(A& a, B& b) { return new T(a, b); }
template <class T> void Delete(T* p) { delete p; }
}

#endif
