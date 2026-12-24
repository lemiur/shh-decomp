#include "TUtilityMatrix.h"
#include "ICharacter.h"
#include "StdMathTransform.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "SceneBoneAnimAPI.h"
#include "VariableOperationNames.h"

// Returns the world matrix of the character's joint, or the identity if character, mesh or joint is missing.
TMatrix4 TUtilityMatrix::GetCharJointMtx() const // FUNCTION: SHH 0x10894ab0
{
	TMatrix4 mat(true);
	if (m_pChar && m_pChar->m_pMesh && m_nJointID != -1)
	{




		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pChar->m_pMesh->GetSkelInst(), m_nJointID, mat);
	}

	return mat;
}
// Returns the character's world matrix, or the identity if there is no character.
TMatrix4 TUtilityMatrix::GetCharMtx() const // FUNCTION: SHH 0x10894b70
{
	TMatrix4 mat(true);
	if (m_pChar)
		mat = m_pChar->Mtx_GetWorld();
	return mat;

}
// Returns the character's matrix with the pitch of the camera object, or the identity if either is missing.
TMatrix4 TUtilityMatrix::GetCharMtxWithCamPitch() const // FUNCTION: SHH 0x10894bf0
{
	TMatrix4 mat(true);
	if (m_pChar && m_pObj)
	{
		TMatrix4 charmtx;
		TMatrix4 cammtx;
		charmtx = m_pChar->Mtx_GetWorld();
		cammtx = m_pObj->Mtx_GetWorld();

		if (m_ePitchComponent == GET_PITCH_WITH_CAM_Z_VECTOR)
		{
			mat.rz = cammtx.rz;
			mat.rx = charmtx.rx;
			mat.ry = mat.rz % mat.rx;
			mat.ry.Normalize();
			mat.rx = mat.ry % mat.rz;
			mat.rx.Normalize();
		}
		else if (m_ePitchComponent == GET_PITCH_WITH_CAM_Y_VECTOR)
		{
			mat.rz = charmtx.rz;
			mat.ry = cammtx.ry;
			mat.rx = mat.ry % mat.rz;
			mat.rx.Normalize();
			mat.rz = mat.rx % mat.ry;
			mat.rz.Normalize();
		}
		mat.rl = charmtx.rl;
	}
	return mat;
}
// Returns the object's world matrix, or the identity if there is no object.
TMatrix4 TUtilityMatrix::GetObjMtx() const // FUNCTION: SHH 0x10894f40
{
	TMatrix4 mat(true);
	if (m_pObj)
		mat = m_pObj->Mtx_GetWorld();
	return mat;

}
// Returns the world matrix of the root matrix, or the identity if there is none.
TMatrix4 TUtilityMatrix::GetRootMtx() const // FUNCTION: SHH 0x10894fc0
{
	TMatrix4 mat(true);
	if (m_pRootMtx)
		mat = m_pRootMtx->Mtx_GetWorld();
	return mat;

}

// Changes the object. A matrix that was relative to the old one becomes a world matrix at the same place.
void TUtilityMatrix::SetObject(const IObject* pNewObj) // FUNCTION: SHH 0x10895030
{
	if (m_pObj != 0 && (m_eMode == OBJ_REL_MTX || m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX))
		ConvertToWorldRelative();
	else if (m_pObj != 0 && m_pChar != 0 && m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX)
		ConvertToWorldRelative();

	m_pObj = const_cast<IObject*>(pNewObj);

	if (m_pObj != 0 && m_eMode == OBJ_REL_MTX)
	{
		TMatrix4 camMtx = GetObjMtx();
		StoreRelative(camMtx, m_mtx);
	}
	else if (m_pObj != 0 && m_pChar != 0 && m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX)
	{
		TMatrix4 charMtx = GetCharMtxWithCamPitch();
		StoreRelative(charMtx, m_mtx);
	}





}
// Changes the character. If the matrix was relative to the old one, it becomes a world matrix instead.
void TUtilityMatrix::SetCharacter(const ICharacter* pNewChar) // FUNCTION: SHH 0x10895220
{
	if (m_pChar != 0 && (m_eMode == CHAR_REL_MTX || m_eMode == CHAR_JOINT_REL_MTX))
		ConvertToWorldRelative();
	else if (m_pObj != 0 && m_pChar != 0 && m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX)
		ConvertToWorldRelative();

	m_pChar = const_cast<ICharacter*>(pNewChar);

	if (m_pChar != 0 && m_eMode == CHAR_REL_MTX)
	{
		TMatrix4 charMtx = GetCharMtx();
		StoreRelative(charMtx, m_mtx);
	}
	else if (m_pChar != 0 && m_eMode == CHAR_JOINT_REL_MTX)
	{
		TMatrix4 jointMtx = GetCharJointMtx();
		StoreRelative(jointMtx, m_mtx);
	}
	else if (m_pObj != 0 && m_pChar != 0 && m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX)
	{
		TMatrix4 charMtx = GetCharMtxWithCamPitch();
		StoreRelative(charMtx, m_mtx);
	}




}
// Changes the object or the character, whichever the matrix is relative to, or else just the character.
void TUtilityMatrix::SetObjectAndCharacter(const IObject* pNewObj, const ICharacter* pNewChar) // FUNCTION: SHH 0x10895470
{
	if (m_pObj != 0 && m_eMode == OBJ_REL_MTX)
	{
		SetObject(pNewObj);
		return;
	}
	else if (m_pChar != 0 && (m_eMode == CHAR_REL_MTX || m_eMode == CHAR_JOINT_REL_MTX))
	{
		SetCharacter(pNewChar);
		return;
	}
	else if (m_pObj != 0 && m_pChar != 0 && m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX)
		ConvertToWorldRelative();

	m_pChar = const_cast<ICharacter*>(pNewChar);

	if (m_pObj != 0 && m_pChar != 0 && m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX)
	{
		TMatrix4 charMtx = GetCharMtxWithCamPitch();
		StoreRelative(charMtx, m_mtx);
	}

}
// Changes character and joint. A matrix relative to the old ones becomes a world one, except with cam pitch.
void TUtilityMatrix::SetCharacterAndJoint(const ICharacter* pNewChar, const int nJointID) // FUNCTION: SHH 0x10895600
{
	if (m_pChar != 0 && (m_eMode == CHAR_REL_MTX || m_eMode == CHAR_JOINT_REL_MTX))
		ConvertToWorldRelative();

	m_pChar = const_cast<ICharacter*>(pNewChar);
	m_nJointID = nJointID;

	if (m_pChar != 0 && m_eMode == CHAR_REL_MTX)
	{
		TMatrix4 charMtx = GetCharMtx();
		StoreRelative(charMtx, m_mtx);
	}
	else if (m_pChar != 0 && m_eMode == CHAR_JOINT_REL_MTX)
	{
		TMatrix4 jointMtx = GetCharJointMtx();
		StoreRelative(jointMtx, m_mtx);
	}

}
// Stores a world matrix as relative to a root matrix. The mode has to be set separately.
void TUtilityMatrix::StoreRelative(const TMatrix4& rootMtx, const TMatrix4& wldMtx) // FUNCTION: SHH 0x10895780
{
	TMatrix4 inverse;
	Matrix4Inverse(&inverse, &rootMtx);
	m_mtx = wldMtx * inverse;



}
// Stores a matrix that is already relative to a character's joint.
void TUtilityMatrix::StoreAsCharacterJointRelative(const TMatrix4& charJointRelMtx, const ICharacter* pChar, const int nJointID) // FUNCTION: SHH 0x108957f0
{
	m_pChar = const_cast<ICharacter*>(pChar);
	m_nJointID = nJointID;
	m_mtx = charJointRelMtx;
	m_eMode = CHAR_JOINT_REL_MTX;














}
// Stores a matrix that is already relative to a character.
void TUtilityMatrix::StoreAsCharacterRelative(const TMatrix4& charRelMtx, const ICharacter* pChar) // FUNCTION: SHH 0x10895860
{
	m_pChar = const_cast<ICharacter*>(pChar);
	m_mtx = charRelMtx;
	m_eMode = CHAR_REL_MTX;
}
// Stores a matrix that is already relative to a character with the pitch of a camera.
void TUtilityMatrix::StoreAsCharacterRelativeWithCamPitch(const TMatrix4& camcharRelMtx, const ICharacter* pChar, const IObject* pCam) // FUNCTION: SHH 0x108958d0
{
	m_pChar = const_cast<ICharacter*>(pChar);
	m_pObj = const_cast<IObject*>(pCam);
	m_mtx = camcharRelMtx;
	m_eMode = CHAR_REL_WITH_CAM_PITCH_MTX;
}
// Stores a matrix that is already relative to an object.
void TUtilityMatrix::StoreAsObjectRelative(const TMatrix4& objRelMtx, const IObject* pObj) // FUNCTION: SHH 0x10895970
{
	m_pObj = const_cast<IObject*>(pObj);
	m_mtx = objRelMtx;
	m_eMode = OBJ_REL_MTX;
}
// Stores a matrix that is already relative to another utility matrix. Only a pointer to that one is kept.
void TUtilityMatrix::StoreAsMatrixRelative(const TMatrix4& roolRelMtx, const TUtilityMatrix* pRootMtx) // FUNCTION: SHH 0x108959e0
{
	m_pRootMtx = const_cast<TUtilityMatrix*>(pRootMtx);
	m_mtx = roolRelMtx;
	m_eMode = MATRIX_REL_MTX;
}
// Stores a world matrix, relative to nothing.
void TUtilityMatrix::StoreAsWorldRelative(const TMatrix4& wldMtx) // FUNCTION: SHH 0x10895a20
{
	m_mtx = wldMtx;
	m_eMode = WORLD_MTX;
}
// Makes the matrix relative to something else without moving it in the world. The old mode is not kept.
void TUtilityMatrix::ConvertToMode(const ENUM_MATRIX_MODE eMode, const ICharacter* pNewChar, const int nJointID, const IObject* pNewObj, const TUtilityMatrix* pNewRootMtx) // FUNCTION: SHH 0x10895a50
{
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	switch (eMode)
	{
	case WORLD_MTX:
		ConvertToWorldRelative();
		break;
	case CHAR_REL_MTX:
		ConvertToCharacterRelative(pNewChar);
		break;
	case CHAR_REL_WITH_CAM_PITCH_MTX:
		ConvertToCharacterRelativeWithCamPitch(pNewChar, pNewObj);
		break;
	case CHAR_JOINT_REL_MTX:
		ConvertToCharacterJointRelative(pNewChar, nJointID);
		break;
	case OBJ_REL_MTX:
		ConvertToObjectRelative(pNewObj);
		break;
	case MATRIX_REL_MTX:
		ConvertToMatrixRelative(pNewRootMtx);
		break;
	}
	m_eLastMode = m_eMode;


}
// Makes the matrix relative to an object without moving it in the world.
void TUtilityMatrix::ConvertToObjectRelative(const IObject* pNewObj) // FUNCTION: SHH 0x10895b00
{
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	if (m_eMode == WORLD_MTX)
	{
		m_pObj = const_cast<IObject*>(pNewObj);
		TMatrix4 camMtx = GetObjMtx();
		TMatrix4 wldMtx = m_mtx;
		StoreRelative(camMtx, wldMtx);
		m_eMode = OBJ_REL_MTX;
	}
	else
	{
		ConvertToWorldRelative();
		ConvertToObjectRelative(pNewObj);
		m_eLastMode = m_eMode;
	}

}
// Makes the matrix relative to a character without moving it in the world, unless it already is.
void TUtilityMatrix::ConvertToCharacterRelative(const ICharacter* pNewChar) // FUNCTION: SHH 0x10895c20
{
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	if (m_eMode == CHAR_REL_MTX && m_pChar == pNewChar) return;
	if (m_eMode == WORLD_MTX)
	{
		m_pChar = const_cast<ICharacter*>(pNewChar);
		TMatrix4 charMtx = GetCharMtx();
		TMatrix4 wldMtx = m_mtx;
		StoreRelative(charMtx, wldMtx);
		m_eMode = CHAR_REL_MTX;
	}
	else
	{
		ConvertToWorldRelative();
		ConvertToCharacterRelative(pNewChar);
		m_eLastMode = m_eMode;
	}
}
// Makes the matrix relative to a character with a camera's pitch, without moving it in the world.
void TUtilityMatrix::ConvertToCharacterRelativeWithCamPitch(const ICharacter* pNewChar, const IObject* pNewCam) // FUNCTION: SHH 0x10895d60
{
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	if (m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX && m_pObj == pNewCam && pNewChar == m_pChar) return;
	if (m_eMode == WORLD_MTX)
	{
		m_pChar = const_cast<ICharacter*>(pNewChar);
		m_pObj = const_cast<IObject*>(pNewCam);
		TMatrix4 charcamMtx = GetCharMtxWithCamPitch();
		TMatrix4 wldMtx = m_mtx;
		StoreRelative(charcamMtx, wldMtx);
		m_eMode = CHAR_REL_WITH_CAM_PITCH_MTX;
	}
	else
	{
		ConvertToWorldRelative();
		ConvertToCharacterRelativeWithCamPitch(pNewChar, pNewCam);
		m_eLastMode = m_eMode;
	}
}
// Makes the matrix relative to a character's joint without moving it in the world, unless it already is.
void TUtilityMatrix::ConvertToCharacterJointRelative(const ICharacter* pNewChar, const int nJointID) // FUNCTION: SHH 0x10895f20
{
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	if (m_eMode == CHAR_JOINT_REL_MTX && nJointID == m_nJointID && m_pChar == pNewChar) return;
	if (m_eMode == WORLD_MTX)
	{
		m_pChar = const_cast<ICharacter*>(pNewChar);
		m_nJointID = nJointID;
		TMatrix4 charjointMtx = GetCharJointMtx();
		TMatrix4 wldMtx = m_mtx;
		StoreRelative(charjointMtx, wldMtx);
		m_eMode = CHAR_JOINT_REL_MTX;
	}
	else
	{
		ConvertToWorldRelative();
		ConvertToCharacterJointRelative(pNewChar, nJointID);
		m_eLastMode = eOldMode;
	}
}
// Makes the matrix relative to another utility matrix without moving it in the world.
void TUtilityMatrix::ConvertToMatrixRelative(const TUtilityMatrix* pNewRootMtx) // FUNCTION: SHH 0x10896080
{
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	if (m_eMode == WORLD_MTX)
	{
		m_pRootMtx = const_cast<TUtilityMatrix*>(pNewRootMtx);
		TMatrix4 rootMtx = GetRootMtx();
		TMatrix4 wldMtx = m_mtx;
		StoreRelative(rootMtx, wldMtx);
		m_eMode = MATRIX_REL_MTX;
	}
	else
	{
		ConvertToWorldRelative();
		ConvertToMatrixRelative(pNewRootMtx);
		m_eLastMode = m_eMode;
	}
}
// Turns the matrix into a world matrix at the same place. The old mode is not remembered.
void TUtilityMatrix::ConvertToWorldRelative() // FUNCTION: SHH 0x10896140
{
	// Retail stores the new mode in both mode fields.
	ENUM_MATRIX_MODE eOldMode = m_eMode;
	if (m_eMode != WORLD_MTX)
		m_mtx = Mtx_GetWorld();
	m_eMode = WORLD_MTX;
	m_eLastMode = m_eMode;




}
// Converts to m_eLastMode. Most conversions set that to the current mode, so this often changes nothing.
void TUtilityMatrix::RestoreToLastMode() // FUNCTION: SHH 0x108961a0
{
	// Retail overwrites the saved mode after conversion without reading it (R36).
	ENUM_MATRIX_MODE eLastMode = m_eMode;


	ConvertToMode(m_eLastMode, m_pChar, m_nJointID, m_pObj, m_pRootMtx);
	eLastMode = m_eMode;





}

// Returns the matrix in world space, based on where its character, object or root matrix is now.
TMatrix4 TUtilityMatrix::Mtx_GetWorld() const // FUNCTION: SHH 0x10896210
{
	if (m_eMode == WORLD_MTX)
	{
		return m_mtx;
	}
	TMatrix4 wldMat;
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
	wldMat = m_mtx * rootMtx;
	return wldMat;
}
// Copies the matrix, its mode and what it is relative to.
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
