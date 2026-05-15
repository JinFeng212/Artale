#pragma once

#include "../../common/define.h"

enum E_PET_EQUIP_STATUS
{
	EPES_None,
	EPES_Decide,
	EPES_OpenPetDeck,
	EPES_OpenPetBox,
	EPES_CheckPet,
	EPES_UnRegisterAllBuff,
	EPES_SetBuff,
	EPES_Enable_Feverbuff,
	EPES_Finish
};

enum E_PET_AUTOPOTION_STATUS
{
	EAPS_Watch,
	EAPS_Open,
	EAPS_Set,
	EAPS_Close
};

class CAutoPet
{
public:
	CAutoPet();
	~CAutoPet();

public:
	WORD GetNextBuffSkillIdx();
	BOOL OnEquipPetProc();
	BOOL OnDefaultPetEquipProc();
	BOOL IsPetEquipFinished() { return m_nStatus == EPES_None; }
	void StartDefaultPetEquip() { m_nStatus = EPES_Decide; }
	void ShowCurStatus();
	BOOL OnPetAutoHpPotionProc();
private:
	E_PET_EQUIP_STATUS m_nPetStatus;
	E_PET_EQUIP_STATUS m_nStatus;
	int	m_nPetIdx;
	int m_nBuffSkillSlotIdx;
	int m_nLastBuffSkillIdx;
	int m_nBuffSlotIdx;

	UINT_PTR	m_dwLastPetCheckTime;
	UINT_PTR	m_dwPetEquipWaitTime;

	E_PET_AUTOPOTION_STATUS m_nAutoPotionStaus;
};

extern CAutoPet g_AutoPet;