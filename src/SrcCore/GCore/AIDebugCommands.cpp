#include "AIDebugCommands.h"
#include "StdMem_Helper.h"
#include "StdDynArray.hpp"
#include "StdMemory.h"
#include "GObjects/GO.h"
#include "GObjects/ICameraControl.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "IAIHint.h"
#include "ICharacter.h"
#include "AI.h"
#include "AIPathKnowledgeMgr.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "VariableOperationNames.h"
TAIDebugCommandMgr* TAIDebugCommandMgr::s_pInstance = 0;


















// Starts with all slots for debug shapes empty.
TAIDebugCommandMgr::TAIDebugCommandMgr() // FUNCTION: SHH 0x10670610
{
	for (unsigned int i = 0; i < sizeof(m_pPrims) / sizeof(m_pPrims[0]); ++i)
		m_pPrims[i] = 0;


}
// Adds a labelled sphere that can follow an object. Returns its ID, or -1 if all 32 slots are in use.
int TAIDebugCommandMgr::AddPrim_Sphere(const TVector& vPos, float fRadius, TRGBA& color, const TString& label, int hAttachedTo) // FUNCTION: SHH 0x10670650
{
	int id = GetNextAvailableID();
	int index = id - 1;
	if (index >= 0)
	{
		TAIDebugPrim_Sphere* pPrim = new TAIDebugPrim_Sphere;
		pPrim->m_color = color;
		pPrim->m_id = id;
		pPrim->m_label = label;
		pPrim->m_fRadius = fRadius;
		pPrim->m_pos = vPos;
		pPrim->m_hAttachedTo = hAttachedTo;
		m_pPrims[index] = pPrim;
	}
	return id;


}
// Adds a labelled line whose start can follow an object. Returns its ID, or -1 if all 32 slots are in use.
int TAIDebugCommandMgr::AddPrim_Line(const TVector& vStart, const TVector& vEnd, TRGBA& color, const TString& label, int hAttachedToStart) // FUNCTION: SHH 0x10670790
{
	int id = GetNextAvailableID();
	int iEmptyIndex = id - 1;
	if (iEmptyIndex >= 0)
	{
		TAIDebugPrim_Line* pLine = new TAIDebugPrim_Line;
		pLine->m_color = color;
		pLine->m_id = id;
		pLine->m_label = label;
		pLine->m_pos = vStart;
		pLine->m_end = vEnd;
		pLine->m_hAttachedTo = hAttachedToStart;
		m_pPrims[iEmptyIndex] = pLine;
	}
	return id;


}
// Deletes the debug shape with this ID. ID 0 is not refused and reads in front of the array.
void TAIDebugCommandMgr::RemovePrimitive(int id) // FUNCTION: SHH 0x106708b0
{
	// R36: The original accepts ID zero even though primitive IDs start at one.
	if (id >= 0 && id <= (int)(sizeof(m_pPrims) / sizeof(m_pPrims[0])))
	{
		int index = id - 1;
		if (m_pPrims[index])
		{
			delete m_pPrims[index];
			m_pPrims[index] = 0;
		}
	}
}
void TAIDebugCommandMgr::ClearPrimitives() // FUNCTION: SHH 0x10670940
{
	for (unsigned int i = 0; i < sizeof(m_pPrims) / sizeof(m_pPrims[0]); ++i)
	{
		if (m_pPrims[i])
		{
			delete m_pPrims[i];
			m_pPrims[i] = 0;
		}
	}
}
// Returns the lowest free shape ID, counted from 1, or -1 if all slots are in use.
int TAIDebugCommandMgr::GetNextAvailableID() // FUNCTION: SHH 0x106709d0
{
	for (unsigned int i = 0; i < sizeof(m_pPrims) / sizeof(m_pPrims[0]); ++i)
	{
		if (!m_pPrims[i])
			return i + 1;
	}
	return -1;

}
// Draws all debug shapes.
void TAIDebugCommandMgr::RenderPrimitives() // FUNCTION: SHH 0x10670a10
{
	for (unsigned int i = 0; i < sizeof(m_pPrims) / sizeof(m_pPrims[0]); ++i)
	{
		if (m_pPrims[i])
			m_pPrims[i]->RenderIMM();
	}


}
// Draws the sphere with its ID and label. If it is attached to an object, it moves there first.
void TAIDebugCommandMgr::TAIDebugPrim_Sphere::RenderIMM() // FUNCTION: SHH 0x10670a60
{
	if (m_hAttachedTo)
	{
		IObject* pObject = TGO::GetObject(m_hAttachedTo, false);
		if (pObject) m_pos = pObject->Mtx_GetPosition();
	}
	TRnd3DPrim::Sphere(m_pos, m_fRadius, m_color, 6, 6, false, false, -1);
	static TString rndText;
	rndText.Set("%d: %s", m_id, *m_label);
	RenderText(m_pos, *rndText);
}
// Draws the line with its ID and label at both ends. An attached line first moves its start to the object.
void TAIDebugCommandMgr::TAIDebugPrim_Line::RenderIMM() // FUNCTION: SHH 0x10670b80
{
	if (m_hAttachedTo)
	{
		IObject* pObject = TGO::GetObject(m_hAttachedTo, false);
		if (pObject) m_pos = pObject->Mtx_GetPosition();
	}
	TRnd3DPrim::Line(m_pos, m_end, 1.0f, m_color, false, -1);
	static TString rndText;
	rndText.Set("%d: %s", m_id, *m_label);
	RenderText(m_pos, *rndText);
	RenderText(m_end, *rndText);
}
// Draws white text at a position in the world.
void TAIDebugCommandMgr::TAIDebugPrim::RenderText(const TVector& vPos, const char* szText) // FUNCTION: SHH 0x10670cb0
{
	ICameraControlManager* pCamMgr = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	const char* pBuffer[1] = { szText };

	TRndFont::DebugText3D(pCamMgr->GetRenderCamera(), 1, pBuffer, vPos, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
}













// GLOBAL: SHH 0x118e662c
TConsoleCommandAIDebug::TAIDebugCommandHandlerDef s_aCmdHandlers[4] =
{
	{ "addprim", TConsoleCommandAIDebug::ExecuteCommand_AddPrim },
	{ "clearprim", TConsoleCommandAIDebug::ExecuteCommand_ClearPrim },
	{ "warpcam", TConsoleCommandAIDebug::ExecuteCommand_WarpCam },
	{ "triggerhint", TConsoleCommandAIDebug::ExecuteCommand_TriggerHint },
};



// Sets the usage text of the console command "aidebugcmd".
TConsoleCommandAIDebug::TConsoleCommandAIDebug() // FUNCTION: SHH 0x10670d30
{
	m_strUsage.Set("For Help, type 'aidebugcmd help'");
}
// Prints an error message and the full usage of "aidebugcmd" to the console.
void TConsoleCommandAIDebug::PrintUsage(const char* szMsg) // FUNCTION: SHH 0x10670da0
{
	static TArray<TString> dHelpMsgs;
	dHelpMsgs.Clear();

	dHelpMsgs.Add(TString("ERROR: %s", szMsg));
	dHelpMsgs.Add(TString(" "));
	dHelpMsgs.Add(TString("|USAGE: aidebugcmd command"));
	dHelpMsgs.Add(TString("|   Valid commands:"));
	dHelpMsgs.Add(TString("|     warpcam position"));
	dHelpMsgs.Add(TString("|     triggerhint hint_id character_id"));
	dHelpMsgs.Add(TString("|     clearprim id|all"));
	dHelpMsgs.Add(TString("|     addprim primtype <options>"));
	dHelpMsgs.Add(TString("|        addprim sphere position [radius] [color] [label]"));
	dHelpMsgs.Add(TString("|        addprim line start_position end_position [color] [label]"));
	dHelpMsgs.Add(TString(" "));
	dHelpMsgs.Add(TString("Positions must be in format x,y,z with no spaces, or use 'cam', 'player', or 'id,#'."));
	dHelpMsgs.Add(TString("Colors must be in format r,g,b with no spaces."));
	dHelpMsgs.Add(TString("Use 'def' to inherit default value for optional arguments."));

	for (unsigned int i = 0; i < dHelpMsgs.Length(); i++)
	{
		g_lpConsole->printf(*dHelpMsgs[i]);
	}
}
// Returns true if the argument is "def", which asks for the default value.
bool TConsoleCommandAIDebug::UseDefaultArgValue(const TString& arg) // FUNCTION: SHH 0x10671230
{
	if (StrICmp(*arg, "def") == 0)
		return true;
	return false;


}









// Runs the subcommand named by the first argument: addprim, clearprim, warpcam or triggerhint. Prints the usage
// and returns false if it is unknown or fails.
bool TConsoleCommandAIDebug::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10671260
{
	if (dArgs.Length() == 1)
	{
		PrintUsage("Invalid arguments");
		return false;
	}
	const TString& strCmd = dArgs[1];
	for (unsigned int i = 0; i < sizeof(s_aCmdHandlers) / sizeof(s_aCmdHandlers[0]); i++)
	{
		if (StrICmp(*strCmd, s_aCmdHandlers[i].szCmd) == 0)
		{
			if (s_aCmdHandlers[i].pfnHandler(dArgs))
			{
				return true;
			}
		}
	}

	PrintUsage(TString("Failed to process command \"%s\"", *strCmd).GetBufPtr());
	return false;
}





// Console "addprim": adds a debug sphere or line at a position, with an optional radius (sphere only), color
// and label. The default color is blue. If the end of a line is given as "id,#", the start of the line is
// attached to that object.
bool TConsoleCommandAIDebug::ExecuteCommand_AddPrim(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10671370
{
	if (dArgs.Length() < 4)
	{
		PrintUsage("Not enough arguments for 'addprim'");
		return false;
	}




	const TString& strPrimType = dArgs[2];
	const TString& strPosition = dArgs[3];


	static TArray<TString> dTokens;
	dTokens.Clear();


	TVector vWorldPos;
	int hAttachTo = 0;
	if (!ParsePosition(strPosition, vWorldPos, hAttachTo))
	{
		PrintUsage("Invalid position. Should be x,y,z w/o spaces.");
		return false;
	}
	if (StrICmp(*strPrimType, "sphere") == 0)
	{


		float fRadius = 6.0f;
		if (dArgs.Length() > 4 && !UseDefaultArgValue(dArgs[4]))
			fRadius = AToF(*dArgs[4]);



		TRGBA rgba(1.0f, 0.0f, 0.0f, 1.0f);

		if (dArgs.Length() > 5 && !UseDefaultArgValue(dArgs[5]))
		{
			dTokens.Clear();
			dArgs[5].GetDelimited(dTokens, ',', false);

			if (dTokens.Length() < 3)
			{
				PrintUsage("Invalid color format, should be R,G,B w/o spaces.");
				return false;
			}
			rgba.r = AToF(*dTokens[0]);
			rgba.g = AToF(*dTokens[1]);
			rgba.b = AToF(*dTokens[2]);
		}


		TString strLabel;
		if (dArgs.Length() > 6 && !UseDefaultArgValue(dArgs[6]))
			strLabel = dArgs[6];



		return TAIDebugCommandMgr::GetInstance()->AddPrim_Sphere(vWorldPos, fRadius, rgba, strLabel, hAttachTo) > 0;
	}
	else if (StrICmp(*strPrimType, "line") == 0)
	{


		if (dArgs.Length() <= 4)
		{
			PrintUsage("Lines require end position.");
			return false;
		}

		TVector vEndPos;
		if (!ParsePosition(dArgs[4], vEndPos, hAttachTo))
		{
			PrintUsage("Invalid end position. Should be x,y,z w/o spaces.");
			return false;
		}



		TRGBA rgba(1.0f, 0.0f, 0.0f, 1.0f);

		if (dArgs.Length() > 5 && !UseDefaultArgValue(dArgs[5]))
		{
			dTokens.Clear();
			dArgs[5].GetDelimited(dTokens, ',', false);

			if (dTokens.Length() < 3)
			{
				PrintUsage("Invalid color format.  Should be R,G,B w/o spaces.");
				return false;
			}
			rgba.r = AToF(*dTokens[0]);
			rgba.g = AToF(*dTokens[1]);
			rgba.b = AToF(*dTokens[2]);
		}


		TString strLabel;
		if (dArgs.Length() > 6 && !UseDefaultArgValue(dArgs[6]))
			strLabel = dArgs[6];



		return TAIDebugCommandMgr::GetInstance()->AddPrim_Line(vWorldPos, vEndPos, rgba, strLabel, hAttachTo) > 0;
	}


	PrintUsage(*TString("Invalid primitive type \"%s\".", *strPrimType));
	return false;
}







// Console "clearprim": deletes the debug shape with the given ID, or all of them for "all". Returns true even
// if there is no such shape.
bool TConsoleCommandAIDebug::ExecuteCommand_ClearPrim(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10671ab0
{
	if (dArgs.Length() < 3)
		return false;

	if (StrICmp(*dArgs[2], "all") == 0)
	{
		TAIDebugCommandMgr::GetInstance()->ClearPrimitives();
		return true;
	}
	else
	{
		int nPrim = AToI(*dArgs[2]);
		TAIDebugCommandMgr::GetInstance()->RemovePrimitive(nPrim);
	}

	return true;
}







// Console "warpcam": switches to the SlayEd debug camera and moves it to a position. The camera keeps its
// direction.
bool TConsoleCommandAIDebug::ExecuteCommand_WarpCam(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10671b40
{
	if (dArgs.Length() < 3)
		return false;

	TVector vCamPos;
	int hDummy = 0;
	if (!ParsePosition(dArgs[2], vCamPos, hDummy))
	{
		PrintUsage("Invalid position.  Should be in format x,y,z w/o spaces.");
		return false;
	}

	ICameraControlManager* pCamMgr = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	pCamMgr->Debug_SetCameraMode(1);

	TMatrix4 mWorld = pCamMgr->Mtx_GetWorld();
	mWorld.rl = vCamPos;
	pCamMgr->Mtx_SetWorld(mWorld, true);


	return true;
}







// Console "triggerhint": orders a character to use an AI hint, both given by object ID. The AI forgets its
// cached path knowledge first. Returns true even if one of the objects is not found.
bool TConsoleCommandAIDebug::ExecuteCommand_TriggerHint(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10671c20
{
	if (dArgs.Length() < 4)
	{
		PrintUsage("Not enough arguments for 'triggerhint'");
		return false;
	}


	const TString& strHintArg = dArgs[2];
	const TString& strCharArg = dArgs[3];


	int hHint = AToI(*strHintArg);
	int hChar = AToI(*strCharArg);

	IAIHint* pHint = rtti_cast<IAIHint>(TGO::GetObject(hHint, false));
	ICharacter* pTargetChar = rtti_cast<ICharacter>(TGO::GetObject(hChar, false));

	if (pHint && pTargetChar)
	{
		pTargetChar->GetAI()->GetPathKnowledgeMgr()->ClearPathKnowledge();
		pHint->TriggerCharacter(pTargetChar);
	}

	return true;

}
// Reads a position given as x,y,z, "cam", "player" or "id,#". Only the last sets hAttachTo. False if invalid.
bool TConsoleCommandAIDebug::ParsePosition(const TString& arg, TVector& vPos, int& hAttachTo) // FUNCTION: SHH 0x10671d10
{

	static TArray<TString> dTokens;
	dTokens.Clear();
	arg.GetDelimited(dTokens, ',', false);


	if (dTokens.Length() == 1 && StrStr(*dTokens[0], "cam"))
	{
		vPos = TGO::GetCamera()->Mtx_GetPosition();
	}
	else if (dTokens.Length() == 1 && StrStr(*dTokens[0], "player"))
	{
		vPos = TGO::GetPlayer()->Mtx_GetPosition();
	}
	else if (dTokens.Length() == 2 && StrStr(*dTokens[0], "id"))
	{
		int hObject = AToI(*dTokens[1]);
		IObject* pObject = TGO::GetObject(hObject, false);

		if (pObject)
		{
			hAttachTo = hObject;
			vPos = pObject->Mtx_GetPosition();
		}
		else
		{
			PrintUsage(*TString("Unable to find object %d", hObject));
			return false;
		}
	}
	else if (dTokens.Length() < 3)
	{
		PrintUsage("Invalid position. Should be x,y,z w/o spaces.");
		return false;
	}
	else
	{
		vPos = TVector(AToF(*dTokens[0]), AToF(*dTokens[1]), AToF(*dTokens[2]));
	}

	return true;
}
