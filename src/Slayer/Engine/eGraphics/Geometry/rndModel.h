// rndModel.h -- a renderable model. Partial: only the functions this tree calls so far. The class derives from
// TRndDynamicRenderable and has about 0x2C0 bytes of members; nothing here may depend on its layout.
#ifndef RNDMODEL_H
#define RNDMODEL_H

struct TIDString;
struct TRndMeshStatic;
template <class T> struct TResource;

struct TRndModel
{
	void CreateFromTemplate(TResource<TRndModel>& pTemplate, char* pszName);
	TRndMeshStatic* GetMesh(unsigned short meshIdx) const; // rndmodel.hpp:10
	bool GetMesh(const TIDString& name, unsigned short& meshOut) const; // rndmodel.cpp:1840
};

#endif
