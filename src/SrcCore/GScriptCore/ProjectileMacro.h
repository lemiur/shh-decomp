#ifndef PROJECTILEMACRO_H
#define PROJECTILEMACRO_H

#include "StdIDString.hpp"
#include "StdString.h"
#include "TXMLPropertyFormatter.h"

struct IObject;
struct TProjectileInfo;
struct IProjectileFX;
struct TProjectile;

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

struct TProjectile {
	// vfptr /* +0x000 */, 3-slot vtable
	bool m_bDeleteMe; /* +0x004 */
	TProjectile() : m_bDeleteMe(false) {} // projectilemacro.h:84
	virtual ~TProjectile() {} // vtbl slot 0, projectilemacro.h:88
	virtual void Render() {} // vtbl slot 1, projectilemacro.h:91
	virtual void Render_Debug() {} // vtbl slot 2, projectilemacro.h:92
}; // sizeof 0x8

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

struct TEventParams_ProjImpact
{
	unsigned int typeId;
	TVector impactLocation;
	TVector impactNormal;
	unsigned int impactSurfaceMaterialId;
	TEventParams_ProjImpact() { impactSurfaceMaterialId = 0; typeId = 0; } // projectilemacro.h:42
	TEventParams_ProjImpact(unsigned int);
}; // sizeof 0x40

inline TProjectileInfo::TProjectileInfo(TIDString _boneName, float x, float y, float z) // FUNCTION: SHH 0x109e0910
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	offset.x = x; offset.y = y; offset.z = z;
	boneName = _boneName;
}

inline TProjectileInfo::TProjectileInfo(float _pan, float _tilt) // FUNCTION: SHH 0x109e0aa0
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	boneName = TIDString();
	pan = _pan;
	tilt = _tilt;
	bAngledShot = true;
}

inline TProjectileInfo::TProjectileInfo(TVector& _vDirection, bool bLocal) // FUNCTION: SHH 0x10459430
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	boneName = TIDString();
	m_bWorldDirection = !bLocal;
	vDirection = _vDirection;
	bUseDirection = true;
}

inline TProjectileInfo::TProjectileInfo(float x, float y, float z, unsigned int specialFlags) // FUNCTION: SHH 0x104223a0
	: offset(0.0f, 0.0f, 0.0f), pan(0.0f), tilt(0.0f), bAngledShot(false), vDirection(0.0f, 0.0f, 1.0f), m_pAttach(0), bUseDirection(false), m_bWorldDirection(false), m_specialFlags(0)
{
	boneName = TIDString();
	offset.x = x; offset.y = y; offset.z = z;
	m_specialFlags = specialFlags;
}

#endif
