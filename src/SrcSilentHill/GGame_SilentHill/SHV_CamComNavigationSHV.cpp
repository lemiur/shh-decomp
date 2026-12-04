#include "SHV_CamComNavigationSHV.h"
#include "StdDynArray.hpp"
#include "../../Slayer/standard/TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>
#include "StdMathTrig.h"
#include "IObject.h"
static const double RADIANS_TO_DEGREES = (float)(180.0 / 3.14159265358979323846);

































































// STUB: SHH 0x10d2a810 ??0TCamComNavigationSHV@@QAE@XZ // Not emitted by the reconstructed callers.







TCamComNavigationSHV::~TCamComNavigationSHV() // FUNCTION: SHH 0x10d2ac80
{
}





// STUB: SHH 0x10d2acf0 ?XML_Serialize@TCamComNavigationSHV@@UAEXAAUTXMLPropertyFormatter@@@Z // Retail body needs reconstruction.



















// STUB: SHH 0x10d2adf0 ?ModifyCameraData@TCamComNavigationSHV@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.


































































































































































































































































































void TCamComNavigationSHV::Trigger() // FUNCTION: SHH 0x10d2c8e0
{
	m_Pitch = MASin(TGO::GetCamera()->Mtx_GetWorld().rz.y) * RADIANS_TO_DEGREES;
	ResetVariables();
}






// STUB: SHH 0x10d2c920 ?Reset@TCamComNavigationSHV@@UAEXAAUTCamData@@M@Z // Retail body needs reconstruction.






















// STUB: SHH 0x10d2c9e0 ?ResetVariables@TCamComNavigationSHV@@IAEXXZ // Retail body needs reconstruction.









































































































// STUB: SHH 0x10d2d4f0 ?GetDebugStrings@TCamComNavigationSHV@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.


















































// STUB: SHH 0x10d2e680 ?ReceiveMessage@TCamComNavigationSHV@@UAEXHPAUTScriptMessage@@@Z // Retail body needs reconstruction.





































// STUB: SHH 0x10d2e7b0 ?SwitchCameraSettings@TCamComNavigationSHV@@IAEXABUTIDString@@@Z // Retail body needs reconstruction.



















// STUB: SHH 0x10d2e8c0 ?UnTrigger@TCamComNavigationSHV@@UAEXXZ // Retail body needs reconstruction.





void TCamComNavigationSHV::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d2e8e0
{
	TCameraControlComponentBase::Init(pOwner);

	SwitchCameraSettings(TIDString("Idle"));
}

















TCamComNavigationSHV::TCameraMode::TCameraMode() : m_InitialOffset(0.0f, 0.0f, 0.0f), m_CollisionOffset(0.0f, 0.0f, 0.0f), m_PitchMin(89.0f), m_PitchMax(-89.0f), m_PitchRate(60.0f), m_YawRate(0.0f), m_CameraDistance(130.0f) // FUNCTION: SHH 0x10d2e960
{
}





// STUB: SHH 0x10d2ea40 ?XML_Serialize@TCameraMode@TCamComNavigationSHV@@QAEXAAUTXMLPropertyFormatter@@@Z // Retail body needs reconstruction.













// FUNCTION: SHH 0x10d2fe70 ??_GTCamComNavigationSHV@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d303b0 ??_E?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d30a40 ??1TCameraMode@TCamComNavigationSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d30ba0 ??0TCameraMode@TCamComNavigationSHV@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d311f0 ??4TCameraMode@TCamComNavigationSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d2feb0 ??0?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAE@XZ
template TArray<TCamComNavigationSHV::TCameraMode>::TArray();
// FUNCTION: SHH 0x10d2ff30 ??1?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAE@XZ
template TArray<TCamComNavigationSHV::TCameraMode>::~TArray();
// FUNCTION: SHH 0x10d30030 ?OnHeapSwitch@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::OnHeapSwitch();
// FUNCTION: SHH 0x10d30070 ?OnHeapReset@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::OnHeapReset();
// FUNCTION: SHH 0x10d303f0 ?At@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEAAUTCameraMode@TCamComNavigationSHV@@H@Z
template TCamComNavigationSHV::TCameraMode& TArray<TCamComNavigationSHV::TCameraMode>::At(int);
// FUNCTION: SHH 0x10d30a60 ?SetLength@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXHABUTCameraMode@TCamComNavigationSHV@@@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::SetLength(int, TCamComNavigationSHV::TCameraMode const&);
// FUNCTION: SHH 0x10d30ca0 ?Add@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEHABUTCameraMode@TCamComNavigationSHV@@@Z
template int TArray<TCamComNavigationSHV::TCameraMode>::Add(TCamComNavigationSHV::TCameraMode const&);
// FUNCTION: SHH 0x10d30ef0 ?Erase@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXPAUTCameraMode@TCamComNavigationSHV@@0@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Erase(TCamComNavigationSHV::TCameraMode*, TCamComNavigationSHV::TCameraMode*);
// STUB: SHH 0x10d30fe0 ?SetAllocLength@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail.
template void TArray<TCamComNavigationSHV::TCameraMode>::SetAllocLength(int);
// FUNCTION: SHH 0x10d31150 ?Expand@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@AAEXH@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Expand(int);
// FUNCTION: SHH 0x10d312c0 ?Allocate@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@CAPAUTCameraMode@TCamComNavigationSHV@@H@Z
template TCamComNavigationSHV::TCameraMode* TArray<TCamComNavigationSHV::TCameraMode>::Allocate(int);
// FUNCTION: SHH 0x10d31310 ?MoveToNewBuffer@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@AAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::MoveToNewBuffer();

// STUB: SHH 0x10d30140 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCamComNavigationSHV::TCameraMode>(char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// STUB: SHH 0x10d30340 ??$rtti_cast@UTCamComConstrainFOV@@@@YAPAUTCamComConstrainFOV@@PAUTRTTI@@@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d304e0 ??$Destroy@PAUTCameraMode@TCamComNavigationSHV@@@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d30540 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyTextStreamReader::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30720 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30870 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d31390 ??$UninitializedCopy@PAUTCameraMode@TCamComNavigationSHV@@PAU12@@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d31450 ??$MoveOpt@PAUTCameraMode@TCamComNavigationSHV@@PAU12@@detail@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.

// STUB: SHH 0x10d2eb00 static ValidateName // Assertion file-path spelling differs from retail.
