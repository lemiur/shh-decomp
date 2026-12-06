#ifndef SHV_IBOUND_H
#define SHV_IBOUND_H

#include "../../SrcCore/GCore/GObjects/IEntity.h"

struct TDebugDrawOptions;
struct TVector;

struct IBound : public IEntity
{
	INSTANCE_DECLARE(IBound, IEntity, true)
protected:
	bool m_CreateCollision;
	float m_BoundRadius;
	float m_BoundRadiusSq;
	float m_BoundWidth;
	float m_BoundHalfWidth;
	float m_BoundDepth;
	float m_BoundHalfDepth;
	float m_BoundHeight;
	float m_BoundHalfHeight;
	int m_BoundType;
public:
	IBound();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void Prop_Serialize();
	virtual bool Init();
	bool CreateCollision();
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	float GetRadius() const { return m_BoundRadius; }
	float GetWidth() const { return m_BoundWidth; }
	float GetHeight() const { return m_BoundHeight; }
	float GetDepth() const { return m_BoundDepth; }
	void SetRadius(float Radius) { m_BoundRadius = Radius; m_BoundRadiusSq = Radius * Radius; }
	void SetWidth(float Width) { m_BoundWidth = Width; m_BoundHalfWidth = Width * 0.5f; }
	void SetHeight(float Height) { m_BoundHeight = Height; m_BoundHalfHeight = Height * 0.5f; }
	void SetDepth(float Depth) { m_BoundDepth = Depth; m_BoundHalfDepth = Depth * 0.5f; }
	int GetBoundType() const { return m_BoundType; }
	virtual void Render_Debug(const TDebugDrawOptions& options);
	virtual bool InBound(const TVector& point);
	virtual bool InOpenBottomBound(const TVector& point);
	virtual bool InOpenTopBound(const TVector& point);
	virtual bool InOpenTopAndBottomBound(const TVector& point);
	virtual TVector GetRandomPointInBound();
	TVector GetBottom();
	TVector GetCenter();
	TVector GetTop();
	TVector GetLeft();
	TVector GetRight();
	TVector GetFront();
	TVector GetBack();
};

struct ISpecialTriggerBound : public IEntity
{
	INSTANCE_DECLARE(ISpecialTriggerBound, IEntity, true)
protected:
	bool m_bTriggered;
	float m_BoundRadius;
	float m_BoundWidth;
	float m_BoundDepth;
	float m_BoundHeight;
	int m_BoundType;
	TArray<IInstancePtr<IObject> > m_dObjects;
public:
	ISpecialTriggerBound();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Event_Touch(const TEventParams_Touch& params);
	float GetRadius() const { return m_BoundRadius; }
	float GetWidth() const { return m_BoundWidth; }
	float GetHeight() const { return m_BoundHeight; }
	float GetDepth() const { return m_BoundDepth; }
	void SetRadius(float Radius) { m_BoundRadius = Radius; }
	void SetWidth(float Width) { m_BoundWidth = Width; }
	void SetHeight(float Height) { m_BoundHeight = Height; }
	void SetDepth(float Depth) { m_BoundDepth = Depth; }
	int GetBoundType() const { return m_BoundType; }
};

#endif
