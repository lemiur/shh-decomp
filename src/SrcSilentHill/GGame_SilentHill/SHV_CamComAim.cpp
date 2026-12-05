#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComAim.h"
#include "StdDynArray.hpp"
#include "../../Slayer/standard/TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include <limits.h>
// include: c:\slayer\PC



















































float GetPercentageOfRange(const TCamComAim::TSHVCamComAimPath& path, int index) // FUNCTION: SHH 0x10ceeb00
{
	return (path.m_dPath[index + 1].m_locationInRange - path.m_dPath[index].m_locationInRange) / (path.m_rangeMax - path.m_rangeMin);
}

float GetInterpT(const TCamComAim::TSHVCamComAimPath& path, int index) // FUNCTION: SHH 0x10ceeb60
{
	return path.m_dPath[index + 1].m_locationInRange - path.m_dPath[index].m_locationInRange;
}

// STUB: SHH 0x10ceebb0 ?SetUpInterp@@YAXAAUTCameraInterpPRF@@ABUTSHVCamComAimPath@TCamComAim@@U?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers.



















TINTERPTYPE GetInterpTypeFromString(const TString& interType) // FUNCTION: SHH 0x10ceef20
{
	for (int i = 0; g_pInterpModes[i]; ++i)
	{
		if (StrICmp(interType.GetBufPtr(), g_pInterpModes[i]) == 0)
		{
			return (TINTERPTYPE)i;
		}
	}

	return ITP_NONE;
}


int CompareSHVCamComAimPathEntry(const TCamComAim::TSHVCamComAimPathPoint* path1, const TCamComAim::TSHVCamComAimPathPoint* path2) // FUNCTION: SHH 0x10ceef80
{
	if (path1->m_locationInRange < path2->m_locationInRange)
	{
		return -1;
	}
	else if (path1->m_locationInRange == path2->m_locationInRange)
	{

		ASSERTMSG(FALSE, TString("Invalid TSHVCamComAimPathPoint the location field of two path points cannot be equal"));
		return 0;
	}
	else
	{

		return 1;
	}
}










































TCamComAim::TCamComAim() : m_path(0), m_defaultPath(-1), m_pathPointIndex(0), m_bRotatePlayerToFaceCamera(false), m_playerRotationTime(0.0f), m_timer(0.0f), m_scaledRotationTime(10.0f) // FUNCTION: SHH 0x10cef0a0
{
}





TCamComAim::~TCamComAim() // FUNCTION: SHH 0x10cef180
{
}





void TCamComAim::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10cef200 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_ElementList("Path", m_dPaths, INT_MAX);
	f.XML_ElementList("Waypoint", m_dWaypoints, INT_MAX);
	f.XML_Attr("PlayerRotationTime", m_playerRotationTime);
}






















// STUB: SHH 0x10cef270 ?ModifyCameraData@TCamComAim@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.




































































































































































































































































































































void TCamComAim::Trigger() // FUNCTION: SHH 0x10cefba0
{
	ResetVariables();
}










void TCamComAim::UnTrigger() // FUNCTION: SHH 0x10cefbc0
{
}










void TCamComAim::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10cefbd0
{
	ResetVariables();
}











// STUB: SHH 0x10cefbf0 ?ResetVariables@TCamComAim@@IAEXXZ // Retail body needs reconstruction.





































































































































// STUB: SHH 0x10cf07d0 ?GetDebugStrings@TCamComAim@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.













































































void TCamComAim::BlendFinal(bool BlendingIn) // FUNCTION: SHH 0x10cf1730
{
}










// STUB: SHH 0x10cf1740 ?ReceiveMessage@TCamComAim@@UAEXHPAUTScriptMessage@@@Z // Retail body needs reconstruction.


















































































































































































void TCamComAim::SwitchCameraSettings(const TIDString& SettingsName) // FUNCTION: SHH 0x10cf1e00
{
}




















// STUB: SHH 0x10cf1e10 ?Init@TCamComAim@@UAEXPAUICameraControl@@@Z // Retail body needs reconstruction.






















void TCamComAim::TSHVCamComAimWaypoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cf1fc0
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("Pitch", m_pitch);
	f.XML_Element("Offset", m_offset, 0, "id");
	f.XML_Attr("Yaw", m_yaw);
}


TCamComAim::TSHVCamComAimWaypoint::TSHVCamComAimWaypoint() : m_name(""), m_offset(0.0f, 0.0f, 0.0f), m_pitch(0.0f), m_yaw(0.0f) // FUNCTION: SHH 0x10cf2030
{
}


void TCamComAim::TSHVCamComAimPathPoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cf20b0
{
	f.XML_Attr("WaypointName", m_waypointName);
	f.XML_Attr("PathLocationInRange", m_locationInRange);
	f.XML_Attr("InterpolationType", m_interpName);
}


TCamComAim::TSHVCamComAimPathPoint::TSHVCamComAimPathPoint() : m_waypointName(""), m_locationInRange(0.0f), m_waypointIndex(-1), m_interpName("Linear"), m_eInterpType(ITP_NONE), m_bAlreadyChecked(false) // FUNCTION: SHH 0x10cf2100
{
}


// STUB: SHH 0x10cf2190 ?CheckPathPoint@TSHVCamComAimPathPoint@TCamComAim@@QAE_NAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@@Z // Not emitted by the reconstructed callers.






































// STUB: SHH 0x10cf2470 ?XML_Serialize@TSHVCamComAimPath@TCamComAim@@QAEXAAUTXMLPropertyFormatter@@@Z // Retail body needs reconstruction.










// STUB: SHH 0x10cf2510 ?CheckPath@TSHVCamComAimPath@TCamComAim@@QAE_NAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@@Z // Not emitted by the reconstructed callers.











































































TCamComAim::TSHVCamComAimPath::TSHVCamComAimPath() : m_weaponName(""), m_rangeMin(0.0f), m_rangeMax(0.0f), m_lengthToTarget(1.0f), m_yawSmoothingTime(0.0f), m_collisionSmoothingTime(0.0f), m_bPathValid(true) // FUNCTION: SHH 0x10cf2b20
{
}




// FUNCTION: SHH 0x10cf3f50 ??_GTCamComAim@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf4d40 ??_G?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf4e80 ??_E?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf4ec0 ??_E?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf6570 ??1TSHVCamComAimPath@TCamComAim@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf65d0 ??1TSHVCamComAimWaypoint@TCamComAim@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf65f0 ??1TSHVCamComAimPathPoint@TCamComAim@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf6a50 ??0TSHVCamComAimPathPoint@TCamComAim@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf6b00 ??0TSHVCamComAimPath@TCamComAim@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf6bd0 ??0TSHVCamComAimWaypoint@TCamComAim@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf7ca0 ??4TSHVCamComAimPathPoint@TCamComAim@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf7d20 ??4TSHVCamComAimPath@TCamComAim@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10cf43e0 ??0?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAE@ABU0@@Z
template TArray<TCamComAim::TSHVCamComAimWaypoint>::TArray(TArray<TCamComAim::TSHVCamComAimWaypoint> const&);
// FUNCTION: SHH 0x10cf44b0 ??0?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAE@XZ
template TArray<TCamComAim::TSHVCamComAimWaypoint>::TArray();
// FUNCTION: SHH 0x10cf4530 ??1?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAE@XZ
template TArray<TCamComAim::TSHVCamComAimWaypoint>::~TArray();
// FUNCTION: SHH 0x10cf4630 ?OnHeapSwitch@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAEXXZ
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10cf4670 ?OnHeapReset@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@UAEXXZ
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::OnHeapReset();
// FUNCTION: SHH 0x10cf5440 ?At@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEAAUTSHVCamComAimWaypoint@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimWaypoint& TArray<TCamComAim::TSHVCamComAimWaypoint>::At(int);
// FUNCTION: SHH 0x10cf5530 ?At@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QBEABUTSHVCamComAimWaypoint@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimWaypoint const& TArray<TCamComAim::TSHVCamComAimWaypoint>::At(int) const;
// FUNCTION: SHH 0x10cf5620 ?Add@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXABU1@@Z
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Add(TArray<TCamComAim::TSHVCamComAimWaypoint> const&);
// FUNCTION: SHH 0x10cf68d0 ?SetLength@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXHABUTSHVCamComAimWaypoint@TCamComAim@@@Z
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::SetLength(int, TCamComAim::TSHVCamComAimWaypoint const&);
// FUNCTION: SHH 0x10cf7750 ?Add@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEHABUTSHVCamComAimWaypoint@TCamComAim@@@Z
template int TArray<TCamComAim::TSHVCamComAimWaypoint>::Add(TCamComAim::TSHVCamComAimWaypoint const&);
// FUNCTION: SHH 0x10cf7960 ?Erase@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXPAUTSHVCamComAimWaypoint@TCamComAim@@0@Z
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Erase(TCamComAim::TSHVCamComAimWaypoint*, TCamComAim::TSHVCamComAimWaypoint*);
// STUB: SHH 0x10cf7a90 ?SetAllocLength@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail.
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10cf7c00 ?Expand@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@AAEXH@Z
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Expand(int);
// FUNCTION: SHH 0x10cf8250 ?Allocate@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@CAPAUTSHVCamComAimWaypoint@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimWaypoint* TArray<TCamComAim::TSHVCamComAimWaypoint>::Allocate(int);
// FUNCTION: SHH 0x10cf82a0 ?MoveToNewBuffer@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@AAEXXZ
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10cf3f90 ??0?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAE@XZ
template TArray<TCamComAim::TSHVCamComAimPathPoint>::TArray();
// FUNCTION: SHH 0x10cf4010 ?OnHeapSwitch@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10cf4050 ?OnHeapReset@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::OnHeapReset();
// FUNCTION: SHH 0x10cf4120 ?Sort@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXP6AHPBUTSHVCamComAimPathPoint@TCamComAim@@0@Z@Z
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Sort(int (*)(const TCamComAim::TSHVCamComAimPathPoint*, const TCamComAim::TSHVCamComAimPathPoint*));
// FUNCTION: SHH 0x10cf4d80 ??1?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@UAE@XZ
template TArray<TCamComAim::TSHVCamComAimPathPoint>::~TArray();
// FUNCTION: SHH 0x10cf4f00 ?At@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEAAUTSHVCamComAimPathPoint@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimPathPoint& TArray<TCamComAim::TSHVCamComAimPathPoint>::At(int);
// FUNCTION: SHH 0x10cf4ff0 ?At@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QBEABUTSHVCamComAimPathPoint@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimPathPoint const& TArray<TCamComAim::TSHVCamComAimPathPoint>::At(int) const;
// FUNCTION: SHH 0x10cf50e0 ?Sort@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXHHP6AHPBUTSHVCamComAimPathPoint@TCamComAim@@0@Z@Z
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Sort(int, int, int (*)(const TCamComAim::TSHVCamComAimPathPoint*, const TCamComAim::TSHVCamComAimPathPoint*));
// FUNCTION: SHH 0x10cf6650 ?SetLength@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXHABUTSHVCamComAimPathPoint@TCamComAim@@@Z
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::SetLength(int, TCamComAim::TSHVCamComAimPathPoint const&);
// FUNCTION: SHH 0x10cf6c60 ??0?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAE@ABU0@@Z
template TArray<TCamComAim::TSHVCamComAimPathPoint>::TArray(TArray<TCamComAim::TSHVCamComAimPathPoint> const&);
// FUNCTION: SHH 0x10cf6d30 ?Add@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEHABUTSHVCamComAimPathPoint@TCamComAim@@@Z
template int TArray<TCamComAim::TSHVCamComAimPathPoint>::Add(TCamComAim::TSHVCamComAimPathPoint const&);
// FUNCTION: SHH 0x10cf6f10 ?Erase@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXPAUTSHVCamComAimPathPoint@TCamComAim@@0@Z
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Erase(TCamComAim::TSHVCamComAimPathPoint*, TCamComAim::TSHVCamComAimPathPoint*);
// FUNCTION: SHH 0x10cf7000 ?SetAllocLength@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXH@Z
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10cf7170 ?Expand@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@AAEXH@Z
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Expand(int);
// FUNCTION: SHH 0x10cf7dc0 ??4?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComAim::TSHVCamComAimPathPoint>& TArray<TCamComAim::TSHVCamComAimPathPoint>::operator=(TArray<TCamComAim::TSHVCamComAimPathPoint> const&);
// FUNCTION: SHH 0x10cf7ea0 ?Add@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXABU1@@Z
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Add(TArray<TCamComAim::TSHVCamComAimPathPoint> const&);
// FUNCTION: SHH 0x10cf7f30 ?Allocate@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@CAPAUTSHVCamComAimPathPoint@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimPathPoint* TArray<TCamComAim::TSHVCamComAimPathPoint>::Allocate(int);
// FUNCTION: SHH 0x10cf7f80 ?MoveToNewBuffer@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@AAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10cf83e0 ?Reset@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPathPoint>::Reset();
// FUNCTION: SHH 0x10cf4150 ??0?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAE@XZ
template TArray<TCamComAim::TSHVCamComAimPath>::TArray();
// FUNCTION: SHH 0x10cf41d0 ??1?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAE@XZ
template TArray<TCamComAim::TSHVCamComAimPath>::~TArray();
// FUNCTION: SHH 0x10cf42d0 ?OnHeapSwitch@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPath>::OnHeapSwitch();
// FUNCTION: SHH 0x10cf4310 ?OnHeapReset@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@UAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPath>::OnHeapReset();
// FUNCTION: SHH 0x10cf52a0 ?At@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEAAUTSHVCamComAimPath@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimPath& TArray<TCamComAim::TSHVCamComAimPath>::At(int);
// FUNCTION: SHH 0x10cf6790 ?SetLength@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXHABUTSHVCamComAimPath@TCamComAim@@@Z
template void TArray<TCamComAim::TSHVCamComAimPath>::SetLength(int, TCamComAim::TSHVCamComAimPath const&);
// FUNCTION: SHH 0x10cf7210 ?Add@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEHABUTSHVCamComAimPath@TCamComAim@@@Z
template int TArray<TCamComAim::TSHVCamComAimPath>::Add(TCamComAim::TSHVCamComAimPath const&);
// FUNCTION: SHH 0x10cf7450 ?Erase@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXPAUTSHVCamComAimPath@TCamComAim@@0@Z
template void TArray<TCamComAim::TSHVCamComAimPath>::Erase(TCamComAim::TSHVCamComAimPath*, TCamComAim::TSHVCamComAimPath*);
// FUNCTION: SHH 0x10cf7540 ?SetAllocLength@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXH@Z
template void TArray<TCamComAim::TSHVCamComAimPath>::SetAllocLength(int);
// FUNCTION: SHH 0x10cf76b0 ?Expand@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@AAEXH@Z
template void TArray<TCamComAim::TSHVCamComAimPath>::Expand(int);
// FUNCTION: SHH 0x10cf80c0 ?Allocate@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@CAPAUTSHVCamComAimPath@TCamComAim@@H@Z
template TCamComAim::TSHVCamComAimPath* TArray<TCamComAim::TSHVCamComAimPath>::Allocate(int);
// FUNCTION: SHH 0x10cf8110 ?MoveToNewBuffer@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@AAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPath>::MoveToNewBuffer();


// STUB: SHH 0x10cf4740 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // XML helper locals, stack layout or inline boundaries differ from retail.
// STUB: SHH 0x10cf4940 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // XML helper locals, stack layout or inline boundaries differ from retail.
// STUB: SHH 0x10cf4b40 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers.
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf51f0 ??$Destroy@PAUTSHVCamComAimPathPoint@TCamComAim@@@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf5390 ??$Destroy@PAUTSHVCamComAimPath@TCamComAim@@@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf56b0 ??$Destroy@PAUTSHVCamComAimWaypoint@TCamComAim@@@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf5710 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf58d0 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf5a10 ??$XML_ElementList@UTSHVCamComAimPath@TCamComAim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPath@TCamComAim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf5be0 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf5db0 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf5f00 ??$XML_ElementList@UTSHVCamComAimWaypoint@TCamComAim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf60d0 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyTextStreamReader::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(TXMLPropertyFormatter&, char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf6270 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(TXMLPropertyFormatter&, char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf63a0 ??$XML_ElementList@UTSHVCamComAimPathPoint@TCamComAim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCamComAim::TSHVCamComAimPathPoint>(TXMLPropertyFormatter&, char const*, TArray<TCamComAim::TSHVCamComAimPathPoint>&, int);
// FUNCTION: SHH 0x10cf6a10 ??$Add@PBUTSHVCamComAimWaypoint@TCamComAim@@@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXPBUTSHVCamComAimWaypoint@TCamComAim@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf8000 ??$UninitializedCopy@PAUTSHVCamComAimPathPoint@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf8190 ??$UninitializedCopy@PAUTSHVCamComAimPath@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf8320 ??$UninitializedCopy@PAUTSHVCamComAimWaypoint@TCamComAim@@PAU12@@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf84a0 ??$Add@PBUTSHVCamComAimPathPoint@TCamComAim@@@?$TArray@UTSHVCamComAimPathPoint@TCamComAim@@@@QAEXPBUTSHVCamComAimPathPoint@TCamComAim@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf84e0 ??$MoveOpt@PAUTSHVCamComAimPathPoint@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimPathPoint@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf85d0 ??$MoveOpt@PAUTSHVCamComAimPath@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimPath@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cf86c0 ??$MoveOpt@PAUTSHVCamComAimWaypoint@TCamComAim@@PAU12@@detail@opt@@YAXPAUTSHVCamComAimWaypoint@TCamComAim@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.

// FUNCTION: SHH 0x10cf2bd0 static ValidateName
