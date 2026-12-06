#ifndef TUTILITYMATRIX_H
#define TUTILITYMATRIX_H

#include "IInstancePtr.hpp"
#include "../../Slayer/Standard/StdMathMatrix.h"

enum ENUM_MATRIX_MODE
{
	WORLD_MTX = 0,
	CHAR_REL_MTX = 1,
	CHAR_REL_WITH_CAM_PITCH_MTX = 2,
	CHAR_JOINT_REL_MTX = 3,
	OBJ_REL_MTX = 4,
	CAM_REL_WITH_CHAR_HEADING_MTX = 5,
	MATRIX_REL_MTX = 6,
};

enum ENUM_CAMERA_PITCH_COMPONENT
{
	GET_PITCH_WITH_CAM_Z_VECTOR = 0,
	GET_PITCH_WITH_CAM_Y_VECTOR = 1,
};

struct IObject;
struct ICharacter;
struct TUtilityMatrix
{
	TUtilityMatrix() : m_mtx(true), m_eMode(WORLD_MTX), m_pObj(0), m_pChar(0), m_pRootMtx(0), m_nJointID(-1), m_ePitchComponent(GET_PITCH_WITH_CAM_Y_VECTOR) {}
	~TUtilityMatrix() {}
	void SetObject(const IObject* pNewObj);
	void SetCharacter(const ICharacter* pNewChar);
	void SetObjectAndCharacter(const IObject* pNewObj, const ICharacter* pNewChar);
	void SetCharacterAndJoint(const ICharacter* pNewChar, const int nJointID);
	IObject* GetObject() const { return m_pObj.GetPtr(); }
	ICharacter* GetCharacter() const { return m_pChar.GetPtr(); }
	int GetJoint() const { return m_nJointID; }
	ENUM_MATRIX_MODE GetMode() const { return m_eMode; }
	bool IsUsingCharacter() const { return m_pChar && (m_eMode == CHAR_REL_MTX || m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX || m_eMode == CHAR_JOINT_REL_MTX); } // FUNCTION: SHH 0x10e50710
	bool IsUsingObject() const { return m_pObj && (m_eMode == OBJ_REL_MTX || m_eMode == CHAR_REL_WITH_CAM_PITCH_MTX); }
	bool IsUsingWorldMtx() const { return m_eMode == WORLD_MTX; }
	void SetCurrentRelMtx(TMatrix4& wldMtx) { m_mtx = wldMtx; }
	TMatrix4 GetCurrentRelMtx() const { return m_mtx; }
	void StoreAsCharacterJointRelative(const TMatrix4& charJointRelMtx, const ICharacter* pChar, const int nJointID);
	void StoreAsCharacterRelative(const TMatrix4& charRelMtx, const ICharacter* pChar);
	void StoreAsCharacterRelativeWithCamPitch(const TMatrix4& camcharRelMtx, const ICharacter* pChar, const IObject* pCam);
	void StoreAsObjectRelative(const TMatrix4& objRelMtx, const IObject* pObj);
	void StoreAsMatrixRelative(const TMatrix4& roolRelMtx, const TUtilityMatrix* pRootMtx);
	void StoreAsWorldRelative(const TMatrix4& wldMtx);
	void ConvertToMode(const ENUM_MATRIX_MODE, const ICharacter*, const int, const IObject*, const TUtilityMatrix*);
	void ConvertToObjectRelative(const IObject* pNewObj);
	void ConvertToCharacterRelative(const ICharacter* pNewChar);
	void ConvertToCharacterRelativeWithCamPitch(const ICharacter* pNewChar, const IObject* pNewCam);
	void ConvertToCharacterJointRelative(const ICharacter* pNewChar, const int nJointID);
	void ConvertToMatrixRelative(const TUtilityMatrix* pNewRootMtx);
	void ConvertToWorldRelative();
	void RestoreToLastMode();
	void Tick();
	TMatrix4 Mtx_GetWorld() const;
	TMatrix4 GetCharMtx() const;
	TMatrix4 GetCharMtxWithCamPitch() const;
	TMatrix4 GetCharJointMtx() const;
	TMatrix4 GetObjMtx() const;
	TMatrix4 GetRootMtx() const;
	void Copy(const TUtilityMatrix& src);
private:
	TMatrix4 m_mtx;
	ENUM_MATRIX_MODE m_eMode;
	ENUM_MATRIX_MODE m_eLastMode;
	IInstancePtr<IObject> m_pObj;
	IInstancePtr<ICharacter> m_pChar;
	TUtilityMatrix* m_pRootMtx;
	int m_nJointID;
	ENUM_CAMERA_PITCH_COMPONENT m_ePitchComponent;
	void StoreRelative(const TMatrix4& rootMtx, const TMatrix4& wldMtx);
};

#endif

