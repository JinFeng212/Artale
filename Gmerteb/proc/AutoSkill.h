#pragma once
#include "../../common/define.h"

enum E_Mount_Recom_Status
{
	EMUS_Check,
	EMUS_Wait,
	EMUS_OpenSkill,
	EMUS_OpenRecommendSetting,
	EMUS_OpenApplyPopup,
	EMUS_Confirm,
	EMUS_Close,
	EMUS_Finish
};

class CAutoSkill
{
public:
	CAutoSkill();
	~CAutoSkill();

public:
	BOOL OnProc();

private:
	BOOL OnAutoBuffProc();
	BOOL OnFeverProc();
	BOOL OnItemBuffProc();

public:
	BOOL UseAttackSkill(BOOL bNoConditionSlot = FALSE);
	BOOL UseAttackSkillInSlot();
	BOOL IsAllSlotSkillFinished();
	BOOL UseRandomSlotSkill();
	BOOL UseRandomSlotSkillInEpisodeDG();
	BOOL MountSiaSkillProc();
	void RefreshAttackSkillState();

	BOOL IsAllSkillFinished(int nIdx);
	void SetRecommendedSkillSet(BOOL bSet);
	void StartSkillSetProc();
	BOOL MountRecommendedSkillProc();
private:
	UINT_PTR m_aryUseSkillTime[MAX_SKILL_SLOT_COUNT];
	UINT_PTR m_aryStopSkillTime[GD_ATTACK_SKILL_COUNT];

	DWORD m_aryAttackSkillCoolState[GD_ATTACK_SKILL_COUNT];
	UINT_PTR m_aryCoolReleaseTime[GD_ATTACK_SKILL_COUNT];

	UINT_PTR m_dwLastSkillAtteptTime;

	E_Mount_Recom_Status m_nRecomStatus;
	BOOL m_bIsRecommendedSkillSet;
};

extern CAutoSkill g_AutoSkill;

