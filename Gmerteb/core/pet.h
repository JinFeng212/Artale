#pragma once
#include "../../common/define.h"

#define GD_PET_MAX_BUFFSKILL_SLOT	4

typedef struct _stPetInfo
{
	UINT_PTR	dwItemPtr;
	UINT_PTR	dwItemFlyweight;
	BOOL	bIsSuperPet;
	BOOL	bValid;
	DWORD	nUniqueIdx;
	DWORD	nRemainHour;
	BOOL	bAutoHp;
	BOOL	bAutoMp;
	WCHAR	wszEnName[MEDIUM_STRING_LEN];
}PetInfo, *PPetInfo;

class CPet
{
public:
	CPet();
	~CPet();

	int GetBagPetCount() { return m_nBagPetCount; }
	void SetBagPetCount(int nPetCount) { m_nBagPetCount = nPetCount; }
	PPetInfo GetBagPetInfo(int nIdx) { return &m_aryBagPetList[nIdx]; }
	PPetInfo GetFirstUniqPetInfo(BOOL bOnlySuperPet = FALSE);

	DWORD GetPetUniqueIdx(WCHAR* wszEnName);
	int GetDeckPetCount() { return m_nDeckPetCount; }
	PPetInfo GetDeckPet(int nPetIdx) { return &m_aryDeckPetList[nPetIdx]; }

	void RefreshDeckPetList(BOOL bPrint = FALSE);
	void InitBagPetInfo();
	BOOL GetPetFeverbuffEnabled();
	void SetPetFeverbuffEnabled();
	PPetInfo GetBagGroupPetInfo();
	BOOL IsAllPetSuper();
	BOOL IsMountBuffSkillExist();
	BOOL IsGroupSet();
	BOOL IsBagPetExchange(BOOL &bOpenBox);
	void RegistPetToDeck(int nPetNo, UINT_PTR dwItemPtr);
	void UnregisterPetBuffSkill(int nPetSlotIdx, int nSlotIdx);
	void SetBuffskillToPet(int nPetIdx, int nIdx, WORD wBuffskillID);
	void OpenPetPopup(int nPetIdx);
	void ClosePetPopup();
	UINT_PTR GetPetDeckPopup();
	void ResetPetDeck(int nSlotIdx);
	BOOL IsExpirePetExist();
	BOOL IsDefaultPetName(WCHAR* wszPetName);
	BOOL IsDefaultPetEquiped();
	PPetInfo GetUnequipedDefaultPet();
	BOOL SelectHpAutoPotionPercent(int nIdx);
	BOOL IsPetAutoHpPotionSet();
private:
	int m_nBagPetCount;
	PetInfo m_aryBagPetList[GD_MAX_PET_COUNT];

	int m_nDeckPetCount;
	PetInfo m_aryDeckPetList[GD_DECK_PET_COUNT];
};

extern CPet g_Pet;

