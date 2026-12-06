#ifndef SHV_IINVESTIGATIONFOCUSSTATE_PLACE_H
#define SHV_IINVESTIGATIONFOCUSSTATE_PLACE_H

#include "SHV_IInvestigationFocusStates.h"
#include "../../SrcCore/GCore/GSound.h"

struct IWeapon;

struct IInvestigationFocusState_Place : public IInvestigationFocusState
{
	IInvestigationFocusState_Place();
	virtual void Init();
	virtual void StartState();
	virtual void NextState(TInvestigationInputEnum input);
	virtual bool ProcessInterrupt() { return false; } // FUNCTION: SHH 0x10e6eca0
	virtual void ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool IsDone();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual bool CheckForExternalActions() { return false; } // FUNCTION: SHH 0x10e6ecb0
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input);
	virtual bool DoesThisInputActivateThisFocusPoint();
	virtual void Remove_AllMessageTIDs();
	bool PlaceItem(IInstancePtr<IWeapon>);
	bool PlaceItemImmediate(IInstancePtr<IWeapon>);
	bool IsItemPlaced();
	bool ExpectedItem(IInstancePtr<IWeapon>);
	bool AcceptableItem(IInstancePtr<IWeapon>);
	TArray<IInstancePtr<IObject> >& GetTakeTriggers() { return m_dTakeTriggers; }
	TString m_takeSound;
private:
	TString m_tsExpectedObject;
	TArray<TString> m_dtsAcceptableObjects;
	bool m_bHoldInHand;
	unsigned int m_eTakeMode;
	TString m_placeSound;
	TArray<IInstancePtr<IObject> > m_dTakeTriggers;
	TIDString m_tidPlace;
	TIDString m_tidBadItem;
	bool m_bExpectedItemIsPlaced;
	IInstancePtr<IObject> m_pQueuedObject;
	GSound m_SndPlace;
	enum TPlaceStateEnum
	{
		PLACE_AVAILABLE = 0,
		PLACE_OFFER_INVENTORY = 1,
		PLACE_OFFER_INVENTORY_2 = 2,
		PLACE_AWAIT_INVENTORY_SELECTION = 3,
		PLACE_UNACCEPTABLE_ITEM_1 = 4,
		PLACE_UNACCEPTABLE_ITEM_2 = 5,
		PLACE_OBJECT_WAS_PLACED = 6,
		PLACE_START_PLACEMENT_ACTION = 7,
		PLACE_DELAY_WHILE_BEING_PLACED = 8,
		PLACE_ITEM = 9,
		PLACE_CONVERT_TO_TAKE = 10,
		PLACE_DONE = 11,
	};
	enum TTakeModeEnum
	{
		DONT_TAKE = 0,
		TAKE_ALWAYS = 1,
		TAKE_UNTIL_EXPECTED = 2,
	};
	IInvestigationFocusState_Place::TPlaceStateEnum m_eState;
	void Display_BadItemTID();
};

#endif
