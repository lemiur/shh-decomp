#ifndef SHV_IDEATHANIMCAMMANAGER_H
#define SHV_IDEATHANIMCAMMANAGER_H

#include "IObject.h"
#include "StdDynArray.h"
#include "StdRTTI.h"

struct ICharacter;















struct TDeathCamSpecification
{
	TDeathCamSpecification(TIDString idsAnimName);
	virtual ~TDeathCamSpecification();

	struct TAvailableCamera
	{
		TAvailableCamera(const char* pszCameraCinName) : m_pszCameraCinName(pszCameraCinName), m_handle(-1) {}
		bool IsObscured(ICharacter* pCharacter);

		const char* m_pszCameraCinName;
		int m_handle;
	};

	void AddCamera(const char* pszCameraCinName);
	bool Play(ICharacter* pCharacter);

	TArray<TAvailableCamera> m_dAvailableCameras;
	TIDString m_idsAnimName;
};
struct IDeathCamAnimManager : public IObject
{
	INSTANCE_DECLARE(IDeathCamAnimManager, IObject, false)

	IDeathCamAnimManager();
	virtual ~IDeathCamAnimManager();
	virtual bool Init();
	bool PlayAppropriateCam(ICharacter* pCharacter);

	TArray<TDeathCamSpecification*> m_dDeathCams;
	bool m_bInitialized;
};

#endif
