#include "StdAfx.h"
#include "AutoManager.h"
#include "BpManager.h"
#include <tchar.h>
#include "core/core.h"
#include "proc/settinginfo.h"
#include "ComUIManager.h"
#include "AutoEngine.h"
#include "core/general.h"
#include "core/GameLogin.h"
#include "core/Quest.h"
#include "core/Duty.h"
#include "core/Skill.h"
#include "core/GameMap.h"
#include "core/Mail.h"
#include "core/Character.h"
#include "core/Party.h"
#include "core/StarForce.h"
#include "proc/JewelCombine.h"
#include "core/option.h"
#include "core/Inven.h"
#include "core/EvolvingSystem.h"
#include "core/Storage.h"
#include "core/CookingDungeon.h"
#include "core/Shop.h"
#include "core/MiniDungeon.h"
#include "core/guild.h"
#include "core/Forge.h"
#include "core/asmfunc.h"
#include "core/reward.h"


#define MD5_RESULT_LEN			16


WCHAR wszBuffer_namespace[260 * 4];
WCHAR wszBuffer_namespace2[260 * 4];




CAutoManager g_AutoManager;

CAutoManager::CAutoManager(void)
{
	m_hAgentMainThread = NULL;
	m_hMouseClickThread = NULL;
	m_hGameMainWnd = NULL;
	m_hGameFrameWnd = NULL;
	m_dwMaplePID = 0;
	m_orgGameMainProc = NULL;
	m_bIsGameReady = FALSE;
	m_hMapleModule = 0;
}

CAutoManager::~CAutoManager(void)
{
}

void CAutoManager::FinishHakunaAction()
{
	GetBpManager()->StopBPHooking();
	AUTO_THREAD_DESTROY(m_hAgentMainThread);
	AUTO_THREAD_DESTROY(m_hMouseClickThread);
}



void CAutoManager::SetGameReady(BOOL bReady)
{
	m_bIsGameReady = bReady;
}


void CAutoManager::MouseClickThread(void* pParam)
{
	XMsg(L"Mouse Click thread start...");
	while (1)
	{
		if (g_AutoManager.m_hGameMainWnd)
		{
			if (g_dwMouseX1 && g_dwMouseX2 && g_dwMouseY1 && g_dwMouseY2)
			{
				SendMouseClick(g_dwMouseX1, g_dwMouseY1, g_bRightClick);
				Sleep(100);
				SendMouseClick(g_dwMouseX2, g_dwMouseY2, g_bRightClick);
				g_dwMouseX1 = 0;
				g_dwMouseX2 = 0;
				g_dwMouseY1 = 0;
				g_dwMouseY2 = 0;
				g_bRightClick = FALSE;
			}
		}
		Sleep(500);
	}
	XMsg(L"Mouse Click thread end...");
}

void CAutoManager::AgentMainThread(void* pParam)
{
	XMsg(L"Main agent thread start...");

	g_hMyProc = GetCurrentProcess();

	Sleep(5000);
	g_ComUIManager.SendEventPacketToUI(e_SO_UI_Connect, GetCurrentProcessId());
	Sleep(5000);
	XMsg(L"sleep finished...");
	DWORD dwErrorCount = 0;

	dwErrorCount = 0;
	while (1)
	{
		if (g_AutoManager.m_hGameMainWnd == NULL)
		{
			XMsg(L"game wnd is null.");
			HWND hWnd = GetGameWnd();
			XMsg(L"Finding game Window handle (%llx)", hWnd);
			if (hWnd != NULL)
			{
				g_AutoManager.m_hGameMainWnd = hWnd;
				XMsg(L"Found MapleStoryM Game Window (%d)", hWnd);
				g_AutoManager.m_orgGameMainProc = (WNDPROC)GetWindowLongPtrW(hWnd, GWLP_WNDPROC);
				XMsg(L"MapleStoryM Original window proc (0x%llX)", (UINT_PTR)g_AutoManager.m_orgGameMainProc);

//#ifdef _DEBUG
				SetWindowLongPtrW(hWnd, GWLP_WNDPROC, (LONG_PTR)g_AutoManager.MapleNewWndProc);
//#endif
				g_AutoManager.m_dwMaplePID = GetCurrentProcessId();
				XMsg(L"Current Process:%lX, PID:%X", GetCurrentProcess(), g_AutoManager.m_dwMaplePID);
				g_AutoManager.m_hMapleModule = GetModuleHandle(NULL);
				g_qwMapleAddress = (UINT_PTR)g_AutoManager.m_hMapleModule;
				g_qwAddrGameAsseblyBase  = (UINT_PTR)GetModuleHandle(L"GameAssembly.dll");

				XMsg(L"MapleStoryM Module base (0x%llX), GameAssembly Module base (0x%llX)", g_qwMapleAddress, g_qwAddrGameAsseblyBase);

				g_AutoManager.SetGameReady(TRUE);
				

				if (g_nMyDeviceID == -1)
				{
					KillMe();
					return;
				}
				
				if (g_SettingInfo.ReadSetting())
				{
					XMsg(L"Read Shared Setting Success");
				}
				else
					XMsg(L"Read Shared Setting Failed");


				g_hMyProc = GetCurrentProcess();
				XMsg(L"============== Engine is Ready (%llX)(%X)======================[%d]", g_AutoManager.m_hMapleModule, g_hMyProc, g_dwCurCharacter);

				if (g_SettingInfo.GetShared()->bUseMultiMode)
				{
					WCHAR wszWndTxt[MAX_PATH] = { 0, };
					wsprintf(wszWndTxt, L"%d_MapleM", g_nMyDeviceID + 1);
					SetWindowText(hWnd, wszWndTxt);

					BYTE aryRetBytes[] = { 0xC3, };
					//ViewHexData((void*)Ida2Real_MemoryAddr(0x64618C0), 0x50);
					UINT_PTR qwAddrNGS = 0;
					__BYTE((UINT_PTR)&qwAddrNGS) = 0xC0;
					__BYTE((UINT_PTR)&qwAddrNGS + 1) = 0x18;
					__BYTE((UINT_PTR)&qwAddrNGS + 2) = 0x46;
					__BYTE((UINT_PTR)&qwAddrNGS + 3) = 0x6;
					PatchMemoryBinary(g_qwAddrGameAsseblyBase + qwAddrNGS, aryRetBytes, 1);
					//ViewHexData((void*)Ida2Real_MemoryAddr(0x64618C0), 0x50);

					/*GetBpManager()->RegisterHookFunctions();
					GetBpManager()->StartBPHooking();*/
				}
				break;
			}
		} 

		if (dwErrorCount > 60)
		{
			XMsg(L"Kill me");
			KillMe();
			return;
		}
		dwErrorCount++;
		Sleep(2000);
	}

	Sleep(5 * 1000);

	g_ComUIManager.SendEventPacketToUI(e_SO_UI_Client_WndInfo, (DWORD)g_AutoManager.m_hGameMainWnd);

	XMsg(L"Il2Cpp Thread Attach Try");
	_Il2Cpp_Thread_Attach();
	XMsg(L"Il2Cpp Thread Attach Success");

	while (EnableShowToday(TRUE) == FALSE)
	{
		XMsg(L"Try Patch ShowToday");
		Sleep(1000);
	}

	srand((unsigned int)GetTickCount());
	while (TRUE)
	{
		::PostMessage(g_AutoManager.m_hGameMainWnd, WM_MAIN_THREAD_COMMAND, 0, 0);
		Sleep(80 + rand() % 50);
	}

	XMsg(L"Main agent thread End...");
}

void CAutoManager::StartEngineAction()
{
	XMsg(L"Engine Started");
	AUTO_THREAD_CREATE(AgentMainThread, NULL, m_hAgentMainThread);
	//AUTO_THREAD_CREATE(LogicThread, NULL, m_hLogicThread);
	//AUTO_THREAD_CREATE(MouseClickThread, NULL, m_hMouseClickThread);
}

LRESULT CALLBACK CAutoManager::MapleNewWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	//XMsg(L"Engine MapleStoryMMainWndProc Msg [%llX](%d), %X, %X", uMsg, uMsg, (DWORD)wParam, (DWORD)lParam);
	switch (uMsg)
	{
	case WM_MAIN_THREAD_COMMAND:
	{
		g_AutoEngine.OnMainGameLogic();
	}
	break;
	}
	return CallWindowProc(g_AutoManager.m_orgGameMainProc, hWnd, uMsg, wParam, lParam);
}


void CAutoManager::OnCommonRunCode()
{
	if (g_dwCallFuncAddress)
	{
		UINT_PTR dwFuncAddress = g_dwCallFuncAddress;
		g_dwCallFuncAddress = 0;
		if (g_dwRunParam_Count == 0)
		{
			XMsg(L"Test Param 0 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallNoParamFunc(Ida2Real_MemoryAddr(dwFuncAddress));
			XMsg(L"Test Param 0 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 1)
		{
			XMsg(L"Test Param 1 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam1Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1);
			XMsg(L"Test Param 1 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 2)
		{
			XMsg(L"Test Param 2 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam2Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2);
			XMsg(L"Test Param 2 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 3)
		{
			XMsg(L"Test Param 3 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam3Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3);
			XMsg(L"Test Param 3 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 4)
		{
			XMsg(L"Test Param 4 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam4Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3, g_dwRunParam_4);
			XMsg(L"Test Param 4 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 5)
		{
			XMsg(L"Test Param 5 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam5Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3, g_dwRunParam_4, g_dwRunParam_5);
			XMsg(L"Test Param 5 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 6)
		{
			XMsg(L"Test Param 6 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam6Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3, g_dwRunParam_4, g_dwRunParam_5, g_dwRunParam_6);
			XMsg(L"Test Param 6 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 7)
		{
			XMsg(L"Test Param 7 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam7Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3, g_dwRunParam_4, g_dwRunParam_5, g_dwRunParam_6, g_dwRunParam_7);
			XMsg(L"Test Param 7 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 8)
		{
			XMsg(L"Test Param 8 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam8Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3, g_dwRunParam_4, g_dwRunParam_5, g_dwRunParam_6, g_dwRunParam_7, g_dwRunParam_8);
			XMsg(L"Test Param 8 function, Return val<0x%llX>", qwRet);
		}
		else if (g_dwRunParam_Count == 9)
		{
			XMsg(L"Test Param 9 function<0x%llX> on UI thread", dwFuncAddress);
			UINT_PTR qwRet = CallParam9Func(Ida2Real_MemoryAddr(dwFuncAddress), g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3, g_dwRunParam_4, g_dwRunParam_5, g_dwRunParam_6, g_dwRunParam_7, g_dwRunParam_8, g_dwRunParam_9);
			XMsg(L"Test Param 9 function, Return val<0x%llX>", qwRet);
		}
	}
}


void CAutoManager::OnThreadSafeFunction()
{
	OnCommonRunCode();

	do
	{
		if (g_dwRunCodeNo_11)
		{
			g_nRunOnWndProcCode = (int)g_dwRunParam_1;
			XMsg(L"Code:%lld", g_dwRunParam_1);

			g_dwRunCodeNo_11 = 0;
		}

		if (g_dwRunCodeNo_12)
		{
			if (g_dwRunParam_1 == 0)
				g_Character.RefreshCharacterInfo(TRUE);
			else if (g_dwRunParam_1 == 1)
				g_InvenInfo.RefreshBag(TRUE);
			else if(g_dwRunParam_1 == 2)
				g_InvenInfo.RefreshSuit(TRUE);

			g_dwRunCodeNo_12 = 0;
		}

		if (g_dwRunCodeNo_13)
		{
			if(g_dwRunParam_1 == 0)
				g_Quest.RefreshQuestInfo(TRUE);
			else
				g_Quest.RefreshQuestTheme(TRUE);
			g_dwRunCodeNo_13 = 0;
		}

		if (g_dwRunCodeNo_14)
		{
			g_Duty.RefreshDutyInfo(TRUE);
			g_dwRunCodeNo_14 = 0;
		}

		if (g_dwRunCodeNo_15)
		{
			g_Skill.RefreshSkill(TRUE);
			g_dwRunCodeNo_15 = 0;
		}

		if (g_dwRunCodeNo_16)
		{
			g_Skill.RefreshBuff(TRUE);

			g_dwRunCodeNo_16 = 0;
		}

		if (g_dwRunCodeNo_17)
		{
			g_Skill.RefreshFeverBuff(TRUE);
			g_dwRunCodeNo_17 = 0;
		}

		if (g_dwRunCodeNo_18)
		{
			UINT_PTR qwField = __Field(g_dwRunParam_1);
			DEBUG_PRINT(qwField);
			g_dwRunCodeNo_18 = 0;
		}

		if (g_dwRunCodeNo_19)
		{
			g_GameActor.RefreshActor(TRUE);

			g_dwRunCodeNo_19 = 0;
		}

		if (g_dwRunCodeNo_20)
		{
			XMsg(L"=======================================1=============================");
			IsNowTopWidget(NULL, NULL, TRUE);
			XMsg(L"========================================2============================");
			RefreshTopPanel(TRUE, TRUE);

			g_dwRunCodeNo_20 = 0;
		}

		if (g_dwRunCodeNo_21)
		{
			g_Party.CreateParty(g_dwRunParam_1, g_dwRunParam_2, g_dwRunParam_3);

			g_dwRunCodeNo_21 = 0;
		}

		if (g_dwRunCodeNo_22)
		{
			FnCallwith11Param(1, g_dwRunParam_1, g_dwRunParam_2, 0, 0, 1, 0, 0, 0, -1, 0, Ida2Real_MemoryAddr(ADDR_FUNC_OPEN_COMBINED_DUTY)); // 0x11

			g_dwRunCodeNo_22 = 0;
		}

		if (g_dwRunCodeNo_23)
		{
			XMsg(L"=======1======");
			if(g_dwRunParam_1 == 0)
				g_Duty.RefreshDailyDuty(TRUE);
			else if (g_dwRunParam_1 == 1)
				g_Duty.RefreshDailyContent(TRUE);
			else if (g_dwRunParam_1 == 2)
				g_Duty.RefreshWeeklyContent(TRUE);
			else if(g_dwRunParam_1 == 3)
				g_Duty.RefreshActiveWeeklyMission(TRUE);
			else if (g_dwRunParam_1 == 4)
				g_Duty.RefreshIceAndBurnMissionDuty(TRUE);
			else if (g_dwRunParam_1 == 5)
				g_Duty.RefreshArchieveDuty(TRUE);
			else if (g_dwRunParam_1 == 6)
				g_Duty.RefreshDailyHunt(TRUE);
			else if (g_dwRunParam_1 == 7)
				g_Duty.RefreshEventDuty(TRUE);
			else if (g_dwRunParam_1 == 8)
				g_Duty.RefreshBoostDuty(TRUE);
			g_dwRunCodeNo_23 = 0;
		}

		if (g_dwRunCodeNo_24)
		{
			g_ShopInfo.RefreshGoaldleafProduct(TRUE);

			g_dwRunCodeNo_24 = 0;
		}

		if (g_dwRunCodeNo_25)
		{
			XMsg(L"Evolving open enter");
			g_StarForce.PrintStarForceList();
			XMsg(L"Evolving open");

			g_dwRunCodeNo_25 = 0;
		}

		if (g_dwRunCodeNo_26)
		{
			DEBUG_PRINT(g_dwRunParam_1);
			CUIButtonTouch(g_dwRunParam_1);
			XMsg(L"==Finish");
			g_dwRunCodeNo_26 = 0;
		}

		if (g_dwRunCodeNo_27)
		{
			XMsg(L"============1==========");
			UINT_PTR dwMapField = g_GameMap.GetMapField();
			DEBUG_PRINT(dwMapField);
			if (dwMapField != 0)
			{
				UINT_PTR dwRoadMapPointTree = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_GET_ROAD_MAP_PONT_TREE), dwMapField);
				DEBUG_PRINT(dwRoadMapPointTree);
				if (dwRoadMapPointTree != 0)
				{
					DWORD dwTreeCount = __DWORD(dwRoadMapPointTree + OFFSET_DICTIONARY_COUNT);
					XMsg(L"TreeCount:%d", dwTreeCount);
					for (DWORD dwIndex = 0; dwIndex < dwTreeCount; dwIndex++)
					{
						UINT_PTR dwCurRoadPoint = Dictionary_Get_Item(dwRoadMapPointTree, dwIndex);
						XMsg(L"RoadPoint(%d)->%llX", dwIndex, dwCurRoadPoint);
						if (dwCurRoadPoint == 0)	continue;
						UINT_PTR dwCurRoadFlyweight = CallParam1Func(Ida2Real_MemoryAddr(ADDR_FUNC_WORLD_MAP_POINT_GET_WORLD_FLYWEIGHT), dwCurRoadPoint);
						DEBUG_PRINT(dwCurRoadFlyweight);
						if (dwCurRoadFlyweight == 0)	continue;

						WCHAR szCurEnRoadName[MEDIUM_STRING_LEN] = { 0, };
						WCHAR szCurKrRoadName[MEDIUM_STRING_LEN] = { 0, };
						g_GameMap.GetWorldFlyweightName(dwCurRoadFlyweight, szCurEnRoadName, szCurKrRoadName);

						XMsg(L"Name:%s,%s,%d", szCurEnRoadName, szCurKrRoadName, g_GameMap.IsTownWorldFlyweight(dwCurRoadFlyweight));
					}
				}
			}

			g_dwRunCodeNo_27 = 0;
			XMsg(L"============2==========");
		}

		if (g_dwRunCodeNo_28)
		{
			XMsg(L"============1==========");
			UINT_PTR qwTab = g_Reward.GetDutyMajorTab();
			DEBUG_PRINT(qwTab);
			if (qwTab)
			{
				UINT_PTR qwBtn = __QWORD(qwTab + 0x50);
				DEBUG_PRINT(qwBtn);
				if (qwBtn)
					CUIButtonTouch(qwBtn);
			}
			XMsg(L"============2==========");

			g_dwRunCodeNo_28 = 0;
		}

		if (g_dwRunCodeNo_29)
		{
			g_dwRunCodeNo_29 = 0;
			UINT_PTR qwCtrl = __QWORD(g_dwRunParam_1 + g_dwRunParam_2);
			DEBUG_PRINT(qwCtrl);
			if (qwCtrl)
			{
				BOOL bActive = GetGameCtrlActiveHierarchy(qwCtrl);
				XMsg(L"Active:%d", bActive);
			}
		}

	} while (0);
}