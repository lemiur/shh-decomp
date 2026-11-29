#ifndef RNDTEXTUREPROCEDURE_H
#define RNDTEXTUREPROCEDURE_H

#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdDynArray.h"
#include "../../../Standard/StdIDString.hpp"

struct TRndDynamicTexture;
struct TRndTextureProcedureList;
struct TXMLPropertyFormatter;
struct TRndRenderable;

class TRndTextureProcedure
{
public:
	enum ProcedureType
	{
		TYPE_BASE = 0,
		TYPE_DAMAGE = 1,
		TYPE_TEXTUREHINT = 2,
		TYPE_PROJECTEDDAMAGE = 3,
		TYPE_DYNAMICWATER = 4,
		TYPE_DYNAMICTEXTURESOURCE = 5,
		NUM_TYPES = 6,
		TYPE_INVALID = 7
	};

	TRndTextureProcedure(ProcedureType type, unsigned int numberOfInputs, TIDString name);
	virtual ~TRndTextureProcedure();
	ProcedureType GetType();
	TIDString GetName() const;
	void SetName(const char* name);
	void SetInputProcedure(unsigned int inputSlot, TRndTextureProcedure* procedure, int sourceOutputTextureSlot);
	unsigned int GetInputProcedureSlotCount();
	TRndDynamicTexture* GetOutputTexture(unsigned int slotIndex);
	static void PopulateListFromXML(TRndTextureProcedureList* pList, const char* filename);

	enum Flags
	{
		EXECUTE_CONTINUOUSLY = 0,
		EXECUTE_ONLY_WHEN_VISIBLE = 1,
		EXECUTE_THIS_FRAME = 2,
		VISIBLE_THIS_FRAME = 3,
		EXECUTE_PER_CAMERA = 4,
		EXECUTED_THIS_FRAME = 5
	};

	void SetFlag(Flags flag, bool value);
	bool GetFlag(Flags flag);
	void Execute();
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter) = 0;

protected:
	virtual void SynchronizeForMultithreadingInternal() = 0;
	virtual TRndTextureProcedure* CreateInstance() const = 0;
	virtual unsigned int GetOutputTextureSlotCount() = 0;
	virtual TRndDynamicTexture* GetOutputTextureInternal(int slotIndex) = 0;

public:
	virtual void ExecuteUpdate() = 0;
	virtual void ExecuteVisible(TRndRenderable* renderable) = 0;
	static ProcedureType GetProcedureTypeFromString(const char* pStrProcedureType);

	struct InputMapping
	{
		InputMapping();
		TRndTextureProcedure* procedure;
		unsigned int outputSlot;

		TRndDynamicTexture* GetTexture();
	};

	InputMapping& GetInputMapping(int index);

private:
	TArray<InputMapping> m_InputMapping;
	unsigned int m_Flags;
	ProcedureType m_Type;
	TIDString m_Name;
	unsigned int m_ReferenceCount;

public:
	void SynchronizeForMultithreading();
	void ReferenceCountIncrement();
	void ReferenceCountDecrement();
	unsigned int GetReferenceCount() const { return m_ReferenceCount; }

protected:
	static void CopyBase(const TRndTextureProcedure* pBase, TRndTextureProcedure* pInstance);
};

inline TRndDynamicTexture* TRndTextureProcedure::InputMapping::GetTexture()
{
	if (procedure == 0)
		return 0;
	return procedure->GetOutputTexture(outputSlot);
}




























































inline TRndTextureProcedure::InputMapping& TRndTextureProcedure::GetInputMapping(int index) // STUB: SHH 0x11079840 // The assertion needs the original lowercase include path in the compile driver.
{
	ASSERT(index < m_InputMapping.Length());
	if (index >= m_InputMapping.Length())
		return m_InputMapping.At(0);
	return m_InputMapping.At(index);
}

inline TRndTextureProcedure::InputMapping::InputMapping() : procedure(0), outputSlot(0)
{
}

inline const char* TRndTextureProcedure::XML_GetName() { return "TRndTextureProcedure"; }
inline const char* TRndTextureProcedure::XML_GetInstName() const // FUNCTION: SHH 0x1106de50
{
	return XML_GetName();
}

inline TRndTextureProcedure::ProcedureType TRndTextureProcedure::GetType()
{
	return m_Type;
}

inline TIDString TRndTextureProcedure::GetName() const
{
	return m_Name;
}

inline void TRndTextureProcedure::ReferenceCountIncrement()
{
	++m_ReferenceCount;
}











inline void TRndTextureProcedure::ReferenceCountDecrement()
{
	ASSERTMSG(m_ReferenceCount > 0, "Decrementing reference count under 0!");
	--m_ReferenceCount;
}

#endif
