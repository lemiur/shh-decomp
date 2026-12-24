#ifndef TINSTRENDERDATA_H
#define TINSTRENDERDATA_H

#include "TInstRenderDataPrim.h"
#include "../../../Slayer/Standard/StdString.h"
#include "../IInstancePtr.hpp"
#include "../../../Slayer/Standard/StdIDString.hpp"
#include "../../../Slayer/Standard/StdMathMatrix.h"
#include "StdGlobalResource.h"

struct TTypeInfoPrim;
struct TInstRenderDataSprite : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataSprite, TInstRenderData)
	TString name; /* +0x040 */
	float size; /* +0x044 */
	TInstRenderDataSprite(const TString& _name, float _size) : TInstRenderData(RENDER_DEFAULT) { name = _name; size = _size; } // tinstrenderdata.h:140
	virtual ~TInstRenderDataSprite(); // override, tinstrenderdata.h:141
}; // sizeof 0x50
// Direction marker in the level editor, for one direction along an axis of the object or for all of them.
struct TInstRenderDataDirection : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataDirection, TInstRenderData) // tinstrenderdata.h:113
	enum {
		showDir_none = 0,
		showDir_xPos = 1,
		showDir_xNeg = 2,
		showDir_yPos = 3,
		showDir_yNeg = 4,
		showDir_zPos = 5,
		showDir_zNeg = 6,
		showDir_all = 7,
	};
	int showDirType; /* +0x040 */
	TMatrix4 deltaMatrix; /* +0x050 */
	TInstRenderDataDirection(int _showDirType, const TMatrix4& _deltaMatrix = TMatrix4(true))
		: TInstRenderData(RENDER_DEFAULT) { showDirType = _showDirType; deltaMatrix = _deltaMatrix; } // tinstrenderdata.h:130
	virtual ~TInstRenderDataDirection() {} // tinstrenderdata.h:131
}; // sizeof 0x90

struct TRndTexture;
// The X360 PDB's class; no PC unit constructs one. Retail's objects show a TResource<TRndTexture> completed here, ahead of
// the TResource<TRndModel> below: that is the order of the TResource<T>::Null initialisers in IShellCasingManager.cpp.
struct TInstRenderDataTagArea : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataTagArea, TInstRenderData)
	TResource<TRndTexture> m_hndOutline; /* +0x040 */
	TResource<TRndTexture> m_hndFill; /* +0x044 */
	TVector m_vULCorner; /* +0x050 */
	TVector m_vLRCorner; /* +0x060 */
	TInstRenderDataTagArea(TResource<TRndTexture>& outline, TResource<TRndTexture>& fill, const TVector& ulCorner, const TVector& lrCorner);
}; // sizeof 0x70

struct TRndModel;
struct TInstRenderDataMesh : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataMesh, TInstRenderData) // tinstrenderdata.h:402
	TString path; /* +0x040 */
	TString relName; /* +0x044 */
	TIDString subName; /* +0x048 */
	bool valid; /* +0x054 */
	bool nobackface; /* +0x055 */
	bool loadFromLevelDir; /* +0x056 */
	bool bCanBeBuffered; /* +0x057 */
	TMatrix4 preTransform; /* +0x060 */
	const char* pTextureSetSuffix; /* +0x0A0 */
	TResource<TRndModel> pRndModel; /* +0x0A4 */
	TResource<TRndModel> pRndTemplate; /* +0x0A8 */
	TInstRenderDataMesh(const TString& _path, const TString& _name, bool _nobackface, const char* _pTextureSetSuffix); // tinstrenderdata.cpp:7
	virtual ~TInstRenderDataMesh(); // override, tinstrenderdata.cpp:58
}; // sizeof 0xB0

// PC only: the render data IEntity::SlayEd_QueryDrawInfo adds for an entity with no mesh and no sprite. The
// name is the bytes'; the class is not in the X360 PDB.
struct TInstRenderDataDefault : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataDefault, TInstRenderData) // FUNCTION: SHH 0x10334350 // FUNCTION: SHH 0x10334380 // FUNCTION: SHH 0x10334400 // FUNCTION: SHH 0x10334430
	TInstRenderDataDefault() : TInstRenderData(RENDER_DEFAULT) {}
	virtual ~TInstRenderDataDefault() {}
	unsigned char unk40[0x10]; /* +0x040: not touched by the constructor; its type is not known */
}; // sizeof 0x50

struct IInstance;
struct TInstRenderDataLink : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataLink, TInstRenderData) // FUNCTION: SHH 0x10114510 // FUNCTION: SHH 0x10114540 // FUNCTION: SHH 0x10114660 // FUNCTION: SHH 0x10114690
	IInstancePtr<IInstance> pInstanceFrom; /* +0x040 */
	IInstancePtr<IInstance> pInstanceTo; /* +0x044 */
	TVector vFrom; /* +0x050 */
	TVector vTo; /* +0x060 */
	TRGB rgbColor; /* +0x070 */
	float fArrowDist; /* +0x07C */
	bool bOrigPoints; /* +0x080 */
	bool bDirectional; /* +0x081 */
	bool m_alwaysDraw; /* +0x082 */
	TVector offsetTo; /* +0x090 */
	char bindToBonename[32]; /* +0x0A0 */
	TInstRenderDataLink(const IInstancePtr<IInstance>&, const IInstancePtr<IInstance>&, const TVector&, const TVector&, const TRGB&, bool, float, bool);
	TInstRenderDataLink(const IInstancePtr<IInstance>& _pInstanceFrom, const IInstancePtr<IInstance>& _pInstanceTo, const TRGB& _rgbColor, bool _bDirectional, float _fArrowDist, bool alwaysDraw) // tinstrenderdata.h:526 // FUNCTION: SHH 0x10114380
		: TInstRenderData(RENDER_DEFAULT), rgbColor(1.0f, 1.0f, 1.0f), m_alwaysDraw(alwaysDraw)
	{
		m_nFilter = RENDER_LINK;
		pInstanceFrom = _pInstanceFrom;
		pInstanceTo = _pInstanceTo;
		rgbColor = _rgbColor;
		bDirectional = _bDirectional;
		bOrigPoints = false;
		fArrowDist = _fArrowDist;
		offsetTo.Zero();
		bindToBonename[0] = 0;
	}
	TInstRenderDataLink(const TVector&, const TVector&, const TRGB&, bool, float, bool);
	virtual ~TInstRenderDataLink() {} // override, tinstrenderdata.h:556
}; // sizeof 0xC0
// Sphere in the level editor, such as the range of a light or the radius of a trigger.
struct TInstRenderDataSphere : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataSphere, TInstRenderData)
	TVector center; /* +0x040 */
	float radius; /* +0x050 */
	TInstRenderDataSphere(const TVector& _center, float _radius) // FUNCTION: SHH 0x1021fc70
		: TInstRenderData(RENDER_DEFAULT), center(_center), radius(_radius)
	{
	}
	TInstRenderDataSphere(const TVector& _center, float _radius, const TRGB& color)
		: TInstRenderData(RENDER_DEFAULT), center(_center), radius(_radius)
	{
		m_bUseOverrideColor = true;
		m_rgbColor = color;
	}
	virtual ~TInstRenderDataSphere() {}
}; // sizeof 0x60
// Straight line in the level editor between two points relative to the object.
struct TInstRenderDataLine : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataLine, TInstRenderData) // FUNCTION: SHH 0x1030c2e0 // FUNCTION: SHH 0x1030c310 // FUNCTION: SHH 0x1030c390 // FUNCTION: SHH 0x1030c3c0
	TVector v1; /* +0x040 */
	TVector v2; /* +0x050 */
	TInstRenderDataLine(const TVector& _v1, const TVector& _v2)
		: TInstRenderData(RENDER_DEFAULT)
	{
		v1 = _v1;
		v2 = _v2;
	}
	virtual ~TInstRenderDataLine() {}
}; // sizeof 0x60
// Nothing to release beyond the members.
inline TInstRenderDataSprite::~TInstRenderDataSprite() {}
// Box in the level editor. originaAtBase puts the object's origin at the bottom of the box.
struct TInstRenderDataBox : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataBox, TInstRenderData)
	TVector vSize;
	bool originaAtBase;

	TInstRenderDataBox(const TVector& _vSize, const TVector& _vOffset, bool _useBaseOrigin = false) : TInstRenderData(RENDER_DEFAULT) { vSize = _vSize; m_offset = _vOffset; originaAtBase = _useBaseOrigin; }
	TInstRenderDataBox(const TVector& _vSize, bool _useBaseOrigin, const TVector& _vOffset) // FUNCTION: SHH 0x1021fa90
		: TInstRenderData(RENDER_DEFAULT)
	{
		vSize = _vSize;
		originaAtBase = _useBaseOrigin;
		m_offset = _vOffset;
	}
	virtual ~TInstRenderDataBox() {}
};
// Cylinder in the level editor, given by the centres of its two ends and its radius.
struct TInstRenderDataCylinder : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataCylinder, TInstRenderData)
	TVector v1;
	TVector v2;
	float radius;
	int nRadialSection;

	TInstRenderDataCylinder(const TVector& _v1, const TVector& _v2, float _radius, int _nRadialSection, bool _allowNonVertical) : TInstRenderData(RENDER_DEFAULT) { v1 = _v1; v2 = _v2; radius = _radius; nRadialSection = _nRadialSection; m_allowNonVertical = _allowNonVertical; }
	virtual ~TInstRenderDataCylinder() {}
};
// Base class of the handles that a designer drags in the level editor. Axis 1 is x, 2 is y and 4 is z.
struct TInstHandleData : public TRTTI
{
	RTTI_DECLARE(TInstHandleData, TRTTI)

	TInstHandleData() : m_nHandleAxis(0), m_fScale(0.5f), m_bAxisAligned(true) {}
	virtual ~TInstHandleData() {}

	int m_nHandleAxis;
	float m_fScale;
	bool m_bAxisAligned;
};
// Drag handle with a position relative to the object, for example at the top of a box.
struct TInstHandleDataPosition : public TInstHandleData
{
	RTTI_DECLARE(TInstHandleDataPosition, TInstHandleData)

	TInstHandleDataPosition(const TVector& vPos = TVector(0.0f, 0.0f, 0.0f)) : m_vPosition(vPos) {}
	virtual ~TInstHandleDataPosition() {}

	TVector m_vPosition;
};
// Group of shapes and drag handles in the level editor. It owns them.
struct TInstRenderDataHandler : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataHandler, TInstRenderData)
	// Starts without shapes and handles; derived classes add their own.
	TInstRenderDataHandler() : TInstRenderData(RENDER_DEFAULT) {} // FUNCTION: SHH 0x10221580
	virtual ~TInstRenderDataHandler();
	virtual bool OnHandleUpdate(TInstHandleData* pInstHandleData) { return false; }

	TArray<TInstRenderData*> m_aInstRenderDataArray;
	TArray<TInstHandleData*> m_aInstHandleDataArray;
};
// Deletes the handles and the shapes of the group.
inline TInstRenderDataHandler::~TInstRenderDataHandler()
{
	for (int i = 0, n = m_aInstHandleDataArray.Length(); i < n; ++i)
	{
		delete m_aInstHandleDataArray.At(i);
	}

	for (int i = 0, n = m_aInstRenderDataArray.Length(); i < n; ++i)
	{
		delete m_aInstRenderDataArray.At(i);
	}
}

struct TLightFan;
struct TLensFlare;
struct TGlow;
// Preview of a light fan in the level editor. It only points to the fan and does not own it.
struct TInstRenderDataLightFan : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataLightFan, TInstRenderData) // FUNCTION: SHH 0x107c1770 // FUNCTION: SHH 0x107c17a0 // FUNCTION: SHH 0x107c1820 // FUNCTION: SHH 0x107c1850
	TLightFan* m_pLightFan;

	TInstRenderDataLightFan(TLightFan* pLightFan)
		: TInstRenderData(RENDER_DEFAULT), m_pLightFan(pLightFan)
	{
	}


};
// Preview of a lens flare or a set of glows in the level editor; m_aRenderMode tells which.
struct TInstRenderDataLensFlare : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataLensFlare, TInstRenderData) // FUNCTION: SHH 0x1073acb0 // FUNCTION: SHH 0x1073ace0 // FUNCTION: SHH 0x1073ad60 // FUNCTION: SHH 0x1073ad90
	enum { erLensFlare, erLensGlow } m_aRenderMode;
	TLensFlare* m_pLensFlare;
	TGlow* m_pLensGlow;
	int m_nGlowCount;
	float m_fGlowDistance;
	bool m_bEndValues;
	float m_fEndSize;
	float m_fEndAlpha;
	bool m_bShowDistanceMarker;

	TInstRenderDataLensFlare(TLensFlare* pLensFlare)
		: TInstRenderData(RENDER_DEFAULT), m_pLensFlare(pLensFlare)
	{
		m_aRenderMode = erLensFlare;
	}

	TInstRenderDataLensFlare(TGlow* pLensGlow, int nCount, float fDistance, float fEndAlpha, float fEndSize, bool bShowDistance)
		: TInstRenderData(RENDER_DEFAULT), m_pLensGlow(pLensGlow), m_nGlowCount(nCount), m_fGlowDistance(fDistance),
		  m_bShowDistanceMarker(bShowDistance)
	{
		m_bEndValues = true;
		m_fEndSize = fEndSize;
		m_fEndAlpha = fEndAlpha;
		m_aRenderMode = erLensGlow;
	}

	TInstRenderDataLensFlare(TGlow* pLensGlow, int nCount, float fDistance, bool bShowDistance)
		: TInstRenderData(RENDER_DEFAULT), m_pLensGlow(pLensGlow), m_nGlowCount(nCount), m_fGlowDistance(fDistance),
		  m_bShowDistanceMarker(bShowDistance)
	{
		m_bEndValues = false;
		m_aRenderMode = erLensGlow;
	}
	virtual ~TInstRenderDataLensFlare() {}
};
// Text label in the level editor, with a position and a 2D offset.
struct TInstRenderData3DText : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderData3DText, TInstRenderData) // FUNCTION: SHH 0x103d81c0 // FUNCTION: SHH 0x103d81f0 // FUNCTION: SHH 0x103d8270 // FUNCTION: SHH 0x103d82a0

	TString m_strText;
	TVector m_vPosition;
	TVector2 m_vOffset;
	// Creates a label with the given text and 2D offset at position zero.
	TInstRenderData3DText(const TString& strText, const TVector2& vOffset) : TInstRenderData(RENDER_DEFAULT), m_strText(strText), m_vPosition(0.0f, 0.0f, 0.0f), m_vOffset(vOffset) {} // FUNCTION: SHH 0x10e97070
	TInstRenderData3DText(const char* strText, const TVector2& vOffset);
	void UpdatePosition(const TVector& vPosition);
};
// Field of view in the level editor, given by an angle, a radius and an offset to the facing direction.
struct TInstRenderDataFOV : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataFOV, TInstRenderData)
	float m_angle;
	float m_radius;
	float m_facingOffset;
	TInstRenderDataFOV(float angle, float radius, float facingOffset = 0.0f)
		: TInstRenderData(RENDER_DEFAULT)
	{
		m_angle = angle;
		m_radius = radius;
		m_facingOffset = facingOffset;
	}
};
// Flat rectangle in the level editor, such as a bound that is a plane.
struct TInstRenderDataPlane : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataPlane, TInstRenderData) // FUNCTION: SHH 0x10481370 // FUNCTION: SHH 0x104813a0 // FUNCTION: SHH 0x10481420 // FUNCTION: SHH 0x10481450
	TVector2 size;
	TInstRenderDataPlane(const TVector2& _size) : TInstRenderData(RENDER_DEFAULT) { size = _size; }
	virtual ~TInstRenderDataPlane() {}
};

#endif
