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
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	const char* SlayEd_QueryDrawSpriteID();
	virtual void Prop_Serialize();
	virtual bool Init();
	bool CreateCollision();
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	float GetRadius() const;
	float GetWidth() const;
	float GetHeight() const;
	float GetDepth() const;
	void SetRadius(float Radius);
	void SetWidth(float Width);
	void SetHeight(float Height);
	void SetDepth(float Depth);
	int GetBoundType() const;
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

#endif
