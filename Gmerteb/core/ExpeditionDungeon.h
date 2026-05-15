#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CExpeditionDungeon : public CDungeon
{
public:
	CExpeditionDungeon();
	~CExpeditionDungeon();

public:
	BOOL GetBossResultPopup();

	void QuickEnterWaitRoom(UINT_PTR dwBoss, E_ExpeditionDifficulty nDifficulty);

	BOOL IsOpenDungeon();
	void OpenDungeon();
	void CloseEnterPopup();
	void EnterDungeon();
	void ExitDungeon();
	void Revive();
	void Leave();
	BOOL IsInDungeon();
	void EnterOnUp();
	BOOL IsEnterAvailable();
	UINT_PTR GetEnterButton();

	void SelectBoss(int nIndex);
	void SelectMode(int nIndex);
private:

	UINT_PTR GetExpeditionInfoPopupField();
	UINT_PTR GetExpeditionInfoCtrl();
};

extern CExpeditionDungeon g_ExpeditionDungeon;