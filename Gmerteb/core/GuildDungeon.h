#pragma once
#include "../../common/define.h"
#include "dungeon.h"

class CGuildDungeon : public CDungeon
{
public:
	CGuildDungeon();
	~CGuildDungeon();

	BOOL IsOpenGuildUnenterPopup();
	void OpenGuild();
	void JoinButtonHandler();
	void ChangeGuildSubTab(int nIndex);	// 2
	void DirectJoinGuild();
	void QuickJoinOnUp();
	void OpenGuildLadderPopup();
	BOOL GetGuildLadderPopupVisible();
	void EnterGuildLadderOnUp();
	UINT_PTR GetGuildLadderInterface();
	UINT_PTR GetGuildPopup();
	void CloseGuildPopup();
	BOOL IsDungeonEnterActive();
	UINT_PTR GetGuildLadderPopupCtrl();
	UINT_PTR CloseGuildLadderPopupCtrl();
	UINT_PTR GetMatchResultCtrl();
	void MatchResultConfirmOnUp();
	UINT_PTR GetGuildLadderPopupSeasonReward();
	void CloseSeasonRewardPopup();
};

extern CGuildDungeon g_GuildDungeon;