#include <TXMLPropertyFormatter.h>
#include "SHV_CamComAnchor.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
// include: c:\slayer\PC\Slayer\standard
#include <limits.h>
#include <TXMLPropertyFormatter.hpp>
#include "GO.h"
#include "IObject.h"

TCamComAnchor::TCamComAnchor() : m_Offset(0.0f, 0.0f, 0.0f), m_bRotateWithCharacter(true) // FUNCTION: SHH 0x10cfb180
{
}

TCamComAnchor::~TCamComAnchor() // FUNCTION: SHH 0x10cfb1e0
{
}

void TCamComAnchor::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10cfb200 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Element("Offset", m_Offset, 0, "id");
	f.XML_Attr("RotateWithCharacter", m_bRotateWithCharacter);
}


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

// STUB: SHH 0x10cfb2f0 ?GetDebugStrings@TCamComAnchor@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.
































// FUNCTION: SHH 0x10cfbaf0 ??_ETCamComAnchor@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10cfb6e0 static ValidateName
