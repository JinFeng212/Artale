#include "stdafx.h"
#include "AutoMap.h"
#include "../core/GameMap.h"
#include "../core/Shop.h"
#include "../core/Inven.h"
#include "../core/StarForce.h"
#include "../core/Character.h"
#include "../core/GameActor.h"
#include "../AutoEngine.h"
#include "AutoShop.h"

CAutoMap g_AutoMap;

CAutoMap::CAutoMap()
{
	InitStatus();
}

CAutoMap::~CAutoMap()
{
}

void CAutoMap::InitStatus()
{
	m_nNoTeleportStatus = e_NoTeleportStatus_Decide;
	m_bReturnTown = FALSE;
}

BOOL CAutoMap::EscapeClosedArea()
{
	BOOL bRet = Proc_Continue;

	static QWORD dwPrevTick = 0;
	if (GetTickCount64() - dwPrevTick < 10000)
		return bRet;
	dwPrevTick = GetTickCount64();

	WCHAR wszMapName[MEDIUM_STRING_LEN] = { 0, };
	g_GameMap.GetCurMapName(wszMapName);
	if (wszMapName[0])
	{
		if (wcscmp(wszMapName, L"陣之房") == 0)
		{
			XMsg(L"[Escape] ----------------------< Phantom esacpe closed area (1)>----------------------");
			g_GameMap.MoveMapStageForce(0x1B3, 0x37F7);
			bRet = Proc_Return;
		}
		else if (wcscmp(wszMapName, L"生命的大地頂端") == 0)
		{
			XMsg(L"[Escape] ----------------------< Phantom esacpe closed area (2)>----------------------");
			g_Character.GoLeft();
			g_GameMap.MoveMapStageForce(0x15B, 0x3528);
			bRet = Proc_Return;
		}
		else if (wcscmp(wszMapName, L"中央大廳") == 0)
		{
			XMsg(L"[Escape] ----------------------< Phantom esacpe closed area (3)>----------------------");
			g_GameMap.MoveMapStageForce(0x34A, 0x3793);
			bRet = Proc_Return;
		}
		else if (wcscmp(wszMapName, L"水晶花園") == 0)
		{
			XMsg(L"[Escape] ----------------------< Phantom esacpe closed area (4)>----------------------");
			g_GameMap.MoveMapStageForce(0x1C4, 0x378C);
			bRet = Proc_Return;
		}
	}

	return bRet;
}

BOOL CAutoMap::OnNoTeleportProc()
{
	BOOL bRet = Proc_Continue;
	switch (m_nNoTeleportStatus)
	{
	case e_NoTeleportStatus_Decide:
	{
		if (g_GameMap.IsNoTeleportArea() == TRUE)
		{
			if (!g_StarForce.IsOpenedDlg())
				m_nNoTeleportStatus = e_NoTeleportStatus_OpenStarForce;
			else
				m_nNoTeleportStatus = e_NoTeleportStatus_EnterStarForce;

			CAutoEngine::SleepEngine(1000);

			bRet = Proc_Return;
		}
		break;
	}
	///////////////////////////////////////////////// 2019-01-02 Added by KCB, When auto move disabled, start starforce hunt
	case e_NoTeleportStatus_OpenStarForce:
	{
		if (!g_StarForce.IsOpenedDlg())
		{
			g_StarForce.OpenStarForceDlg();
		}
		else
		{
			m_nNoTeleportStatus = e_NoTeleportStatus_EnterStarForce;

		}
		bRet = Proc_Return;

		break;
	}
	case e_NoTeleportStatus_EnterStarForce:
	{
		_stStarForceInfo* pWorld = g_StarForce.GetStarForceField(10);	// g_aryStarForceList { 1643, L"Wild Pig Land", 60, 10 }
		DWORD dwStarForceID = 0;
		if (pWorld)
			dwStarForceID = pWorld->dwID;
		if (dwStarForceID)
		{
			if (g_StarForce.IsInStarForce(10))
			{
				XMsg(L"[NoTeleport] Entered in Starforce(%d)", dwStarForceID);
				if (g_StarForce.IsOpenedDlg())
				{
					g_StarForce.CloseStarForceDlg();
					XMsg(L"[NoTeleport] Close Starforce Dialog");
					CAutoEngine::SleepEngine(1000);
				}
				else
				{
					m_nNoTeleportStatus = e_NoTeleportStatus_Decide;
					XMsg(L"[NoTeleport] Close Starforce Dialog");
				}
			}
			else
			{
				XMsg(L"[NoTeleport] Enter starforce at world ID(%d)", dwStarForceID);
				g_StarForce.EnterStarForceField(dwStarForceID);
				CAutoEngine::SleepEngine(3000);
			}
		}
		else
		{
			g_StarForce.CloseStarForceDlg();
			XMsg(L"[NoTeleport] No starforce to enter");
		}
		bRet = Proc_Return;
		break;
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	case e_NoTeleportStatus_OpenShop:
	{
		XMsg(L"[NoTeleport] Open shop.");
		g_ShopInfo.OpenShop();
		m_nNoTeleportStatus = e_NoTeleportStatus_ChangeMain;
		CAutoEngine::SleepEngine(5000);
		bRet = Proc_Return;
		break;
	}
	case e_NoTeleportStatus_ChangeMain:
	{
		XMsg(L"[NoTeleport] Move potion tab.");
		m_nNoTeleportStatus = e_NoTeleportStatus_ChangeHpSub;
		CAutoEngine::SleepEngine(4000);
		bRet = Proc_Return;
		g_ShopInfo.SelectPotionMainTab();
		break;
	}
	case e_NoTeleportStatus_ChangeHpSub:
	{
		XMsg(L"[NoTeleport] Move HP Potion tab.");
		g_ShopInfo.InitShopItem();
		m_nNoTeleportStatus = e_NoTeleportStatus_ChangeMpSub;
		CAutoEngine::SleepEngine(4000);
		bRet = Proc_Return;
		g_ShopInfo.SelectPotionSubTab(0);
		break;
	}
	case e_NoTeleportStatus_ChangeMpSub:
	{
		XMsg(L"[NoTeleport] Move MP Potion tab.");
		m_nNoTeleportStatus = e_NoTeleportStatus_ChangeGoodsSub;
		CAutoEngine::SleepEngine(4000);
		bRet = Proc_Return;
		g_ShopInfo.SelectPotionSubTab(1);
		break;
	}
	case e_NoTeleportStatus_ChangeGoodsSub:
	{
		XMsg(L"[NoTeleport] Move Goods tab.");
		m_nNoTeleportStatus = e_NoTeleportStatus_BuyReturnSheet;
		CAutoEngine::SleepEngine(2000);
		bRet = Proc_Return;
		g_ShopInfo.SelectPotionSubTab(2);
		break;
	}
	case e_NoTeleportStatus_BuyReturnSheet:
	{
		XMsg(L"[NoTeleport] Buy Return Sheet.");
		g_ShopInfo.BuyReturnSheet(1);
		m_nNoTeleportStatus = e_NoTeleportStatus_CloseShop;
		CAutoEngine::SleepEngine(2000);
		bRet = Proc_Return;
		break;
	}
	case e_NoTeleportStatus_CloseShop:
	{
		XMsg(L"[NoTeleport] Close shop.");
		g_ShopInfo.CloseShop();
		m_nNoTeleportStatus = e_NoTeleportStatus_UseRetureSheet;
		CAutoEngine::SleepEngine(2000);
		bRet = Proc_Return;
		break;
	}
	case e_NoTeleportStatus_UseRetureSheet:
	{
		g_InvenInfo.ReturnVillage();
		m_nNoTeleportStatus = e_NoTeleportStatus_Decide;
		CAutoEngine::SleepEngine(2000);
		bRet = Proc_Return;
		break;
	}
	default:
		break;
	}
	return bRet;
}

BOOL CAutoMap::OnReturnTownProc()
{
	BOOL bRet = Proc_Continue;

	if (m_bReturnTown == FALSE)
		return bRet;

	if (g_GameActor.IsInTown() != TRUE)
	{
		XMsg(L"[ReturnTownProc] Character is not in town, try to return town");
		if (g_InvenInfo.GetReturnSheetCount() > 0)
		{
			XMsg(L"[ReturnTownProc] Return town by using sheet");
			g_InvenInfo.ReturnVillage();
			CAutoEngine::SleepEngine(2000);
		}
		else
		{
			XMsg(L"[ReturnTownProc] No returnsheet, buy one");
			g_AutoShop.BuyReturnSheet();
		}

		bRet = Proc_Return;
	}
	else
		m_bReturnTown = FALSE;

	return bRet;
}

void CAutoMap::ReturnTown()
{
	XMsg(L"[ReturnTown] Return to town");
	m_bReturnTown = TRUE;
}