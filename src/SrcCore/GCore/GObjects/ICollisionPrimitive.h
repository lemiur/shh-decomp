#ifndef ICOLLISIONPRIMITIVE_H
#define ICOLLISIONPRIMITIVE_H

#include "IEntity.h"
#include "TInstRenderData.h"
struct ICollisionPrimitive : public IEntity
{
	INSTANCE_DECLARE(ICollisionPrimitive, IEntity, true)

	ICollisionPrimitive();

	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Ghost();
	virtual void UnGhost();
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);

	float GetRadius() const { return m_BoundRadius; }
	float GetWidth() const { return m_BoundWidth; }
	float GetHeight() const { return m_BoundHeight; }
	float GetDepth() const { return m_BoundDepth; }
	void SetRadius(float fRadius) { m_BoundRadius = fRadius; }
	void SetWidth(float fWidth) { m_BoundWidth = fWidth; }
	void SetHeight(float fHeight) { m_BoundHeight = fHeight; }
	void SetDepth(float fDepth) { m_BoundDepth = fDepth; }
	int GetBoundType() const { return m_BoundType; }
	const TBaseProperty* GetSurfaceMaterial() const { return m_pSurfaceMaterial; }

private:
	bool m_Invulnerable;
	float m_BoundRadius;
	float m_BoundWidth;
	float m_BoundDepth;
	float m_BoundHeight;
	int m_BoundType;
	TString m_MyClassName;
	PHYSICS_CLASS m_MyClass;
	TString m_SurfaceMaterialName;
	const TBaseProperty* m_pSurfaceMaterial;
	IInstancePtr<IObject> m_pTriggerWhenHit;
	IInstancePtr<IObject> m_pTriggerWhenTakeDamage;
	IInstancePtr<IObject> m_pTriggerWhenDie;
};

struct TCollisionPrimitiveShapeHandler : public TInstRenderDataHandler
{
private:
	ICollisionPrimitive* m_pBound;

public:
	TCollisionPrimitiveShapeHandler(ICollisionPrimitive* pBound);
	virtual bool OnHandleUpdate(TInstHandleData* pInstHandleData);
};

#endif
