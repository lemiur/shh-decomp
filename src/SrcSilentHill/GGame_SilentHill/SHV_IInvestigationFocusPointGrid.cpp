#include "SHV_IInvestigationFocusPointGrid.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"
#include <limits.h>
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_IInvestigationFocusStates.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdMathTrig.h"
void TXML2DGridLocation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e62500 // Open. The declined integer XML_Attr expansion leaves an extra stack slot and store in retail.
{
	f.XML_Attr("x", x); f.XML_Attr("y", y);
}
TXML2DGridLocation TXML2DGridLocation::operator-(const TXML2DGridLocation& arg2) // FUNCTION: SHH 0x10e62540
{ return TXML2DGridLocation(x - arg2.x, y - arg2.y); }
TXML2DGridLocation TXML2DGridLocation::operator+(const TXML2DGridLocation& arg2) // FUNCTION: SHH 0x10e62580
{ return TXML2DGridLocation(x + arg2.x, y + arg2.y); }
// GLOBAL: SHH 0x11deef28
const TXML2DGridLocation TXML2DGridLocation::INVALID(-1, -1);
TArchive& operator<<(TArchive& archive, TXML2DGridLocation& location) // FUNCTION: SHH 0x10e625c0
{ archive << location.x; archive << location.y; return archive; }
void TXMLFocusPointref::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e625f0
{
	f.XML_Attr("Name", m_name);
	f.XML_Element("puzzles:Location", m_location, 0, "id");
}
bool TXMLFocusPointref::ValidateData(int maxX, int maxY) // FUNCTION: SHH 0x10e62640
{ return m_location.ValidateData(maxX, maxY); }
void TXMLFocusPointref::SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat, float scaleX, float scaleY) // FUNCTION: SHH 0x10e62690
{
	TVector offset = (worldMat.rx * (float(m_location.x) * -1.0)) * scaleX + (worldMat.ry * float(m_location.y * -1)) * scaleY;
	unk10 = new TInstRenderDataSphere(offset, 0.1f, TRGB(1.0f, 0.0f, 0.0f));
	renderData.Add(unk10);
}

















void TXMLFocusPointref::DebugRender() // FUNCTION: SHH 0x10e62a70
{
	ASSERT(m_pFP);
	if (m_pFP->IsActive())
	{
		TRGBA color(g_colorRed);
		bool bRender = false;
		if (IInvestigation::GetActiveInvestigation() && IInvestigation::GetActiveInvestigation()->GetActiveFocusPoint() == m_pFP)
		{
			color = g_colorGreen; color.a = 0.5f; bRender = true;
		}
		if (bRender)
			TRnd3DPrim::Sphere(m_pFP->Mtx_GetWorld().rl, 0.2f, color, 6, 6, false, true, -1);
	}
}





bool TXMLFocusPointref::CreateFocusPoints(EFocusPointTypes eFocusPointType, IInvestigation* pInvestigationObject, const TMatrix4& worldMat) // FUNCTION: SHH 0x10e62b90
{
	m_pFP = rtti_cast<IInvestigationFocusPoint>(TGO::Object_SpawnBegin(IInvestigationFocusPoint::GetClassScriptDef()));
	ASSERT(m_pFP);
	m_pFP->SetAction((IInvestigationFocusPoint::TIPActionEnum)eFocusPointType);
	m_pFP->SetInvestigationObject(pInvestigationObject);

	if (TGO::Object_SpawnEnd(m_pFP, 0, worldMat, true))
	{
		m_pFP->CreateStateMachine();
		pInvestigationObject->AddFocusPoint(m_pFP);


		TFocusPointGridLocationMessage message;
		message.m_location = m_location;
		m_pFP->GetState()->PuzzleControllerMessage(&message);
	}
	else
	{
		ASSERT(NULL);
	}

	return true;
}

void TXMLFocusPointref::SetInvitation(TIDString invitation) // FUNCTION: SHH 0x10e62d40
{
	if (!m_pFP)
		return;

	m_pFP->SetInvitation(invitation);
}





void TMXLFocusPointBlock::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e62dd0
{
	f.XML_Attr("BaseName", m_baseName);
	f.XML_Attr("XStep", m_xStep);
	f.XML_Attr("YStep", m_yStep);
	f.XML_Element("puzzles:UpperLeft", m_upperLeft, 0, "id");
	f.XML_Element("puzzles:LowerRight", m_lowerRight, 0, "id");
	f.XML_ElementList("puzzles:ExcludedLocation", m_dExcludedLocations, INT_MAX);
}

bool TMXLFocusPointBlock::ValidateData(int maxX, int maxY) // FUNCTION: SHH 0x10e62e70
{
	// The original rejects an invalid upper-left corner only when the lower-right is valid.
	if (!m_upperLeft.ValidateData(maxX, maxY) && m_lowerRight.ValidateData(maxX, maxY))
		return false;

	for (int i = m_dExcludedLocations.Length() - 1; i >= 0; --i)
	{
		if (!m_dExcludedLocations.At(i).ValidateData(maxX, maxY))
			return false;
	}
	return true;
}

void TMXLFocusPointBlock::CreateFocusPointRefs(TArray<TXMLFocusPointref>& focusPoints) // FUNCTION: SHH 0x10e62f90
{
	int dy = m_lowerRight.GetYCoord() - m_upperLeft.GetYCoord();
	int yDir;
	if (dy < 0)
		yDir = -1;
	else
		yDir = 1;
	dy = MAbs(dy);
	for (; dy >= 0; dy -= m_yStep)
	{
		int xDir;
		int xDelta = m_lowerRight.GetXCoord() - m_upperLeft.GetXCoord();
		if (xDelta < 0)
			xDir = -1;
		else
			xDir = 1;
		xDelta = MAbs(xDelta);
		for (; xDelta >= 0; xDelta -= m_xStep)
		{
			int y;
			int x = m_upperLeft.GetXCoord() + xDelta * xDir;
			y = m_upperLeft.GetYCoord() + dy * yDir;
			if (!IsProtectedLocation(TXML2DGridLocation(x, y)))
			{
				TXMLFocusPointref newFPRef(x, y, m_baseName + TString("%d_%d", x, y));
				focusPoints.Add(newFPRef);
			}
		}
	}
}










bool TMXLFocusPointBlock::IsProtectedLocation(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e631a0
{
	for (int i = m_dExcludedLocations.Length() - 1; i >= 0; --i)
	{
		if (location == m_dExcludedLocations.At(i))
			return true;
	}
	return false;
}









void TXMLFocusPointGrid::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e63220 // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
{
	f.XML_Attr("NumberOfXGridPoints", m_gridSizeX);
	f.XML_Attr("NumberOfYGridPoints", m_gridSizeY);
	f.XML_ElementList("puzzles:FocusPoint", m_dFocusPoints, INT_MAX);
	f.XML_ElementList("puzzles:FocusPointBlock", m_dFocusPointBlocks, INT_MAX);
}

bool TXMLFocusPointGrid::ValidateXMLData() // STUB: SHH 0x10e632a0 // Open. The nested duplicate-check loops still differ in the inline helper expansion and loop control flow.
{
	for (int i = m_dFocusPointBlocks.Length() - 1; i >= 0; --i)
	{
		if (!m_dFocusPointBlocks.At(i).ValidateData(m_gridSizeX, m_gridSizeY))
			return false;
	}

	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (!m_dFocusPoints.At(i).ValidateData(m_gridSizeX, m_gridSizeY))
			return false;

		for (int j = m_dFocusPoints.Length() - 1; j >= 0 && m_bRequiresUniqueFocusPointName; --j)
		{
			if (i != j)
			{
				if ((m_dFocusPoints.At(i).CheckName(m_dFocusPoints.At(j)) && m_bRequiresUniqueFocusPointName)
					|| m_dFocusPoints.At(i).CheckLocation(m_dFocusPoints.At(j)))
					return false;
			}
		}
	}
	return true;
}





void TXMLFocusPointGrid::CreateXMLAssets() // FUNCTION: SHH 0x10e634a0
{
	for (int i = m_dFocusPointBlocks.Length() - 1; i >= 0; --i)
	{
		m_dFocusPointBlocks.At(i).CreateFocusPointRefs(m_dFocusPoints);
	}
}

void TXMLFocusPointGrid::SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat) // FUNCTION: SHH 0x10e634f0
{
	if (m_bShowArrow)
	{
		TMatrix4 mat(true);
		mat.rl = TVector(0.0f, 0.0f, 5.0f);
		TInstRenderDataDirection* pDir = new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos, mat);
		renderData.Add(pDir);
	}
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		m_dFocusPoints[i].SlayEdRender(renderData, worldMat, m_puzzleScaleX, m_puzzleScaleY);
	}
}



void TXMLFocusPointGrid::DebugRender() // FUNCTION: SHH 0x10e636c0
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		m_dFocusPoints.At(i).DebugRender();
	}
}





bool TXMLFocusPointGrid::CreateFocusPoints(EFocusPointTypes eFocusPointType, IInvestigation* pInvestigationObject) // FUNCTION: SHH 0x10e63710
{
	ASSERT(pInvestigationObject->GetPuzzleController());
	TMatrix4 worldMat(pInvestigationObject->GetPuzzleController()->Mtx_GetWorld());
	TVector basePos(worldMat.rl);
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		float y = float(m_dFocusPoints[i].GetLocation().y * -1);
		float x = float(m_dFocusPoints[i].GetLocation().x) * -1.0;
		worldMat.rl = ((worldMat.rx * x) * m_puzzleScaleX) + ((worldMat.ry * y) * m_puzzleScaleY) + basePos;
		if (!m_dFocusPoints[i].CreateFocusPoints(eFocusPointType, pInvestigationObject, worldMat))
			return false;
	}
	return true;
}


void TXMLFocusPointGrid::SetFocusPointParent(IObject* pParent) // FUNCTION: SHH 0x10e63980
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
		m_dFocusPoints.At(i).GetFocusPoint()->Hier_SetParent(pParent);
}

TXMLFocusPointref* TXMLFocusPointGrid::GetFocusPointRef(const TString& name) // FUNCTION: SHH 0x10e639e0
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (m_dFocusPoints.At(i).GetName() == name)
			return &m_dFocusPoints.At(i);
	}
	return 0;
}



TXMLFocusPointref* TXMLFocusPointGrid::GetFocusPointRef(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e63a80
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (m_dFocusPoints.At(i).GetLocation() == location)
			return &m_dFocusPoints.At(i);
	}
	return 0;
}



TXMLFocusPointref* TXMLFocusPointGrid::GetFocusPointRef(IInvestigationFocusPoint* m_pFP) // FUNCTION: SHH 0x10e63b10
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		if (m_dFocusPoints.At(i).GetFocusPoint() == m_pFP)
			return &m_dFocusPoints.At(i);
	}
	return 0;
}




void TXMLFocusPointGrid::Clear() // FUNCTION: SHH 0x10e63b80
{
	m_dFocusPoints.Clear();
	m_dFocusPointBlocks.Clear();
}

void TXMLFocusPointGrid::SetInvitation(TIDString invitation) // STUB: SHH 0x10e63bb0 // File-static ValidateName (0x10e63c50) sits inside retail map extent.
{
	for (int i = m_dFocusPoints.Length() - 1; i >= 0; --i)
	{
		m_dFocusPoints.At(i).SetInvitation(invitation);
	}
}

// FUNCTION: SHH 0x10e63c50 static ValidateName


// FUNCTION: SHH 0x10e64670 ?Clear@?$TArray@UTXMLFocusPointref@@@@QAEXXZ
template void TArray<TXMLFocusPointref>::Clear();
// FUNCTION: SHH 0x10e64700 ?Add@?$TArray@UTXMLFocusPointref@@@@QAEHABUTXMLFocusPointref@@@Z
template int TArray<TXMLFocusPointref>::Add(TXMLFocusPointref const&);
// FUNCTION: SHH 0x10e648c0 ?Clear@?$TArray@UTMXLFocusPointBlock@@@@QAEXXZ
template void TArray<TMXLFocusPointBlock>::Clear();
// FUNCTION: SHH 0x10e65150 ?At@?$TArray@UTXML2DGridLocation@@@@QAEAAUTXML2DGridLocation@@H@Z
template TXML2DGridLocation& TArray<TXML2DGridLocation>::At(int);
// FUNCTION: SHH 0x10e65240 ?At@?$TArray@UTXMLFocusPointref@@@@QAEAAUTXMLFocusPointref@@H@Z
template TXMLFocusPointref& TArray<TXMLFocusPointref>::At(int);
// FUNCTION: SHH 0x10e65330 ?Expand@?$TArray@UTXMLFocusPointref@@@@AAEXH@Z
template void TArray<TXMLFocusPointref>::Expand(int);
// FUNCTION: SHH 0x10e653d0 ?MoveToNewBuffer@?$TArray@UTXMLFocusPointref@@@@AAEXXZ
template void TArray<TXMLFocusPointref>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e65450 ??$Destroy@PAUTXMLFocusPointref@@@opt@@YAXPAUTXMLFocusPointref@@0@Z
template void opt::Destroy<TXMLFocusPointref*>(TXMLFocusPointref*, TXMLFocusPointref*);
// FUNCTION: SHH 0x10e654c0 ?At@?$TArray@UTMXLFocusPointBlock@@@@QAEAAUTMXLFocusPointBlock@@H@Z
template TMXLFocusPointBlock& TArray<TMXLFocusPointBlock>::At(int);
// FUNCTION: SHH 0x10e655b0 ??$Destroy@PAUTMXLFocusPointBlock@@@opt@@YAXPAUTMXLFocusPointBlock@@0@Z
template void opt::Destroy<TMXLFocusPointBlock*>(TMXLFocusPointBlock*, TMXLFocusPointBlock*);
// FUNCTION: SHH 0x10e65660 ??1?$TArray@UTXML2DGridLocation@@@@UAE@XZ
template TArray<TXML2DGridLocation>::~TArray();
// FUNCTION: SHH 0x10e65770 ?OnHeapSwitch@?$TArray@UTXML2DGridLocation@@@@UAEXXZ
template void TArray<TXML2DGridLocation>::OnHeapSwitch();
// FUNCTION: SHH 0x10e657b0 ?OnHeapReset@?$TArray@UTXML2DGridLocation@@@@UAEXXZ
template void TArray<TXML2DGridLocation>::OnHeapReset();
// FUNCTION: SHH 0x10e65b70 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXML2DGridLocation>(TXMLPropertyFormatter&, char const*, TArray<TXML2DGridLocation>&, int);
// FUNCTION: SHH 0x10e65cc0 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXML2DGridLocation>(TXMLPropertyFormatter&, char const*, TArray<TXML2DGridLocation>&, int);
// FUNCTION: SHH 0x10e65da0 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXML2DGridLocation>(TXMLPropertyFormatter&, char const*, TArray<TXML2DGridLocation>&, int);
// FUNCTION: SHH 0x10e65f70 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLFocusPointref>(TXMLPropertyFormatter&, char const*, TArray<TXMLFocusPointref>&, int);
// FUNCTION: SHH 0x10e66160 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLFocusPointref>(TXMLPropertyFormatter&, char const*, TArray<TXMLFocusPointref>&, int);
// FUNCTION: SHH 0x10e662d0 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLFocusPointref>(TXMLPropertyFormatter&, char const*, TArray<TXMLFocusPointref>&, int);
// FUNCTION: SHH 0x10e664a0 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TMXLFocusPointBlock>(TXMLPropertyFormatter&, char const*, TArray<TMXLFocusPointBlock>&, int);
// FUNCTION: SHH 0x10e66750 ??0?$TArray@UTXML2DGridLocation@@@@QAE@XZ
template TArray<TXML2DGridLocation>::TArray();
// FUNCTION: SHH 0x10e667d0 ?Clear@?$TArray@UTXML2DGridLocation@@@@QAEXXZ
template void TArray<TXML2DGridLocation>::Clear();
// FUNCTION: SHH 0x10e66870 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TMXLFocusPointBlock>(TXMLPropertyFormatter&, char const*, TArray<TMXLFocusPointBlock>&, int);
// FUNCTION: SHH 0x10e669d0 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TMXLFocusPointBlock>(TXMLPropertyFormatter&, char const*, TArray<TMXLFocusPointBlock>&, int);
// FUNCTION: SHH 0x10e66c10 ?SetLength@?$TArray@UTXML2DGridLocation@@@@QAEXHABUTXML2DGridLocation@@@Z
template void TArray<TXML2DGridLocation>::SetLength(int, TXML2DGridLocation const&);
// FUNCTION: SHH 0x10e66d30 ?SetLength@?$TArray@UTXMLFocusPointref@@@@QAEXHABUTXMLFocusPointref@@@Z
template void TArray<TXMLFocusPointref>::SetLength(int, TXMLFocusPointref const&);
// FUNCTION: SHH 0x10e66e70 ?SetAllocLength@?$TArray@UTXMLFocusPointref@@@@QAEXH@Z
template void TArray<TXMLFocusPointref>::SetAllocLength(int);
// FUNCTION: SHH 0x10e66fe0 ?Allocate@?$TArray@UTXMLFocusPointref@@@@CAPAUTXMLFocusPointref@@H@Z
template TXMLFocusPointref* TArray<TXMLFocusPointref>::Allocate(int);
// FUNCTION: SHH 0x10e670f0 ?SetLength@?$TArray@UTMXLFocusPointBlock@@@@QAEXHABUTMXLFocusPointBlock@@@Z
template void TArray<TMXLFocusPointBlock>::SetLength(int, TMXLFocusPointBlock const&);
// FUNCTION: SHH 0x10e67320 ??0?$TArray@UTXML2DGridLocation@@@@QAE@ABU0@@Z
template TArray<TXML2DGridLocation>::TArray(TArray<TXML2DGridLocation> const&);
// FUNCTION: SHH 0x10e673f0 ?Add@?$TArray@UTXML2DGridLocation@@@@QAEHABUTXML2DGridLocation@@@Z
template int TArray<TXML2DGridLocation>::Add(TXML2DGridLocation const&);
// FUNCTION: SHH 0x10e67580 ?Erase@?$TArray@UTXML2DGridLocation@@@@QAEXPAUTXML2DGridLocation@@0@Z
template void TArray<TXML2DGridLocation>::Erase(TXML2DGridLocation*, TXML2DGridLocation*);
// FUNCTION: SHH 0x10e67690 ?SetAllocLength@?$TArray@UTXML2DGridLocation@@@@QAEXH@Z
template void TArray<TXML2DGridLocation>::SetAllocLength(int);
// FUNCTION: SHH 0x10e677f0 ?Expand@?$TArray@UTXML2DGridLocation@@@@AAEXH@Z
template void TArray<TXML2DGridLocation>::Expand(int);
// FUNCTION: SHH 0x10e67890 ?Erase@?$TArray@UTXMLFocusPointref@@@@QAEXPAUTXMLFocusPointref@@0@Z
template void TArray<TXMLFocusPointref>::Erase(TXMLFocusPointref*, TXMLFocusPointref*);
// FUNCTION: SHH 0x10e67980 ?Add@?$TArray@UTMXLFocusPointBlock@@@@QAEHABUTMXLFocusPointBlock@@@Z
template int TArray<TMXLFocusPointBlock>::Add(TMXLFocusPointBlock const&);
// FUNCTION: SHH 0x10e67bc0 ?Erase@?$TArray@UTMXLFocusPointBlock@@@@QAEXPAUTMXLFocusPointBlock@@0@Z
template void TArray<TMXLFocusPointBlock>::Erase(TMXLFocusPointBlock*, TMXLFocusPointBlock*);
// STUB: SHH 0x10e67cb0 ?SetAllocLength@?$TArray@UTMXLFocusPointBlock@@@@QAEXH@Z // Open. The retail template expansion differs in record copy, allocation or cleanup.
template void TArray<TMXLFocusPointBlock>::SetAllocLength(int);
// FUNCTION: SHH 0x10e67e20 ?Expand@?$TArray@UTMXLFocusPointBlock@@@@AAEXH@Z
template void TArray<TMXLFocusPointBlock>::Expand(int);
// FUNCTION: SHH 0x10e67fe0 ??4?$TArray@UTXML2DGridLocation@@@@QAEAAU0@ABU0@@Z
template TArray<TXML2DGridLocation>& TArray<TXML2DGridLocation>::operator=(TArray<TXML2DGridLocation> const&);
// FUNCTION: SHH 0x10e680c0 ?Add@?$TArray@UTXML2DGridLocation@@@@QAEXABU1@@Z
template void TArray<TXML2DGridLocation>::Add(TArray<TXML2DGridLocation> const&);
// FUNCTION: SHH 0x10e68150 ?Allocate@?$TArray@UTXML2DGridLocation@@@@CAPAUTXML2DGridLocation@@H@Z
template TXML2DGridLocation* TArray<TXML2DGridLocation>::Allocate(int);
// FUNCTION: SHH 0x10e681a0 ?MoveToNewBuffer@?$TArray@UTXML2DGridLocation@@@@AAEXXZ
template void TArray<TXML2DGridLocation>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e68430 ?Allocate@?$TArray@UTMXLFocusPointBlock@@@@CAPAUTMXLFocusPointBlock@@H@Z
template TMXLFocusPointBlock* TArray<TMXLFocusPointBlock>::Allocate(int);
// FUNCTION: SHH 0x10e68480 ?MoveToNewBuffer@?$TArray@UTMXLFocusPointBlock@@@@AAEXXZ
template void TArray<TMXLFocusPointBlock>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e685c0 ?Reset@?$TArray@UTXML2DGridLocation@@@@QAEXXZ
template void TArray<TXML2DGridLocation>::Reset();
// FUNCTION: SHH 0x10e68690 ??$Add@PBUTXML2DGridLocation@@@?$TArray@UTXML2DGridLocation@@@@QAEXPBUTXML2DGridLocation@@0@Z
template void TArray<TXML2DGridLocation>::Add<TXML2DGridLocation const*>(TXML2DGridLocation const*, TXML2DGridLocation const*);
// FUNCTION: SHH 0x10e65890 ??_E?$TArray@UTXML2DGridLocation@@@@UAEPAXI@Z


// FUNCTION: SHH 0x10e64650 ??1TXMLFocusPointref@@QAE@XZ
// FUNCTION: SHH 0x10e64950 ??$XML_Element@UTXML2DGridLocation@@@TXMLPropertyFormatter@@QAEXPBDAAUTXML2DGridLocation@@00@Z
// FUNCTION: SHH 0x10e64b00 ??$XML_ElementList@UTXML2DGridLocation@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXML2DGridLocation@@@@H@Z
// FUNCTION: SHH 0x10e64ce0 ??$XML_ElementList@UTXMLFocusPointref@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFocusPointref@@@@H@Z
// FUNCTION: SHH 0x10e64ee0 ??$XML_ElementList@UTMXLFocusPointBlock@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMXLFocusPointBlock@@@@H@Z
// FUNCTION: SHH 0x10e650e0 ??0TXMLFocusPointref@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e658d0 ??$XML_Element@UTXML2DGridLocation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXML2DGridLocation@@11@Z
// FUNCTION: SHH 0x10e66670 ??0TMXLFocusPointBlock@@QAE@XZ
// FUNCTION: SHH 0x10e66ba0 ??1TMXLFocusPointBlock@@QAE@XZ
// FUNCTION: SHH 0x10e67030 ??$UninitializedCopy@PAUTXMLFocusPointref@@PAU1@@opt@@YAXPAUTXMLFocusPointref@@00@Z
// FUNCTION: SHH 0x10e67230 ??0TMXLFocusPointBlock@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e67ec0 ??4TXMLFocusPointref@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e67f30 ??4TMXLFocusPointBlock@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e68220 ??$UninitializedCopy@PAUTXML2DGridLocation@@PAU1@@opt@@YAXPAUTXML2DGridLocation@@00@Z
// FUNCTION: SHH 0x10e682c0 ??$Move@PAUTXML2DGridLocation@@PAU1@@opt@@YAXPAUTXML2DGridLocation@@00@Z
// FUNCTION: SHH 0x10e68360 ??$MoveOpt@PAUTXMLFocusPointref@@PAU1@@detail@opt@@YAXPAUTXMLFocusPointref@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e68500 ??$UninitializedCopy@PAUTMXLFocusPointBlock@@PAU1@@opt@@YAXPAUTMXLFocusPointBlock@@00@Z
// FUNCTION: SHH 0x10e686d0 ??$MoveOpt@PAUTMXLFocusPointBlock@@PAU1@@detail@opt@@YAXPAUTMXLFocusPointBlock@@00U?$IsPODTag@$0A@@01@@Z

#include "SHV_IInvestigationFocus.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10e64a90 ??$rtti_cast@UIInvestigationFocusPoint@@@@YAPAUIInvestigationFocusPoint@@PAUTRTTI@@@Z
template IInvestigationFocusPoint* rtti_cast<IInvestigationFocusPoint>(TRTTI*);

// FUNCTION: SHH 0x10e645b0 ??1TFocusPointGridLocationMessage@@UAE@XZ
// FUNCTION: SHH 0x10e645d0 ??_GTFocusPointGridLocationMessage@@UAEPAXI@Z
// FUNCTION: SHH 0x10e64610 ??_GTPuzzleControllerMessage@@UAEPAXI@Z
