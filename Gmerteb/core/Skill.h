#pragma once
#include "../../common/define.h"

typedef struct _stBuffInfo
{
	UINT_PTR		dwPtr;
	UINT_PTR		dwFlyweight;
	WCHAR	szEnName[MEDIUM_STRING_LEN];
	WCHAR	szKrName[MEDIUM_STRING_LEN];

	_stBuffInfo()
	{
		dwPtr = 0;
		dwFlyweight = 0;
		memset(szEnName, 0, sizeof(szEnName));
		memset(szKrName, 0, sizeof(szKrName));
	}

	BOOL IsEqual(WCHAR* szName)
	{
		BOOL bEqual = FALSE;
		
		if (wcscmp(szKrName, szName) == 0)
		{
			bEqual = TRUE;
		}

		return bEqual;
	}
} BuffInfo, *PBuffInfo;

typedef struct _stSkillSlotInfo
{
	UINT_PTR dwSkillPtr;
} SkillSlotInfo, *PSkillSlotInfo;

typedef struct _stFeverBuffInfo
{
	DWORD dwNo;
	UINT_PTR dwValue;
	DWORD dwCurIndex;
	DWORD dwNextIndex;
	UINT_PTR dwFlyweight;
	UINT_PTR dwNextFlyweight;
	UINT_PTR dwProvide;
	DWORD dwCurMoney;
	DWORD dwCrystal;
	DWORD dwNextMoney;
	DWORD dwNextCrystal;
	WCHAR szEnName[MEDIUM_STRING_LEN];
	WCHAR szKrName[MEDIUM_STRING_LEN];
} FeverBuffInfo, *PFeverBuffInfo;

class CSkill
{
public:
	CSkill();
	~CSkill();

	BOOL IsPresetSkill(DWORD dwSkillID);
	BOOL IsStealedSkill(PSkillInfo pSkillInfo);
public:
	UINT_PTR GetSkillDeckInfo();
	void GetSkillTypeName(UINT_PTR dwPtr, WCHAR* szEnType, WCHAR* szKrType);
	void GetSkillName(UINT_PTR dwFlyweight, WCHAR* szEnName, WCHAR* szKrName);
	void UpdateSkillFlyweight(UINT_PTR dwFlyweight, PSkillInfo pSkillInfo);
	void UpdateSkill(UINT_PTR dwPtr, PSkillInfo pSkillInfo);
	void RefreshSkill(BOOL bPrint);
	BOOL AddNewSkillInfo(SkillInfo* pNewSkill);
	int GetSkillCount();
	SkillInfo* GetSkillInfo(int dwIndex);
	SkillInfo* GetSkillInfo(const WCHAR* wszSkillEnName);
	UINT_PTR GetPresetSkillPtr(int nPresetIndex);
	PSkillInfo GetPresetSkillInfo(PSkillInfo pSkill);
	PSkillInfo GetPresetSkillInfo(int nPresetIndex);
	SkillInfo* FindSkillInfoWithPtr(UINT_PTR dwSkillPtr);
	SkillInfo* FindSkillInfoWithID(DWORD dwID);
	SkillInfo* IsLearnedSkill(WCHAR* szSkillName);
	BOOL IsActiveSkillUpgradable(PSkillInfo pSkillInfo, DWORD dwGrade);

	BOOL IsUpgradable(SkillInfo* pSkillInfo);
	void SkillUpgrade(DWORD dwSkillId);
	int GetTotalSkillPoint();
	int GetSkillPoint(DWORD dwGrade);
	BOOL IsUseableSkill(SkillInfo* pSkillInfo);
	UINT_PTR UseSkill(SkillInfo* pSkillInfo, BOOL bCheckUsable = FALSE);
	UINT_PTR StopSkill(SkillInfo* pSkillInfo);
	void EndSkill();
	BOOL CanUseSkill(SkillInfo* pSkillInfo);
	UINT_PTR GetSkillPreProcessorSkill();
	BOOL IsPhantomNoCheckSkill(SkillInfo* pSkillInfo);
	DWORD IsCoolTimeProgress(SkillInfo* pSkillInfo);
	BOOL IsUsedBuffEx(SkillInfo* pSkillInfo);
	BOOL IsUsedBuff(SkillInfo* pSkillInfo);
	BOOL IsUsedBuff(WCHAR* szBuffName);

	BOOL IsUsedBuffGuild(WCHAR* szBuffName);

	int GetSkillSlotCount();
	UINT_PTR GetSkillSlot(int nSlotIdx);
	UINT_PTR GetSkillSlotButton(int nSlotIdx);
	int GetSkillSlotIndex(SkillInfo* PSkillInfo);
	int GetSkillSlotIndex(DWORD dwSkillID);
	BOOL IsContinueUseSkill(SkillInfo* pSkillInfo);
	void StopPreviousSkill();
	UINT_PTR GetSkillSlotBtnHandler(int nSlotIdx);
	void SkillSlot_OnDown(int nSlotIdx);
	void SkillSlot_OnHover(int nSlotIdx);
	void SkillSlot_OnLongDown(int nSlotIdx);
	void SkillSlot_OnDownHover(int nSlotIdx);
	void SkillSlot_OnUp(int nSlotIdx);
	//DWORD GetSkillSlotBtnHandle(int nSlotIdx);
	//BOOL SkillSlot_OnDown(int nSlotIdx);
	
	void GetBuffName(UINT_PTR dwFlyweight, WCHAR* szBuffEnName, WCHAR* szBuffKrName);
	void RefreshBuff(BOOL bPrint);
	int GetBuffCount();
	BuffInfo* GetBuffInfo(int dwIndex);

	BOOL CloseQuickSkillWnd();

	UINT_PTR GetUserFeverBuff();
	DWORD GetFeverBuffPoint();
	DWORD GetFeverBuffMaxPoint();
	BOOL IsFullFeverBuff();
	void UseFeverBuff();

	void RegistSlot(int dwSlotIndex, DWORD dwSkillId);
	void UnregistSlot(int dwSlotIndex);
	PSkillInfo GetSkillInfoBySlotIdx(int nIndex);
	int GetEmptySlotIndex();
	BOOL IsSkillToRegistExist();
	int GetSkillSlotToUnregist(int nCurGrade);
	void SetPresetSkillEx(int nPresetIndex, int nSubIdx, DWORD dwSkillIndex);
	void SetPresetSkill(int nPresetIndex, int nSubIdx, DWORD dwSkillIndex);
	void UnsetPresetSkill(int nPresetIndex, int nSubIdx);
	UINT_PTR GetPresetSkill(int nPresetIndex, int nSubIdx);
	BOOL IsRegistSlot(UINT_PTR dwSkillPtr);

	BOOL UseSkillSlotHandler(SkillInfo* pSkillInfo);
	void ReleaseTimeoutSkill();
	BOOL SetDownSlot(int nIdx, UINT_PTR dwUseTime);
	void ReleaseDownSlot();

	void RefreshFeverBuff(BOOL bPrint);
	void BuyFeverBuff(int nFeverBuffIndex);
	DWORD GetBuyFeverBuffIndex();

	UINT_PTR GetFieldGlobalFeverBuff();
	UINT_PTR GetGlobalFeverBuffCtrl();
	void OpenFeverDlg();
	void CloseFeverDlg();
	void OpenSkillMenu();
	void CloseSkillMenu();
	BOOL IsOpenSkillMenu();
	BOOL IsOpenQuickSkillManager();
	void CloseQuickSkillEquip();
	void PrintSkillResource();
	UINT_PTR GetCurrentSkillBinaryFlyweight();
	PSkillInfo GetCurrentUseSkillInfo();

	UINT_PTR GetRecommnededSkillSettingPopup();
	void OpenApplyPopup();
	void ConfirmApplyPopup();
	void OpenRecommendedSkillSettingPopup();
	BOOL IsSkillExistMounted();
private:
	int			m_dwSkillCount;
	SkillInfo		m_arySkillInfo[MAX_SKILL_COUNT];
	int			m_dwBuffCount;
	BuffInfo		m_aryBuffInfo[MAX_BUFF_COUNT];
	int			m_dwFeverBuffInfoCount;
	FeverBuffInfo	m_aryFeverBuffInfo[MAX_FEVER_BUFF_INFO_COUNT];
public:
	UINT_PTR			m_dwLastSkillUseTime;
	DWORD			m_dwLastUsedSkillID;

	int				m_nCurDownSlotIdx;
	UINT_PTR		m_dwSlotDownTick;
	UINT_PTR			m_dwSlotUseTime;
	UINT_PTR		m_dwLastDownProcessedBtn;
};

extern CSkill g_Skill;