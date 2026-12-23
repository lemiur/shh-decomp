#ifndef HAVOKREFLECTION_H
#define HAVOKREFLECTION_H
#include <exception>
// ABI declarations for the Havok reflection objects used by HavokMaterial.cpp.
class hkClass;
class hkStatisticsCollector;
class hkTypeInfo;
class hkTypeInfoRegistry;
class hkClassNameRegistry;

class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
	static void* operator new(unsigned int nbytes); static void operator delete(void* p);
	hkReferencedObject() : m_referenceCount(1) {} virtual ~hkReferencedObject() {}
	void addReference() const { if (m_memSizeAndFlags != 0) { ++const_cast<hkReferencedObject*>(this)->m_referenceCount; } }
	void removeReference() const { if (m_memSizeAndFlags != 0) { --const_cast<hkReferencedObject*>(this)->m_referenceCount; if (m_referenceCount == 0) delete this; } }
	virtual void calcStatistics(hkStatisticsCollector* collector) const;
	virtual void calcContentStatistics(hkStatisticsCollector* collector, const hkClass* cls) const;

	unsigned short m_memSizeAndFlags;
	short m_referenceCount;
};

template<class T>
class hkSingleton : public hkReferencedObject
{
public:
	static T* s_instance;
	static void* operator new(unsigned int size);
	static void operator delete(void* p);
	static T& getInstance() { return *s_instance; }
	static void replaceInstance(T* instance) { if (s_instance) { s_instance->removeReference(); } s_instance = instance; }
};

class hkBool
{
public:
	hkBool() {}
	hkBool(bool value) : m_bool(value) {}
	operator bool() const { return m_bool != 0; }
	hkBool& operator=(bool value) { m_bool = value; return *this; }
private:
	char m_bool;
};

class hkClass
{
public:
	hkBool isSuperClass(const hkClass& k) const;
	const char* getName() const;
};

class hkVtableClassRegistry : public hkSingleton<hkVtableClassRegistry>
{
public:
	virtual void registerVtable(const void* vtable, const hkClass* klass);
	virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
};

class hkBuiltinTypeRegistry : public hkSingleton<hkBuiltinTypeRegistry>
{
public:
	virtual hkTypeInfoRegistry* getLoadedObjectRegistry() = 0;
	virtual hkClassNameRegistry* getClassNameRegistry() = 0;
	virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
	virtual void addType(hkTypeInfo* info, hkClass* klass);
	static const hkTypeInfo* const StaticLinkedTypeInfos[];
	static const hkClass* const StaticLinkedClasses[];
};
class hkVersionRegistry : public hkSingleton<hkVersionRegistry>
{
public:
	struct Updater;
	struct ClassList
	{
		const char* version;
		hkClass* const* privateClasses;
		int classVersion;
		int readyToUse;
	};
	static const Updater* StaticLinkedUpdaters[];
	static ClassList StaticLinkedClassList[];
};
class hkResource : public hkReferencedObject {}; class hkPackfileData : public hkResource {};
extern const hkClass hkRootLevelContainerClass;
extern const hkClass hkaAnimationContainerClass;
#endif
