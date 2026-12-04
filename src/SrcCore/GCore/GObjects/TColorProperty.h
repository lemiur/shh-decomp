#ifndef TCOLORPROPERTY_H
#define TCOLORPROPERTY_H

#include "StdColor.h"
#include "TProperty.h"

struct TColorProperty : public TColor, public TRefLinkBase
{
	TColorProperty();
	~TColorProperty();
	virtual void Serialize(TArchive& aArchive);
};

#endif
