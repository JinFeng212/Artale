#pragma once

#include "../../../common/define.h"
#include "../../core/EpisodeDungeon.h"
#include <vector>

enum E_Episode_Dungeon_Status
{
	EEPDS_Decide,
	EEPDS_Open,
	EEPDS_SelectStory,
	EEPDS_SelectEpisode,
	EEPDS_Enter,
	EEPDS_Start,
	EEPDS_Hunt,
	EEPDS_JumpToPos,
	EEPDS_KillFish,
	EEPDS_Exit,
	EEPDS_Finish
};

class CAutoEpisode
{
public:
	CAutoEpisode();
	~CAutoEpisode();

public:
	void InitStatus();
	BOOL IsEnterable(int nChapter = 0);
	BOOL OnProc();
	void RefreshFishList(BOOL bPrint /*= FALSE*/);
private:
	E_Episode_Dungeon_Status	m_nStatus;
	BOOL m_bKilledFish;
	BOOL m_aryIsNoEpisode[2];
	int  m_nStoryIndex;
	int  m_nEpisodeIndex;

	int	m_nMovePortalCount;
	UINT_PTR m_dwDungeonStartTime;

	std::vector<FishData> m_aryPrevFishList;
	std::vector<FishData> m_aryFishList;
};

extern CAutoEpisode g_AutoEpisode;