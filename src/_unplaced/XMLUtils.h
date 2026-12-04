#ifndef XMLUTILS_H
#define XMLUTILS_H

struct TString;

namespace XMLUtils
{
void MovePathUpOneNode(TString& path);
bool CanGoUpOneNode(const TString& path);
}

#endif
