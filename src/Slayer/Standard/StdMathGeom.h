#ifndef STDMATHGEOM_H
#define STDMATHGEOM_H

#include "StdDynArray.h"
#include "StdMathPlane.h"

void LogInput(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TPlane& plane, float EPS);
void Geom_ConvexHull(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TPlane& plane, float EPS);
void Geom_ConvexHull(TArray<int>& dHullVecIndex, const TArray<TVector>& dVector, const TArray<int>& dSourceIndex, const TPlane& plane, float EPS);
float Geom_PolyArea(const TArray<TVector>& dVector);
float Geom_PolyArea(const TArray<TVector>& dVector, const TArray<int>& dIndex);
TPlane Geom_GetBestPlane(const TArray<TVector>& dVector);
TPlane Geom_GetBestPlane(const TArray<TVector>& dVector, const TArray<int>& dIndex);
float Geom_TriangleArea(const TVector& a, const TVector& b, const TVector& c);
int Geom_LineAndPointDistance(const TVector& ps, const TVector& pe, const TVector& point, float& distance, TVector& minDistPointOnLine);

#endif
