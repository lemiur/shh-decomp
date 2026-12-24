#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include <InstanceManager.h>
#include "SHV_MapSystem.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "StdMathTrig.h"
#include "StdMathTransform.h"
#include "XMLDataLoader.h"
#include "TXMLPropertyFormatter.hpp"
#include "GO.h"
#include "IStreamGroup.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "Geometry/rndModel.h"
#include "Scene/RndScene.h"
#include "VisualHints/RndVisualHint.h"
#include "TInstRenderData.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../SrcCore/GCore/TFontManager.h"
#undef GetObject
// FUNCTION: SHH 0x10d7a7f0 ??1?$IInstancePtr@UIMapCorner@@@@QAE@XZ
// FUNCTION: SHH 0x10d7a800 ??1?$IInstancePtr@UIMapPositionOffset@@@@QAE@XZ
const char* g_MapNotationTypes[11] = { "MapNotation_OpenDoor", "MapNotation_LockedDoor", "MapNotation_DeadDoor", "MapNotation_Barrier", "MapNotation_Impassible", "MapNotation_ActionRequired", "MapNotation_IncompleteObjective", "MapNotation_CompleteObjective", "MapNotation_SavePoint", "MapNotation_Custom", 0 }; // GLOBAL: SHH 0x118f8b64

const char* g_MapNotationFileNames[11] = // GLOBAL: SHH 0x118f8b90
{
	"map_green_arrow",
	"map_key",
	"map_red_x",
	"map_dash_line",
	"map_red_x",
	"map_red_check",
	"map_red_circle",
	"map_red_circle_complete",
	"map_cult_symbol",
	"invalid", 0
};
const char* g_MapStates[2] = { "Locked", "Unlocked" }; // GLOBAL: SHH 0x118f8bbc

ICurrentMap* ICurrentMap::m_spCurrentMap = 0; // GLOBAL: SHH 0x11dea8e8
TSilentHillMapDatabase* ISilentHillMapManager::m_pDatabase = 0; // GLOBAL: SHH 0x11dea8ec
// Defaults to normal size, turned 90 degrees about the X axis.
TMapNotation::TMapNotation() : m_xRotation(90.0f), m_yRotation(0.0f), m_zRotation(0.0f), m_scale(1.0f) // FUNCTION: SHH 0x10d754e0
{
}
// Sets the marker's size. A mesh marker reads it in Init, so set it before that.
void TMapNotation::SetScale(float scale) // FUNCTION: SHH 0x10d75540 // Out-of-line PC setter awaits byte verification.
{
	m_scale = scale;
}
// Creates a marker that shows a text from the string table.
TMapNotationText::TMapNotationText(const TIDString& notationTextTag) // FUNCTION: SHH 0x10d75560
{
	m_notationTextTag = notationTextTag;
}
// Draws the text at the marker's place on the map, if that is on screen. Ignores the fade value.
void TMapNotationText::Render(float alphaValue) // FUNCTION: SHH 0x10d755d0
{
	_UI::ISilentHillUIManager* pUIManager = (_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton();
	TVector2 renderPosition;
	if (pUIManager->GetCamera()->ProjectWorldToScreen(renderPosition, m_renderPosition))
	{
		TFontRenderParams renderParams(TVector(renderPosition.x, renderPosition.y, 0.0f));
		renderParams.renderList = TRndScene::GetDefaultUI2DPost3DListID();
		renderParams.pUnicodeString = IStandard->base.pIF->pStringTable->GetLocalText(m_notationTextTag, 0).UnicodeString();
		renderParams.fontName = TIDStringLiteral("shv_fontcento01");
		TGO::GetFontManager()->RenderString(renderParams);
	}
}
// Creates a marker that shows a model. Init loads the mesh.
TMapNotationMesh::TMapNotationMesh(const TString& meshFileName) : m_pMesh(0) // FUNCTION: SHH 0x10d757c0 // Filename assignment awaits byte verification.
{
	m_meshFileName = meshFileName;
}
// Deletes the marker's mesh, after removing the visual hints from its model.
TMapNotationMesh::~TMapNotationMesh() // FUNCTION: SHH 0x10d75840
{
	if (m_pMesh)
	{
		m_pMesh->m_pModel->VisualHint_RemoveAll();
		delete m_pMesh;
		m_pMesh = 0;
	}
}
// Loads the marker's model ahead of time, and the file that lists its mesh attachments if there is one.
void TMapNotationMesh::PreCache() // FUNCTION: SHH 0x10d75910
{
	IStandard->base.pIF->pRes->PreCache(m_meshFileName, RESOURCETYPE_MODEL, 0);
	TFileName attachmentXMLFile(m_meshFileName, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML
		&& IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_BINARY_GAT))
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_BINARY_GAT, 0);
	else if (IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_GAT))
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_GAT, 0);
}
// Loads the marker's model and finds its center. Without the model, the marker stays invisible.
void TMapNotationMesh::Init() // FUNCTION: SHH 0x10d75a40 // TGMMesh allocation size and the local bounds calculation await byte verification.
{
	TGMMeshSpec meshSpec;
	meshSpec.m_file.Set(m_meshFileName);
	m_pMesh = new TGMMesh;
	if (!m_pMesh->Load(meshSpec))
	{
		delete m_pMesh;
		m_pMesh = 0;
		return;
	}

	if (m_pMesh->m_pModel.IsPtrValid())
	{
		TBoundBox bb;
		if (m_pMesh->m_pModel->GetNumMeshes() > 0)
		{
			m_pMesh->GetLocalBounds(0, bb);
			m_center = bb.GetCenter() * m_scale;
		}
	}
}
// Places the model on its map position, turned and scaled around its center.
void TMapNotationMesh::Tick(float elapsed) // FUNCTION: SHH 0x10d75d70
{
	if (!m_pMesh)
		return;

	TMatrix4 meshWorld;
	meshWorld.Identity();
	meshWorld.rl.Set(m_center);
	ApplyRotationToMatrix(meshWorld, TVector(1.0f, 0.0f, 0.0f), m_xRotation * (3.1415927f / 180.0f));
	ApplyRotationToMatrix(meshWorld, TVector(0.0f, 1.0f, 0.0f), m_yRotation * (3.1415927f / 180.0f));
	ApplyRotationToMatrix(meshWorld, TVector(0.0f, 0.0f, 1.0f), m_zRotation * (3.1415927f / 180.0f));
	meshWorld.rl = m_renderPosition - meshWorld.rl;
	m_pMesh->Update_Base(meshWorld, elapsed, m_scale, TVector::ZERO);
}
// Draws the marker's model, unless the map is more than a quarter faded out.
void TMapNotationMesh::Render(float alphaValue) // FUNCTION: SHH 0x10d75f80 // The UI render-list accessor and alpha comparison await byte verification.
{
	if (!m_pMesh)
		return;

	if (alphaValue < 0.75f)
		return;

	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultUI3DListID(), 1);
}






INSTANCE_IMPLEMENT(IMapCorner, IEntity) // FUNCTION: SHH 0x10d75fe0 // FUNCTION: SHH 0x10d75ff0 // FUNCTION: SHH 0x10d76000 // FUNCTION: SHH 0x10d76010 // FUNCTION: SHH 0x10d76020
// Nothing to set up: only the corner's position in the world matters.
IMapCorner::IMapCorner() // FUNCTION: SHH 0x10d76060
{
}





INSTANCE_IMPLEMENT(IMapPositionOffset, IEntity) // FUNCTION: SHH 0x10d76080 // FUNCTION: SHH 0x10d76090 // FUNCTION: SHH 0x10d760a0 // FUNCTION: SHH 0x10d760b0 // FUNCTION: SHH 0x10d760c0
// Nothing to set up. The offset comes from the level data.
IMapPositionOffset::IMapPositionOffset() // FUNCTION: SHH 0x10d76100
{
}

// Exposes the X and Y offset that is added to positions shown on the map.
void IMapPositionOffset::Prop_Serialize() // FUNCTION: SHH 0x10d76120
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("XOffset", m_offset.x, 0, -1e38f, 1e38f);
	GetClassScriptDef()->Prop_AddFlt("YOffset", m_offset.y, 0, -1e38f, 1e38f);
}
void IMapPositionOffset::Trigger() // FUNCTION: SHH 0x10d761b0
{
	ICurrentMap::GetCurrentMap()->SetCurrentOffset(this);
}

// Stops shifting positions on the current map. There must be a current map.
void IMapPositionOffset::UnTrigger() // FUNCTION: SHH 0x10d76210
{
	ICurrentMap::GetCurrentMap()->ClearCurrentOffset();
}




INSTANCE_IMPLEMENT(IMapNotation, IEntity) // FUNCTION: SHH 0x10d76230 // FUNCTION: SHH 0x10d76240 // FUNCTION: SHH 0x10d76250 // FUNCTION: SHH 0x10d76260 // FUNCTION: SHH 0x10d76270




// Defaults to a hidden open-door marker of normal size. The marker belongs to no stream group.
IMapNotation::IMapNotation() : m_pMapNotation(0), m_notationScale(1.0f), m_eNotationType(MapNotation_OpenDoor), m_bGhostAtStartup(true) // FUNCTION: SHH 0x10d762b0
{
	m_dontAssignToStreamGroup = true;
}
IMapNotation::~IMapNotation() // FUNCTION: SHH 0x10d76360
{
	delete m_pMapNotation;
	m_pMapNotation = 0;
}
void IMapNotation::Object_Remove() // FUNCTION: SHH 0x10d76410
{
	IObject::Object_Remove();
	delete m_pMapNotation;
	m_pMapNotation = 0;
}




// Loads the settings and creates the marker: a text if a text tag is set, or else a model.
void IMapNotation::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10d76470 // Notation construction and setter call await byte verification.
{
	IObject::Serialize(aArchive);
	if (m_notationTextTag.IsEmpty())
	{
		TString fileName;
		GetNotationFileName(fileName);
		m_pMapNotation = new TMapNotationMesh(fileName);
		m_pMapNotation->SetScale(m_notationScale);
	}
	else
	{
		m_pMapNotation = new TMapNotationText(m_notationTextTag);
	}
}















// Saves or loads whether the marker starts out hidden. Always returns true, even if the archive has an error.
bool IMapNotation::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d765e0
{
	IObject::SerializePersistentData(aArchive);
	aArchive << m_bGhostAtStartup;
	return true;
}
// Loads the marker's model ahead of time and detaches the object from its stream group.
void IMapNotation::PreCache() // FUNCTION: SHH 0x10d76620
{
	m_tieToStreamGroup = 0;
	if (m_pMapNotation)
	{
		m_pMapNotation->PreCache();
	}
}




// Prepares the marker and hides it if it is set to start hidden. Returns false if the base set-up fails.
bool IMapNotation::Init() // FUNCTION: SHH 0x10d76690 // Base initialization and notation callbacks await byte verification.
{
	m_tieToStreamGroup = static_cast<IStreamGroup*>(0);
	if (!IObject::Init())
	{
		return false;
	}
	if (m_pMapNotation)
	{
		m_pMapNotation->Init();
	}
	if (m_bGhostAtStartup)
	{
		Ghost();
	}
	return true;
}











// Exposes the type of marker, its size, the custom model name and the text. A text replaces the model.
void IMapNotation::Prop_Serialize() // FUNCTION: SHH 0x10d76740 // Notation property declarations await byte verification.
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddDrp("Notation Type", reinterpret_cast<unsigned int&>(m_eNotationType), 0, g_MapNotationTypes, 10);
	GetClassScriptDef()->Prop_AddFlt("Notation Scale", m_notationScale, 0, 0.0f, 1e38f);
	GetClassScriptDef()->Prop_AddStr("Custom Notation Name", m_customNotationFileName, 0)->SetHelpText("The file name of the custom model.");
	GetClassScriptDef()->Prop_AddIDStr("Notation Text", m_notationTextTag, 0)->SetHelpText("The ID of the text in the strings file.");
}





// Draws an arrow along the object's forward axis in the editor, because its rotation shows on the map.
void IMapNotation::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10d76830 // The direction marker constructor and render-data vtable await byte verification.
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
}


// Gives the model file name for the marker type, or the custom name for a custom marker.
void IMapNotation::GetNotationFileName(TString& fileName) // FUNCTION: SHH 0x10d76920 // Notation name table relocations await byte verification.
{
	if (m_eNotationType == MapNotation_Custom)
	{
		fileName = m_customNotationFileName;
	}
	else
	{
		fileName = g_MapNotationFileNames[m_eNotationType];
	}
}




// Shows the marker. If the level lists it as a persistent object, it also starts out visible next time.
void IMapNotation::Trigger() // FUNCTION: SHH 0x10d76970
{
	UnGhost();
	m_bGhostAtStartup = false;
}
void IMapNotation::UnTrigger() // FUNCTION: SHH 0x10d769a0
{
	Ghost();
}
// Shows the marker, which also starts out visible next time if the level lists it as a persistent object.
void IMapNotation::UnGhost() // FUNCTION: SHH 0x10d769c0
{
	IObject::UnGhost();
	m_bGhostAtStartup = false;
}


INSTANCE_IMPLEMENT(ICurrentMap, IEntity) // FUNCTION: SHH 0x10d769e0 // FUNCTION: SHH 0x10d769f0 // FUNCTION: SHH 0x10d76a00 // FUNCTION: SHH 0x10d76a10 // FUNCTION: SHH 0x10d76a20





// Starts without corners, position offset or player arrow, and not as the current map.
ICurrentMap::ICurrentMap() : m_pMapNotationMesh(0), m_pUpperLeftCorner(0), m_pLowerRightCorner(0), m_pPositionOffset(0), m_bSetAsCurrentMapAtStartup(false) // FUNCTION: SHH 0x10d76a60 // Member initializers await byte verification.
{

}

// Loads the settings and creates the blue arrow that shows the player on the map.
void ICurrentMap::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10d76b30 // Player-arrow allocation and cleanup await byte verification.
{
	IObject::Serialize(aArchive);
	m_pMapNotationMesh = new TMapNotationMesh("map_blue_arrow");
}










// Loads the model of the player's arrow ahead of time.
void ICurrentMap::PreCache() // FUNCTION: SHH 0x10d76c00
{
	m_pMapNotationMesh->PreCache();
}









// Prepares the player's arrow, and makes this the current map if it is set to be that at startup. Both corners
// must be set, and only one map per level may start as the current one.
bool ICurrentMap::Init() // FUNCTION: SHH 0x10d76c30
{
	if (!IObject::Init())
		return false;
	m_pMapNotationMesh->Init();
	ASSERTMSG(m_pUpperLeftCorner, TString("UpperLeftCorner not set for ICurrentMap"));
	ASSERTMSG(m_pLowerRightCorner, TString("LowerRightCorner not set for ICurrentMap"));

	if (m_bSetAsCurrentMapAtStartup == true)
	{
		ASSERTMSG(m_spCurrentMap == NULL, TString("Multiple instances of ICurrentMap are set as Current Map At Startup"));
		m_spCurrentMap = this;
	}
	return true;
}





















// Deletes the player's arrow, and leaves the level without a current map if this was it.
void ICurrentMap::Object_Remove() // FUNCTION: SHH 0x10d76ec0 // Notation mesh deletion and current-map reset await byte verification.
{
	IObject::Object_Remove();
	if (m_pMapNotationMesh)
	{
		delete m_pMapNotationMesh;
		m_pMapNotationMesh = 0;
	}
	if (m_spCurrentMap == this)
	{
		m_spCurrentMap = 0;
	}
}

















// Sets the offset that is added to positions before they are shown on this map.
void ICurrentMap::SetCurrentOffset(IInstancePtr<IMapPositionOffset> pOffset) // FUNCTION: SHH 0x10d76f40
{
	m_pPositionOffset = pOffset;
}
// Goes back to showing positions on this map without an offset.
void ICurrentMap::ClearCurrentOffset() // FUNCTION: SHH 0x10d76f70
{
	m_pPositionOffset = IInstancePtr<IMapPositionOffset>();
}

// Makes this the current map and starts loading its picture.
void ICurrentMap::Trigger() // FUNCTION: SHH 0x10d76fa0
{
	IObject::Trigger();
	m_spCurrentMap = this;
	StartStreaming();
}









// Leaves the level without a current map, if this was it.
void ICurrentMap::UnTrigger() // FUNCTION: SHH 0x10d76fd0
{
	IObject::UnTrigger();
	if (m_spCurrentMap == this)
		m_spCurrentMap = 0;
}

// Starts streaming in this map's picture on the map screen, if the screen has an item for it.
void ICurrentMap::StartStreaming() // FUNCTION: SHH 0x10d77000
{
	_UI::TUIMeshScreenItem* pItem = rtti_cast<_UI::TUIMeshScreenItem>(static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem(GetMapName()));
	if (pItem)
	{
		_UI::TUIControllerStreamGroup* pGroup = pItem->GetStreamGroup();
		if (pGroup)
			pGroup->Trigger(0);
	}
}

// Returns the width of the area the map covers: the distance between the corners along the world's X axis.
float ICurrentMap::GetMapWidth() const // FUNCTION: SHH 0x10d770e0 // Corner vector copies and absolute width await byte verification.
{
	TVector upperLeft = m_pUpperLeftCorner->Mtx_GetPosition();
	TVector lowerRight = m_pLowerRightCorner->Mtx_GetPosition();
	return MathAbs(upperLeft.x - lowerRight.x);
}


// Returns the height of the map on paper: the distance between the corners along the world's Z axis.
float ICurrentMap::GetMapHeight() const // FUNCTION: SHH 0x10d771f0 // Corner vector copies and absolute height await byte verification.
{
	TVector upperLeft = m_pUpperLeftCorner->Mtx_GetPosition();
	TVector lowerRight = m_pLowerRightCorner->Mtx_GetPosition();
	return MathAbs(upperLeft.z - lowerRight.z);
}

// Gives the object's place on the map as fractions of the map's width and height, counted from the upper left
// corner. An object beyond that corner is mirrored back onto the map.
void ICurrentMap::GetObjectRatio(IInstancePtr<IObject> pObject, TVector2& ratio) const // FUNCTION: SHH 0x10d77300 // The vector temporaries and inlined absolute values await byte verification.
{
	TVector worldPosition(pObject->Mtx_GetPosition());
	TVector worldOffset;
	GetOffset(worldOffset);
	TVector offsetPosition = worldPosition + worldOffset;
	float mapWidth = GetMapWidth();
	float mapHeight = GetMapHeight();
	float x = MathAbs(m_pUpperLeftCorner->Mtx_GetPosition().x - offsetPosition.x);
	float z = MathAbs(m_pUpperLeftCorner->Mtx_GetPosition().z - offsetPosition.z);
	ratio.x = x / mapWidth;
	ratio.y = z / mapHeight;
}













// Gives the angle, from 0 to 360 degrees, between the object's forward direction and a reference direction.
// Used to turn the arrow and the markers on the map.
void ICurrentMap::GetObjectRotation(IInstancePtr<IObject> pObject, const TVector& initialOrientation, float& rotation) const // FUNCTION: SHH 0x10d77500
{
	TVector objectOrientation = pObject->Mtx_GetWorld().GetRZ();
	objectOrientation.Normalize();
	float dot = (objectOrientation.x * initialOrientation.x) + (objectOrientation.y * initialOrientation.y) + (objectOrientation.z * initialOrientation.z);
	rotation = MACos(dot / (initialOrientation.Length() * objectOrientation.Length()));
	if (objectOrientation.x > 0.0f)
		rotation = (2.0f * 3.14159265358979323846f) - rotation;
	rotation *= (float)(180.0 / 3.14159265358979323846);
}











// Gives the current position offset, or zero if none is set.
void ICurrentMap::GetOffset(TVector& offset) const // FUNCTION: SHH 0x10d776d0
{
	if (m_pPositionOffset)
	{
		m_pPositionOffset->GetOffset(offset);
	}
	else
	{
		offset.Zero();
	}
}
void ICurrentMap::Prop_Serialize() // FUNCTION: SHH 0x10d77760 // Corner and linked-notation template calls await byte verification.
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("UpperLeftCorner", m_pUpperLeftCorner, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtr("LowerRightCorner", m_pLowerRightCorner, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtrList("Linked Notations", m_dLinkedNotations, 128, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("CurrentMapName", m_mapName, 0)->SetHelpText("The name of the current map");
	GetClassScriptDef()->Prop_AddBool("SetAsCurrentMapAtStartup", m_bSetAsCurrentMapAtStartup, 0);
}








// Copies the list of markers that belong to this map.
void ICurrentMap::GetLinkedNotations(TArray<IInstancePtr<IObject> >& dNotationList) const // FUNCTION: SHH 0x10d77870
{
	dNotationList = m_dLinkedNotations;
}
// Draws editor links to the two corners (green) and to the linked markers (red).
void ICurrentMap::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10d77890
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (m_pUpperLeftCorner)
		dList.Add(new TInstRenderDataLink(this, m_pUpperLeftCorner, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	if (m_pLowerRightCorner)
		dList.Add(new TInstRenderDataLink(this, m_pLowerRightCorner, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	for (int i = 0; i < m_dLinkedNotations.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dLinkedNotations[i], TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}
















// Returns the name of the icon that marks the map object in the editor.
const char* ICurrentMap::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10d77d10
{
	return "current_map";
}



INSTANCE_IMPLEMENT(ISilentHillMapEntryTrigger, IEntity) // FUNCTION: SHH 0x10d77d20 // FUNCTION: SHH 0x10d77d30 // FUNCTION: SHH 0x10d77d40 // FUNCTION: SHH 0x10d77d50 // FUNCTION: SHH 0x10d77d60

// Defaults to locking the map.
ISilentHillMapEntryTrigger::ISilentHillMapEntryTrigger() : m_eMapState(MapState_Locked) // FUNCTION: SHH 0x10d77da0
{
}

// Exposes the map and its new state. The editor offers the map names from the database.
void ISilentHillMapEntryTrigger::Prop_Serialize() // FUNCTION: SHH 0x10d77e10 // Editor drop-down properties await byte verification.
{
	IObject::Prop_Serialize();
	if (TGO::RunningEditor())
	{
		TArray<TIDString> dMapNameList;
		ISilentHillMapManager::SlayEd_GetMapNameList(dMapNameList);
		if (dMapNameList.Length() == 0)
		{
			dMapNameList.Add(TIDStringLiteral("None"));
		}
		GetClassScriptDef()->Prop_AddDrpIDStr("Entry", m_mapName, 0, dMapNameList);
	}
	else
	{
		GetClassScriptDef()->Prop_AddIDStr("Entry", m_mapName, 0);
	}
	GetClassScriptDef()->Prop_AddDrp("New State", reinterpret_cast<unsigned int&>(m_eMapState), 0, g_MapStates, MapState_Count);
}
















// Locks or unlocks the chosen map in the map database.
void ISilentHillMapEntryTrigger::Trigger() // FUNCTION: SHH 0x10d77f50
{
	static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->GetDatabase()->SetMapState(m_mapName, m_eMapState);
}






// Starts as a locked map, at a depth of 50 on the map screen, or 10 when zoomed in.
TSilentHillMap::TSilentHillMap() : m_normalMapDepth(50), m_zoomMapDepth(10), m_eMapState(MapState_Locked) // FUNCTION: SHH 0x10d77fa0
{
}

// Nothing to release beyond the members.
TSilentHillMap::~TSilentHillMap() // FUNCTION: SHH 0x10d78000
{
}

// Reads the map's name and its depth on the map screen, both normal and zoomed in.
void TSilentHillMap::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d78020 // Retail calls the out-of-line XML_Attr instances.
{
	f.XML_Attr("Name", m_entryName);
	f.XML_Attr("NormalMapDepth", m_normalMapDepth);
	f.XML_Attr("ZoomMapDepth", m_zoomMapDepth);
}
// Does nothing: a map has no data of its own to load.
void TSilentHillMap::PreCache() // FUNCTION: SHH 0x10d78070
{
}

// Does nothing: there is nothing to prepare.
void TSilentHillMap::Init() // FUNCTION: SHH 0x10d78080
{
}

// Saves or loads whether the map is unlocked. Returns false if the archive reports an error.
bool TSilentHillMap::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78090
{
	aArchive << reinterpret_cast<int&>(m_eMapState);
	return aArchive.errorMessage == 0;
}
// Does nothing: there is nothing to release.
void TSilentHillMap::Destroy() // FUNCTION: SHH 0x10d780c0
{
}




// Starts empty. The maps come from the XML file.
TSilentHillMapDatabase::TSilentHillMapDatabase() // FUNCTION: SHH 0x10d780d0
{
}

// Tells every map to release its data, which currently does nothing.
TSilentHillMapDatabase::~TSilentHillMapDatabase() // FUNCTION: SHH 0x10d78100
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].Destroy();
	}
}
// Locks or unlocks the map with this name.
void TSilentHillMapDatabase::SetMapState(TIDString entryName, EMapState eState) // FUNCTION: SHH 0x10d78190
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetMapName() == entryName)
		{
			m_dEntries[i].SetMapState(eState);
		}
	}
}
// Returns whether the map with this name is unlocked. Unknown names count as locked.
EMapState TSilentHillMapDatabase::GetMapState(TIDString entryName) const // FUNCTION: SHH 0x10d782d0
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetMapName() == entryName)
		{
			return m_dEntries[i].GetMapState();
		}
	}
	return MapState_Locked;
}
// Copies all maps into the list, the locked ones included.
void TSilentHillMapDatabase::GetMapList(TArray<TSilentHillMap>& dMapList) // FUNCTION: SHH 0x10d78420
{
	dMapList = m_dEntries;
}
// Reads the list of maps.
void TSilentHillMapDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d78440
{
	f.XML_ElementList<TSilentHillMap>("Map", m_dEntries, 0x7fffffff);
}
// Asks every map to load its data ahead of time, which currently does nothing.
void TSilentHillMapDatabase::PreCache() // FUNCTION: SHH 0x10d78480
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].PreCache();
	}
}




// Asks every map to prepare itself, which currently does nothing.
void TSilentHillMapDatabase::Init() // FUNCTION: SHH 0x10d784d0
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].Init();
	}
}




// Saves or loads the state of all maps, in list order. Returns false if the archive reports an error.
bool TSilentHillMapDatabase::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78520
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SerializePersistentData(aArchive);
	}

	return aArchive.errorMessage == 0;
}
// Adds the names of all maps to the list.
void TSilentHillMapDatabase::SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList) // FUNCTION: SHH 0x10d78580
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		dMapNameList.Add(m_dEntries[i].GetMapName());
	}
}
// Locks every map again.
void TSilentHillMapDatabase::Reset() // FUNCTION: SHH 0x10d78620
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SetMapState(MapState_Locked);
	}
}



INSTANCE_IMPLEMENT(ISilentHillMapManager, IEntity) // FUNCTION: SHH 0x10d78670 // FUNCTION: SHH 0x10d78680 // FUNCTION: SHH 0x10d78690 // FUNCTION: SHH 0x10d786a0 // FUNCTION: SHH 0x10d786b0



// Marks the manager as a singleton.
ISilentHillMapManager::ISilentHillMapManager() // FUNCTION: SHH 0x10d786f0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}
// Loads MapDatabase.xml ahead of time and reads the map database from it, which locks all maps again.
void ISilentHillMapManager::PreCache() // FUNCTION: SHH 0x10d78730
{
	TFileName xmlFile("MapDatabase.xml", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML
		&& IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
	LoadXMLFile();
	m_pDatabase->PreCache();
}












// Reads the map database if that has not happened yet. Returns false only if the base set-up fails.
bool ISilentHillMapManager::Init() // FUNCTION: SHH 0x10d78800
{
	if (!Parent::Init())
		return false;

	if (!m_pDatabase)
		LoadXMLFile();

	m_pDatabase->Init();
	return true;
}




// Locks every map again, if the database is loaded.
void ISilentHillMapManager::ResetDatabase() // FUNCTION: SHH 0x10d78840
{
	if (m_pDatabase) m_pDatabase->Reset();
}

// Saves or loads which maps are unlocked. Reads the database first if needed.
bool ISilentHillMapManager::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78860
{
	if (!m_pDatabase)
		LoadXMLFile();

	return m_pDatabase->SerializePersistentData(aArchive);
}
// Adds the names of all maps to the list. The editor reads the database first if needed.
void ISilentHillMapManager::SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList) // FUNCTION: SHH 0x10d78890
{
	if (TGO::RunningEditor() && !m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetMapNameList(dMapNameList);
}
// Deletes the map database.
void ISilentHillMapManager::Object_Remove() // FUNCTION: SHH 0x10d788d0
{
	delete m_pDatabase;
	m_pDatabase = 0;
}
// Reads the map database again from its XML file. If that fails, m_pDatabase points to deleted memory.
void ISilentHillMapManager::LoadXMLFile() // FUNCTION: SHH 0x10d78930
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillMapDatabase;

	TFileName xmlfile(TString("gameinfo\\%s", "MapDatabase.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize(TSilentHillMapDatabase::XML_GetName(), *m_pDatabase, xmlfile, true))
	{
		Warning(WARNING_Programming, TString("Map Database %s did not deserialize correctly", "MapDatabase.xml"));
		delete m_pDatabase;
	}
}



INSTANCE_IMPLEMENT(ISilentHillTriggerMapScreen, IEntity) // FUNCTION: SHH 0x10d78b60 // FUNCTION: SHH 0x10d78b70 // FUNCTION: SHH 0x10d78b80 // FUNCTION: SHH 0x10d78b90 // FUNCTION: SHH 0x10d78ba0

// Nothing to set up: the trigger has no settings.
ISilentHillTriggerMapScreen::ISilentHillTriggerMapScreen() // FUNCTION: SHH 0x10d78be0
{
}


#include "SHV_UIScript.h"
void ISilentHillTriggerMapScreen::Trigger() // FUNCTION: SHH 0x10d78c00
{
	IObject::Trigger();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->MapScreen_Activate();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10d79ba0 ??_GTMapNotation@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79c00 ??_GTMapNotationText@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79c80 ??_GTMapNotationMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79de0 ??_GIMapCorner@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79f40 ??_GIMapPositionOffset@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a0a0 ??_GIMapNotation@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a200 ??_GICurrentMap@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a420 ??_GISilentHillMapEntryTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a650 ??_GISilentHillMapManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a7b0 ??_GISilentHillTriggerMapScreen@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7ab80 ??$Prop_AddInstPtr@UIMapCorner@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIMapCorner@@@@G@Z // Property-template byte verification is queued.


// FUNCTION: SHH 0x10d7bc00 ??_G?$TArray@UTSilentHillMap@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7d210 ??4TSilentHillMap@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d7e5c0 ??_G?$TScriptDefTemplate@UIMapCorner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7e960 ??_G?$TScriptDefTemplate@UIMapPositionOffset@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7ed00 ??_G?$TScriptDefTemplate@UIMapNotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7f0a0 ??_G?$TScriptDefTemplate@UICurrentMap@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7f440 ??_G?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7f7e0 ??_G?$TScriptDefTemplate@UISilentHillMapManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7fb80 ??_G?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d7a810 ??0?$TArray@UTSilentHillMap@@@@QAE@XZ

// FUNCTION: SHH 0x10d7a890 ??1?$TArray@UTSilentHillMap@@@@UAE@XZ

// FUNCTION: SHH 0x10d7a990 ??4?$TArray@UTSilentHillMap@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d7aa70 ?OnHeapSwitch@?$TArray@UTSilentHillMap@@@@UAEXXZ

// FUNCTION: SHH 0x10d7aab0 ?OnHeapReset@?$TArray@UTSilentHillMap@@@@UAEXXZ

// FUNCTION: SHH 0x10d7bc40 ?Reset@?$TArray@UTSilentHillMap@@@@QAEXXZ

// FUNCTION: SHH 0x10d7bd00 ?At@?$TArray@UTSilentHillMap@@@@QAEAAUTSilentHillMap@@H@Z

// FUNCTION: SHH 0x10d7bdf0 ?At@?$TArray@UTSilentHillMap@@@@QBEABUTSilentHillMap@@H@Z

// FUNCTION: SHH 0x10d7bee0 ?Add@?$TArray@UTSilentHillMap@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d7bf70 ?Add@?$TArray@UTSilentHillMap@@@@QAEHABUTSilentHillMap@@@Z

// FUNCTION: SHH 0x10d7c1f0 ?Erase@?$TArray@UTSilentHillMap@@@@QAEXPAUTSilentHillMap@@0@Z

// FUNCTION: SHH 0x10d7c2d0 ??$Destroy@PAUTSilentHillMap@@@opt@@YAXPAUTSilentHillMap@@0@Z

// FUNCTION: SHH 0x10d7c330 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z

// FUNCTION: SHH 0x10d7c4c0 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z

// FUNCTION: SHH 0x10d7c5e0 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z

// FUNCTION: SHH 0x10d7d280 ?SetLength@?$TArray@UTSilentHillMap@@@@QAEXHABUTSilentHillMap@@@Z

// FUNCTION: SHH 0x10d7d3f0 ?Expand@?$TArray@UTSilentHillMap@@@@AAEXH@Z

// FUNCTION: SHH 0x10d7d490 ?MoveToNewBuffer@?$TArray@UTSilentHillMap@@@@AAEXXZ

// FUNCTION: SHH 0x10d7d550 ??$Add@PBUTSilentHillMap@@@?$TArray@UTSilentHillMap@@@@QAEXPBUTSilentHillMap@@0@Z

// FUNCTION: SHH 0x10d7da10 ?SetAllocLength@?$TArray@UTSilentHillMap@@@@QAEXH@Z

// FUNCTION: SHH 0x10d7dbb0 ?Allocate@?$TArray@UTSilentHillMap@@@@CAPAUTSilentHillMap@@H@Z

// FUNCTION: SHH 0x10d7e270 ?CreateInstance@?$TScriptDefTemplate@UIMapCorner@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7e3f0 ?GetTypeInfo@?$TScriptDefTemplate@UIMapCorner@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d7e420 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapCorner@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7e610 ?CreateInstance@?$TScriptDefTemplate@UIMapPositionOffset@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7e790 ?GetTypeInfo@?$TScriptDefTemplate@UIMapPositionOffset@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d7e7c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapPositionOffset@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7e9b0 ?CreateInstance@?$TScriptDefTemplate@UIMapNotation@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7eb30 ?GetTypeInfo@?$TScriptDefTemplate@UIMapNotation@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d7eb60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapNotation@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7ed50 ?CreateInstance@?$TScriptDefTemplate@UICurrentMap@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7eed0 ?GetTypeInfo@?$TScriptDefTemplate@UICurrentMap@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d7ef00 ?CreateDefaultInstance@?$TScriptDefTemplate@UICurrentMap@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7f0f0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7f270 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d7f2a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7f490 ?CreateInstance@?$TScriptDefTemplate@UISilentHillMapManager@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7f610 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillMapManager@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d7f640 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillMapManager@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7f830 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d7f9b0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d7f9e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x10d7de90 ??$Serialize@UTSilentHillMapDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@AAUTArchive@@@Z


// FUNCTION: SHH 0x10d7ac40 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillMap@@@@H@Z
// FUNCTION: SHH 0x10d7de00 ??$Move@PAUTSilentHillMap@@PAU1@@opt@@YAXPAUTSilentHillMap@@00@Z
// FUNCTION: SHH 0x10d7e1d0 ??$placement_new@UTSilentHillMap@@U1@@@YAPAUTSilentHillMap@@PAXABU0@@Z
// FUNCTION: SHH 0x10d7c7b0 ??$Res_DeserializeBinary@UTSilentHillMapDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x10d7cce0 ??$Res_DeserializeText@UTSilentHillMapDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10d7d590 ??$XML_DeserializeBinary@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillMapDatabase@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10d7d7e0 ??$XML_DeserializeText@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillMapDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10d7d910 ??$XML_SerializeBinary@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillMapDatabase@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10d7dc00 ??$Serialize@UTSilentHillMapDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillMapDatabase@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10d7dd10 ??$XML_DeserializeText@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillMapDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10d7dff0 ??$Deserialize@UTSilentHillMapDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillMapDatabase@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x10d7ae40 ??$XML_Deserialize@UTSilentHillMapDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillMapDatabase@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10d7c950 ??$XML_DeserializeDelegate@UTSilentHillMapDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillMapDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10d7cea0 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillMapDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillMapDatabase@@ABUTFileName@@I@Z
