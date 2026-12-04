#ifndef XMLSPECIALFXEDITOR_H
#define XMLSPECIALFXEDITOR_H

#include "../InteractiveConsoleDebugDisplay.h"
#include "../../Slayer/Standard/StdColor.h"
#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdString.h"
#include <limits.h>
struct TSpecialFXConsoleDisplay;
struct TSpecialFXDbgDisplay;
struct TSpecialFXFieldDbgDisplay;
struct TSpecialFXGroupDbgDisplay;
struct TSpecialFXGroupListDbgDisplay;
struct TSpecialFXMainGroupDbgDisplay;
struct TXMLEffectsGroup;
struct TXMLEffectsGroupManager;
struct TXMLPropertyFormatter;

enum USERINPUTSTATES
{
	INVALID = 0,
	VARIABLE_EDIT = 1,
	NEWFX = 2,
	NEWFXDONE = 3,
	ERROR_OUTPUT = 4,
};

struct TSpecialFXUserInputElement : public TI_C_D_D_ElementEdit
{
	bool m_bWasCanceled; /* +0x3B4 */
	TSpecialFXUserInputElement(TInteractiveConsoleDebugDisplay* pMaster);
	RTTI_DECLARE_NO_ID(TSpecialFXUserInputElement, TI_C_D_D_ElementEdit) // FUNCTION: SHH 0x10812350 // FUNCTION: SHH 0x10812380 // FUNCTION: SHH 0x10812400 // FUNCTION: SHH 0x10812430
	void SetStartEditing();
	bool WasCanceled();
	virtual void Tick(); // override
}; // sizeof 0x3B8

struct TSpecialFXFieldDbgDisplay : public TI_C_D_D_ElementEdit
{
	TSpecialFXFieldDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster);
	RTTI_DECLARE_NO_ID(TSpecialFXFieldDbgDisplay, TI_C_D_D_ElementEdit) // FUNCTION: SHH 0x10812210 // FUNCTION: SHH 0x10812240 // FUNCTION: SHH 0x108122c0 // FUNCTION: SHH 0x108122f0
}; // sizeof 0x3B4

struct TSpecialFXDbgDisplay : public TI_C_D_D_ElementGroup
{
protected:
	bool m_bEditing; /* +0x1F0 */
	TI_C_D_D_CommandList m_startEditCommands; /* +0x1F4 */
	TI_C_D_D_CommandList m_endEditCommands; /* +0x24C */
	TI_C_D_D_CommandList m_valueTickUpCommands; /* +0x2A4 */
	TI_C_D_D_CommandList m_valueTickDownCommands; /* +0x2FC */
	int m_oldIndent; /* +0x354 */
public:
	RTTI_DECLARE_NO_ID(TSpecialFXDbgDisplay, TI_C_D_D_ElementGroup) // FUNCTION: SHH 0x10811c60 // FUNCTION: SHH 0x10811c90 // FUNCTION: SHH 0x10811d10 // FUNCTION: SHH 0x10811d40
	TSpecialFXDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title);
	virtual void Tick(); // override
	virtual void AddElement(TI_C_D_D_Element* element); // override
}; // sizeof 0x358

struct TSpecialFXGroupDbgDisplay : public TI_C_D_D_ElementGroup
{
	RTTI_DECLARE_NO_ID(TSpecialFXGroupDbgDisplay, TI_C_D_D_ElementGroup) // FUNCTION: SHH 0x10811e50 // FUNCTION: SHH 0x10811e80 // FUNCTION: SHH 0x10811f00 // FUNCTION: SHH 0x10811f30
	TSpecialFXGroupDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title);
	virtual void Tick(); // override
}; // sizeof 0x1F0

struct TSpecialFXGroupListDbgDisplay : public TI_C_D_D_ElementGroup
{
	RTTI_DECLARE_NO_ID(TSpecialFXGroupListDbgDisplay, TI_C_D_D_ElementGroup) // FUNCTION: SHH 0x108120d0 // FUNCTION: SHH 0x10812100 // FUNCTION: SHH 0x10812180 // FUNCTION: SHH 0x108121b0
	TSpecialFXGroupListDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title);
	void SetColorForXMLGroupByName(const TString& groupName, const TColor& color);
	virtual void Tick(); // override
}; // sizeof 0x1F0

struct TSpecialFXMainGroupDbgDisplay : public TI_C_D_D_ElementGroup
{
	RTTI_DECLARE_NO_ID(TSpecialFXMainGroupDbgDisplay, TI_C_D_D_ElementGroup) // FUNCTION: SHH 0x10811f90 // FUNCTION: SHH 0x10811fc0 // FUNCTION: SHH 0x10812040 // FUNCTION: SHH 0x10812070
	TSpecialFXMainGroupDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title);
	void SetColorForOtherGroup(bool triggerable, const TString& groupName, const TColor& color);
	virtual void Tick(); // override
}; // sizeof 0x1F0

struct TDbgXmlPropertyReader
{
	struct TDbgField
	{
	protected:
		TString m_name; /* +0x004 */
	public:
		TDbgField(const char* fieldName);
		virtual bool operator==(const TDbgXmlPropertyReader::TDbgField& other); // vtbl slot 0
		virtual void SetDbgFieldValues(TSpecialFXFieldDbgDisplay*) = 0; // vtbl slot 1
		virtual bool GetUpdated() = 0; // vtbl slot 2
		virtual bool VerifyData(); // vtbl slot 3
		TString GetName();
		virtual void XML_Serialize(TXMLPropertyFormatter&) = 0; // vtbl slot 4
	}; // sizeof 0x8

	struct TDbgSpecialFX
	{
		friend struct TDbgXmlPropertyReader;
	protected:
		TString m_name; /* +0x004 */
		TArray<TDbgXmlPropertyReader::TDbgField *> m_dFields; /* +0x008 */
		bool m_bActive; /* +0x028 */
		bool m_bOutput; /* +0x029 */
		bool m_bCreatedFX; /* +0x02A */
		int m_outputCount; /* +0x02C */
	public:
		TDbgSpecialFX(const char* FXname = "");
		~TDbgSpecialFX();
		void Clear();
		void AddBool(const char* fieldName, bool& data);
		void AddInt(const char* fieldName, int& data, int min, int max);
		void AddUInt(const char* fieldName, unsigned int& data, unsigned int min, unsigned int max);
		void AddFlt(const char* fieldName, float& data, float min, float max);
		void AddStr(const char* fieldName, TString& data);
		void AddClr(const char* fieldName, TRGB& data);
		void SetDbgFieldValues(TSpecialFXDbgDisplay* fx);
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0
		bool GetUpdated();
		TString GetName();
		void SetActive(bool active);
		bool IsActive();
	}; // sizeof 0x30

	struct TDbgFieldBool : public TDbgXmlPropertyReader::TDbgField
	{
		friend struct TDbgSpecialFX;
	protected:
		bool& m_data; /* +0x008 */
		bool m_oldValue; /* +0x00C */
	public:
		TDbgFieldBool(bool& data, const char* fieldName);
		virtual void SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field); // override
		virtual bool GetUpdated(); // override
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // override
	}; // sizeof 0x10

	struct TDbgFieldInt : public TDbgXmlPropertyReader::TDbgField
	{
		friend struct TDbgSpecialFX;
	protected:
		int& m_data; /* +0x008 */
		int m_oldValue; /* +0x00C */
		int m_min; /* +0x010 */
		int m_max; /* +0x014 */
	public:
		TDbgFieldInt(int& data, const char* fieldName, int min, int max);
		virtual void SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field); // override
		virtual bool VerifyData(); // override
		virtual bool GetUpdated(); // override
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // override
	}; // sizeof 0x18

	struct TDbgFieldUInt : public TDbgXmlPropertyReader::TDbgField
	{
		friend struct TDbgSpecialFX;
	protected:
		unsigned int& m_data; /* +0x008 */
		unsigned int m_oldValue; /* +0x00C */
		unsigned int m_min; /* +0x010 */
		unsigned int m_max; /* +0x014 */
	public:
		TDbgFieldUInt(unsigned int& data, const char* fieldName, unsigned int min, unsigned int max);
		virtual void SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field); // override
		virtual bool VerifyData(); // override
		virtual bool GetUpdated(); // override
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // override
	}; // sizeof 0x18

	struct TDbgFieldFlt : public TDbgXmlPropertyReader::TDbgField
	{
		friend struct TDbgSpecialFX;
	protected:
		float& m_data; /* +0x008 */
		float m_oldValue; /* +0x00C */
		float m_min; /* +0x010 */
		float m_max; /* +0x014 */
	public:
		TDbgFieldFlt(float& data, const char* fieldName, float min, float max);
		virtual void SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field); // override
		virtual bool VerifyData(); // override
		virtual bool GetUpdated(); // override
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // override
	}; // sizeof 0x18

	struct TDbgFieldStr : public TDbgXmlPropertyReader::TDbgField
	{
		friend struct TDbgSpecialFX;
	protected:
		TString& m_data; /* +0x008 */
		TString m_oldValue; /* +0x00C */
	public:
		TDbgFieldStr(TString& data, const char* fieldName);
		virtual void SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field); // override
		virtual bool GetUpdated(); // override
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // override
	}; // sizeof 0x10

	struct TDbgFieldClr : public TDbgXmlPropertyReader::TDbgField
	{
		friend struct TDbgSpecialFX;
	protected:
		TRGB& m_data; /* +0x008 */
		TRGB m_oldValue; /* +0x00C */
	public:
		TDbgFieldClr(TRGB& data, const char* fieldName);
		virtual void SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field); // override
		virtual bool GetUpdated(); // override
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // override
	}; // sizeof 0x18

	struct TDbgSpecialFXGroup
	{
		friend struct TDbgXmlPropertyReader;
	protected:
		TString m_name; /* +0x004 */
		TArray<TDbgXmlPropertyReader::TDbgSpecialFX> m_dEffects; /* +0x008 */
	public:
		TDbgSpecialFXGroup(const char* grpName = "");
		~TDbgSpecialFXGroup();
		void AddEffect(TDbgXmlPropertyReader::TDbgSpecialFX& newFX);
		void SetDbgFieldValues(TSpecialFXGroupDbgDisplay* grp);
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0
		TString GetName();
		void Clear();
		bool GetUpdated();
	}; // sizeof 0x28

	struct TDbgSpecialFXGroupList
	{
		friend struct TDbgXmlPropertyReader;
	protected:
		TString m_name; /* +0x004 */
		TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup> m_dEffectsGroups; /* +0x008 */
		TDbgXmlPropertyReader::TDbgSpecialFX* m_pCurrentFX; /* +0x028 */
	public:
		TDbgSpecialFXGroupList(const char* grpName = "");
		~TDbgSpecialFXGroupList();
		void SerializeGrpLst(TXMLEffectsGroup* grpLst, TDbgXmlPropertyReader& reader);
		void SetDbgFieldValues(TSpecialFXGroupListDbgDisplay* grpList);
		virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0
		TDbgXmlPropertyReader::TDbgSpecialFX* GetCurrentFX();
		TString GetName();
		bool GetUpdated();
		void Clear();
	}; // sizeof 0x2C

private:
	TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList> m_dEffects; /* +0x000 */
	TDbgXmlPropertyReader::TDbgSpecialFXGroupList* m_pCurrentGrp; /* +0x020 */
	TSpecialFXConsoleDisplay* m_pMasterDisplay; /* +0x024 */
	bool m_isCreating; /* +0x028 */
public:
	TDbgXmlPropertyReader();
	~TDbgXmlPropertyReader();
	TDbgXmlPropertyReader::TDbgSpecialFXGroupList* GetCurrentGroup();
	bool IsCreating() const { return m_isCreating; }
	bool XML_Attr(const char* attrName, bool& field);
	bool XML_Attr(const char* attrName, int& field, int min = INT_MIN + 2, int max = INT_MAX);
	bool XML_Attr(const char* attrName, unsigned int& field, unsigned int min, unsigned int max);
	bool XML_Attr(const char* attrName, float& field, float min = -1.0e38f, float max = 1.0e38f);
	bool XML_Attr(const char* attrName, TString& field);
	void XML_Element(const char* elementName, TRGB& field);
	void SerializeFXGroup(TXMLEffectsGroupManager* groupManager);
	void GetDbgInfo();
	void SetDbgFieldValues(TSpecialFXMainGroupDbgDisplay* grpList);
	void Clear();
	bool SetActiveFX(const TString& group, const TString& name, bool triggerable);
	bool CreateFX(const TString& group, const TString& name, bool triggerable, TSpecialFXGroupDbgDisplay* consoleGrp);
	void XML_Serialize();
	void XML_SerializeByName(const TString& group, const TString& name, bool triggerable);
	void Dbg_LockResources();
	void SetMasterDisplay(TSpecialFXConsoleDisplay* pMasterDisplay);
}; // sizeof 0x2C

struct TSpecialFXConsoleDisplay : public TInteractiveConsoleDebugDisplay
{
protected:
	TDbgXmlPropertyReader m_reader; /* +0x0AC */
	USERINPUTSTATES m_eUserInputState; /* +0x0D8 */
	bool m_bXMLInfoObtained; /* +0x0DC */
	TI_C_D_D_ElementGroup m_userInputDisplay; /* +0x0E0 */
	TString m_userInput; /* +0x2D0 */
	bool m_bCreateFX; /* +0x2D4 */
	TI_C_D_D_CommandList m_clearEditorEffectsCommands; /* +0x2D8 */
	TI_C_D_D_CommandList m_triggerCommands; /* +0x330 */
	TI_C_D_D_CommandList m_ouputAllCommands; /* +0x388 */
	TI_C_D_D_CommandList m_outputSelectedCommands; /* +0x3E0 */
	TI_C_D_D_CommandList m_createFXCommands; /* +0x438 */
public:
	RTTI_DECLARE_NO_ID(TSpecialFXConsoleDisplay, TInteractiveConsoleDebugDisplay) // FUNCTION: SHH 0x10811a20 // FUNCTION: SHH 0x10811a50 // FUNCTION: SHH 0x10811ad0 // FUNCTION: SHH 0x10811b00
	TSpecialFXConsoleDisplay();
	virtual void Show(); // override
	virtual void Hide(); // override
	void TriggerCurrentFX();
	virtual void DrawDebugInfo(const TRectangle& rec, const TVector2& vec); // override
	void SetEditing(bool bEditing);
	bool Editing() const;
protected:
	virtual void CreateMainGroup(TI_C_D_D_ElementGroup* pMainGroup); // override
}; // sizeof 0x490

#endif
