#ifndef RNDMOTIONBLURAGENT_H
#define RNDMOTIONBLURAGENT_H

#include "RndAgent.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMathHomogeneousMatrix.h"
#include "../../../Standard/StdSimple.h"

struct TRndRenderable;
struct TRndMotionBlurAgent : public TRndAgent
{
	struct CameraInfo
	{
		TMatrix4 m_cameraMatrix; // check alignment
		TMatrix4 m_viewMatrix; // check alignment
		TMatrix4x4 m_projectionMatrix; // check alignment
		TMatrix4x4 m_transposedProjectionMatrix; // check alignment
		TRectangle m_viewport;
		TVector4 m_viewportConstants; // check alignment
		float m_depthCoefficients[4];
		float m_depthMin;
		float m_depthMax;
		TMatrix4x4 m_transpossedWorldViewProjectionMatrix; // check alignment
	};
private:
	TRndMotionBlurAgent::CameraInfo m_oldCameraInfo; // check alignment
	TRndMotionBlurAgent::CameraInfo m_currentCameraInfo; // check alignment
	TMatrix4 m_viewMatrixDelta; // check alignment
	TMatrix4* m_matrixCache;
	int m_matrixCacheCount;
	int m_nextFreeMatrixCacheMatrix;
	struct MatrixCacheEntry
	{
		const TRndRenderable* m_associatedRenderable;
		TMatrix4x4 m_transposedWorldViewProjectionLastFrame; // check alignment
		TMatrix4x4 m_transposedWorldViewLastFrame; // check alignment
		int m_offsetIntoMatrixCache;
		int m_matrixCacheCount;
	};
	TRndMotionBlurAgent::MatrixCacheEntry* m_matrixCacheEntries;
	int m_matrixCacheEntriesCount;
	int m_nextFreeMatrixCacheMatrixEntry;
	TRndMotionBlurAgent::MatrixCacheEntry* GetNewEntry();
	TRndMotionBlurAgent::MatrixCacheEntry* GetEntryByRenderable(const TRndRenderable* renderable);
	void PushMatrixOntoCache(const TMatrix4* data, const int);
	bool m_enabled;
	float m_cameraBlurMultiplier;
public:
	TRndMotionBlurAgent();
	virtual ~TRndMotionBlurAgent();
	virtual void Execute();
	void ReadCameraData();
	static void PreAllocateTextures();
private:
	void ExecuteVelocityBufferConstruction();
	void ExecuteMatrixCopy();
	void ExecuteFullScreenPass();
public:
	void SetEnabled(bool enabled);
	bool IsEnabled();
	void SetCameraBlurMultiplier(float multiplier);
	static void LoadShaders();
	static void UnloadShaders();
};

inline void TRndMotionBlurAgent::SetEnabled(bool enabled)
{
	m_enabled = enabled;
}

inline void TRndMotionBlurAgent::SetCameraBlurMultiplier(float multiplier)
{
	m_cameraBlurMultiplier = multiplier;
}

#endif
