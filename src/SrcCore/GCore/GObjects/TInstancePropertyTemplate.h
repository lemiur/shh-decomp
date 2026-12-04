#ifndef TINSTANCEPROPERTYTEMPLATE_H
#define TINSTANCEPROPERTYTEMPLATE_H

#include "../../../Slayer/Standard/TPropertyTemplates.h"
#include "InstanceManager.h"
#include "../../GMesh/GMMeshSpec.h"

TArchive& operator<<(TArchive& aArchive, TTypeInfoPrim& aTypeInfo); // Properties.obj (properties.cpp)
TArchive& operator<<(TArchive& aArchive, TGMMeshSpec& aMeshSpec); // InstanceManager.obj

struct TInstanceProperty_TransformInstance : public TProperty_Transform
{
	RTTI_DECLARE(TInstanceProperty_TransformInstance, TProperty_Transform)
	virtual TProperty* NewProperty() const { return new TInstanceProperty_TransformInstance; }
	virtual const char* GetPropTypeName() const { return "Transform Instance"; }
	virtual unsigned int GetPropType() const { return 0x15; }
};

struct TInstanceProperty_ResourceString : public TProperty_EngineResource
{
	RTTI_DECLARE(TInstanceProperty_ResourceString, TProperty_EngineResource)
	virtual TProperty* NewProperty() const { return new TInstanceProperty_ResourceString; }
	virtual int GetResourceManagerType() { return -1; }
	virtual void RemapResource(TString& strData);
};

struct TInstanceProperty_Instance : public TPropertyTemplateValue<TInstanceProperty_Instance, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >
{
	RTTI_DECLARE(TInstanceProperty_Instance, TParentTemplate)
	TArray<TTypeInfoPrim> aRuntimeIDList; /* +0x024 */
	bool bKeepID; /* +0x044 */
	TInstanceProperty_Instance() { nSlayEdPropType = 2; }
	virtual ~TInstanceProperty_Instance() {}
	virtual void SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID);
	virtual void InitProperty(const TProperty* pProperty);
	virtual const char* GetPropTypeName() const { return "Instance"; }
	virtual unsigned int GetPropType() const { return 0x17; }
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual void UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char *>& aRefLinkHash, int nRefType);
	virtual bool IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType);
	virtual void UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType);
	virtual void AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char *>& aRefArray, int nRefType);
	virtual IInstancePtr<IInstance> GetUninitValue() const { return IInstancePtr<IInstance>((IInstance*)0); }
protected:
	virtual void SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault);
	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void ConstrainItem(void* aPropertyDataPtr, short nArrayIndex);
};

struct TInstanceProperty_Class : public TPropertyTemplate<TInstanceProperty_Class, TTypeInfoPrim, TProperty, TTypeInfoPrim>
{
	RTTI_DECLARE(TInstanceProperty_Class, TParentTemplate)
	TArray<TTypeInfoPrim> aRuntimeIDList; /* +0x024 */
	TInstanceProperty_Class() { nSlayEdPropType = 2; }
	virtual ~TInstanceProperty_Class() {}
	virtual void SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList);
	virtual void InitProperty(const TProperty* pProperty);
	virtual const char* GetPropTypeName() const { return "Class"; }
	virtual unsigned int GetPropType() const { return 0x18; }
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual TTypeInfoPrim GetUninitValue() const { return TTypeInfoPrim(); }
protected:
	virtual void SerializeList(TArchive& aArchive, TArray<TTypeInfoPrim>& aDataArray);
	virtual void ConstrainItemData(void* aPropertyDataPtr, TTypeInfoPrim& aTypeInfo);
};

struct TInstanceProperty_Mesh : public TPropertyTemplateSerialize<TInstanceProperty_Mesh, TGMMeshSpec, TProperty_Resource, TString>
{
	RTTI_DECLARE(TInstanceProperty_Mesh, TParentTemplate)
	TInstanceProperty_Mesh() { pszExt = ".mdl"; nSlayEdPropType = 2; }
	virtual ~TInstanceProperty_Mesh() {}
	virtual const char* GetPropTypeName() const { return "Mesh"; }
	virtual unsigned int GetPropType() const { return 0x1b; }
	virtual void SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual TString GetValue(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex);
	virtual void RemapMesh(TGMMeshSpec& aMeshSpec);
protected:
	virtual void SerializeList(TArchive& aArchive, TArray<TGMMeshSpec>& aDataArray);
	virtual void SerializeItem(TArchive& aArchive, TGMMeshSpec& aMeshSpec);
	virtual void ConstrainItemData(void* aPropertyDataPtr, TGMMeshSpec& aMeshSpec);
};

struct TInstanceProperty_MapMesh : public TInstanceProperty_Mesh
{
	RTTI_DECLARE(TInstanceProperty_MapMesh, TInstanceProperty_Mesh)
	virtual TProperty* NewProperty() const { return new TInstanceProperty_MapMesh; }
	virtual void RemapMesh(TGMMeshSpec& aMeshSpec) {}
};

struct TInstanceProperty_Sound : public TInstanceProperty_ResourceString
{
	RTTI_DECLARE(TInstanceProperty_Sound, TInstanceProperty_ResourceString)
	TInstanceProperty_Sound() { pszExt = ".xsb"; nSlayEdPropType = 1; }
	virtual ~TInstanceProperty_Sound() {}
	virtual TProperty* NewProperty() const { return new TInstanceProperty_Sound; }
	virtual const char* GetPropTypeName() const { return "Sound"; }
	virtual unsigned int GetPropType() const { return 0x1c; }
	virtual int GetResourceManagerType();
};

struct TInstanceProperty_Music : public TInstanceProperty_ResourceString
{
	RTTI_DECLARE(TInstanceProperty_Music, TInstanceProperty_ResourceString)
	TInstanceProperty_Music() { pszExt = ".mp3"; nSlayEdPropType = 1; }
	virtual ~TInstanceProperty_Music() {}
	virtual TProperty* NewProperty() const { return new TInstanceProperty_Music; }
	virtual const char* GetPropTypeName() const { return "Music"; }
	virtual unsigned int GetPropType() const { return 0x1e; }
	virtual int GetResourceManagerType();
};

struct TInstanceProperty_PathNodeGroups : public TPropertyTemplate<TInstanceProperty_PathNodeGroups, int, TProperty, int>
{
	RTTI_DECLARE(TInstanceProperty_PathNodeGroups, TParentTemplate)
	TInstanceProperty_PathNodeGroups() {}
	virtual ~TInstanceProperty_PathNodeGroups() {}
	virtual const char* GetPropTypeName() const { return "Path Node Groups"; }
	virtual unsigned int GetPropType() const { return 0x16; }
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const { return true; }
	virtual int GetUninitValue() const { return -1; }
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, int& nData);
};

struct TInstanceProperty_Component : public TPropertyTemplate<TInstanceProperty_Component, TString, TProperty, TString>
{
	RTTI_DECLARE(TInstanceProperty_Component, TParentTemplate)
	ESceneComponentType m_eSceneComponentType; /* +0x024 */
	TInstanceProperty_Component() { nSlayEdPropType = 2; }
	virtual ~TInstanceProperty_Component() {}
	virtual void SetConstraints(ESceneComponentType eSceneComponentType);
	virtual void InitProperty(const TProperty* pProperty);
	virtual const char* GetPropTypeName() const { return "Component"; }
	virtual unsigned int GetPropType() const { return 0x21; }
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual TString GetUninitValue() const { return TString(""); }
protected:
	virtual void SerializeList(TArchive& aArchive, TArray<TString>& aDataArray);
	virtual void ConstrainItemData(void* aPropertyDataPtr, TString& strData);
};

struct TFXModAttribute;

struct TInstanceProperty_ModulatorGroup : public TProperty_Group
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_Group Parent;
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TInstanceProperty_ModulatorGroup* CheckRTTI();

	TInstanceProperty_ModulatorGroup();
	TInstanceProperty_ModulatorGroup(const char* file, int line);
	virtual TProperty* NewProperty() const;
	virtual const char* GetPropTypeName() const;
	virtual unsigned int GetPropType() const;
	virtual TFXModAttribute* GetModAttribute(void* const aPropertyDataPtr, short nArrayIndex) const;
};

#endif
