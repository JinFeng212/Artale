#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CCookingDungeon : public CDungeon
{
public:
	CCookingDungeon();
	~CCookingDungeon();

public:
	BOOL IsOpenEnterWindow();
	void OpenDungeon(int nCookingIdx);

	void SelectCookingArrowBtnOnUp();
	void SelectCookingArrowLeftBtnOnUp();
	void CloseDungeon();
	BOOL IsInDungeon();
	void EnterDungeon();
	BOOL IsHuntFinish();
	void OpenCookingDungeon();

	void SetToggleCooking();
	void SelectCookngredient(int nIdx);
	BOOL IsCookingRewardAvailable();
	void OpenReselectPopup();
	int GetCurrentCookIndex();
	void SelectCookingInfo(int nCookIndex);
	void ConfirmReselectCook();
	void AcceptReward();
	void Finish();
	UINT_PTR GetCookingDungeonField();
	UINT_PTR GetCookingDungeonCtrl();
	UINT_PTR GetDeungeonInterfaceCtrl();
	BOOL IsSelectCookingVisible();
	BOOL SelectInterfaceCooking();
	void ConfirmSelectCooking();
private:
};

extern CCookingDungeon g_CookingDungeon;