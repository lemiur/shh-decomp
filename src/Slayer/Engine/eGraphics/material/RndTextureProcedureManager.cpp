#include "RndTextureProcedureManager.h"
#include "RndTextureProcedureList.h"
#include "../Geometry/RndRenderable.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include <windows.h>

TRndTextureProcedureManager TRndTextureProcedureManager::s_Instance;
enum { INITIAL_PROCEDURE_CAPACITY = 128 };



















TRndTextureProcedureManager::TRndTextureProcedureManager() : m_bInitialized(false) // FUNCTION: SHH 0x11070a10
{

}

TRndTextureProcedureManager::~TRndTextureProcedureManager() // FUNCTION: SHH 0x11070a90
{

}


void TRndTextureProcedureManager::Initialize() // FUNCTION: SHH 0x11070b00
{
	ASSERT(s_Instance.m_bInitialized == FALSE);
	if (s_Instance.m_bInitialized)
		return;


	s_Instance.m_Associations.Reserve(INITIAL_PROCEDURE_CAPACITY);
	s_Instance.m_Procedures.Reserve(INITIAL_PROCEDURE_CAPACITY);
	s_Instance.m_Lists.Reserve(INITIAL_PROCEDURE_CAPACITY);



	s_Instance.m_TemplateLists.Reserve(INITIAL_PROCEDURE_CAPACITY);





	s_Instance.m_bInitialized = true;
}

void TRndTextureProcedureManager::Deinitialize() // FUNCTION: SHH 0x11070bc0
{
	ASSERT(s_Instance.m_bInitialized == TRUE);
	if (!s_Instance.m_bInitialized)
		return;

	s_Instance.m_bInitialized = false;
}




TRndTextureProcedureList* TRndTextureProcedureManager::AddNewTextureProcedureList(TRndRenderable* renderable) // STUB: SHH 0x11070c10 // The list constructor inlines here, while retail calls its out-of-line copy.
{
	TRndTextureProcedureList* newList = new TRndTextureProcedureList;







	Association newAssociation;

	newAssociation.list = newList;
	newAssociation.renderable = renderable;
	GetInstance().m_Associations.Add(newAssociation);
	GetInstance().m_Lists.Add(newList);



	++newList->m_ReferenceCount;
	return newList;
}
void TRndTextureProcedureManager::AttachSharedTextureProcedureList(TRndTextureProcedureList* list, TRndRenderable* renderable) // STUB: SHH 0x11070cf0 // The association and array-reference locals occupy different stack slots.
{






	Association newAssociation;
	newAssociation.list = list;
	newAssociation.renderable = renderable;
	TArray<Association>& associations = GetInstance().m_Associations;
	associations.Add(newAssociation);

	++list->m_ReferenceCount;
}

void TRndTextureProcedureManager::RemoveTextureProcedureList(TRndRenderable* renderable, TRndTextureProcedureList* list) // STUB: SHH 0x11070d40 // Retail calls the association array's Remove instance. The shared template expands it here.
{
	if (!s_Instance.m_bInitialized)
		return;

	TArray<Association>& associations = GetInstance().m_Associations;
	for (int i = associations.Length() - 1; i >= 0; --i)
	{
		if (associations[i].renderable == renderable &&
		    (associations[i].list == list || list == NULL))
		{
			--associations[i].list->m_ReferenceCount;
			associations.Remove(i);
		}
	}
















}

void TRndTextureProcedureManager::RegisterTextureProcedure(TRndTextureProcedure* procedure) // FUNCTION: SHH 0x11070e00
{

	GetInstance().m_Procedures.Add(procedure);



}

TRndTextureProcedureList* TRndTextureProcedureManager::GetTextureProcedureList(const TRndRenderable* renderable, TRndTextureProcedureList* searchStart) // FUNCTION: SHH 0x11070e20
{
	if (!renderable)
		return NULL;

	bool foundSearchStart = false;
	if (!searchStart)
		foundSearchStart = true;

	for (Association* association = GetInstance().m_Associations.Begin();
	     association != GetInstance().m_Associations.End(); ++association)
	{
		if (association->list == searchStart)
			foundSearchStart = true;

		if (!foundSearchStart)
			continue;

		if (association->renderable == renderable)
			return association->list;
	}




	return NULL;
}

void TRndTextureProcedureManager::UpdateInternal() // STUB: SHH 0x11070ec0 // The cleanup and update passes are present. The array Remove call boundaries and frame layout differ.
{
	ASSERT(s_Instance.m_bInitialized);
	if (!s_Instance.m_bInitialized)
		return;





































	for (int i = s_Instance.m_Lists.Length() - 1; i >= 0; --i)
	{
		if (s_Instance.m_Lists[i]->m_ReferenceCount <= 0)
		{
			delete s_Instance.m_Lists[i];
			s_Instance.m_Lists.Remove(i);
		}
	}
	for (int i = s_Instance.m_Procedures.Length() - 1; i >= 0; --i)
	{
		if (s_Instance.m_Procedures[i]->GetReferenceCount() <= 0)
		{
			delete s_Instance.m_Procedures[i];
			s_Instance.m_Procedures.Remove(i);
		}
	}
	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::VISIBLE_THIS_FRAME, false);

	for (Association* it = s_Instance.m_Associations.Begin(); it != s_Instance.m_Associations.End(); ++it)
	{
		if (it->renderable->IsCurrentlyVisibleToCamera())
		{
			for (int i = 0; i < it->list->m_ProcedureList.Length(); ++i)
				it->list->m_ProcedureList[i]->SetFlag(TRndTextureProcedure::VISIBLE_THIS_FRAME, true);
		}
	}

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
	{
		if (!(*it)->GetFlag(TRndTextureProcedure::EXECUTE_PER_CAMERA) &&
		    !(*it)->GetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME))
			(*it)->ExecuteUpdate();
	}

	for (Association* it = s_Instance.m_Associations.Begin(); it != s_Instance.m_Associations.End(); ++it)
	{
		if (it->renderable->IsCurrentlyVisibleToCamera())
		{
			for (int i = 0; i < it->list->m_ProcedureList.Length(); ++i)
			{
				TRndTextureProcedure* procedure = it->list->m_ProcedureList[i];
				if (!procedure->GetFlag(TRndTextureProcedure::EXECUTE_PER_CAMERA) &&
				    !procedure->GetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME))
					procedure->ExecuteVisible(it->renderable);
			}
		}
	}

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME, true);
}

void TRndTextureProcedureManager::ReleaseTextureProcedureXMLTemplate(TRndMaterial* ownerMaterial) // STUB: SHH 0x110712a0 // Retail calls the template-list Remove instance. The shared template expands it here.
{
	ASSERT(ownerMaterial != NULL);

	for (int i = GetInstance().m_TemplateLists.Length() - 1; i >= 0; --i)
	{
		if (GetInstance().m_TemplateLists[i].m_OwnerMaterial == ownerMaterial)
			GetInstance().m_TemplateLists.Remove(i);
	}
}

void TRndTextureProcedureManager::LoadTextureProcedureXMLTemplate(const char* filename, TRndMaterial* ownerMaterial) // FUNCTION: SHH 0x11071340
{
	TIDString fileID(filename);


	for (int i = 0; i < GetInstance().m_TemplateLists.Length(); ++i)
		if (GetInstance().m_TemplateLists[i].m_SourceFilenameID == fileID)
			return;

	ProcedureListTemplate newTemplate;
	newTemplate.m_SourceFilenameID = TIDString(filename);
	newTemplate.m_List = new TRndTextureProcedureList;
	newTemplate.m_List->PopulateFromXML(filename);
	newTemplate.m_OwnerMaterial = ownerMaterial;
	GetInstance().m_TemplateLists.Add(newTemplate);
}


void TRndTextureProcedureManager::InstantiateTemplatesForModel(TRndModel* renderable) // STUB: SHH 0x11071560 // The PC material-template traversal discards the lookup results. The original source boundary is unresolved.
{















}

void TRndTextureProcedureManager::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11071670
{
}





































































void TRndTextureProcedureManager::BeginFrameInternal() // FUNCTION: SHH 0x11071680
{

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME, false);
}

void TRndTextureProcedureManager::OnMapUnload() // FUNCTION: SHH 0x110716d0
{
	s_Instance.m_Associations.Clear();
	for (int i = 0; i < s_Instance.m_Lists.Length(); ++i)
		delete s_Instance.m_Lists[i];
	s_Instance.m_Lists.Clear();
	for (int i = 0; i < s_Instance.m_Procedures.Length(); ++i)
		delete s_Instance.m_Procedures[i];
	s_Instance.m_Procedures.Clear();
}

inline TRndTextureProcedureList::TRndTextureProcedureList() : m_ReferenceCount(0) // STUB: SHH 0x11071b40 // Both current call sites inline the list constructor, leaving its out-of-line copy unemitted.
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11071c70 ??1ProcedureListTemplate@TRndTextureProcedureManager@@QAE@XZ
// FUNCTION: SHH 0x11072910 ??_G?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11072950 ??_E?$TArray@PAUTRndTextureProcedureList@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11072990 ??_G?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEPAXI@Z

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11071c90 ??0?$TArray@PAVTRndTextureProcedure@@@@QAE@XZ
// FUNCTION: SHH 0x11071d10 ??0?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAE@XZ
// STUB: SHH 0x11071d90 ??1?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAE@XZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11071ea0 ?Clear@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXXZ
// FUNCTION: SHH 0x11071f40 ?OnHeapSwitch@?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEXXZ
// STUB: SHH 0x11071f80 ?OnHeapReset@?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEXXZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x11072060 ?Remove@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAE_NH@Z // The original caller has yet to emit this out-of-line instance.
// FUNCTION: SHH 0x110720d0 ??0?$TArray@PAUTRndTextureProcedureList@@@@QAE@XZ
// STUB: SHH 0x11072150 ??1?$TArray@PAUTRndTextureProcedureList@@@@UAE@XZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11072240 ?Clear@?$TArray@PAUTRndTextureProcedureList@@@@QAEXXZ
// FUNCTION: SHH 0x110722c0 ?OnHeapSwitch@?$TArray@PAUTRndTextureProcedureList@@@@UAEXXZ
// STUB: SHH 0x11072300 ?OnHeapReset@?$TArray@PAUTRndTextureProcedureList@@@@UAEXXZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x110723c0 ?Remove@?$TArray@PAUTRndTextureProcedureList@@@@QAE_NH@Z // The original caller has yet to emit this out-of-line instance.
// FUNCTION: SHH 0x11072430 ??0?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAE@XZ
// STUB: SHH 0x110724b0 ??1?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAE@XZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x110725b0 ?OnHeapSwitch@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEXXZ
// STUB: SHH 0x110725f0 ?OnHeapReset@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEXXZ // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x110726c0 ?Add@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEHABUProcedureListTemplate@TRndTextureProcedureManager@@@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// STUB: SHH 0x110728a0 ?Remove@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAE_NH@Z // The original caller has yet to emit this out-of-line instance.
// FUNCTION: SHH 0x110729d0 ?At@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEAAUAssociation@TRndTextureProcedureManager@@H@Z
// STUB: SHH 0x11072ac0 ?Add@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEHABUAssociation@TRndTextureProcedureManager@@@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11072c30 ?Erase@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXPAUAssociation@TRndTextureProcedureManager@@0@Z
// STUB: SHH 0x11072d40 ?SetAllocLength@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXH@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11072f80 ?At@?$TArray@PAUTRndTextureProcedureList@@@@QAEAAPAUTRndTextureProcedureList@@H@Z
// STUB: SHH 0x11073070 ?Add@?$TArray@PAUTRndTextureProcedureList@@@@QAEHABQAUTRndTextureProcedureList@@@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x110731d0 ?Erase@?$TArray@PAUTRndTextureProcedureList@@@@QAEXPAPAUTRndTextureProcedureList@@0@Z
// STUB: SHH 0x110732b0 ?SetAllocLength@?$TArray@PAUTRndTextureProcedureList@@@@QAEXH@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11073460 ?At@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEAAUProcedureListTemplate@TRndTextureProcedureManager@@H@Z
// FUNCTION: SHH 0x11073550 ?Erase@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEXPAUProcedureListTemplate@TRndTextureProcedureManager@@0@Z
// STUB: SHH 0x11073660 ?SetAllocLength@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEXH@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11073840 ?Expand@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@AAEXH@Z
// FUNCTION: SHH 0x110738e0 ?MoveToNewBuffer@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@AAEXXZ
// FUNCTION: SHH 0x110739d0 ??$Destroy@PAUProcedureListTemplate@TRndTextureProcedureManager@@@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@0@Z
// FUNCTION: SHH 0x11073a40 ?Expand@?$TArray@UAssociation@TRndTextureProcedureManager@@@@AAEXH@Z
// STUB: SHH 0x11073ae0 ?Allocate@?$TArray@UAssociation@TRndTextureProcedureManager@@@@CAPAUAssociation@TRndTextureProcedureManager@@H@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11073b30 ?MoveToNewBuffer@?$TArray@UAssociation@TRndTextureProcedureManager@@@@AAEXXZ
// FUNCTION: SHH 0x11073c10 ?Expand@?$TArray@PAUTRndTextureProcedureList@@@@AAEXH@Z
// STUB: SHH 0x11073cb0 ?Allocate@?$TArray@PAUTRndTextureProcedureList@@@@CAPAPAUTRndTextureProcedureList@@H@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11073d00 ?MoveToNewBuffer@?$TArray@PAUTRndTextureProcedureList@@@@AAEXXZ
// STUB: SHH 0x11073db0 ?Allocate@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@CAPAUProcedureListTemplate@TRndTextureProcedureManager@@H@Z // The shared array template emits different copy, allocation or unwind instructions for this instance.
// FUNCTION: SHH 0x11073e00 ??$Move@PAUProcedureListTemplate@TRndTextureProcedureManager@@PAU12@@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@00@Z
