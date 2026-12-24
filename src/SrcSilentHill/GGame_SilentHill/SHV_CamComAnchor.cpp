#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "SHV_CamComAnchor.h"
#include "StdDynArray.hpp"

// include: c:\slayer\PC
#include "GO.h"
#include "IObject.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "SHV_CharClassNames.h"
TCamComAnchor::TCamComAnchor() : m_Offset(0.0f, 0.0f, 0.0f), m_bRotateWithCharacter(true) // FUNCTION: SHH 0x10cfb180
{
}
// Has nothing to release beyond the base component.
TCamComAnchor::~TCamComAnchor() // FUNCTION: SHH 0x10cfb1e0
{
}
// Reads the offset from the player and whether it turns with the player.
void TCamComAnchor::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cfb200
{
	f.XML_Element("Offset", m_Offset, 0, "id");
	f.XML_Attr("RotateWithCharacter", m_bRotateWithCharacter);
	TCameraControlComponentBase::XML_Serialize(f);
}

// Places the camera at a fixed offset from the player. The offset turns with the player if so configured.
void TCamComAnchor::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10cfb240
{
	IObject* pPlayer = TGO::GetPlayer(); // Local name reconstructed from its use.
	TMatrix4 world = pPlayer->Mtx_GetWorld();

	if (m_bRotateWithCharacter)
	{
		TVector offsetTransformed;
		Matrix4Transform(&offsetTransformed, &world, &m_Offset);
		modified.m_pos = offsetTransformed;
	}
	else
	{
		world.rl += m_Offset;
		modified.m_pos = world.rl;
	}
}
// Adds the rotation setting, the player's position, the offset and the camera's position to the debug text.
void TCamComAnchor::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10cfb2f0
{
	dStrings.Add(TColorString(g_colorCyan, "    << ANCHOR >>"));

	TString tStr("      Rotate with character: %s", m_bRotateWithCharacter ? "TRUE" : "FALSE");
	dStrings.Add(TColorString(tStr));

	{
		IObject* player = TGO::GetPlayer();
		TMatrix4 world = player->Mtx_GetWorld();
		TString TempString("      Player = <%.3f, %.3f, %.3f>", world.rl.x, world.rl.y, world.rl.z);
		dStrings.Add(TColorString(TempString));
	}

	{
		TString TempString("      Offset = <%.3f, %.3f, %.3f>", m_Offset.x, m_Offset.y, m_Offset.z);
		dStrings.Add(TColorString(TempString));
	}

	{
		TMatrix4 mat = TGO::GetCamera()->Mtx_GetWorld();
		TString TempString("      World RL = <%.3f, %.3f, %.3f>", mat.rl.x, mat.rl.y, mat.rl.z);
		dStrings.Add(TColorString(TempString));
	}
}

#include "TXMLPropertyFormatter.hpp"
































// FUNCTION: SHH 0x10cfbaf0 ??_ETCamComAnchor@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10cfb6e0 static ValidateName
