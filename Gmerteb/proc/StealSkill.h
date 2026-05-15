#pragma once

#include "../../common/define.h"

#define STEAL_SKILL_BISHOP_MAGIC_GUARD			0x8B2
#define STEAL_SKILL_HERO_UNMANAGED_ANGER		0x76CB
#define STEAL_SKILL_PALADIN_COMBAT_ORDERS		0x8283
#define STEAL_SKILL_BISHOP_ADVANCED_BLESSING	0x8C6

#define	MAIN_STEAL_SKILL_1					STEAL_SKILL_BISHOP_MAGIC_GUARD
#define	MAIN_STEAL_SKILL_2					STEAL_SKILL_HERO_UNMANAGED_ANGER
#define	MAIN_STEAL_SKILL_3					STEAL_SKILL_PALADIN_COMBAT_ORDERS
#define	MAIN_STEAL_SKILL_4					STEAL_SKILL_BISHOP_ADVANCED_BLESSING

enum E_STEALSKILL_STATUS
{
	ESS_None,
	ESS_Start,
	ESS_Open,
	ESS_Steal_1,
	ESS_Steal_2,
	ESS_Steal_3,
	ESS_Steal_4,
	ESS_FillSlot,
	ESS_Finish
};

class CStealSkill
{
public:
	CStealSkill();
	~CStealSkill();

public:
	void Init();
	void StartProc();
	BOOL IsStarted();
	BOOL OnProc();

	BOOL CheckStealSkill();
	UINT_PTR GetSkillLayerList(int nSlotIdx);
	BOOL CheckAllSlotStealed(int &nLevel);
	void FillUnfilledStealSlot(int nLevel);
	void DoOnce();

	
public:
	BOOL StealAndEquip(DWORD dwSkillIndex, DWORD dwLayerIndex);
	BOOL StealAndEquipOnce(DWORD dwSkillIndex, DWORD dwLayerIndex);

	void SetSteal(DWORD dwSkillIndex);
	void UnSteal(DWORD dwSkillIndex);
	void SetMainStealSkill(DWORD dwSkillIndex, DWORD dwLayerIndex);
	void UnSetMainStealSkill(DWORD dwLayerIndex);

	UINT_PTR GetStealSkill();
	BOOL IsExistStealSkill(DWORD dwSkillIndex);
	int IsExistMainSkill(DWORD dwSkillIndex);
	DWORD GetMainSkill(DWORD dwLayerIndex);
	void RemoveAllStealSkill();
	int GetStealableSkillCountByLv(int nLevel);
private:
	E_STEALSKILL_STATUS	m_eStatus;
};

extern CStealSkill g_stealSkill;