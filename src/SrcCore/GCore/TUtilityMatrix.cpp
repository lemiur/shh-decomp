#include "TUtilityMatrix.h"
#include "ICharacter.h"
#include "StdMathTransform.h"





TMatrix4 TUtilityMatrix::GetCharJointMtx() const // STUB: SHH 0x10894ab0 // Needs the skeleton bone world transform accessor.
{
	// Needs the skeleton bone world transform accessor.
	return TMatrix4(true);








}

TMatrix4 TUtilityMatrix::GetCharMtx() const // FUNCTION: SHH 0x10894b70
{
	TMatrix4 mat(true);
	if (m_pChar)
		mat = m_pChar->Mtx_GetWorld();
	return mat;

}

TMatrix4 TUtilityMatrix::GetCharMtxWithCamPitch() const // STUB: SHH 0x10894bf0 // Needs camera pitch and character orientation composition.
{
	// Needs camera pitch and character orientation composition.
	return TMatrix4(true);



























}

TMatrix4 TUtilityMatrix::GetObjMtx() const // FUNCTION: SHH 0x10894f40
{
	TMatrix4 mat(true);
	if (m_pObj)
		mat = m_pObj->Mtx_GetWorld();
	return mat;

}

TMatrix4 TUtilityMatrix::GetRootMtx() const // FUNCTION: SHH 0x10894fc0
{
	TMatrix4 mat(true);
	if (m_pRootMtx)
		mat = m_pRootMtx->Mtx_GetWorld();
	return mat;

}


void TUtilityMatrix::SetObject(const IObject* pNewObj) // STUB: SHH 0x10895030 // Needs the transform mode, joint matrix, or camera pitch calculation.
{






















}

void TUtilityMatrix::SetCharacter(const ICharacter* pNewChar) // STUB: SHH 0x10895220 // Needs the transform mode, joint matrix, or camera pitch calculation.
{



























}

void TUtilityMatrix::SetObjectAndCharacter(const IObject* pNewObj, const ICharacter* pNewChar) // STUB: SHH 0x10895470 // Needs the transform mode, joint matrix, or camera pitch calculation.
{






















}

void TUtilityMatrix::SetCharacterAndJoint(const ICharacter* pNewChar, const int nJointID) // STUB: SHH 0x10895600 // Needs the transform mode, joint matrix, or camera pitch calculation.
{


















}

void TUtilityMatrix::StoreRelative(const TMatrix4& rootMtx, const TMatrix4& wldMtx) // FUNCTION: SHH 0x10895780
{
	TMatrix4 inverse;
	Matrix4Inverse(&inverse, &rootMtx);
	m_mtx = wldMtx * inverse;



}

void TUtilityMatrix::StoreAsCharacterJointRelative(const TMatrix4& charJointRelMtx, const ICharacter* pChar, const int nJointID) // FUNCTION: SHH 0x108957f0
{
	m_pChar = const_cast<ICharacter*>(pChar);
	m_nJointID = nJointID;
	m_mtx = charJointRelMtx;
	m_eMode = CHAR_JOINT_REL_MTX;














}

void TUtilityMatrix::StoreAsCharacterRelative(const TMatrix4& charRelMtx, const ICharacter* pChar) // FUNCTION: SHH 0x10895860
{
	m_pChar = const_cast<ICharacter*>(pChar);
	m_mtx = charRelMtx;
	m_eMode = CHAR_REL_MTX;
}

void TUtilityMatrix::StoreAsCharacterRelativeWithCamPitch(const TMatrix4& camcharRelMtx, const ICharacter* pChar, const IObject* pCam) // STUB: SHH 0x108958d0 // Needs the transform mode, joint matrix, or camera pitch calculation.
{




}

void TUtilityMatrix::StoreAsObjectRelative(const TMatrix4& objRelMtx, const IObject* pObj) // FUNCTION: SHH 0x10895970
{
	m_pObj = const_cast<IObject*>(pObj);
	m_mtx = objRelMtx;
	m_eMode = OBJ_REL_MTX;
}

void TUtilityMatrix::StoreAsMatrixRelative(const TMatrix4& roolRelMtx, const TUtilityMatrix* pRootMtx) // FUNCTION: SHH 0x108959e0
{
	m_pRootMtx = const_cast<TUtilityMatrix*>(pRootMtx);
	m_mtx = roolRelMtx;
	m_eMode = MATRIX_REL_MTX;
}

void TUtilityMatrix::StoreAsWorldRelative(const TMatrix4& wldMtx) // FUNCTION: SHH 0x10895a20
{
	m_mtx = wldMtx;
	m_eMode = WORLD_MTX;
}

void TUtilityMatrix::ConvertToMode(const ENUM_MATRIX_MODE, const ICharacter*, const int, const IObject*, const TUtilityMatrix*) // STUB: SHH 0x10895a50 // Needs the transform mode, joint matrix, or camera pitch calculation.
{

























}

void TUtilityMatrix::ConvertToObjectRelative(const IObject* pNewObj) // STUB: SHH 0x10895b00 // Needs the transform mode, joint matrix, or camera pitch calculation.
{
















}

void TUtilityMatrix::ConvertToCharacterRelative(const ICharacter* pNewChar) // STUB: SHH 0x10895c20 // Needs the transform mode, joint matrix, or camera pitch calculation.
{















}

void TUtilityMatrix::ConvertToCharacterRelativeWithCamPitch(const ICharacter* pNewChar, const IObject* pNewCam) // STUB: SHH 0x10895d60 // Needs the transform mode, joint matrix, or camera pitch calculation.
{
















}

void TUtilityMatrix::ConvertToCharacterJointRelative(const ICharacter* pNewChar, const int nJointID) // STUB: SHH 0x10895f20 // Needs the transform mode, joint matrix, or camera pitch calculation.
{
















}

void TUtilityMatrix::ConvertToMatrixRelative(const TUtilityMatrix* pNewRootMtx) // STUB: SHH 0x10896080 // Needs the transform mode, joint matrix, or camera pitch calculation.
{















}

void TUtilityMatrix::ConvertToWorldRelative() // FUNCTION: SHH 0x10896140
{
	// Retail stores the new mode in both mode fields.
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	if (m_eMode != WORLD_MTX)
		m_mtx = Mtx_GetWorld();
	m_eMode = WORLD_MTX;
	m_eLastMode = m_eMode;




}

void TUtilityMatrix::RestoreToLastMode() // FUNCTION: SHH 0x108961a0
{
	// Retail overwrites the saved mode after conversion without reading it (R36).
	ENUM_MATRIX_MODE eLastMode = m_eMode;


	ConvertToMode(m_eLastMode, m_pChar, m_nJointID, m_pObj, m_pRootMtx);
	eLastMode = m_eMode;





}


TMatrix4 TUtilityMatrix::Mtx_GetWorld() const // STUB: SHH 0x10896210 // Needs the original switch lowering and matrix return-temporary shape.
{
	if (m_eMode == WORLD_MTX)
	{
		return m_mtx;
	}

	TMatrix4 rootMtx(true);



	switch (m_eMode)
	{
	case CHAR_REL_MTX:
		rootMtx = GetCharMtx();
		break;
	case CHAR_REL_WITH_CAM_PITCH_MTX:
		rootMtx = GetCharMtxWithCamPitch();
		break;
	case OBJ_REL_MTX:
		rootMtx = GetObjMtx();
		break;
	case CHAR_JOINT_REL_MTX:
		rootMtx = GetCharJointMtx();
		break;
	case MATRIX_REL_MTX:
		rootMtx = GetRootMtx();
		break;
	}
	TMatrix4 worldMtx = m_mtx * rootMtx;
	return worldMtx;
}

void TUtilityMatrix::Copy(const TUtilityMatrix& src) // FUNCTION: SHH 0x108963d0
{
	m_mtx = src.m_mtx;
	m_eMode = src.m_eMode;
	m_eLastMode = src.m_eLastMode;
	m_pObj = src.m_pObj;
	m_pChar = src.m_pChar;
	m_pRootMtx = src.m_pRootMtx;
	m_nJointID = src.m_nJointID;
	m_ePitchComponent = src.m_ePitchComponent;




}
