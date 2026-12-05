#include "IAIHintRegion.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/GO.h"
#include "StdCollision.h"
#include "StdMathBound.h"
#include "StdMathMatrix.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "GObjects/TInstRenderData.h"
#include "StdMathTrig.h"

static const char* s_boundTypes[] =
{
	"Box",
	"Cylinder",
	NULL
};
























INSTANCE_IMPLEMENT(IAIHintRegion, IAIHint) // FUNCTION: SHH 0x106b8a00 // FUNCTION: SHH 0x106b8a10 // FUNCTION: SHH 0x106b8a20 // FUNCTION: SHH 0x106b8a30 // FUNCTION: SHH 0x106b8a40















IAIHintRegion::IAIHintRegion() : m_eBoundType(HINTBOUND_Box), m_fWidth(24.0f), m_fHeight(24.0f), m_fDepth(24.0f) // FUNCTION: SHH 0x106b8a80
{
	m_fOffset = 72.0f;
	m_bObeyFacing = false;
	m_bAlignToGround = false;
	m_eHintType = HINTTYPE_GenericRegion;
	m_vUsePosition.Set(0.0f, 0.0f, 0.0f);
	m_vGroundPosition.Set(0.0f, 0.0f, 0.0f);



}

IAIHintRegion::~IAIHintRegion() // FUNCTION: SHH 0x106b8b90
{

}










void IAIHintRegion::InitInLevel() // FUNCTION: SHH 0x106b8bb0
{
	Parent::InitInLevel();

	TCollision coll;
	TVector vFrom = Mtx_GetPosition();
	vFrom.y += 6.0;
	TVector vTo = vFrom;
	vTo.y -= 48.0;

	if (TGO::TestCollision_LineTrace(coll, vFrom, vTo, 1.0f, 2, NULL, NULL))
	{
		if (PointInRegion(coll.contactPoint, 6.0f))
		{
			m_vGroundPosition = coll.contactPoint + TVector(0.0f, 6.0f, 0.0f);
		}
		else
		{
			m_vGroundPosition = Mtx_GetPosition() + TVector(0.0f, 6.0f, 0.0f);
		}
	}
	else
	{
		m_vGroundPosition = Mtx_GetPosition() + TVector(0.0f, 6.0f, 0.0f);
	}
}

const TVector& IAIHintRegion::GetHintUsePosition(TAI* pAI) // FUNCTION: SHH 0x106b8e10
{
	return m_vGroundPosition;
}









void IAIHintRegion::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x106b8e30
{
	Parent::SerializeProperties(aArchive);
}

void IAIHintRegion::Prop_Serialize() // FUNCTION: SHH 0x106b8e50
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddFlt("Bound Radius", m_fWidth, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Bound Width", m_fWidth, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Bound Height", m_fHeight, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Bound Depth", m_fDepth, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddDrp("Bound Type", reinterpret_cast<unsigned int&>(m_eBoundType), 0, s_boundTypes, 2)->nSlayEdPropType = 2;
}









struct TInstRenderDataAIRegionHandler : public TInstRenderDataHandler
{
private:
	IAIHintRegion* m_pRegion;
public:
	TInstRenderDataAIRegionHandler(IAIHintRegion* pRegion);
	virtual bool OnHandleUpdate(TInstHandleData* pInstHandleData);
};

void IAIHintRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106b8fa0
{
	dList.Add(new TInstRenderDataAIRegionHandler(this));
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IAIHintRegion::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106b9040
{
	return "AIRegion";
}














TInstRenderDataAIRegionHandler::TInstRenderDataAIRegionHandler(IAIHintRegion* pRegion) // STUB: SHH 0x106b9050 // 2864/2863: third TInstHandleDataPosition new-expression uses Set + EH state 5/6 in retail.
	: m_pRegion(pRegion)
{
	switch (m_pRegion->GetBoundType())
	{
	case HINTBOUND_Cylinder:
		{
			TInstRenderDataCylinder* pCyl = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_pRegion->GetHeight(), 0.0f), m_pRegion->GetRadius(), 4, false);
			pCyl->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pCyl);

			TInstHandleDataPosition* pHandleRadius = new TInstHandleDataPosition(TVector(m_pRegion->GetRadius(), 0.0f, 0.0f));
			pHandleRadius->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandleRadius);

			TInstHandleDataPosition* pHandleHeight = new TInstHandleDataPosition(TVector(0.0f, m_pRegion->GetHeight(), 0.0f));
			pHandleHeight->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandleHeight);
		}
		break;
	case HINTBOUND_Box:
		{
			TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_pRegion->GetDepth(), m_pRegion->GetHeight(), m_pRegion->GetWidth()), false, TVector(0.0f, 0.0f, 0.0f));
			pBox->originaAtBase = true;
			pBox->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pBox);

			TInstHandleDataPosition* pHandleDepth = new TInstHandleDataPosition(TVector((float)(m_pRegion->GetDepth() * 0.5), 0.0f, 0.0f));
			pHandleDepth->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandleDepth);

			TInstHandleDataPosition* pHandleHeight = new TInstHandleDataPosition(TVector(0.0f, m_pRegion->GetHeight(), 0.0f));
			pHandleHeight->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandleHeight);

			TInstHandleDataPosition* pHandleWidth = new TInstHandleDataPosition(TVector(0.0f, 0.0f, (float)(m_pRegion->GetWidth() * 0.5)));
			pHandleWidth->m_nHandleAxis = 4;
			m_aInstHandleDataArray.Add(pHandleWidth);
		}
		break;
	}
}

bool TInstRenderDataAIRegionHandler::OnHandleUpdate(TInstHandleData* pInstHandleData) // STUB: SHH 0x106b9b80 // 1341/1350: frame 0xd4 vs 0xd8 shifts HINTBOUND_Box temps by 4 bytes across -0x80 boundary.
{
	switch (m_pRegion->GetBoundType())
	{
	case HINTBOUND_Cylinder:
		{
			TInstRenderDataCylinder* pCyl = rtti_cast<TInstRenderDataCylinder>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pRegion->SetRadius(MathMin(MathMax(1.0f, pHandle->m_vPosition.Length()), 1.0e38f));
					pCyl->radius = m_pRegion->GetRadius();
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pRegion->SetHeight(MathMin(MathMax(1.0f, pHandle->m_vPosition.y), 1.0e38f));
					pCyl->v2.y = m_pRegion->GetHeight();
				}
				break;
			}
		}
		break;
	case HINTBOUND_Box:
		{
			TInstRenderDataBox* pBox = rtti_cast<TInstRenderDataBox>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pRegion->SetDepth(MathMin(MathMax(1.0f, (float)(pHandle->m_vPosition.x * 2.0)), 1.0e38f));
					pBox->vSize.x = m_pRegion->GetDepth();
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pRegion->SetHeight(MathMin(MathMax(1.0f, pHandle->m_vPosition.y), 1.0e38f));
					pBox->vSize.y = m_pRegion->GetHeight();
				}
				break;
			case 4:
				{
					TInstHandleDataPosition* pHandle = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pRegion->SetWidth(MathMin(MathMax(1.0f, (float)(pHandle->m_vPosition.z * 2.0)), 1.0e38f));
					pBox->vSize.z = m_pRegion->GetWidth();
				}
				break;
			}
		}
		break;
	}
	return true;
}











































































void IAIHintRegion::RenderDebug() // FUNCTION: SHH 0x106ba0d0
{
	Parent::RenderDebug();

	TVector vMin((float)(-m_fDepth * 0.5), 0.0f, (float)(-m_fWidth * 0.5));
	TVector vMax((float)(m_fDepth * 0.5), m_fHeight, (float)(m_fWidth * 0.5));
	TMatrix4 mWorld(Mtx_GetWorld());

	switch (m_eBoundType)
	{
	case HINTBOUND_Box:
		{
			TBoundBox box;
			box.AddPoint(vMin);
			box.AddPoint(vMax);
			TRnd3DPrim::Box(&mWorld, box, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), true, false, -1);
		}
		break;
	case HINTBOUND_Cylinder:
		TRnd3DPrim::Cylinder(mWorld, m_fWidth, m_fHeight, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 6, 6, true, false, -1);
		break;
	}
}

bool IAIHintRegion::PointInRegion(const TVector& vPoint, float fBloat) // FUNCTION: SHH 0x106ba360
{
	TVector vBoxCorner1((float)(-m_fDepth * 0.5), 0.0f, (float)(-m_fWidth * 0.5));
	TVector vBoxCorner2((float)(m_fDepth * 0.5), m_fHeight, (float)(m_fWidth * 0.5));
	TVector vPointWorld(vPoint);
	const TMatrix4& mBoundWorld = Mtx_GetWorld();
	const TVector& vBoundPos = Mtx_GetPosition();
	TMatrix4 mBoundWorldInv;
	TVector vPointLocal;

	switch (m_eBoundType)
	{
	case HINTBOUND_Box:
		Matrix4Inverse(&mBoundWorldInv, &mBoundWorld);
		vPointLocal = mBoundWorldInv * vPointWorld;
		return (vPointLocal.x >= (vBoxCorner1.x - fBloat) && vPointLocal.x <= (vBoxCorner2.x + fBloat) &&
			vPointLocal.y >= (vBoxCorner1.y - fBloat) && vPointLocal.y <= (vBoxCorner2.y + fBloat) &&
			vPointLocal.z >= (vBoxCorner1.z - fBloat) && vPointLocal.z <= (vBoxCorner2.z + fBloat));
		break;
	case HINTBOUND_Cylinder:
		{
			TVector vPointXZ(vPoint.x, 0.0f, vPoint.z);
			TVector vCylXZ(vBoundPos.x, 0.0f, vBoundPos.z);
			float fDistSq = (vPointXZ - vCylXZ).LengthSquared();
			if (fDistSq > (m_fWidth + fBloat) * (m_fWidth + fBloat))
				return false;
			if (vPoint.y < (vBoundPos.y - fBloat) || vPoint.y > (vBoundPos.y + m_fHeight + fBloat))
				return false;
			return true;
		}
	}

	return false;
}

void IAIHintRegion::GetAABB(TBoundBox& AABB) // FUNCTION: SHH 0x106ba7e0
{
	TVector vBoxCorner1((float)(-m_fDepth * 0.5), 0.0f, (float)(-m_fWidth * 0.5));
	TVector vBoxCorner2((float)(m_fDepth * 0.5), m_fHeight, (float)(m_fWidth * 0.5));
	TVector vCylMin((float)(-m_fWidth * 0.5), 0.0f, (float)(-m_fWidth * 0.5));
	TVector vCylMax((float)(m_fWidth * 0.5), m_fHeight, (float)(m_fWidth * 0.5));
	const TMatrix4& mBoundWorld = Mtx_GetWorld();

	switch (m_eBoundType)
	{
	case HINTBOUND_Box:
		AABB.Reset();
		{
			TVector vCorner1World = mBoundWorld * vBoxCorner1;
			AABB.AddPoint(vCorner1World);
			TVector vCorner2World = mBoundWorld * vBoxCorner2;
			AABB.AddPoint(vCorner2World);
		}
		break;
	case HINTBOUND_Cylinder:
		AABB.Reset();
		AABB.AddPoint(vCylMin);
		AABB.AddPoint(vCylMax);
		break;
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x106bb5f0 ??_EIAIHintRegion@@UAEPAXI@Z
// FUNCTION: SHH 0x106bb630 ??_GTInstRenderDataAIRegionHandler@@UAEPAXI@Z
// FUNCTION: SHH 0x106bb9c0 ??_E?$TScriptDefTemplate@UIAIHintRegion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106bb670 ?CreateInstance@?$TScriptDefTemplate@UIAIHintRegion@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bb7f0 ?GetTypeInfo@?$TScriptDefTemplate@UIAIHintRegion@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106bb820 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAIHintRegion@@@@MAEPAUIInstance@@XZ
