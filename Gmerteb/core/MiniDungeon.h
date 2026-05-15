#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CMiniDungeon : public CDungeon
{
public:
	CMiniDungeon();
	~CMiniDungeon();

public:
	DWORD GetFreeTicketCount();
	DWORD GetInitFreeTicketCount();
	void SetFreeTicketCount();
	DWORD GetTicketCount();
	BOOL IsInDungeon();
	BOOL IsEnoughTicket(DWORD dwTicketCount, E_Mini_DG_PlayTime nPlayTime);

	BOOL IsOpenEnterWindow();
	void OpenDungeon();
	BOOL SetPlayTime(E_Mini_DG_PlayTime nPlayTime);
	BOOL IsSelectedItemExist();
	BOOL SetMonsterStage(BOOL bManual = FALSE);
	BOOL SetBooster(E_Mini_DG_Booster nBooster);
	void ClickEnterButton();

	UINT_PTR GetEnterPopupCtrl();

	BOOL IsOpenConfirmWindow();
	BOOL CheckDutySkip();
	void ClickConfirmButton();
	void ClickRetryConfirmButton();

	void ClickReviveButton();

	UINT_PTR GetMiniDungeonResultPopup();
	BOOL IsOpenResultWindow();
	void ClickExitButton();
	void ClickRetryButton();

	BOOL IsOpenContinueWindow();
	void ClickContinueButton();

	void ClickGoOutButton();
	UINT_PTR GetMiniEnterControl();
	void CloseMiniDungeonPopup();
	UINT_PTR GetNewMiniPopupControl();
private:
	UINT_PTR GetMiniDungeonProperty();
	UINT_PTR GetMiniEnterField();
};

extern CMiniDungeon g_MiniDungeon;