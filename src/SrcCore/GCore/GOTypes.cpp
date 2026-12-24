#include "GOTypes.h"
#include "GO.h"
#include "IObject.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "GPhysicsInterface.h"
#include "InstanceManager.h"
#include "../GHavokPhysics/HavokPhantom.h"
#include "../GHavokPhysics/HavokShapes.h"




















// Takes damage off the hit points, which may drop below 0. Ignored on a multiplayer client, where the server
// decides.
void TGHealth::Damage(const TGDamage& aGDamage) // FUNCTION: SHH 0x1021dfe0
{
	if (TGO::MPDedicatedClient())
		return;
	current -= aGDamage.damage;
}
// Same, for a plain amount of damage.
void TGHealth::Damage(float rDamage) // FUNCTION: SHH 0x1021e020
{
	if (TGO::MPDedicatedClient())
		return;
	current -= rDamage;
}

// Exposes the current hit points to the editor, from 0 to 100000.
void TGHealth::Prop_Serialize(TPropertySystem* pPropertySystem) // FUNCTION: SHH 0x1021e060
{ pPropertySystem->Prop_AddFlt("Hit Points", current, 0, 0.0f, 100000.0f); }
































// Starts as an empty white text.
TColorString::TColorString() // FUNCTION: SHH 0x1021e0a0
{
	m_color = g_colorWhite;
}
// Makes a white text from a plain string.
TColorString::TColorString(const char* s) // FUNCTION: SHH 0x1021e0e0
{
	m_color = g_colorWhite;
	m_string.Set(s);
}
// Makes a white text.
TColorString::TColorString(const TString& s) // FUNCTION: SHH 0x1021e170
{
	m_color = g_colorWhite;
	m_string = s;
}
// Makes a text in the given color.
TColorString::TColorString(const TRGBA color, const TString& s) // FUNCTION: SHH 0x1021e1f0
{
	m_color = color;
	m_string = s;
}
// Makes a text in the given color from a plain string.
TColorString::TColorString(const TRGBA color, const char* s) // FUNCTION: SHH 0x1021e270
{
	m_color = color;
	m_string.Set(s);
}







































































































































































// Starts with default sizes but no shape. Pick a type and call Init() before the bound can detect anything.
TCollisionBound::TCollisionBound() // FUNCTION: SHH 0x1021e2f0
{
	m_radius = 16.0f;
	m_height = 64.0f;
	m_width = 64.0f;
	m_length = 64.0f;
	m_type = CB_NONE;
	m_pOwner = 0;
	m_nMyClass = PHYSICS_CLASS_NONE;
	m_handle = 0;
}
void TCollisionBound::Init(IObject* owner, PHYSICS_CLASS myClass, const TVector& offset) // FUNCTION: SHH 0x1021e370
{
	physics::InitPhysics(owner);
	physics::TPhantomProps PhantomProps(myClass);
	PhantomProps.m_offset = offset;
	switch (m_type)
	{
	case TCollisionBound::CB_CYLINDER:
		m_handle = physics::collision::CreatePhantom(owner, PhantomProps, physics::CreateShape(physics::TCylinderProps(m_radius, m_height)));
		break;
	case TCollisionBound::CB_SPHERE:
		m_handle = physics::collision::CreatePhantom(owner, PhantomProps, physics::CreateShape(physics::TSphereProps(m_radius)));
		break;
	case TCollisionBound::CB_BOX:
		m_handle = physics::collision::CreatePhantom(owner, PhantomProps, physics::CreateShape(physics::TBoxProps(TVector(m_length * 0.5, m_width * 0.5, m_height * 0.5))));
		break;
	}
	m_pOwner = owner;
	m_nMyClass = myClass;
}









// Gives the bound's collision class to its physics phantom again. A changed size is not passed on. Returns
// false if there is no phantom.
bool TCollisionBound::Update() // FUNCTION: SHH 0x1021e720
{
	if (!m_handle)
		return false;

	physics::TPhantom* pPhantom = rtti_cast<physics::TPhantom>(m_handle);
	if (pPhantom)
	{
		physics::TPhantomProps props(m_nMyClass);
		pPhantom->UpdateProps(props);
	}
	return true;
}
// Exposes the shape of the bound (none, cylinder, sphere or box) and its sizes to the editor.
void TCollisionBound::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1021e790 // Verify the bounds list and SlayEd property type.
{	pScriptDef->Prop_AddFlt("Radius", m_radius, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Height", m_height, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Width", m_width, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Length", m_length, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;



	const char* pDescBounds[] = { "None", "Cylinder", "Sphere", "Box", 0 };






	pScriptDef->Prop_AddDrp("Bound Type", reinterpret_cast<unsigned int&>(m_type), 0, pDescBounds, sizeof(pDescBounds) / sizeof(pDescBounds[0]) - 1)->SetHelpText("Determines what geometry to use as the trigger area.")->nSlayEdPropType = 2;
}


// PC only: the editor handler that draws a collision bound's grab handles.
struct TInstRenderDataCollisionBoundHandler : public TInstRenderDataHandler
{
	TInstRenderDataCollisionBoundHandler(TCollisionBound* pCollisionBound);
	virtual bool OnHandleUpdate(TInstHandleData* pInstHandleData);

	TCollisionBound* m_pCollisionBound;
};
// Gives the editor the outline of the bound and the handles that change its size.
void TCollisionBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, unsigned int nRenderFilter) // FUNCTION: SHH 0x1021e8c0
{
	dList.Add(new TInstRenderDataCollisionBoundHandler(this));

	ERenderFilter eRenderFilter = static_cast<ERenderFilter>(nRenderFilter);
	if (eRenderFilter == RENDER_DEFAULT)
		eRenderFilter = RENDER_BOUND;

	switch (m_type)
	{
	case TCollisionBound::CB_CYLINDER:
	{
		TInstRenderDataCylinder* pCylinder = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_height, 0.0f), m_radius, 4, false);
		pCylinder->m_nFilter = eRenderFilter;
		dList.Add(pCylinder);
		break;
	}
	case TCollisionBound::CB_SPHERE:
	{
		TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_radius);
		pSphere->m_nFilter = eRenderFilter;
		dList.Add(pSphere);
		break;
	}
	case TCollisionBound::CB_BOX:
	{
		TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_length, m_height, m_width), false, TVector(0.0f, 0.0f, 0.0f));
		pBox->m_nFilter = eRenderFilter;
		pBox->originaAtBase = true;
		dList.Add(pBox);
		break;
	}
	}
}
// Returns whether a world position lies inside the bound. False before Init() has set the owner.
bool TCollisionBound::ContainsWorldPoint(const TVector& v) const // FUNCTION: SHH 0x1021edb0 // Verify the transformed-vector copy.
{	if (m_pOwner)
	{
		TMatrix4 inverse;
		Matrix4Inverse(&inverse, &m_pOwner->Mtx_GetWorld());
		return ContainsPoint(inverse * v);
	}
	return false;
}


// Returns whether a point in the owner's space lies inside the bound. A cylinder and a box stand on the origin,
// a sphere is centered on it. A bound without a shape contains nothing.
bool TCollisionBound::ContainsPoint(const TVector& v) const // FUNCTION: SHH 0x1021ee40
{	switch (m_type)
	{
	case TCollisionBound::CB_CYLINDER:
		return v.y >= 0 && v.y <= m_height && v.LengthHorizSquared() <= m_radius * m_radius;
	case TCollisionBound::CB_SPHERE:
		return v.LengthSquared() <= m_radius * m_radius;
	case TCollisionBound::CB_BOX:
	{

		float halfX = m_length * 0.5f;
		float halfZ = m_width * 0.5f;

		return v.y >= 0 && v.y <= m_height && v.x >= -halfX && v.x <= halfX && v.z >= -halfZ && v.z <= halfZ;
	}
	}
	return false;
}

// Grows the radius of a cylinder or sphere by units, or the length and width of a box by half of that. Negative
// units shrink it. Has no effect on touches: the physics phantom keeps the size it had at Init().
void TCollisionBound::Resize(float units) // FUNCTION: SHH 0x1021f020 // Verify the switch and floating-point evaluation.
{	switch (m_type)
	{
	case TCollisionBound::CB_CYLINDER:
	case TCollisionBound::CB_SPHERE:
		m_radius += units;
		break;
	case TCollisionBound::CB_BOX:
		m_length += units * 0.5f;
		m_width += units * 0.5f;
		break;
	}
	Update();
}





// Exposes the kinds of things to collide with as check boxes: scene, static objects, moving brushes,
// characters, pickups and the offensive and defensive character capsules.
void CollisionClass::Prop_Serialize(TScriptDef* pScriptDef, unsigned int& flags) // FUNCTION: SHH 0x1021f0c0 // Verify the flag setters and property help text.
{	pScriptDef->Prop_AddFlg_Begin_("Collision Flags", flags, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddFlgBit("Scene", flags, 0, SCENE)->SetHelpText("Static scene geometry");
	pScriptDef->Prop_AddFlgBit("Static Objects and Brushes", flags, 0, STATIC_OBJECTS)->SetHelpText("Static objects and brush persistents in the world");
	pScriptDef->Prop_AddFlgBit("Moving Brushes", flags, 0, MOVING_BRUSHES)->SetHelpText("Moving brushes");
	pScriptDef->Prop_AddFlgBit("Characters", flags, 0, CHARACTERS)->SetHelpText("Character bounding cylinders");
	pScriptDef->Prop_AddFlgBit("Pickups", flags, 0, PICKUPS);
	pScriptDef->Prop_AddFlgBit("Offensive Capsules", flags, 0, OFFENSIVE_CAPSULES)->SetHelpText("Offensive character capsules");
	pScriptDef->Prop_AddFlgBit("Defensive Capsules", flags, 0, DEFENSIVE_CAPSULES)->SetHelpText("Defensive character capsules");
	pScriptDef->Prop_AddFlg_End();
}



// Starts with nothing to ignore. maxItems limits the class list and the instance list separately.
TIgnoreList::TIgnoreList(int maxItems) // FUNCTION: SHH 0x1021f210
	: m_maxItems(maxItems) {}

// Same, but limits the editor's choice to the types in runtimeIDList.
TIgnoreList::TIgnoreList(const TArray<TTypeInfoPrim>& runtimeIDList, int maxItems) // FUNCTION: SHH 0x1021f280
	: m_maxItems(maxItems), m_runtimeIDList(runtimeIDList) {}
// Exposes the classes and the single objects to ignore to the editor.
void TIgnoreList::Prop_Serialize(TScriptDef* scriptDef) // FUNCTION: SHH 0x1021f2f0 // Verify the list overload and max-item conversion.
{	scriptDef->Prop_AddClassList("Ignore Classes", m_ignoreClasses, m_maxItems, 0, m_runtimeIDList);
	scriptDef->Prop_AddInstPtrList("Ignore Instances", m_ignoreInstances, m_maxItems, 0, m_runtimeIDList);
}

// Returns true if the object is on the list or its class is. Derived classes are not covered.
bool TIgnoreList::Ignores(IObject* obj) const // FUNCTION: SHH 0x1021f370
{
	for (int i = 0; i < m_ignoreInstances.Length(); ++i)
		if (obj == m_ignoreInstances[i]) return true;

	for (int i = 0; i < m_ignoreClasses.Length(); ++i)
		if (m_ignoreClasses[i] == obj->GetTypeInfo()) return true;
	return false;
}


// Returns the number of entries, classes and single objects together.
int TIgnoreList::Length() const // FUNCTION: SHH 0x1021f440
{
	return m_ignoreInstances.Length() + m_ignoreClasses.Length();
}

// FUNCTION: SHH 0x1021f990 ??0TPhantomProps@physics@@QAE@W4PHYSICS_CLASS@@@Z
// FUNCTION: SHH 0x1021f9c0 ??0TEntityProps@physics@@QAE@W4PHYSICS_CLASS@@@Z
// FUNCTION: SHH 0x10221f10 ??0?$TArray@UTTypeInfoPrim@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10221fe0 ??0?$TArray@PAUTInstRenderData@@@@QAE@XZ
// FUNCTION: SHH 0x10222060 ??1?$TArray@PAUTInstRenderData@@@@UAE@XZ
// FUNCTION: SHH 0x10222150 ?OnHeapSwitch@?$TArray@PAUTInstRenderData@@@@UAEXXZ
// FUNCTION: SHH 0x10222190 ?OnHeapReset@?$TArray@PAUTInstRenderData@@@@UAEXXZ
// FUNCTION: SHH 0x102212b0 ??1TInstHandleData@@UAE@XZ



// Builds the outline of a collision bound and the handles for dragging its size in the editor: radius and
// height for a cylinder, radius for a sphere, and length, height and width for a box.
inline TInstRenderDataCollisionBoundHandler::TInstRenderDataCollisionBoundHandler(TCollisionBound* pCollisionBound) // FUNCTION: SHH 0x1021ff90
	: m_pCollisionBound(pCollisionBound)
{
	switch (m_pCollisionBound->m_type)
	{
	case TCollisionBound::CB_CYLINDER:
		{
			TInstRenderDataCylinder* pCyl = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_pCollisionBound->m_height, 0.0f), m_pCollisionBound->m_radius, 4, false);
			pCyl->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pCyl);

			TInstHandleDataPosition* pHandleRadius = new TInstHandleDataPosition(TVector(m_pCollisionBound->m_radius, 0.0f, 0.0f));
			pHandleRadius->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandleRadius);

			TInstHandleDataPosition* pHandleHeight = new TInstHandleDataPosition(TVector(0.0f, m_pCollisionBound->m_height, 0.0f));
			pHandleHeight->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandleHeight);
		}
		break;
	case TCollisionBound::CB_SPHERE:
		{
			TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_pCollisionBound->m_radius);
			pSphere->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pSphere);

			TInstHandleDataPosition* pHandleRadius = new TInstHandleDataPosition(TVector(m_pCollisionBound->m_radius, 0.0f, 0.0f));
			pHandleRadius->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandleRadius);
		}
		break;
	case TCollisionBound::CB_BOX:
		{
			TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_pCollisionBound->m_length, m_pCollisionBound->m_height, m_pCollisionBound->m_width), true, TVector(0.0f, m_pCollisionBound->m_height * 0.5f, 0.0f));
			pBox->originaAtBase = false; // R36: the constructor sets a base origin that the half-height offset replaces
			pBox->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pBox);

			TInstHandleDataPosition* pHandleLength = new TInstHandleDataPosition(TVector(m_pCollisionBound->m_length * 0.5f, 0.0f, 0.0f));
			pHandleLength->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandleLength);

			TInstHandleDataPosition* pHandleHeight = new TInstHandleDataPosition(TVector(0.0f, m_pCollisionBound->m_height, 0.0f));
			pHandleHeight->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandleHeight);

			TInstHandleDataPosition* pHandleWidth = new TInstHandleDataPosition(TVector(0.0f, 0.0f, m_pCollisionBound->m_width * 0.5f));
			pHandleWidth->m_nHandleAxis = 4;
			m_aInstHandleDataArray.Add(pHandleWidth);
		}
		break;
	}
}
// Changes the bound's size to follow the handle that was dragged, with a minimum of 1. Always returns true.
inline bool TInstRenderDataCollisionBoundHandler::OnHandleUpdate(TInstHandleData* pInstHandleData) // FUNCTION: SHH 0x102217f0
{
	switch (m_pCollisionBound->m_type)
	{
	case TCollisionBound::CB_CYLINDER:
		{
			TInstRenderDataCylinder* pCyl = rtti_cast<TInstRenderDataCylinder>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pCollisionBound->m_radius = MathRange(1.0f, pHandle->m_vPosition.Length(), 1.0e38f);
					pCyl->radius = m_pCollisionBound->m_radius;
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pCollisionBound->m_height = MathRange(1.0f, pHandle->m_vPosition.y, 1.0e38f);
					pCyl->v2.y = m_pCollisionBound->m_height;
				}
				break;
			}
		}
		break;
	case TCollisionBound::CB_SPHERE:
		{
			TInstRenderDataSphere* pData = rtti_cast<TInstRenderDataSphere>(m_aInstRenderDataArray[0]);
			TInstHandleDataPosition* pPosition = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pCollisionBound->m_radius = MathRange(1.0f, pPosition->m_vPosition.Length(), 1.0e38f);
			pData->radius = m_pCollisionBound->m_radius;
		}
		break;
	case TCollisionBound::CB_BOX:
		{
			TInstRenderDataBox* pBox = rtti_cast<TInstRenderDataBox>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pCollisionBound->m_length = MathRange(1.0f, (float)(pHandle->m_vPosition.x * 2.0), 1.0e38f);
					pBox->vSize.x = m_pCollisionBound->m_length;
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pCollisionBound->m_height = MathRange(1.0f, pHandle->m_vPosition.y, 1.0e38f);
					pBox->vSize.y = m_pCollisionBound->m_height;
				}
				break;
			case 4:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pCollisionBound->m_width = MathRange(1.0f, (float)(pHandle->m_vPosition.z * 2.0), 1.0e38f);
					pBox->vSize.z = m_pCollisionBound->m_width;
				}
				break;
			}
		}
		break;
	}
	return true;
}

// FUNCTION: SHH 0x10221330 ?GetTypeInfo@TInstHandleDataPosition@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10221360 ?IsTypeOf@TInstHandleDataPosition@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102213e0 ?GetParentTypeInfo@TInstHandleDataPosition@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10221410 ?GetTypeName@TInstHandleDataPosition@@UAEPBDXZ
// FUNCTION: SHH 0x10221430 ??_GTInstHandleDataPosition@@UAEPAXI@Z
// FUNCTION: SHH 0x10221ed0 ??_ETInstRenderDataCollisionBoundHandler@@UAEPAXI@Z

// FUNCTION: SHH 0x10221610 ??1TInstRenderDataHandler@@UAE@XZ
// FUNCTION: SHH 0x10221190 ?GetTypeInfo@TInstHandleData@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102211c0 ?IsTypeOf@TInstHandleData@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10221260 ?GetParentTypeInfo@TInstHandleData@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10221290 ?GetTypeName@TInstHandleData@@UAEPBDXZ
// FUNCTION: SHH 0x102212e0 ??_GTInstHandleData@@UAEPAXI@Z
// FUNCTION: SHH 0x10221480 ?GetTypeInfo@TInstRenderDataHandler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102214b0 ?IsTypeOf@TInstRenderDataHandler@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10221530 ?GetParentTypeInfo@TInstRenderDataHandler@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10221560 ?GetTypeName@TInstRenderDataHandler@@UAEPBDXZ
// FUNCTION: SHH 0x10221790 ?OnHandleUpdate@TInstRenderDataHandler@@UAE_NPAUTInstHandleData@@@Z
// FUNCTION: SHH 0x102217b0 ??_ETInstRenderDataHandler@@UAEPAXI@Z

// FUNCTION: SHH 0x10222250 ??0?$TArray@PAUTInstHandleData@@@@QAE@XZ
// FUNCTION: SHH 0x102222d0 ??1?$TArray@PAUTInstHandleData@@@@UAE@XZ
// FUNCTION: SHH 0x102223c0 ?OnHeapSwitch@?$TArray@PAUTInstHandleData@@@@UAEXXZ
// FUNCTION: SHH 0x10222400 ?OnHeapReset@?$TArray@PAUTInstHandleData@@@@UAEXXZ
// FUNCTION: SHH 0x102224c0 ?Add@?$TArray@PAUTInstHandleData@@@@QAEHABQAUTInstHandleData@@@Z
// FUNCTION: SHH 0x10222850 ??_G?$TArray@PAUTInstRenderData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10222890 ??_E?$TArray@PAUTInstHandleData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102228d0 ?At@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBEABU?$IInstancePtr@UIObject@@@@H@Z
// FUNCTION: SHH 0x102229c0 ?At@?$TArray@UTTypeInfoPrim@@@@QBEABUTTypeInfoPrim@@H@Z
// FUNCTION: SHH 0x10222b40 ?At@?$TArray@PAUTInstRenderData@@@@QAEAAPAUTInstRenderData@@H@Z
// FUNCTION: SHH 0x10222c30 ?At@?$TArray@PAUTInstHandleData@@@@QAEAAPAUTInstHandleData@@H@Z
// FUNCTION: SHH 0x10222d20 ?Expand@?$TArray@PAUTInstHandleData@@@@AAEXH@Z
// FUNCTION: SHH 0x10222dc0 ?MoveToNewBuffer@?$TArray@PAUTInstHandleData@@@@AAEXXZ
// FUNCTION: SHH 0x10222e70 ??$Add@PBUTTypeInfoPrim@@@?$TArray@UTTypeInfoPrim@@@@QAEXPBUTTypeInfoPrim@@0@Z
// FUNCTION: SHH 0x10222eb0 ?SetAllocLength@?$TArray@PAUTInstHandleData@@@@QAEXH@Z
// FUNCTION: SHH 0x10223060 ?Allocate@?$TArray@PAUTInstHandleData@@@@CAPAPAUTInstHandleData@@H@Z
// FUNCTION: SHH 0x102230b0 ?Erase@?$TArray@PAUTInstHandleData@@@@QAEXPAPAUTInstHandleData@@0@Z





















// FUNCTION: SHH 0x10222ab0 ?Add@?$TArray@UTTypeInfoPrim@@@@QAEXABU1@@Z


// FUNCTION: SHH 0x10222620 ??$rtti_cast@UTInstRenderDataCylinder@@@@YAPAUTInstRenderDataCylinder@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10222700 ??$rtti_cast@UTInstRenderDataSphere@@@@YAPAUTInstRenderDataSphere@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10222770 ??$rtti_cast@UTInstRenderDataBox@@@@YAPAUTInstRenderDataBox@@PAUTRTTI@@@Z


#include "StdRtti.h"
// FUNCTION: SHH 0x102227e0 ??$rtti_cast@UTPhantom@physics@@@@YAPAUTPhantom@physics@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x1021fb20 ?GetTypeInfo@TInstRenderDataBox@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1021fb50 ?IsTypeOf@TInstRenderDataBox@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1021fbd0 ?GetParentTypeInfo@TInstRenderDataBox@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1021fc00 ?GetTypeName@TInstRenderDataBox@@UAEPBDXZ
// FUNCTION: SHH 0x1021fc20 ??_GTInstRenderDataBox@@UAEPAXI@Z
// FUNCTION: SHH 0x1021fcf0 ?GetTypeInfo@TInstRenderDataSphere@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1021fd20 ?IsTypeOf@TInstRenderDataSphere@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1021fda0 ?GetParentTypeInfo@TInstRenderDataSphere@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1021fdd0 ?GetTypeName@TInstRenderDataSphere@@UAEPBDXZ
// FUNCTION: SHH 0x1021fdf0 ??_GTInstRenderDataSphere@@UAEPAXI@Z
// FUNCTION: SHH 0x1021fe40 ?GetTypeInfo@TInstRenderDataCylinder@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1021fe70 ?IsTypeOf@TInstRenderDataCylinder@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1021fef0 ?GetParentTypeInfo@TInstRenderDataCylinder@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1021ff20 ?GetTypeName@TInstRenderDataCylinder@@UAEPBDXZ
// FUNCTION: SHH 0x1021ff40 ??_ETInstRenderDataCylinder@@UAEPAXI@Z
// FUNCTION: SHH 0x10222690 ??$rtti_cast@UTInstHandleDataPosition@@@@YAPAUTInstHandleDataPosition@@PAUTRTTI@@@Z

