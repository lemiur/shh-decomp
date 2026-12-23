#include "RenderAPI.h"
#include "Material/RndTextureProcedureManager.h"
#include "RndTextureProcedureList.h"
#include "Geometry/rndRenderable.h"
#include "RndModel.hpp"
#include "../Geometry/RndMesh.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include <windows.h>
TRndTextureProcedureManager TRndTextureProcedureManager::s_Instance;
enum { INITIAL_PROCEDURE_CAPACITY = 128 };
















// Starts uninitialized; Initialize() must be called before the manager can be used.
TRndTextureProcedureManager::TRndTextureProcedureManager() : m_bInitialized(false) // FUNCTION: SHH 0x11070a10
{

}
// Frees only the arrays; the procedures and lists in them are not deleted here.
TRndTextureProcedureManager::~TRndTextureProcedureManager() // FUNCTION: SHH 0x11070a90
{

}

// Reserves room for 128 entries in each table and makes the manager ready for use.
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
// Marks the manager as no longer usable. It frees nothing.
void TRndTextureProcedureManager::Deinitialize() // FUNCTION: SHH 0x11070bc0
{
	ASSERT(s_Instance.m_bInitialized == TRUE);
	if (!s_Instance.m_bInitialized)
		return;

	s_Instance.m_bInitialized = false;
}


// Creates an empty procedure list and attaches it to a renderable. The manager owns the list and deletes it
// when no renderable uses it any more.
TRndTextureProcedureList* TRndTextureProcedureManager::AddNewTextureProcedureList(TRndRenderable* renderable) // FUNCTION: SHH 0x11070c10
{
	TRndTextureProcedureList* newList = new TRndTextureProcedureList;







	Association newAssociation;

	newAssociation.list = newList;
	newAssociation.renderable = renderable;
	GetInstance().m_Associations.Push(newAssociation);
	GetInstance().m_Lists.Push(newList);



	++newList->m_ReferenceCount;
	return newList;
}
void TRndTextureProcedureManager::AttachSharedTextureProcedureList(TRndTextureProcedureList* list, TRndRenderable* renderable) // FUNCTION: SHH 0x11070cf0
{






	Association newAssociation;
	newAssociation.list = list;
	newAssociation.renderable = renderable;
	GetInstance().m_Associations.Push(newAssociation);


	++list->m_ReferenceCount;
}
// Detaches a list from a renderable, or all of its lists when list is NULL.
void TRndTextureProcedureManager::RemoveTextureProcedureList(TRndRenderable* renderable, TRndTextureProcedureList* list) // FUNCTION: SHH 0x11070d40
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
// Adds a procedure to those the manager runs. The manager also deletes it when it is no longer used.
void TRndTextureProcedureManager::RegisterTextureProcedure(TRndTextureProcedure* procedure) // FUNCTION: SHH 0x11070e00
{

	GetInstance().m_Procedures.Add(procedure);



}
// Returns the renderable's first list, or NULL. The search begins with searchStart when one is given.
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
// Deletes unused lists and procedures, then runs the rest: once a frame, unless flagged EXECUTE_PER_CAMERA.
void TRndTextureProcedureManager::UpdateInternal() // FUNCTION: SHH 0x11070ec0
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
		if (!(*it)->GetFlag(TRndTextureProcedure::EXECUTE_PER_CAMERA) && (*it)->GetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME))
			continue;
		(*it)->ExecuteUpdate();
	}

	for (Association* it = s_Instance.m_Associations.Begin(); it != s_Instance.m_Associations.End(); ++it)
	{
		if (it->renderable->IsCurrentlyVisibleToCamera())
		{
			for (int i = 0; i < it->list->m_ProcedureList.Length(); ++i)
			{
				TRndTextureProcedure* procedure = it->list->m_ProcedureList[i];
				if (!procedure->GetFlag(TRndTextureProcedure::EXECUTE_PER_CAMERA) && procedure->GetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME))
					continue;
				procedure->ExecuteVisible(it->renderable);
			}
		}
	}

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME, true);
}
// Forgets the templates that belong to a material. Their procedure lists are not freed.
void TRndTextureProcedureManager::ReleaseTextureProcedureXMLTemplate(TRndMaterial* ownerMaterial) // FUNCTION: SHH 0x110712a0
{
	ASSERT(ownerMaterial != NULL);

	for (int i = GetInstance().m_TemplateLists.Length() - 1; i >= 0; --i)
	{
		if (GetInstance().m_TemplateLists[i].m_OwnerMaterial == ownerMaterial)
			GetInstance().m_TemplateLists.Remove(i);
	}
}
// Loads a procedure list from an XML file as a template for a material, unless the file is already loaded.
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

// Has no effect: it finds the templates for the model's materials but does nothing with them.
void TRndTextureProcedureManager::InstantiateTemplatesForModel(TRndModel* renderable) // FUNCTION: SHH 0x11071560
{
	for (int meshIndex = 0; meshIndex < renderable->GetNumMeshes(); ++meshIndex)
	{
		TRndMeshStatic* mesh = renderable->GetMesh(meshIndex);
		for (int matIndex = 0; matIndex < mesh->GetNumGeometries(); ++matIndex)
		{
			for (int templateIndex = 0; templateIndex < GetInstance().m_TemplateLists.Length(); ++templateIndex)
			{
				if (mesh->GetMaterial(matIndex).GetPtr() == GetInstance().m_TemplateLists[templateIndex].m_OwnerMaterial)
				{
				}
			}
		}
	}
}















// Does nothing.
void TRndTextureProcedureManager::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11071670
{
}




































































// Allows every procedure to run again in the new frame.
void TRndTextureProcedureManager::BeginFrameInternal() // FUNCTION: SHH 0x11071680
{

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME, false);
}
// Deletes all lists and procedures. The templates stay, but the procedures they point to are deleted too.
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
// Starts empty and without users.
inline TRndTextureProcedureList::TRndTextureProcedureList() : m_ReferenceCount(0) // FUNCTION: SHH 0x11071b40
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
// FUNCTION: SHH 0x11071d90 ??1?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAE@XZ
// FUNCTION: SHH 0x11071ea0 ?Clear@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXXZ
// FUNCTION: SHH 0x11071f40 ?OnHeapSwitch@?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEXXZ
// FUNCTION: SHH 0x11071f80 ?OnHeapReset@?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEXXZ
// FUNCTION: SHH 0x11072060 ?Remove@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x110720d0 ??0?$TArray@PAUTRndTextureProcedureList@@@@QAE@XZ
// FUNCTION: SHH 0x11072150 ??1?$TArray@PAUTRndTextureProcedureList@@@@UAE@XZ
// FUNCTION: SHH 0x11072240 ?Clear@?$TArray@PAUTRndTextureProcedureList@@@@QAEXXZ
// FUNCTION: SHH 0x110722c0 ?OnHeapSwitch@?$TArray@PAUTRndTextureProcedureList@@@@UAEXXZ
// FUNCTION: SHH 0x11072300 ?OnHeapReset@?$TArray@PAUTRndTextureProcedureList@@@@UAEXXZ
// FUNCTION: SHH 0x110723c0 ?Remove@?$TArray@PAUTRndTextureProcedureList@@@@QAE_NH@Z
// FUNCTION: SHH 0x11072430 ??0?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAE@XZ
// FUNCTION: SHH 0x110724b0 ??1?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAE@XZ
// FUNCTION: SHH 0x110725b0 ?OnHeapSwitch@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEXXZ
// FUNCTION: SHH 0x110725f0 ?OnHeapReset@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEXXZ
// FUNCTION: SHH 0x110726c0 ?Add@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEHABUProcedureListTemplate@TRndTextureProcedureManager@@@Z
// FUNCTION: SHH 0x110728a0 ?Remove@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x110729d0 ?At@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEAAUAssociation@TRndTextureProcedureManager@@H@Z
// FUNCTION: SHH 0x11072ac0 ?Add@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEHABUAssociation@TRndTextureProcedureManager@@@Z
// FUNCTION: SHH 0x11072c30 ?Erase@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXPAUAssociation@TRndTextureProcedureManager@@0@Z
// FUNCTION: SHH 0x11072d40 ?SetAllocLength@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXH@Z
// FUNCTION: SHH 0x11072f80 ?At@?$TArray@PAUTRndTextureProcedureList@@@@QAEAAPAUTRndTextureProcedureList@@H@Z
// FUNCTION: SHH 0x11073070 ?Add@?$TArray@PAUTRndTextureProcedureList@@@@QAEHABQAUTRndTextureProcedureList@@@Z
// FUNCTION: SHH 0x110731d0 ?Erase@?$TArray@PAUTRndTextureProcedureList@@@@QAEXPAPAUTRndTextureProcedureList@@0@Z
// FUNCTION: SHH 0x110732b0 ?SetAllocLength@?$TArray@PAUTRndTextureProcedureList@@@@QAEXH@Z
// FUNCTION: SHH 0x11073460 ?At@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEAAUProcedureListTemplate@TRndTextureProcedureManager@@H@Z
// FUNCTION: SHH 0x11073550 ?Erase@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEXPAUProcedureListTemplate@TRndTextureProcedureManager@@0@Z
// FUNCTION: SHH 0x11073660 ?SetAllocLength@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEXH@Z
// FUNCTION: SHH 0x11073840 ?Expand@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@AAEXH@Z
// FUNCTION: SHH 0x110738e0 ?MoveToNewBuffer@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@AAEXXZ
// FUNCTION: SHH 0x110739d0 ??$Destroy@PAUProcedureListTemplate@TRndTextureProcedureManager@@@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@0@Z
// FUNCTION: SHH 0x11073a40 ?Expand@?$TArray@UAssociation@TRndTextureProcedureManager@@@@AAEXH@Z
// FUNCTION: SHH 0x11073ae0 ?Allocate@?$TArray@UAssociation@TRndTextureProcedureManager@@@@CAPAUAssociation@TRndTextureProcedureManager@@H@Z
// FUNCTION: SHH 0x11073b30 ?MoveToNewBuffer@?$TArray@UAssociation@TRndTextureProcedureManager@@@@AAEXXZ
// FUNCTION: SHH 0x11073c10 ?Expand@?$TArray@PAUTRndTextureProcedureList@@@@AAEXH@Z
// FUNCTION: SHH 0x11073cb0 ?Allocate@?$TArray@PAUTRndTextureProcedureList@@@@CAPAPAUTRndTextureProcedureList@@H@Z
// FUNCTION: SHH 0x11073d00 ?MoveToNewBuffer@?$TArray@PAUTRndTextureProcedureList@@@@AAEXXZ
// FUNCTION: SHH 0x11073db0 ?Allocate@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@CAPAUProcedureListTemplate@TRndTextureProcedureManager@@H@Z
// FUNCTION: SHH 0x11073e00 ??$Move@PAUProcedureListTemplate@TRndTextureProcedureManager@@PAU12@@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@00@Z
