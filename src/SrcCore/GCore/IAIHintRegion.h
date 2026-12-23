#ifndef IAIHINTREGION_H
#define IAIHINTREGION_H
#include "XMLHeader.h"
#include "IAIHint.h"
#include "VariableOperationNames.h"
struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TAI;
struct TInstRenderData;
struct TArchive;
struct TBoundBox;
#include "HintBoundTypeNames.h"
// The enum's home is not recorded; it is declared with the class that stores it.
enum EAIHintBoundType {
	HINTBOUND_INVALID = -1,
	HINTBOUND_Box = 0,
	HINTBOUND_Cylinder = 1
}; // sizeof 0x4

struct IAIHintRegion : public IAIHint /* +0x0 */ {
	INSTANCE_DECLARE(IAIHintRegion, IAIHint, true) // FUNCTION: SHH 0x106bb480 // FUNCTION: SHH 0x106bb4b0 // FUNCTION: SHH 0x106bb550 // FUNCTION: SHH 0x106bb580 // FUNCTION: SHH 0x106bb5a0
	IAIHintRegion(); // iaihintregion.cpp:44
	// [compiler-generated] IAIHintRegion(const IAIHintRegion&);
	virtual ~IAIHintRegion(); // override, iaihintregion.cpp:57
	virtual bool ClaimHint(TAI* pAI) { return true; } // FUNCTION: SHH 0x106bb5b0
	virtual bool CanHintMove() { return false; } // FUNCTION: SHH 0x106bb5d0
	virtual void InitInLevel(); // override, iaihintregion.cpp:71
	virtual const TVector& GetHintUsePosition(TAI* pAI); // override, iaihintregion.cpp:99
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 146, iaihintregion.cpp:137
	virtual const char* SlayEd_QueryDrawSpriteID(); // iaihintregion.cpp:146
	virtual void SerializeProperties(TArchive& aArchive); // override, iaihintregion.cpp:112
	virtual void Prop_Serialize(); // override, iaihintregion.cpp:117
	virtual void RenderDebug(); // override, iaihintregion.cpp:302
	EAIHintBoundType GetBoundType() const { return m_eBoundType; }
	float GetWidth() const { return m_fWidth; }
	float GetHeight() const { return m_fHeight; }
	float GetDepth() const { return m_fDepth; }
	float GetRadius() const { return m_fWidth; }
	void SetBoundType(EAIHintBoundType eType) { m_eBoundType = eType; }
	void SetWidth(float fWidth) { m_fWidth = fWidth; }
	void SetRadius(float fRadius) { m_fWidth = fRadius; }
	void SetHeight(float fHeight) { m_fHeight = fHeight; }
	void SetDepth(float fDepth) { m_fDepth = fDepth; }
	void GetAABB(TBoundBox& AABB); // iaihintregion.cpp:386
	bool PointInRegion(const TVector& vPoint, float fBloat); // iaihintregion.cpp:331
	virtual bool IsExportable() const { return true; } // FUNCTION: SHH 0x106bb5e0
protected:
	EAIHintBoundType m_eBoundType; /* +0x380 */
	float m_fWidth; /* +0x384 */
	float m_fHeight; /* +0x388 */
	float m_fDepth; /* +0x38C */
	TVector m_vUsePosition; /* +0x390 */ // check alignment
	TVector m_vGroundPosition; /* +0x3A0 */ // check alignment
}; // sizeof 0x3B0

#endif
