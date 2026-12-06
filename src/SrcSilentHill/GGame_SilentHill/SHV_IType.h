#ifndef SHV_ITYPE_H
#define SHV_ITYPE_H

#include "SHV_ICharacterSilentHill.h"
#include "SHV_IAlex.h"
#include "SHV_ISepulcher.h"
#include "../../SrcCore/GCore/GObjects/TMeshInfo.h"

extern TCharacterInformation Info_Alex;
extern TCharacterInformation Info_Elle;
extern TCharacterInformation Info_Sheriff;
extern TCharacterInformation Info_Doctor;
extern TCharacterInformation Info_Curtis;
extern TCharacterInformation Info_Joshua;
extern TCharacterInformation Info_Adam;
extern TCharacterInformation Info_Mayor;
extern TCharacterInformation Info_Judge;
extern TCharacterInformation Info_Lillian;
extern TCharacterInformation Info_Feral;
extern TCharacterInformation Info_AxeHead;
extern TCharacterInformation Info_Lurker;
extern TCharacterInformation Info_Swarm;
extern TCharacterInformation Info_Smog;
extern TCharacterInformation Info_Needler;
extern TCharacterInformation Info_Nurse;
extern TCharacterInformation Info_Order;
extern TCharacterInformation Info_Siam;
extern TCharacterInformation Info_PyramidHead;
extern TCharacterInformation Info_Sepulcher;
extern TCharacterInformation Info_Meatsack;
extern TCharacterInformation Info_BloodBoss;
extern TCharacterInformation Info_Asphyxia;
extern TCharacterInformation Info_Amnion;

struct IElle : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IElle, ICharacterSilentHill, true)
	virtual void DefineControllers();
	IElle() { pBaseInformation = &Info_Elle; }
	virtual bool Init();
	virtual void PreCache();
};

struct ISheriff : public ICharacterSilentHill
{
	INSTANCE_DECLARE(ISheriff, ICharacterSilentHill, true)
	virtual void DefineControllers();
	ISheriff() { pBaseInformation = &Info_Sheriff; }
	virtual bool Init();
	virtual void PreCache();
};

struct IDoctor : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IDoctor, ICharacterSilentHill, true)
	virtual void DefineControllers();
	IDoctor() { pBaseInformation = &Info_Doctor; }
	virtual bool Init();
	virtual void PreCache();
};

struct ICurtis : public ICharacterSilentHill
{
	INSTANCE_DECLARE(ICurtis, ICharacterSilentHill, true)
	virtual void DefineControllers();
	ICurtis() { pBaseInformation = &Info_Curtis; }
	virtual bool Init();
	virtual void PreCache();
};

struct IJoshua : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IJoshua, ICharacterSilentHill, true)
	virtual void DefineControllers();
	IJoshua() { pBaseInformation = &Info_Joshua; }
	virtual bool Init();
	virtual void PreCache();
};

struct IAdam : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IAdam, ICharacterSilentHill, true)
	virtual void DefineControllers();
	IAdam() { pBaseInformation = &Info_Adam; }
};

struct IMayor : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IMayor, ICharacterSilentHill, true)
	virtual void DefineControllers();
	IMayor() { pBaseInformation = &Info_Mayor; }
	virtual bool Init();
	virtual void PreCache();
};

struct IJudge : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IJudge, ICharacterSilentHill, true)
	virtual void DefineControllers();
	IJudge() { pBaseInformation = &Info_Judge; }
	virtual bool Init();
	virtual void PreCache();
};

struct ILillian : public ICharacterSilentHill
{
	INSTANCE_DECLARE(ILillian, ICharacterSilentHill, true)
	virtual void DefineControllers();
	ILillian() { pBaseInformation = &Info_Lillian; }
};

struct INightmareCharacter : public ICharacterSilentHill
{
	INSTANCE_DECLARE(INightmareCharacter, ICharacterSilentHill, false)
	INightmareCharacter() {}
};

struct IFeral : public INightmareCharacter
{
	INSTANCE_DECLARE(IFeral, INightmareCharacter, true)
	virtual void DefineControllers();
	IFeral() { pBaseInformation = &Info_Feral; }
};

struct IAxeHead : public INightmareCharacter
{
	INSTANCE_DECLARE(IAxeHead, INightmareCharacter, true)
	virtual void DefineControllers();
	IAxeHead() { pBaseInformation = &Info_AxeHead; }
};

struct ILurker : public INightmareCharacter
{
	INSTANCE_DECLARE(ILurker, INightmareCharacter, true)
	virtual void DefineControllers();
	ILurker() { pBaseInformation = &Info_Lurker; }
};

struct ISwarm : public INightmareCharacter
{
	INSTANCE_DECLARE(ISwarm, INightmareCharacter, true)
	virtual void DefineControllers();
	ISwarm() { pBaseInformation = &Info_Swarm; }
	virtual bool Init();
};

struct ISmog : public INightmareCharacter
{
	INSTANCE_DECLARE(ISmog, INightmareCharacter, true)
	virtual void DefineControllers();
	ISmog() { pBaseInformation = &Info_Smog; }
};

struct INeedler : public INightmareCharacter
{
	INSTANCE_DECLARE(INeedler, INightmareCharacter, true)
	virtual void DefineControllers();
	INeedler() { pBaseInformation = &Info_Needler; m_bStartOnCeiling = false; }
	virtual bool Movement_Drop(TVector& Movement) { return Movement_DropForCeilingCharacters(Movement); }
	virtual void Prop_Serialize();
	bool m_bStartOnCeiling;
};

struct INurse : public INightmareCharacter
{
	INSTANCE_DECLARE(INurse, INightmareCharacter, true)
	virtual void DefineControllers();
	INurse() { pBaseInformation = &Info_Nurse; }
	virtual bool Init();
	virtual void PreCache();
};

struct IOrder : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IOrder, ICharacterSilentHill, true)
	virtual void DefineControllers();
	IOrder() { pBaseInformation = &Info_Order; }
	virtual bool Init();
	virtual void PreCache();
	virtual void Prop_Serialize();
	TString m_sOrderWeapon;
};

struct ISiam : public INightmareCharacter
{
	INSTANCE_DECLARE(ISiam, INightmareCharacter, true)
	virtual void DefineControllers();
	ISiam() { pBaseInformation = &Info_Siam; }
};

struct IPyramidHead : public INightmareCharacter
{
	INSTANCE_DECLARE(IPyramidHead, INightmareCharacter, true)
	virtual void DefineControllers();
	IPyramidHead() { pBaseInformation = &Info_PyramidHead; }
};

struct IBloodBoss : public INightmareCharacter
{
	INSTANCE_DECLARE(IBloodBoss, INightmareCharacter, true)
	virtual void DefineControllers();
	IBloodBoss() : m_pTriggerCine1(0), m_pTriggerCine2(0) { pBaseInformation = &Info_BloodBoss; m_characterBoundType = BOUND_TYPE_CYLINDER; }
	virtual bool Movement_Drop(TVector& Movement) { return Movement_DropForCeilingCharacters(Movement); }
	virtual void Prop_Serialize();
	IInstancePtr<IObject> m_pTriggerCine1;
	IInstancePtr<IObject> m_pTriggerCine2;
};

struct IAsphyxia : public INightmareCharacter
{
	INSTANCE_DECLARE(IAsphyxia, INightmareCharacter, true)
	virtual void DefineControllers();
	IAsphyxia() : m_pTriggerCine(0) { s_pGlobalAsphyxia = this; pBaseInformation = &Info_Asphyxia; }
	virtual ~IAsphyxia() { s_pGlobalAsphyxia = 0; }
	virtual bool Init();
	virtual void Prop_Serialize();
	static IAsphyxia* GetAsphyxia() { return s_pGlobalAsphyxia; }
	IInstancePtr<IObject> m_pTriggerCine;

private:
	static IAsphyxia* s_pGlobalAsphyxia;
};

struct IAmnion : public INightmareCharacter
{
	INSTANCE_DECLARE(IAmnion, INightmareCharacter, true)
	virtual void DefineControllers();
	IAmnion() : m_pTriggerCine1(0) { pBaseInformation = &Info_Amnion; m_characterBoundType = BOUND_TYPE_CYLINDER; }
	virtual bool Init();
	virtual void Prop_Serialize();
	IInstancePtr<IObject> m_pTriggerCine1;
};

#endif
