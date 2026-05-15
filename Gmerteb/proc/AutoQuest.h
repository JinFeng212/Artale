#pragma once

#include "../../common/define.h"
#include "../core/Quest.h"

#define ANSI_STR_85_HANDI_QUEST_NAME	"Epic0285"
#define ANSI_STR_85_HANDI_QUEST_NAME_2	"Sleepywood_039"


enum E_AUTO_QUEST_STATUS
{
	EAQS_Decide,
	EAQS_Select,
	EAQS_Talk_Npc,
	EAQS_Reward,
	EAQS_DirectMove,
	EAQS_CrystalGarden,
	EAQS_CommonAlert,
};

class CAutoQuest
{
public:
	CAutoQuest();
	~CAutoQuest();

public:
	void InitStatus();
	BOOL IsExistQuest();
	BOOL OnProc();

private:
	void CheckFault();

private:
	E_AUTO_QUEST_STATUS	m_nStatus;
	PQuestInfo m_pCurQuestInfo;
	QWORD m_dwQuestStartTick;
};

extern CAutoQuest g_AutoQuest;