#pragma once
#include "../../common/define.h"

#define MAX_QUEST_COUNT		50
#define MAX_THEME_COUNT		150

typedef struct _stQuestInfo
{
	UINT_PTR	dwPtr;
	DWORD	dwId;
	int		nLevel;
	DWORD	dwQuestSubIdx;
	DWORD	dwESort;	// 0 : Epic, 1 : Event, 2 : Normal, 3 : Tutorial
	WCHAR szCode[MEDIUM_STRING_LEN];
} QuestInfo, *PQuestInfo;

typedef struct _stQuestTheme
{
	UINT_PTR dwPtr;
	DWORD dwThemeIndex;
	DWORD dwRecvReward;
	DWORD dwAchieveCount;
	DWORD dwGoalCount;
} QuestTheme, *PQuestTheme;


class CQuest
{
public:
	CQuest();
	~CQuest();

public:
	int GetQuestCount();
	void RefreshQuestInfo(BOOL bPrint);
	QuestInfo* GetFirstQuest(UINT_PTR dwStartPtr);
	QuestInfo* GetFirstValidQuest(DWORD* aryQuestID, int nCount);
	UINT_PTR GetQuestPanel();
	BOOL StartQuest(BOOL bOnlyCheck = FALSE);
	void PlayAutoQuest();
	void StopQuest();
	BOOL IsPlayingQuest();
	UINT_PTR GetCommonAlertPopup();

	void _SelectNext_OnUp();
	UINT_PTR GetQuestDialog();
	UINT_PTR GetQuestDialogCtrl();
	BOOL IsUseAutoAccept();
	int GetQuestAutoState();
	UINT_PTR GetQuestDlgListCtrl();
	DWORD GetStartableQuestCount();
	UINT_PTR GetStartableQuestCtrl(int nIdx);
	void _SelectAccept_OnUp();
	void _SelectLeftAccept_OnUp();
	void _SelectQuest_OnUp(UINT_PTR dwBtnQuest);
	void _SelectComplete_OnUp();
	void _SelectConfirm_OnUp();
	void _SelectSkip_OnUp();
	void _QuestDialog_Close();
	BOOL ClickQuestDialogButton();

	void RewardConfimOnUp();
	BOOL IsQuestRewardPopupDisplayed();
	UINT_PTR GetQuestRewardPopupField();
	UINT_PTR GetQuestRewardPopupCtrl();

	BOOL IsOpenCrystalGarden();
	UINT_PTR ConfirmCrystalGarden();

	BOOL IsOpenCommonAlertPopup();
	BOOL IsQuestMoveCommonAlert();
	void ClickCommonAlertConfirm(BOOL bCancel = FALSE);

	BOOL IsOpenForceTutorialDialog();
	void CloseForceTutorialDialog();

	BOOL RefreshQuestTheme(BOOL bPrint);
	QuestTheme* GetRewardQuestTheme();
	void RewardQuestTheme(DWORD dwThemeIndex);
	void StopQuestNavigation();
	BOOL _QuestPanel_IsFocusNavigation();

private:
	UINT_PTR _Navigation_OpenQuest(UINT_PTR dwQuestInfo);
	BOOL QuestNavigation_get_IsPlaying();
	void GetQuestDialogButtons();
	UINT_PTR GetQuestInfo();

private:
	int		m_nQuestCount;
	QuestInfo	m_aryQuestInfo[MAX_QUEST_COUNT];

	UINT_PTR m_dwNextButton;
	UINT_PTR m_dwAcceptButton;
	UINT_PTR m_dwCompleteButton;
	UINT_PTR m_dwRefuseButton;
	UINT_PTR m_dwConfirmButton;
	UINT_PTR m_dwLeftRefuseButton;
	UINT_PTR m_dwLeftAcceptButton;
	UINT_PTR m_dwSkipButton;

	int			m_nThemeCount;
	QuestTheme	m_aryQuestTheme[MAX_THEME_COUNT];
};

extern CQuest g_Quest;