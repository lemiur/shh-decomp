#ifndef FXINSTANCEMANAGER_H
#define FXINSTANCEMANAGER_H

template <class T> struct TResource;
struct TFXTemplate;
struct TFXInstance;

struct TFXEffectsInstanceManager
{
	static void Init();
	static void Deinit();
	static void Reset();
	static void InitParticleInstancePool(unsigned int nSize);
	static void InitMeshInstancePool(unsigned int nSize);
	static int GetInstancePeak(int aInstanceType);
	static int GetInstanceActive(int aInstanceType);
	static TFXInstance* AllocDynamicInstance(TResource<TFXTemplate>& pTemplate);
	static void FreeDynamicInstance(TFXInstance* pInstance);
};

#endif
