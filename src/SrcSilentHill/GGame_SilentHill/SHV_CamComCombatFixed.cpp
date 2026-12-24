#include "RenderAPI.h"
#include "CameraPriorityNames.h"
#include "SHV_CharClassNames.h"
#include "CameraDebugModes.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComCombatFixed.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include <limits.h>
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#ifdef GetObject
#undef GetObject
#endif
#include "GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "CameraTools.h"
#include "SHV_ICharacterSilentHill.h"
#include "TMeshInfo.h"
#include "TargetFinder.h"
#include "GCharGrappling.h"
#include "Slayer\standard\StdBitField.h"
#include "CharScriptImplement.h"
#include "StdColor.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"


















// Starts with the camera and its focus at the origin. Trigger() moves them to the player.
TCamComCombatFixed::TCamComCombatFixed() // FUNCTION: SHH 0x10d06490
	: m_InitialOffset(0.0f, 0.0f, 0.0f), m_InitialFocus(0.0f, 0.0f, 0.0f), m_CameraFocus(0.0f, 0.0f, 0.0f), m_CameraFocusSmoothing(0.0f, 0.0f, 0.0f), m_CameraPosition(0.0f, 0.0f, 0.0f), m_CameraPositionSmoothing(0.0f, 0.0f, 0.0f)
{
}


// Has nothing to release beyond the members.
TCamComCombatFixed::~TCamComCombatFixed() // FUNCTION: SHH 0x10d06670
{
}




// Reads the named groups of animation categories, and the camera offsets for each kind of enemy.
void TCamComCombatFixed::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d066e0
{
	f.XML_ElementList("CombatSequenceCategory", m_dTargetSequenceCategory, INT_MAX);
	f.XML_ElementList("CombatTarget", m_dTargetOffsets, INT_MAX);
	TCameraControlComponentBase::XML_Serialize(f);
}




// Links every camera offset to the animation category group that it names. Offsets with an unknown name are
// never used.
void TCamComCombatFixed::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d06730
{
	TCameraControlComponentBase::Init(pOwner);

	for (int i = 0, Count = m_dTargetOffsets.Length(); i < Count; ++i)
	{
		TCombatTarget& Offset = m_dTargetOffsets[i];
		for (int j = 0, CountJ = Offset.m_dTargetOffsets.Length(); j < CountJ; ++j)
		{
			TCombatTargetOffset& TargetOffset = Offset.m_dTargetOffsets[j];
			for (int k = 0, CountK = m_dTargetSequenceCategory.Length(); k < CountK; ++k)
			{
				TCombatTargetSequenceCategory& TargetCategory = m_dTargetSequenceCategory[k];
				if (TargetOffset.m_Name == TargetCategory.m_Name)
				{
					TargetOffset.m_pCategory = &TargetCategory;
					break;
				}
			}
		}
	}
}







// Keeps the camera at an offset from the player that depends on the enemy and on what it is doing. A wall
// between the focus and the camera moves the camera closer. Changes are smoothed.
void TCamComCombatFixed::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d06820
{	float Elapsed = TGO::Time_GetModifiedElapsed();


	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacter ) ) );
	ICharacter* pPlayer = (ICharacter*)pObject;
	const TMatrix4& PlayerMatrix = pPlayer->Mtx_GetWorld();

	GetOffsets(m_InitialOffset, m_InitialFocus);

	TVector CameraFocus = PlayerMatrix * m_InitialFocus;
	TVector CameraPosition = PlayerMatrix * m_InitialOffset;



	{
		TVector CollisionFoc = PlayerMatrix * m_InitialFocus;
		TVector CollisionPos = PlayerMatrix * m_InitialOffset;

		if (TGO::TestCollision_LineTrace(m_CollisionInfo, CameraFocus, CameraPosition, 4.0f, 0x6001c, 0, 0))
		{
			m_CollisionInfo.t = MClamp(m_CollisionInfo.t, 0.01f, 1.0f);
			CameraPosition = CameraFocus + (CameraPosition - CameraFocus) * m_CollisionInfo.t;
			m_CameraPositionSmoothing.Zero();
		}
		else
		{
			m_CollisionInfo.Reset();
		}
	}

	m_CameraFocus = Smooth(m_CameraFocus, CameraFocus, m_CameraFocusSmoothing, 0.1f, Elapsed);
	m_CameraPosition = Smooth(m_CameraPosition, CameraPosition, m_CameraPositionSmoothing, 0.1f, Elapsed);

	modified.m_foc = m_CameraFocus;
	modified.m_pos = m_CameraPosition;
}





// Puts the camera in its place for the present enemy at once, without smoothing.
void TCamComCombatFixed::Trigger() // FUNCTION: SHH 0x10d06d10
{
	ResetVariables();
}




// Does nothing: the camera keeps its position and its smoothing.
void TCamComCombatFixed::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d06d30
{
}













// Stops all smoothing and puts the camera and its focus where they belong for the present enemy. A wall between
// the two moves the camera closer.
void TCamComCombatFixed::ResetVariables() // FUNCTION: SHH 0x10d06d40
{
	m_CameraFocusSmoothing.Zero();
	m_CameraPositionSmoothing.Zero();

	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacter ) ) );
	ICharacter* pPlayer = (ICharacter*)pObject;
	const TMatrix4& PlayerMatrix = pPlayer->Mtx_GetWorld();

	GetOffsets(m_InitialOffset, m_InitialFocus);

	TVector CameraFocus = PlayerMatrix * m_InitialFocus;
	TVector CameraPosition = PlayerMatrix * m_InitialOffset;

	if (TGO::TestCollision_LineTrace(m_CollisionInfo, CameraFocus, CameraPosition, 4.0f, 0x6001c, 0, 0))
	{
		m_CollisionInfo.t = MClamp(m_CollisionInfo.t, 0.01f, 1.0f);
		CameraPosition = CameraFocus + (CameraPosition - CameraFocus) * m_CollisionInfo.t;
	}
	else
	{
		m_CollisionInfo.Reset();
	}

	m_CameraFocus = CameraFocus;
	m_CameraPosition = CameraPosition;
}
















// Returns the camera and focus offsets for the player's target, or else for the player's grapple partner or the
// first possible target. Uses the first entry for that enemy whose animation categories fit what the enemy is
// doing. Without one, returns a default offset.
void TCamComCombatFixed::GetOffsets(TVector& Position, TVector& Focus) // FUNCTION: SHH 0x10d070c0
{	Position.Set(75.0f, 55.0f, -60.0f);
	Focus.Set(0.0f, 25.0f, 50.0f);

	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacterSilentHill ) ) );
	ICharacterSilentHill* pPlayer = (ICharacterSilentHill*)pObject;

	if (pPlayer->pScriptData && pPlayer->pScriptData->m_pTargetFinder)
	{
		ICharacter* pTargetTemp = pPlayer->pScriptData->m_pTargetFinder->GetCharacterTarget();
		if (!pTargetTemp && pPlayer->pScriptData->m_grappleManager && pPlayer->pScriptData->m_grappleManager->IsGrappling())
		{
			pTargetTemp = pPlayer->pScriptData->m_grappleManager->GetPartner(0);
		}
		if (!pTargetTemp)
		{
			pTargetTemp = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->pScriptData->m_pTargetFinder->GetProspectId(0, 0), false));
		}


		if (pTargetTemp)
		{



			ASSERT( pTargetTemp->IsTypeOf( GETID( ICharacterSilentHill ) ) );
			ICharacterSilentHill* pTarget = (ICharacterSilentHill*)pTargetTemp;
			if (pTarget)
			{
				for (int i = 0, Count = m_dTargetOffsets.Length(); i < Count; ++i)
				{
					TCombatTarget& Offset = m_dTargetOffsets[i];
					if (Offset.m_Name == TIDString(pTarget->pBaseInformation->m_ScriptName))
					{
						for (int j = 0, CountJ = Offset.m_dTargetOffsets.Length(); j < CountJ; ++j)
						{
							TCombatTargetOffset& TargetOffset = Offset.m_dTargetOffsets[j];
							if (!TargetOffset.m_pCategory)
								continue;

							if (TargetOffset.m_pCategory->m_Category.IsZero() || pTarget->pState->IsCurCategory(TargetOffset.m_pCategory->m_Category))
							{
								Position = TargetOffset.m_PositionOffset;
								Focus = TargetOffset.m_FocusOffset;
								return;
							}
						}
						break;
					}
				}
			}
		}
	}
}





// Adds the target's name and the collision result to the debug text, and draws spheres at the camera's focus
// and position.
void TCamComCombatFixed::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d07550
{



	dStrings.Add(TColorString(g_colorCyan, "    << COMBAT FIXED >>"));

	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacterSilentHill ) ) );
	ICharacterSilentHill* pPlayer = (ICharacterSilentHill*)pObject;

	if (pPlayer->pScriptData && pPlayer->pScriptData->m_pTargetFinder)
	{
		ICharacter* pTargetTemp = pPlayer->pScriptData->m_pTargetFinder->GetCharacterTarget();
		if (!pTargetTemp && pPlayer->pScriptData->m_grappleManager && pPlayer->pScriptData->m_grappleManager->IsGrappling())
		{
			pTargetTemp = pPlayer->pScriptData->m_grappleManager->GetPartner(0);
		}
		if (!pTargetTemp)
		{
			pTargetTemp = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->pScriptData->m_pTargetFinder->GetProspectId(0, 0), false));
		}

		if (pTargetTemp)
		{




			ASSERT( pTargetTemp->IsTypeOf( GETID( ICharacterSilentHill ) ) );
			ICharacterSilentHill* pTarget = (ICharacterSilentHill*)pTargetTemp;
			if (pTarget)
			{
				dStrings.Add(TColorString(g_colorWhite, TString("      Target %s", pTarget->pBaseInformation->m_ScriptName)));
			}
		}
		else
		{
			dStrings.Add(TColorString(g_colorWhite, "      No Target"));
		}
	}

	if (m_CollisionInfo.detected)
	{
		dStrings.Add(TColorString(g_colorRed, TString("      Collision:  YES")));
		dStrings.Add(TColorString(g_colorRed, TString("      Collision Normal: <%.3f %.3f %.3f>", m_CollisionInfo.normal.x, m_CollisionInfo.normal.y, m_CollisionInfo.normal.z)));
		dStrings.Add(TColorString(g_colorRed, TString("      Collision Point: <%.3f %.3f %.3f>", m_CollisionInfo.contactPoint.x, m_CollisionInfo.contactPoint.y, m_CollisionInfo.contactPoint.z)));
	}
	else
	{
		dStrings.Add(TColorString(g_colorWhite, TString("      Collision:  NO")));
	}

	TRnd3DPrim::Sphere(m_CameraFocus, 4.0f, TRGBA(1.0f, 0.9f, 0.9f, 0.9f), 12, 12, false, false, -1);
	TRnd3DPrim::Sphere(m_CameraPosition, 4.0f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 12, 12, false, false, -1);
}






// Does nothing: this component reacts to no messages.
void TCamComCombatFixed::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10d07ec0
{
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;

	// The original normalizes the message ID before an empty dispatch.
	switch (MessageId)
	{
	}
}














// Starts without a name or categories. An empty group fits everything an enemy does.
TCamComCombatFixed::TCombatTargetSequenceCategory::TCombatTargetSequenceCategory() // FUNCTION: SHH 0x10d07ef0
{
}



// Reads the group's name and its comma-separated list of animation categories, and converts the list to flags.
// Unknown category names are ignored.
void TCamComCombatFixed::TCombatTargetSequenceCategory::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d07f60
{
	f.XML_Attr("Name", m_Name);
	f.XML_Attr("Categories", Categories);

	if (f.XML_IsReading() && StrLen(*Categories))
	{
		char buffer[256];
		StrCpy(buffer, *Categories);
		TOpCharArray::RemoveCharacter(buffer, ' ');
		const char* pScan = buffer;
		int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
		for (int i = 0; i < nString; ++i)
		{
			char myString[256];
			TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
			unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
			if (value)
			{
				m_Category.Set(value);
			}
		}
	}
}
















// Starts with both offsets at zero and without a category group.
TCamComCombatFixed::TCombatTargetOffset::TCombatTargetOffset() : m_PositionOffset(0.0f, 0.0f, 0.0f), m_FocusOffset(0.0f, 0.0f, 0.0f), m_pCategory(0) // FUNCTION: SHH 0x10d080f0
{
}




// Reads the name of the category group, and the camera and focus offsets that belong to it.
void TCamComCombatFixed::TCombatTargetOffset::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d08190
{
	f.XML_Attr("Name", m_Name);
	f.XML_Element("PositionOffset", m_PositionOffset, 0, "id");
	f.XML_Element("FocusOffset", m_FocusOffset, 0, "id");
}












// Starts without a name or offsets.
TCamComCombatFixed::TCombatTarget::TCombatTarget() // FUNCTION: SHH 0x10d08200
{
}




// Reads the enemy's script name and its list of camera offsets.
void TCamComCombatFixed::TCombatTarget::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d08250
{
	f.XML_Attr("Name", m_Name);
	f.XML_ElementList("CombatTargetOffset", m_dTargetOffsets, INT_MAX);
}


// FUNCTION: SHH 0x10d08cd0 ??_GTCamComCombatFixed@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d099c0 ??_G?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d09b00 ??_G?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d09b40 ??_G?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d0ae60 ??1TCombatTargetSequenceCategory@TCamComCombatFixed@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d0aec0 ??1TCombatTarget@TCamComCombatFixed@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d0af20 ??1TCombatTargetOffset@TCamComCombatFixed@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d0b340 ??0TCombatTargetOffset@TCamComCombatFixed@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d0b410 ??0TCombatTargetSequenceCategory@TCamComCombatFixed@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d0c5c0 ??4TCombatTargetSequenceCategory@TCamComCombatFixed@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d08ea0 ??0?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAE@XZ

// FUNCTION: SHH 0x10d08f20 ??1?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAE@XZ

// FUNCTION: SHH 0x10d09020 ?OnHeapSwitch@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAEXXZ

// FUNCTION: SHH 0x10d09060 ?OnHeapReset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAEXXZ

// FUNCTION: SHH 0x10d09cd0 ?At@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEAAUTCombatTargetSequenceCategory@TCamComCombatFixed@@H@Z

// FUNCTION: SHH 0x10d0b080 ?SetLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXHABUTCombatTargetSequenceCategory@TCamComCombatFixed@@@Z

// FUNCTION: SHH 0x10d0bb30 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEHABUTCombatTargetSequenceCategory@TCamComCombatFixed@@@Z

// FUNCTION: SHH 0x10d0bd10 ?Erase@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@0@Z

// FUNCTION: SHH 0x10d0be00 ?SetAllocLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXH@Z

// FUNCTION: SHH 0x10d0bfb0 ?Expand@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@AAEXH@Z

// FUNCTION: SHH 0x10d0c950 ?Allocate@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@CAPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@H@Z

// FUNCTION: SHH 0x10d0c9a0 ?MoveToNewBuffer@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@AAEXXZ

// FUNCTION: SHH 0x10d08d10 ??0?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAE@XZ

// FUNCTION: SHH 0x10d08d90 ?OnHeapSwitch@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAEXXZ

// FUNCTION: SHH 0x10d08dd0 ?OnHeapReset@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAEXXZ

// FUNCTION: SHH 0x10d09a00 ??1?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAE@XZ

// FUNCTION: SHH 0x10d09b80 ?At@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEAAUTCombatTargetOffset@TCamComCombatFixed@@H@Z

// FUNCTION: SHH 0x10d0af40 ?SetLength@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXHABUTCombatTargetOffset@TCamComCombatFixed@@@Z

// FUNCTION: SHH 0x10d0b4e0 ??0?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10d0b5b0 ?Add@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEHABUTCombatTargetOffset@TCamComCombatFixed@@@Z

// FUNCTION: SHH 0x10d0b7d0 ?Erase@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXPAUTCombatTargetOffset@TCamComCombatFixed@@0@Z

// FUNCTION: SHH 0x10d0b920 ?SetAllocLength@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail.

// FUNCTION: SHH 0x10d0ba90 ?Expand@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@AAEXH@Z

// FUNCTION: SHH 0x10d0c650 ??4?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d0c730 ?Add@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d0c7c0 ?Allocate@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@CAPAUTCombatTargetOffset@TCamComCombatFixed@@H@Z

// FUNCTION: SHH 0x10d0c810 ?MoveToNewBuffer@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@AAEXXZ

// FUNCTION: SHH 0x10d0cca0 ?Reset@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXXZ

// FUNCTION: SHH 0x10d09130 ??0?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAE@XZ

// FUNCTION: SHH 0x10d091b0 ??1?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAE@XZ

// FUNCTION: SHH 0x10d092b0 ?OnHeapSwitch@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAEXXZ

// FUNCTION: SHH 0x10d092f0 ?OnHeapReset@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAEXXZ

// FUNCTION: SHH 0x10d09e70 ?At@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEAAUTCombatTarget@TCamComCombatFixed@@H@Z

// FUNCTION: SHH 0x10d0b1c0 ?SetLength@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXHABUTCombatTarget@TCamComCombatFixed@@@Z

// FUNCTION: SHH 0x10d0c050 ?Add@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEHABUTCombatTarget@TCamComCombatFixed@@@Z

// FUNCTION: SHH 0x10d0c2b0 ?Erase@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXPAUTCombatTarget@TCamComCombatFixed@@0@Z

// FUNCTION: SHH 0x10d0c3b0 ?SetAllocLength@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXH@Z

// FUNCTION: SHH 0x10d0c520 ?Expand@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@AAEXH@Z

// FUNCTION: SHH 0x10d0cae0 ?Allocate@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@CAPAUTCombatTarget@TCamComCombatFixed@@H@Z

// FUNCTION: SHH 0x10d0cb30 ?MoveToNewBuffer@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@AAEXXZ


// FUNCTION: SHH 0x10d093c0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z
// FUNCTION: SHH 0x10d095c0 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z
// FUNCTION: SHH 0x10d097c0 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers.
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x10d09c70 ??$Destroy@PAUTCombatTargetOffset@TCamComCombatFixed@@@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d09dc0 ??$Destroy@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d09f60 ??$Destroy@PAUTCombatTarget@TCamComCombatFixed@@@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0a010 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0a1b0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0a2e0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0a4b0 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0a670 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0a7a0 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0a970 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers.

// FUNCTION: SHH 0x10d0ab40 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers.

// FUNCTION: SHH 0x10d0ac90 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers.

// FUNCTION: SHH 0x10d0c890 ??$UninitializedCopy@PAUTCombatTargetOffset@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0ca20 ??$UninitializedCopy@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0cbb0 ??$UninitializedCopy@PAUTCombatTarget@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0cd60 ??$Add@PBUTCombatTargetOffset@TCamComCombatFixed@@@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXPBUTCombatTargetOffset@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0cda0 ??$MoveOpt@PAUTCombatTargetOffset@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0ce60 ??$MoveOpt@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0cf50 ??$MoveOpt@PAUTCombatTarget@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d0d070 ??$placement_new@UTCombatTargetSequenceCategory@TCamComCombatFixed@@U12@@@YAPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAXABU01@@Z // Awaiting the owning inline or template body.

// FUNCTION: SHH 0x10d082a0 static ValidateName
