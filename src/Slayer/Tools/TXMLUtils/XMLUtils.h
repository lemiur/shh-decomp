#ifndef XMLUTILS_H
#define XMLUTILS_H

#import <msxml3.dll>

#include "../../Standard/StdString.h"

namespace XMLUtils
{
	MSXML2::IXMLDOMDocument2Ptr CreateDOM();
	TString GetAttribute(MSXML2::IXMLDOMNodePtr pNode, TString attrName);
}

#endif
