#pragma once
#include "../../common/define.h"

class CPyramidDungeon : public CDungeon
{
public:
	CPyramidDungeon();
	~CPyramidDungeon();

public:
	BOOL IsOpenEnterWindow();
	BOOL IsInDungeon();
	BOOL IsHuntFinish();

	void OpenDungeon();
	void CloseDungeon();
	BOOL SelectDifficulty(E_NetPyramid_Difficulty nDifficulty);
	void EnterWaitRoom();
	void EnterDungeon();
	void Finish();

private:
	UINT_PTR GetNetPyramidField();
	UINT_PTR GetNetPyramidControl();
	UINT_PTR GetNetPyramidPanelField();
	UINT_PTR GetResultPopupField();
};

extern CPyramidDungeon g_PyramidDungeon;