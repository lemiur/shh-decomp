#ifndef INSTANCEPROPERTIES_H
#define INSTANCEPROPERTIES_H

#include "../../../Slayer/Standard/StdDynArray.h"
#include "../../../Slayer/Standard/StdIDString.hpp"

struct IInstance;
struct TIDString;
struct TProperty;
struct TXMLPropertyFormatter;
namespace InstanceTemplates
{
struct TXMLPropertyBase;
struct TXMLPropertyTemplate {
	TXMLPropertyTemplate(IInstance* inst) : m_instance(inst), m_parent(0) {} // instanceproperties.h:66
	void XML_Serialize(TXMLPropertyFormatter& f); // instanceproperties.cpp:11
	void SetData(void* const dataPtr) const; // instanceproperties.cpp:20
	void SetDefault(void* const dataPtr, void* const defaultPtr) const; // instanceproperties.cpp:28
	bool IsDefaultProperty(const TProperty* prop, void* const dataPtr) const; // instanceproperties.cpp:36
	TXMLPropertyFormatter& GetFormattter() { return *m_formatter; } // instanceproperties.h:79
	const TIDString& GetName() const; // instanceproperties.h:81
	const TIDString& GetParentName() const { return m_inherits; } // instanceproperties.h:82
	void SetParent(const InstanceTemplates::TXMLPropertyTemplate* parent) { m_parent = parent; } // instanceproperties.h:84
	IInstance* GetInstance() const { return m_instance; } // instanceproperties.h:85
private:
	IInstance* m_instance; /* +0x000 */
	TIDString m_name; /* +0x004 */
	TIDString m_inherits; /* +0x010 */
	const InstanceTemplates::TXMLPropertyTemplate* m_parent; /* +0x01C */
	TArray<InstanceTemplates::TXMLPropertyBase *> m_props; /* +0x020 */
	static TXMLPropertyFormatter* m_formatter;
public: template <class T> void AddProp(const char* name, T& value);
}; // sizeof 0x40
struct TXMLPropertyTemplateContainer {
	TXMLPropertyTemplateContainer() : m_instance(0) {} // instanceproperties.h:100
	void SetInstance(IInstance* inst); // instanceproperties.h:101
	const InstanceTemplates::TXMLPropertyTemplate* FindTemplate(const TIDString& name) const // instanceproperties.h:103 // FUNCTION: SHH 0x102b1b10
	{
		for (int i = 0; i < m_templates.Length(); ++i)
			if (m_templates[i].GetName() == name)
				return &m_templates.At(i);
		return 0;
	}
	void SetDefaults(void* const dataPtr, void* const defaultPtr) const; // instanceproperties.cpp:46
	void XML_Serialize(TXMLPropertyFormatter& f); // instanceproperties.cpp:52
	void XML_PostSerialize(); // instanceproperties.cpp:57
	IInstance* m_instance; /* +0x000 */
	TArray<InstanceTemplates::TXMLPropertyTemplate> m_templates; /* +0x004 */
}; // sizeof 0x24
}

#include "TXMLPropertyFormatter.h"

namespace InstanceTemplates
{
inline const TIDString& TXMLPropertyTemplate::GetName() const
{
	return m_name;
}

struct TXMLPropertyBase
{
	virtual void XML_Serialize(TXMLPropertyFormatter& f) = 0;
	virtual void SetData(void* const dataPtr) const = 0;
	virtual void SetDefault(void* const dataPtr, void* const defaultPtr) const = 0;
	virtual bool IsEqual(void* const dataPtr) const = 0;

	const char* GetName() const { return m_name; }
	short GetOffset() const { return m_offset; }
	void* GetDataField(void* const startPtr) const { return static_cast<char*>(startPtr) + GetOffset(); }

protected:
	TXMLPropertyBase(const char* name, short offset) : m_name(name), m_offset(offset) {}

	const char* m_name;
	short m_offset;
};

template <class T>
struct TXMLPropertyImpl : public TXMLPropertyBase
{
	virtual void SetData(void* const dataPtr) const
	{
		*static_cast<T*>(GetDataField(dataPtr)) = m_data;
	}

	virtual void SetDefault(void* const dataPtr, void* const defaultPtr) const
	{
		*static_cast<T*>(GetDataField(dataPtr)) = *static_cast<T*>(GetDataField(defaultPtr));
	}

	virtual bool IsEqual(void* const dataPtr) const
	{
		return m_data == *static_cast<T*>(GetDataField(dataPtr));
	}

protected:
	TXMLPropertyImpl(const char* name, short offset) : TXMLPropertyBase(name, offset) {}
	T m_data;
};

template <class T>
struct TXMLPropertyChildValue : public TXMLPropertyImpl<T>
{
	TXMLPropertyChildValue(const char* name, short offset) : TXMLPropertyImpl<T>(name, offset) {}

	virtual void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ChildValue(this->m_name, this->m_data);
	}
};
}

#endif
