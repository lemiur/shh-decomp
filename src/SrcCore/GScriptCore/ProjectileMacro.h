#ifndef PROJECTILEMACRO_H
#define PROJECTILEMACRO_H

#include "StdIDString.hpp"
#include "StdString.h"
#include "TXMLPropertyFormatter.h"

struct IObject;
struct TProjectileInfo;
struct IProjectileFX;
struct TProjectile;
// Describes a kind of projectile and creates projectiles of that kind. This base class creates none.
struct TProjectileTemplate
{
	virtual const char* XML_GetInstName() const { return "BaseTemplate"; } // FUNCTION: SHH 0x104cd100
	static const char* XML_GetName();

	unsigned int m_TypeId;
	TString m_strName;
	TIDString m_idsName;

	TProjectileTemplate() {}
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x104cd120
	{
		formatter.XML_Attr("Name", m_strName);
		if (formatter.XML_IsReading())
		{
			m_idsName = TIDString(m_strName);
		}
	}
	virtual bool PreCache() { return true; } // FUNCTION: SHH 0x104cd1f0
	virtual TProjectile* Spawn(IObject*, const TProjectileInfo&, IObject*, const TProjectileInfo&, int, IObject*, IProjectileFX*) { return 0; } // FUNCTION: SHH 0x104cd200
};
// A projectile in flight. It is removed after m_bDeleteMe has been set.
struct TProjectile {
	// vfptr /* +0x000 */, 3-slot vtable
	bool m_bDeleteMe; /* +0x004 */
	TProjectile() : m_bDeleteMe(false) {} // projectilemacro.h:84
	virtual ~TProjectile() {} // vtbl slot 0, projectilemacro.h:88
	virtual void Render() {} // vtbl slot 1, projectilemacro.h:91
	virtual void Render_Debug() {} // vtbl slot 2, projectilemacro.h:92
}; // sizeof 0x8
// Describes where a shot starts or where it goes: a bone or an offset, two angles, or a direction.
struct TProjectileInfo
{
	TVector offset;
	float pan;
	float tilt;
	TIDString boneName;
	bool bAngledShot;
	TVector vDirection;
	const TGMAttachment* m_pAttach;
	bool bUseDirection;
	bool m_bWorldDirection;
	unsigned int m_specialFlags;
	void Clear();
	TProjectileInfo(TGMAttachment*, float, float, float);
	TProjectileInfo();
	TProjectileInfo(TIDString, float, float, float);
	TProjectileInfo(float _pan, float _tilt);
	TProjectileInfo(float x, float y, float z, unsigned int specialFlags);
	TProjectileInfo(TVector& _vDirection, bool bLocal);
};
// Where a projectile hit something, and the normal and the material of the surface there.
struct TEventParams_ProjImpact
{
	unsigned int typeId;
	TVector impactLocation;
	TVector impactNormal;
	unsigned int impactSurfaceMaterialId;
	TEventParams_ProjImpact() { impactSurfaceMaterialId = 0; typeId = 0; } // projectilemacro.h:42
	TEventParams_ProjImpact(unsigned int);
}; // sizeof 0x40
// Describes a point at an offset from a bone.
inline TProjectileInfo::TProjectileInfo(TIDString _boneName, float x, float y, float z) // FUNCTION: SHH 0x109e0910
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	offset.x = x; offset.y = y; offset.z = z;
	boneName = _boneName;
}
// Describes a shot by its pan and tilt angles in degrees, relative to the shooter.
inline TProjectileInfo::TProjectileInfo(float _pan, float _tilt) // FUNCTION: SHH 0x109e0aa0
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	boneName = TIDString();
	pan = _pan;
	tilt = _tilt;
	bAngledShot = true;
}
// Describes a shot by its direction, in the shooter's space if bLocal is set, otherwise in the world's.
inline TProjectileInfo::TProjectileInfo(TVector& _vDirection, bool bLocal) // FUNCTION: SHH 0x10459430
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	boneName = TIDString();
	m_bWorldDirection = !bLocal;
	vDirection = _vDirection;
	bUseDirection = true;
}
// Describes a point at an offset from the object itself. The special flags are only stored.
inline TProjectileInfo::TProjectileInfo(float x, float y, float z, unsigned int specialFlags) // FUNCTION: SHH 0x104223a0
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	boneName = TIDString();
	offset.x = x; offset.y = y; offset.z = z;
	m_specialFlags = specialFlags;
}

#endif
