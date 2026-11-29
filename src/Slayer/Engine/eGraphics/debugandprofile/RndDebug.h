#ifndef RNDDEBUG_H
#define RNDDEBUG_H
struct TRndLight;
struct TRGBA;
struct TRndPortal;
struct TRndSector;
struct TRndConvexHull;
struct TBoundSphere;
struct TBoundBox;
struct TRndVertexLight;
struct TVector;
struct TRndCamera;
struct TMatrix4;
struct TRndDebug
{
	static void DrawLightFrustum(TRndLight* pLight, const TRGBA& debugCol);
	static void DrawPortal(TRndPortal* pRndPortal, const TRGBA& debugCol);
	static void DrawSectorBoxes(TRndSector* pSector);
	static void DrawConvexHull(TRndConvexHull* pRndConvexHull, const TRGBA& debugCol);
	static void DrawBoundSphere(const TBoundSphere& sphere, const TRGBA& debugCol);
	static void DrawBoundBox(const TBoundBox& box, const TRGBA& debugCol);
	static void DrawVertexLight(const TRndVertexLight* pRndVertexLight);
	static void DrawDebugSweep(TVector* frustumBox);
	static void DrawDebugKeys();
	static void DrawLightName(TRndCamera* pCamera, TRndLight* pLight, const TRGBA& debugCol);
	static void GetLookAtMatrix(const TVector& vPos, const TVector& vDir, TMatrix4& tmDst);
protected:
	static void DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight);
	static void DrawSpotVertexLight(const TRndVertexLight* pRndVertexLight, float fAngle, const TRGBA& rgbaColor);
	static void DrawOmniVertexLight(const TRndVertexLight* pRndVertexLight);
};

#endif
