#include "SHV_NavDebugRender.h"
#include "StdDynArray.hpp"
#include "StdRtti.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include <math.h>
// Returns the X or Z axis closest to the vector, with its sign. A Y result is always overwritten.
TVector NavDbg_Primitive::NearestWorldAxis(TVector& inputvec) // FUNCTION: SHH 0x10e16740
{
	TVector out;
	float x = inputvec ^ TVector(1.0f, 0.0f, 0.0f);
	float y = inputvec ^ TVector(0.0f, 1.0f, 0.0f);
	float z = inputvec ^ TVector(0.0f, 0.0f, 1.0f);

	if (fabsf(y) > fabsf(z) && fabsf(y) > fabsf(x))
	{
		out.Set(0.0f, 1.0f, 0.0f);
		if (y < 0.0)
			out *= -1.0f;
	}
	// Original lacks 'else' here, so the Y branch is overwritten by the X/Z branch below.
	if (fabsf(x) > fabsf(z))
	{
		out.Set(1.0f, 0.0f, 0.0f);
		if (x < 0.0)
			out *= -1.0f;
	}
	else
	{
		out.Set(0.0f, 0.0f, 1.0f);
		if (z < 0.0)
			out *= -1.0f;
	}
	return out;
}
// Returns an axis at a right angle to the nearest world axis: Y for X, and X for Z.
TVector NavDbg_Primitive::NearestOtherAxis(TVector& inputvec) // FUNCTION: SHH 0x10e169e0
{
	TVector NearestAAAxis = NearestWorldAxis(inputvec);
	TVector out;
	if (fabsf(NearestAAAxis.GetX()) == 1.0)
		out.Set(0.0f, NearestAAAxis.GetX(), 0.0f);
	else if (fabsf(NearestAAAxis.GetY()) == 1.0)
		out.Set(0.0f, 0.0f, NearestAAAxis.GetY());
	else
		out.Set(NearestAAAxis.GetZ(), 0.0f, 0.0f);

	return out;
}


// Draws the line, with its name just above the middle.
void NavDbg_Line::Render() // FUNCTION: SHH 0x10e16b40
{


	TRnd3DPrim::Line(TMatrix4::IDENTITY, vFrom, vTo, fThickness, cCol, bOnTop, -1);
	if (szName.Length())
	{
		const char* pBuffer = *szName;
		TVector loc = vFrom + (vTo - vFrom) * 0.5f;
		loc.y += 1.0;

		if (TGO::GetCamera())
		{
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam && pCam->GetRenderCamera())
				TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &pBuffer, loc, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}

}


// Draws the sphere as a wireframe, with its name at the top.
void NavDbg_Sphere::Render() // FUNCTION: SHH 0x10e16cb0
{


	TRnd3DPrim::Sphere(mMat, fRadius, cCol, nLonDiv, nLatDiv, true, bOnTop, -1);

	if (szName.Length())
	{
		const char* pBuffer = *szName;

		if (TGO::GetCamera())
		{
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam && pCam->GetRenderCamera())
				TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &pBuffer, mMat.rl + mMat.ry * fRadius, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}


}


// Draws the three axes in one color, with the name at the end of the Y axis.
void NavDbg_Axis::Render() // FUNCTION: SHH 0x10e16e00
{




	TRnd3DPrim::CoordinateSystem(mMat, TVector(fRadius, fRadius, fRadius), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, cCol, cCol, cCol, -1);

	if (szName.Length())
	{
		const char* pBuffer = *szName;

		if (TGO::GetCamera())
		{
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam && pCam->GetRenderCamera())
				TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &pBuffer, mMat.rl + mMat.ry * fRadius, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}


}


// Draws the point as a tiny solid sphere, with its name above it.
void NavDbg_Point::Render() // FUNCTION: SHH 0x10e16ff0
{


	TMatrix4 mMat(TMatrix4::IDENTITY);

	mMat.rl = vLoc;

	TRnd3DPrim::Sphere(mMat, 1.0f, cCol, 3, 3, false, bOnTop, -1);

	if (szName.Length())
	{
		const char* pBuffer = *szName;

		if (TGO::GetCamera())
		{
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam && pCam->GetRenderCamera())
				TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &pBuffer, vLoc + mMat.ry * 1.5f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}

}


// Draws the cylinder as a wireframe, with its name just above the origin.
void NavDbg_Cylinder::Render() // FUNCTION: SHH 0x10e17180
{


	TRnd3DPrim::Cylinder(mMat, fRadius, fHeight, cCol, nLatDiv, nLonDiv, true, bOnTop, -1);

	if (szName.Length())
	{
		const char* pBuffer = *szName;
		if (TGO::GetCamera())
		{
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam && pCam->GetRenderCamera())
				TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &pBuffer, mMat.rl + mMat.ry * 1.5f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}

}


// Draws the box as a wireframe, turned to the nearest world axes if set to do so, with its name above it.
void NavDbg_Box::Render() // FUNCTION: SHH 0x10e172e0
{

	if (bAxisAlign)
	{
		TMatrix4 AAM(mMat);
		AAM.rx = NearestWorldAxis(AAM.rx);
		AAM.ry = NearestWorldAxis(AAM.ry);
		AAM.rz = NearestWorldAxis(AAM.rz);


		TRnd3DPrim::Box(AAM, fLength, fWidth, fHeight, cCol, true, bOnTop, -1);
	}
	else
	{
		TRnd3DPrim::Box(mMat, fLength, fWidth, fHeight, cCol, true, bOnTop, -1);
	}


	if (szName.Length())
	{
		const char* pBuffer = *szName;

		if (TGO::GetCamera())
		{
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam && pCam->GetRenderCamera())
				TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &pBuffer, mMat.rl + mMat.ry * (fWidth * 0.5), TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}


}


// Draws the enabled primitives, and notes whether there were any.
void NavDbg_Group::RenderPrimitives() // FUNCTION: SHH 0x10e175b0
{
	for (int i = 0; i < m_primatives.Length(); i++)
	{
		if (m_primatives[i]->IsEnabled())
		{
			m_primatives[i]->Render();
			bRendered = true;
		}
	}
}
// Draws the group, with its name on the first line of the on-screen list.
void NavDbg_Group::Render() // FUNCTION: SHH 0x10e17640
{
	int nNameLine = 0;
	Render(nNameLine);
}
// Draws the group, then lists its name on this line: gray if the group is off or empty. Advances the line.
void NavDbg_Group::Render(int& nNameLine) // FUNCTION: SHH 0x10e17660
{
	bRendered = false;

	if (IsEnabled())
		RenderPrimitives();

	TRGBA cColOut(cCol);
	if (!IsEnabled())
		cColOut = TRGBA(1.0f, 1.0f, 0.0f, 0.0f);
	if (!bRendered)
		cColOut = TRGBA(1.0f, 0.4f, 0.4f, 0.4f);

	TString buff("%d:%s", nNameLine, *szName);
	float fY = (float)nNameLine * 15.0 + 10.0;

	TRndFont::DebugText(320.0f, fY, *buff, cColOut, 0.8f);
	nNameLine++;

}
// Empties the group without deleting its primitives, and switches it off.
void NavDbg_Group::Reset() // FUNCTION: SHH 0x10e17860
{
	m_primatives.Reset();

	Enable(false);
}



// Switches a group on or off. Ignores numbers that do not exist.
void NavDebugManager::SetGroupEnable(int nGrp, bool bEnable) // FUNCTION: SHH 0x10e17880
{
	if (nGrp >= 0 && nGrp < m_groups.Length())
	{
		m_groups[nGrp]->Enable(bEnable);
	}
}
// Draws one group and remembers it. For -1, draws the remembered group, or all groups if there is none.
void NavDebugManager::Render(int GrpNum) // FUNCTION: SHH 0x10e178d0
{


	nNameLine = 0;

	if (GrpNum == -1)
	{
		if (n_Current == -1)
		{
			for (int i = 0; i < m_groups.Length(); i++)
				m_groups[i]->Render(nNameLine);
			return;
		}
		GrpNum = n_Current;
	}

	if (GrpNum >= 0 && GrpNum < m_groups.Length())
	{
		m_groups[GrpNum]->Render(nNameLine);
		n_Current = GrpNum;
	}
	else
	{
		TString errormsg("Invalid Group Number");
		const char* pBuffer = *errormsg;
		TRndFont::DebugText(320.0f, 10.0f, pBuffer, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 2.0f);
	}
}

// FUNCTION: SHH 0x10e17f20 ?Reset@?$TArray@PAUNavDbg_Primitive@@@@QAEXXZ
// FUNCTION: SHH 0x10e17fd0 ?At@?$TArray@PAUNavDbg_Primitive@@@@QAEAAPAUNavDbg_Primitive@@H@Z
// FUNCTION: SHH 0x10e180c0 ?At@?$TArray@PAUNavDbg_Group@@@@QAEAAPAUNavDbg_Group@@H@Z
