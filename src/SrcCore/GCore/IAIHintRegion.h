#ifndef IAIHINTREGION_H
#define IAIHINTREGION_H

#include "IAIHint.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TAI;
struct TInstRenderData;
struct TArchive;
struct TBoundBox;

// The enum's home is not recorded; it is declared with the class that stores it.
enum EAIHintBoundType {
	HINTBOUND_INVALID = -1,
	HINTBOUND_Box = 0,
	HINTBOUND_Cylinder = 1
}; // sizeof 0x4

struct IAIHintRegion : public IAIHint /* +0x0 */ {
	INSTANCE_DECLARE(IAIHintRegion, IAIHint, false) // iaihintregion.h:43
	IAIHintRegion(); // iaihintregion.cpp:44
	// [compiler-generated] IAIHintRegion(const IAIHintRegion&);
	virtual ~IAIHintRegion(); // override, iaihintregion.cpp:57
	virtual bool ClaimHint(TAI* pAI); // override, iaihintregion.h:55
	virtual bool CanHintMove(); // override, iaihintregion.h:56
	virtual void InitInLevel(); // override, iaihintregion.cpp:71
	virtual const TVector& GetHintUsePosition(TAI* pAI); // override, iaihintregion.cpp:99
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 146, iaihintregion.cpp:137
	const char* SlayEd_QueryDrawSpriteID(); // iaihintregion.cpp:146
	virtual void SerializeProperties(TArchive& aArchive); // override, iaihintregion.cpp:112
	virtual void Prop_Serialize(); // override, iaihintregion.cpp:117
	virtual void RenderDebug(); // override, iaihintregion.cpp:302
	EAIHintBoundType GetBoundType() const;
	float GetWidth() const; // iaihintregion.h:70
	float GetHeight() const; // iaihintregion.h:71
	float GetDepth() const; // iaihintregion.h:72
	float GetRadius() const;
	void SetBoundType(EAIHintBoundType);
	void SetWidth(float);
	void SetRadius(float);
	void SetHeight(float);
	void SetDepth(float);
	void GetAABB(TBoundBox& AABB); // iaihintregion.cpp:386
	bool PointInRegion(const TVector& vPoint, float fBloat); // iaihintregion.cpp:331
	bool IsExportable() const;
protected:
	EAIHintBoundType m_eBoundType; /* +0x380 */
	float m_fWidth; /* +0x384 */
	float m_fHeight; /* +0x388 */
	float m_fDepth; /* +0x38C */
	TVector m_vUsePosition; /* +0x390 */ // check alignment
	TVector m_vGroundPosition; /* +0x3A0 */ // check alignment
}; // sizeof 0x3B0

#endif
