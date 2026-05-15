#include "stdafx.h"
#include <stdlib.h>
#include "AutoProtect.h"
#include "SettingInfo.h"
#include "../core/Character.h"
#include "../core/Inven.h"
#include "../core/Skill.h"
#include "../core/general.h"
#include "../core/option.h"
#include "../core/Core.h"
#include "../core/Storage.h"
#include "../AutoEngine.h"
#include "../core/Character.h"
#include "../core/Quest.h"
#include "../ComUIManager.h"

CAutoProtect g_AutoProtect;

CAutoProtect::CAutoProtect()
{
	m_nOptionStatus = EORS_None;
	m_nCurOptionIdx = 0;
	m_nChangeOptionCount = 0;
}

CAutoProtect::~CAutoProtect()
{
}

BOOL CAutoProtect::OnProc()
{
	BOOL bRet = Proc_Continue;
#if !DEBUG_MODE
	bRet = OnPotionEquipProc();
	if (bRet == Proc_Return)
		return bRet;
#endif

	bRet = OnPotionProc();
	if (bRet == Proc_Return)
		return bRet;

	return bRet;
}

void CAutoProtect::Pause()
{
	m_bStop = TRUE;
}

void CAutoProtect::Resume()
{
	m_bStop = FALSE;
}

BOOL CAutoProtect::OnPotionEquipProc()
{
	if (m_bStop == TRUE || g_bAutoMountPotion == TRUE)
		return Proc_Continue;

	static DWORD s_dwPrevCheckTime = 0;
	if (GetTickCount64() - s_dwPrevCheckTime < 60 * 1000)
		return Proc_Continue;

	DWORD dwBestHPPotionStrategyID = g_InvenInfo.GetBestPotionStrategyID(FALSE);
	DWORD dwBestMPPotionStrategyID = 0;
	DWORD dwJob = g_Character.GetCurJob();
	//if(dwJob != e_JobType_AngelicBuster && dwJob != e_JobType_DemonSlayer && dwJob != e_JobType_Aran && dwJob != e_JobType_DemonAvenger)
		dwBestMPPotionStrategyID = g_InvenInfo.GetBestPotionStrategyID(TRUE);
	XMsg(L"[PotionSlot] HP Potion(%X) MP Potion(%llX)", dwBestHPPotionStrategyID, dwBestMPPotionStrategyID);
	BOOL bQuickSet = FALSE;
	if (dwBestHPPotionStrategyID > 0)
		bQuickSet = TRUE;
	if (dwBestMPPotionStrategyID > 0)
		bQuickSet = TRUE;

	if (bQuickSet == TRUE)
	{
		/*if (g_Quest.IsPlayingQuest() && g_Storage.IsCircleStarted() == FALSE)
		{
			XMsg(L"[PotionSlot] Stop Quest Navigation before slot set");
			g_Quest.StopQuest();
			CAutoEngine::SleepEngine(1000);
			return Proc_Return;
		}*/

		if (dwBestHPPotionStrategyID > 0)
		{
			XMsg(L"[PotionSlot] QuickSet Best HP Potion, StrategyID:%X", dwBestHPPotionStrategyID);
			SetQuickSlotPotion(0, dwBestHPPotionStrategyID);
		}

		if (dwBestMPPotionStrategyID > 0)
		{
			XMsg(L"[PotionSlot] QuickSet Best MP Potion, StrategyID:%X", dwBestMPPotionStrategyID);
			SetQuickSlotPotion(1, dwBestMPPotionStrategyID);
		}

		s_dwPrevCheckTime = GetTickCount64();
		CAutoEngine::SleepEngine(1000);
		return Proc_Return;
	}
	else
		s_dwPrevCheckTime = GetTickCount64();

return Proc_Continue;
}

BOOL CAutoProtect::OnPotionProc()
{
	BOOL bRet = Proc_Continue;

	if (m_bStop == TRUE)
		return bRet;

	if (bRet == Proc_Continue && g_SettingInfo.GetHunt()->bUseHpPotion == 1)
	{
		if ((int)g_SettingInfo.GetHunt()->dwHpValue > g_Character.GetCurHpPer())
		{
			DWORD dwUpValue = 0;
			QWORD dwItemNo = 0;
			int dwItemCount = g_InvenInfo.GetItemCount();
			ItemInfo* pItemInfo = NULL;
			for (int dwIndex = 0; dwIndex < dwItemCount; dwIndex++)
			{
				pItemInfo = g_InvenInfo.GetItemInfo(dwIndex);
				if (pItemInfo != NULL)
				{
					if (pItemInfo->dwType == 4 && pItemInfo->dwHpValue > 0 &&
						(int)pItemInfo->dwUseLevel <= g_Character.GetCurLevel() && dwUpValue < pItemInfo->dwHpValue)
					{
						XMsg(L"[Potion] HP Potion. Item no <%llX> <%s>", dwItemNo, pItemInfo->szEnName);
						dwItemNo = pItemInfo->dwNo;
						dwUpValue = pItemInfo->dwHpValue;
					}
				}
			}
			if (dwItemNo != 0)
			{
				XMsg(L"[Potion] Use HP Potion. Item no <%llX>", dwItemNo);
				if (g_Skill.m_dwLastSkillUseTime > 0 && GetTickCount64() - g_Skill.m_dwLastSkillUseTime < 800)
				{
					CAutoEngine::SleepEngine(1000);
					g_Skill.m_dwLastSkillUseTime = 0;
					return Proc_Return;
				}

				if (g_InvenInfo.UsePotion(dwItemNo) != 0)
				{
					bRet = Proc_Return;
				}
			}
		}
	}

	if (bRet == Proc_Continue && g_SettingInfo.GetHunt()->bUseMpPotion == 1)
	{
		E_JobType nJobType = (E_JobType)g_Character.GetCurJob();
		//if (nJobType != e_JobType_DemonSlayer && nJobType != e_JobType_DemonAvenger && nJobType != e_JobType_Aran)
		{
			if ((int)g_SettingInfo.GetHunt()->dwMpValue > g_Character.GetCurMpPer() && g_Character.GetCharacterInfo()->dwMaxMP > 50)
			{
				DWORD dwUpValue = 0;
				QWORD dwItemNo = 0;
				int dwItemCount = g_InvenInfo.GetItemCount();
				ItemInfo* pItemInfo = 0;
				for (int dwIndex = 0; dwIndex < dwItemCount; dwIndex++)
				{
					pItemInfo = g_InvenInfo.GetItemInfo(dwIndex);
					if (pItemInfo != 0)
					{
						if (pItemInfo->dwType == 5 && pItemInfo->dwMpValue > 0 &&
							(int)pItemInfo->dwUseLevel <= g_Character.GetCurLevel() && dwUpValue < pItemInfo->dwMpValue)
						{
							dwItemNo = pItemInfo->dwNo;
							dwUpValue = pItemInfo->dwMpValue;
						}
					}
				}
				if (dwItemNo != 0)
				{
					XMsg(L"[Potion] Use MP Potion. Item No <%llX>", dwItemNo);
					if (g_Skill.m_dwLastSkillUseTime > 0 && GetTickCount64() - g_Skill.m_dwLastSkillUseTime < 800)
					{
						CAutoEngine::SleepEngine(1000);
						g_Skill.m_dwLastSkillUseTime = 0;
						return Proc_Return;
					}
					if (g_InvenInfo.UsePotion(dwItemNo) != 0)
					{
						bRet = Proc_Return;
					}
				}
			}
		}
		//XMsg(L"[Potion] Setting MP Value = %d, (%d/%d) Current MP Value = %d(%d)", g_SettingInfo.GetHunt()->dwMpValue, (DWORD)g_Character.GetCharacterInfo()->dwCurMP * 100, (DWORD)g_Character.GetCharacterInfo()->dwMaxMP, g_Character.GetCurMpPer(), nMpPercent);
	}

	if (bRet == Proc_Continue)
	{
		static DWORD dwPrevCheckTime = 0;
		if (GetTickCount64() - dwPrevCheckTime > 5 * 1000)
		{
			dwPrevCheckTime = GetTickCount64();
			if (g_SettingInfo.GetAdditional()->bUse75StarforceStationHunt || g_SettingInfo.GetAdditional()->bUseStationHunt)
			{
				PItemInfo pVehicle = g_InvenInfo.GetEquipedItemInfo((WCHAR*)L"Vehicle");
				if (pVehicle)
				{
					_SendLog(L"卸除騎坐");
					CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_UNREGIST_SUIT_ITEM), pVehicle->qwPtr);
					bRet = Proc_Return;
				}
			}
			else
			{
				PItemInfo pEquipVehicle = g_InvenInfo.GetEquipedItemInfo((WCHAR*)L"Vehicle");
				PItemInfo pVehicle = g_InvenInfo.GetVehicleInfo();
				if (pEquipVehicle == NULL && pVehicle)
				{
					_SendLog(L"裝備騎坐");
					CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_EQUIP_VEHICLE), pVehicle->qwPtr);
					bRet = Proc_Return;
				}
			}

			/*PItemInfo pExpPotion = g_InvenInfo.GetItemByNameEx((WCHAR*)L"GrowthPotion_Mpass+");
			if(pExpPotion == NULL)
				pExpPotion = g_InvenInfo.GetItemByNameEx((WCHAR*)L"Ep_Dungeon_GrowthPotion_03");
			if (pExpPotion == NULL)
				pExpPotion = g_InvenInfo.GetItemByNameEx((WCHAR*)L"Event_GrowthPotion_");

			if (pExpPotion)
			{
				_SendLog(L"使用故事地城成長秘藥");
				Func_Ret_D_Param_Q fn_UsePotion = (Func_Ret_D_Param_Q)Ida2Real_MemoryAddr(ADDR_FUNC_USE_EXPOTION_SEND);
				DWORD dwUse = fn_UsePotion(pExpPotion->dwNo);
				bRet = Proc_Return;
			}*/
		}
	}

	if (bRet == Proc_Return)
	{
		CAutoEngine::SleepEngine(800);
	}

	return bRet;
}


////////////////////////////////////////////////////////////////////////////////////

// DamageEffectFont,5
int g_aryOptionSetting[] = {
	73, 0,	// MyEffectAlpha
	74, 0,	// OtherEffectAlpha
	8, 1	// MyDamageFontView
	// 7, 0
};

void CAutoProtect::StartOptionProc()
{
	m_nOptionStatus = EORS_Check;
}

BOOL CAutoProtect::OnChangeOptionProc()
{
	/*static DWORD s_dwStartCheckTick = 0;
	static DWORD s_dwWaitTick = 0;*/
	static QWORD s_dwStartCheckTick = 0;
	static QWORD s_dwWaitTick = 200 + rand() % 20;

	if(g_Character.GetCurLevel() < 40)
		return Proc_Continue;

	switch (m_nOptionStatus)
	{
	case EORS_None:
		return Proc_Continue;
	case EORS_Check:
	{
		/*if (s_dwStartCheckTick == 0)
		{
			s_dwStartCheckTick = GetTickCount64();
			s_dwWaitTick = 40 + rand() % 20;
		}*/
		if (GetTickCount64() - s_dwStartCheckTick < s_dwWaitTick * 1000)
			return Proc_Continue;

		if (IsOptionRootValid())
		{
			_SendLog(L"[优化畫質]遊戲設定正常");
			s_dwStartCheckTick = 0;
			m_nOptionStatus = EORS_None;
			break;
		}

		_SendLog(L"[优化畫質]开始设定窗口");
		m_nOptionStatus = EORS_Open;
	}
	break;
	case EORS_Open:
	{
		if (GetOptionOneCtrl())
		{
			m_nCurOptionIdx = 0;
			m_nChangeOptionCount = sizeof(g_aryOptionSetting) / sizeof(int);
			XMsg(L"Start Change Option(%d)", m_nChangeOptionCount);
			m_nOptionStatus = EORS_ChangeOption;
		}
		else
		{
			XMsg(L"Open Option One");
			OpenOptionOne(0xB);
			CAutoEngine::SleepEngine(3000);
		}
	}
	break;
	case EORS_ChangeOption:
	{
		if (m_nCurOptionIdx >= m_nChangeOptionCount || g_aryOptionSetting[m_nCurOptionIdx] == 0)
		{
			XMsg(L"Change option root complete");
			///ScreenTouch(751, 528);
			m_nOptionStatus = EORS_OpenDamageEffect;
			//CAutoEngine::SleepEngine(2000);
			break;
		}

		XMsg(L"Change option root(%d)->(%d) Index:%d/%d", g_aryOptionSetting[m_nCurOptionIdx], g_aryOptionSetting[m_nCurOptionIdx + 1], m_nCurOptionIdx, m_nChangeOptionCount / 2);
		/*int nValue = g_aryOptionSetting[m_nCurOptionIdx + 1];
		if (g_aryOptionSetting[m_nCurOptionIdx] == 7)
		{
			if (g_dwChangeFrame30FPS != 0)
				nValue = g_dwChangeFrame30FPS - 1;
			else
			{
				m_nCurOptionIdx += 2;
				break;
			}
		}*/
			
		ChangeRootOption(g_aryOptionSetting[m_nCurOptionIdx], g_aryOptionSetting[m_nCurOptionIdx + 1]);
		m_nCurOptionIdx += 2;
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case EORS_OpenDamageEffect:
	{
		if (GetDamageEffectPopup())
		{
			XMsg(L"Damage Effect Popup is opened");
			m_nOptionStatus = EORS_SetDamageEffect;
			break;
		}

		OpenDamageEffectPopup();
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case EORS_SetDamageEffect:
	{
		if (GetDamageEffectPopup() == 0)
		{
			XMsg(L"Damage Effect Popup closed");
			m_nOptionStatus = EORS_Finish;
			break;
		}

		if(GetCurDamangeEffect() != 4)
		{
			XMsg(L"Set Damage Effect 4");
			SelectDamageEffect(4);
		}
		else
		{
			XMsg(L"Save Damage Effect 4");
			SaveDamageEffect();
		}
		CAutoEngine::SleepEngine(1500);
	}
	break;
	case EORS_Finish:
	{
		if (GetOptionOneCtrl())
		{
			XMsg(L"Close Option One control");
			CloseOptionOne();
			CAutoEngine::SleepEngine(1500);
			break;
		}

		XMsg(L"Change Option All Complete");
		m_nOptionStatus = EORS_None;
		s_dwStartCheckTick = 0;
	}
	break;
	}

	return Proc_Return;
}