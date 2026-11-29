#ifndef SCENEBONEANIMAPI_H
#define SCENEBONEANIMAPI_H

struct TIDString;
struct TMatrix4;

namespace TAnimationAPI
{
struct TAnimationCallback
{
	void* m_SkelInst;
	TAnimationCallback* m_pNext;

	TAnimationCallback();
	TAnimationCallback(void* skelInst) : m_SkelInst(skelInst), m_pNext(0) {}
	virtual ~TAnimationCallback()
	{
		m_pNext = 0;
		m_SkelInst = 0;
	}
	virtual void Update(float Elapsed) = 0;
};

int Skel_GetBoneIndex(void* hAnim, const TIDString& boneName);
void Skel_GetBoneTransformInWorldSpace(void* hAnim, int boneIndex, TMatrix4& transform);
void Skel_GetBoneTransformInModelSpace(void* hAnim, int boneIndex, TMatrix4& transform);
}

#endif
