#pragma once
#include "../../common/define.h"
#include "dungeon.h"

typedef struct stFishData
{
	int	nType;
	int nCurrentIndex;
	UINT_PTR dwFishMove;
	BOOL bIsSpawn;
}FishData, * PFishData;

class CEpisodeDungeon : public CDungeon
{
public:
	CEpisodeDungeon();
	~CEpisodeDungeon();

public:
	BOOL IsOpenEnterWindow();
	void OpenDungeon();

	UINT_PTR GetEpisodeDungeonField();
	UINT_PTR GetEpisodeDungeonCtrl();

	void CloseDungeon();
	BOOL IsInDungeon();
	BOOL ConfirmEpisodeContinue();
	UINT_PTR GetEpisodeClearPopup();
	void EnterDungeon();
	UINT_PTR GetEpisodeDugeonInterface();
	UINT_PTR GetEpisodeDGInterfaceCtrl();
	BOOL IsClearPopupVisible();

	BOOL IsOpenFailPopupDisplayed();
	void ExitInClearPopup();
	void ExitDungeon();

	void SelectStory(int nSelectIdx);
	UINT_PTR GetFirstUnlockedDungeonEpisodeItem();
	int GetEpisodeIndexFromEpisodeItem(UINT_PTR dwEpisodeItem);
	int GetCurSelectStory();
	int GetCurSelectEpisode();
	//void SelectEpisode(int nIdx);
	void SelectEpisode(UINT_PTR qwEpisodeItem);
	BOOL IsPlayDialogAnimation();
	void OnCompleteQuestDialog();
	BOOL IsPlayingAnimation();
	UINT_PTR GetFishDragField();
	UINT_PTR GetFishDragControl();
	void KillFish(UINT_PTR dwFishMove);
	void AddDragData(FishData* pFishData);
};

extern CEpisodeDungeon g_EpisodeDungeon;