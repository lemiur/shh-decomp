#include "../Slayer/Standard/StdOperatorNew.h"
#include "../Slayer/Tools/HavokTools/HavokSystemApi.h"

class hkClassEnum;

struct hkVariant
{
	void* m_object;
	const hkClass* m_class;
};

class hkStringMapBase
{
public:
	hkStringMapBase();
	~hkStringMapBase();

protected:
	unsigned long* m_elem;
	int m_numElems;
	int m_hashMod;
};

template <class Value>
class hkStringMap
{
protected:
	hkStringMapBase m_map;
};

class hkPackfileWriter : public hkReferencedObject
{
	class AddObjectListener;
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE);

	struct Options;

	hkPackfileWriter();
	virtual ~hkPackfileWriter();
	virtual void setContentsWithRegistry(const void* contents, const hkClass& klass, const hkVtableClassRegistry* registry, AddObjectListener* listener);
	virtual void setContents(const void* contents, const hkClass& klass, AddObjectListener* listener);
	virtual void addImport(const void* address, const char* name);
	virtual void addExport(const void* address, const char* name);
	virtual hkResult save(hkStreamWriter* stream, const Options& options) = 0;
	virtual void addSection(const char* tag);
	virtual void setSectionForPointer(const void* address, const char* tag);
	virtual void setSectionForClass(const hkClass& klass, const char* tag);

protected:
	struct PendingWrite;
	hkArray<PendingWrite> m_pendingWrites;
	hkPointerMap<const void*, int> m_knownObjects;
	hkPointerMap<const void*, const char*> m_imports;
	hkPointerMap<const void*, const char*> m_exports;
	hkStringMap<const hkClass*> m_knownClasses;
	hkStringMap<const hkClassEnum*> m_knownEnums;
	hkPointerMap<const void*, const void*> m_replacements;
	hkArray<char*> m_knownSections;
	hkStringMap<int> m_sectionTagToIndex;
	hkArray<hkVariant> m_objectsWithUnregisteredClass;
	int m_contentsPtrPWIndex;
	int m_contentsClassPWIndex;
	int m_numDataInstances;
	int m_numClassInstances;
	hkPointerMap<const void*, unsigned int> m_sectionOverrideByPointer;
	hkStringMap<unsigned int> m_sectionOverrideByType;
};

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
	hkBinaryPackfileWriter();
	virtual ~hkBinaryPackfileWriter();
	virtual hkResult save(hkStreamWriter* stream, const Options& options);
};

// STUB: SHH 0x10fceb20 // The native packfile post-processing path needs the loader and layout options.
// STUB: SHH 0x10fcfbb0 // The scalar deleting destructor needs the loader constructor in the post-processing path.
// STUB: SHH 0x10fcfbf0 // The loader's deleting destructor emits the allocator release.

// FUNCTION: SHH 0x10fcfc40 ??$Instantiate@VhkBinaryPackfileWriter@@@operator_new@@YAPAVhkBinaryPackfileWriter@@XZ
template hkBinaryPackfileWriter* operator_new::Instantiate<hkBinaryPackfileWriter>();
// FUNCTION: SHH 0x10fcfcf0 ??3hkPackfileWriter@@SAXPAX@Z
