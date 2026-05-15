#pragma once
#include "../../common/define.h"

class CCreateCharacter
{
public:
	CCreateCharacter();
	~CCreateCharacter();

public:
	BOOL IsOpenExistNickName();
	void CloseLobbyPopup();
	void CreateCharacter(E_JobType nJobType, WCHAR* szCharName);
	void ClickCreateCharacter();
	BOOL IsOpenRaceSelect();
	UINT_PTR GetRaceCreateReturnBtn();
	void CloseRaceSelect();
	void SelectRace(E_JobType nJobType);
	void CheckRecaptchaCharacterCreate();
	UINT_PTR GetBurningCharacterPopup();
	void ConfirmBurningCharacter();
	void CancelBurningCharacter();
	E_RaceType GetRaceType(E_JobType nJobType);

	// Screen Mode
	int GetRaceUIIndexByRaceType(E_RaceType nRaceType);
	int GetJobPageIndex(E_JobType nJobType);
	GamePos GetJobPosInPage(E_JobType nJobType);
	void SelectRaceByUI(E_RaceType nRaceType);
	void MakeRandomCostume();
	void MoveJobPage();
	void CreateCharacterBtnClick();
	void ConfirmCreateCharacter(E_RaceType nType);
	void CreateCharacterAfterNickName(E_RaceType nType);
};

extern CCreateCharacter g_CreateCharacter;
