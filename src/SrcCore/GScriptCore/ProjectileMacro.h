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
	virtual const char* XML_GetInstName() const { return "BaseTemplate"; }
	static const char* XML_GetName();

	unsigned int m_TypeId;
	TString m_strName;
	TIDString m_idsName;

	TProjectileTemplate();
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter)
	{
		formatter.XML_Attr("Name", m_strName);
		if (formatter.XML_IsReading())
		{
			m_idsName = TIDString(m_strName);
		}
	}
	virtual bool PreCache() { return true; }
	virtual TProjectile* Spawn(IObject*, const TProjectileInfo&, IObject*, const TProjectileInfo&, int, IObject*, IProjectileFX*) { return 0; }
};

#endif
