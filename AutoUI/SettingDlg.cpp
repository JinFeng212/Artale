// SettingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "SettingDlg.h"
#include "afxdialogex.h"
#include "SocketManager.h"
#include "AutoManager.h"
#include "AutoUIDlg.h"
#include "../common/StringDefine.h"
#include "MajorDlg.h"
#include "DungeonDlg.h"
#include "PartyDlg.h"
#include "HuntDlg.h"
#include "WorldHuntDlg.h"
#include "ItemDlg.h"
#include "ScheduleDlg.h"
#include "AuctionDlg.h"
#include "DebugDlg.h"
#include "ForgeDlg.h"
#include "SkillDlg.h"
#include "ShopBuyDlg.h"
#include "../common/CryString.h"
#include "MultiSettingDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CSettingDlg dialog

IMPLEMENT_DYNAMIC(CSettingDlg, CDialog)

CSettingDlg::CSettingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(IDD_SETTING, pParent)
{
	m_pMajorDlg = NULL;
	m_pDungeonDlg = NULL;
	//m_pPartyDlg = NULL;
	m_pHuntDlg = NULL;
	m_pSkillDlg = NULL;
	m_pWorldHuntDlg = NULL;
	m_pItemDlg = NULL;
	m_pShopBuyDlg = NULL;
	m_pScheduleDlg = NULL;
	m_pAuctionDlg = NULL;
	m_pForgeDlg = NULL;
	m_pDebugDlg = NULL;

	for (int i = 0; i < GD_SETTING_PAGE_COUNT; i++)
	{
		m_aryPageWnds[i] = NULL;
	}
	m_pCurShowWnd = NULL;

	m_nCurGameNo = -1;
}

CSettingDlg::~CSettingDlg()
{
	ReleaseControls();
}

void CSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_FILE_NAME, m_cboFileName);
	DDX_Control(pDX, IDC_TAB_SETTING, m_tabSetting);
}


BOOL CSettingDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InitControls();

	return TRUE;
}

BEGIN_MESSAGE_MAP(CSettingDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_START, &CSettingDlg::OnBnClickedBtnStart)
	ON_BN_CLICKED(IDC_BTN_STOP, &CSettingDlg::OnBnClickedBtnStop)
	ON_BN_CLICKED(IDC_BTN_SAVE, &CSettingDlg::OnBnClickedBtnSave)
	ON_BN_CLICKED(IDC_BTN_SAVE_ALL, &CSettingDlg::OnBnClickedBtnSaveAll)
	ON_BN_CLICKED(IDC_BTN_LOAD, &CSettingDlg::OnBnClickedBtnLoad)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_SETTING, &CSettingDlg::OnTcnSelchangeTabSetting)
	ON_CBN_SELCHANGE(IDC_CBO_FILE_NAME, &CSettingDlg::OnCbnSelchangeCboFileName)
	ON_BN_CLICKED(IDC_BTN_PREV_EMUL, &CSettingDlg::OnBnClickedBtnPrevEmul)
	ON_BN_CLICKED(IDC_BTN_NEXT_EMUL, &CSettingDlg::OnBnClickedBtnNextEmul)
	ON_MESSAGE(GD_MSG_NEW_EMULATOR_NO, &CSettingDlg::OnResetGameSetting)
	ON_MESSAGE(GD_WM_UPDATE_SETTING_UI, &CSettingDlg::OnUpateUI)
	ON_MESSAGE(GD_WM_RELOAD_SKILL_INFO, &CSettingDlg::OnReloadSkillInfo)
	ON_MESSAGE(GD_WM_RELOAD_ITEM_INFO, &CSettingDlg::OnReloadInvenInfo)
END_MESSAGE_MAP()


// CSettingDlg message handlers


void CSettingDlg::OnBnClickedBtnStart()
{
	theMainDlg->StartAuto(m_nCurGameNo);
}


void CSettingDlg::OnBnClickedBtnStop()
{
	theMainDlg->StopAuto(m_nCurGameNo);
}


void CSettingDlg::OnBnClickedBtnSave()
{
	CString strFileName = _T("");

	m_cboFileName.GetWindowText(strFileName);

	if (strFileName.IsEmpty() == FALSE)
	{
		SaveSetting(strFileName);
		ACCOUNT_INFO* pAccountInfo = theMainDlg->GetAccountInfo(m_nCurGameNo);
		if (pAccountInfo != NULL)
		{
			memset(pAccountInfo->szSettingName, 0, sizeof(pAccountInfo->szSettingName));
			_tcscpy(pAccountInfo->szSettingName, strFileName);
			::PostMessage(theMainDlg->GetSafeHwnd(), MSG_SETTING_FILE_CHANGED, 0, 0);
		}

		theMainDlg->SendNewSetting(m_nCurGameNo);
	}
	else
	{
		MessageBox(_T("Please Input setting file name."), _T("Alarm"), MB_OK);
	}
}

void CSettingDlg::SaveThisSettingToAll(int nSettingIdx)
{
	CMultiSettingDlg *pMultiSettingDlg = new CMultiSettingDlg(this);
	if (pMultiSettingDlg->DoModal() == IDOK)
	{
		ApplySaveAllSetting(nSettingIdx);
	}
}

void CSettingDlg::ApplySaveAllSetting(int nSettingIdx)
{
	CString strFileName = _T("");

	m_cboFileName.GetWindowText(strFileName);

	if (strFileName.IsEmpty() == FALSE)
	{
		SaveSetting(strFileName);
		ACCOUNT_INFO* pAccountInfo = theMainDlg->GetAccountInfo(m_nCurGameNo);
		if (pAccountInfo != NULL)
		{
			_tcscpy(pAccountInfo->szSettingName, strFileName);
		}

		theMainDlg->PostMessage(GD_WM_APPLY_ALL_SETTING, (WPARAM)m_nCurGameNo, (LPARAM)nSettingIdx);
		theMainDlg->SendNewSetting(m_nCurGameNo);
	}
	else
	{
		MessageBox(_T("Please Input setting file name."), _T("Alarm"), MB_OK);
	}
}

void CSettingDlg::OnBnClickedBtnSaveAll()
{
	SaveThisSettingToAll(e_Setting_All);
}

void CSettingDlg::OnBnClickedBtnLoad()
{
	CString strFileName = _T("");

	m_cboFileName.GetWindowText(strFileName);

	if (strFileName.IsEmpty() == FALSE)
	{
		LoadSetting(strFileName);
	}
	else
	{
		MessageBox(_T("Please Input setting file name."), _T("Alarm"), MB_OK);
	}
}

void CSettingDlg::OnTcnSelchangeTabSetting(NMHDR *pNMHDR, LRESULT *pResult)
{
	int nIndex = m_tabSetting.GetCurSel();

	if (m_pCurShowWnd != NULL)
		m_pCurShowWnd->ShowWindow(SW_HIDE);

	m_pCurShowWnd = m_aryPageWnds[nIndex];

	if (m_pCurShowWnd != NULL)
		m_pCurShowWnd->ShowWindow(SW_SHOW);

	*pResult = 0;
}

void CSettingDlg::OnCbnSelchangeCboFileName()
{
	CString strFileName = _T("");

	m_cboFileName.GetLBText(m_cboFileName.GetCurSel(), strFileName);
	LoadSetting(strFileName);
}

void CSettingDlg::OnBnClickedBtnPrevEmul()
{
	if (m_nCurGameNo > 0)
	{
		int nPrevIndex = m_nCurGameNo - 1;

		if (theMainDlg->GetAccountInfo(nPrevIndex) != NULL)
		{
			PostMessage(GD_MSG_NEW_EMULATOR_NO, nPrevIndex, 0);
		}
	}
}


void CSettingDlg::OnBnClickedBtnNextEmul()
{
	if (m_nCurGameNo < MAX_DEVICE_NO - 1)
	{
		int nNextIndex = m_nCurGameNo + 1;

		if (theMainDlg->GetAccountInfo(nNextIndex) != NULL)
		{
			PostMessage(GD_MSG_NEW_EMULATOR_NO, nNextIndex, 0);
		}
	}
}

LRESULT CSettingDlg::OnResetGameSetting(WPARAM w, LPARAM l)
{
	m_nCurGameNo = (int)w;

	CSocketManager* pSocketManager = theMainDlg->GetSocketManager();
	CAutoManager* pAutoManager = theMainDlg->GetAutoManager();
	if (pSocketManager != NULL && pAutoManager != NULL)
	{
		//pAutoManager->InitItemInfo(m_nCurGameNo);
		pAutoManager->InitSkillInfo(m_nCurGameNo);
		CAClientSocket* pClientSocket = (CAClientSocket*)pAutoManager->GetSocket(m_nCurGameNo);
		pSocketManager->SendEventPacket(pClientSocket, m_nCurGameNo, e_UI_SO_Request_Skill);
	}

	RefreshSettingNames();
	ResetSetting();

	UpdateUI();

	if (m_pHuntDlg != NULL)
	{
		m_pHuntDlg->SetGameNo(m_nCurGameNo);
		m_pHuntDlg->LoadAllBuff();
	}

	if (m_pSkillDlg != NULL)
	{
		m_pSkillDlg->SetGameNo(m_nCurGameNo);
		m_pSkillDlg->LoadAllSkill();
	}

	if (m_pMajorDlg != NULL)
		m_pMajorDlg->SetGameNo(m_nCurGameNo);

	if (m_pDungeonDlg != NULL)
		m_pDungeonDlg->SetGameNo(m_nCurGameNo);

// 	if (m_pPartyDlg != NULL)
// 		m_pPartyDlg->SetGameNo(m_nCurGameNo);

	if (m_pWorldHuntDlg != NULL)
		m_pWorldHuntDlg->SetGameNo(m_nCurGameNo);

	if (m_pItemDlg != NULL)
		m_pItemDlg->SetGameNo(m_nCurGameNo);

	if (m_pShopBuyDlg != NULL)
		m_pShopBuyDlg->SetGameNo(m_nCurGameNo);

	if (m_pScheduleDlg != NULL)
		m_pScheduleDlg->SetGameNo(m_nCurGameNo);

	if (m_pAuctionDlg != NULL)
		m_pAuctionDlg->SetGameNo(m_nCurGameNo);

 	if (m_pForgeDlg != NULL)
 		m_pForgeDlg->SetGameNo(m_nCurGameNo);

	if (m_pDebugDlg != NULL)
		m_pDebugDlg->SetGameNo(m_nCurGameNo);

	return 0;
}

LRESULT CSettingDlg::OnUpateUI(WPARAM w, LPARAM l)
{
	UpdateUI();
	return 0;
}

LRESULT CSettingDlg::OnReloadInvenInfo(WPARAM w, LPARAM l)
{
	if (m_pItemDlg != NULL)
	{
		m_pItemDlg->ReloadItemInfo();
	}
	return 0;
}

LRESULT CSettingDlg::OnReloadSkillInfo(WPARAM w, LPARAM l)
{
	if (m_pHuntDlg != NULL)
	{
		m_pHuntDlg->ReloadSkillInfo();
	}
	if (m_pSkillDlg != NULL)
	{
		m_pSkillDlg->ReloadSkillInfo();
	}
	return 0;
}

void CSettingDlg::InitControls()
{
	int x, y, width, height;
	CRect rcTabControl;

	m_tabSetting.GetClientRect(&rcTabControl);

	x = 2; y = 22; 
	width = rcTabControl.Width() - x * 3; 
	height = rcTabControl.Height() - x - y;

	m_pMajorDlg = new CMajorDlg;
	m_pMajorDlg->Create(CMajorDlg::IDD, &m_tabSetting);
	m_pMajorDlg->MoveWindow(x, y, width, height);
	m_pMajorDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[0] = m_pMajorDlg;

	m_pDungeonDlg = new CDungeonDlg;
	m_pDungeonDlg->Create(CDungeonDlg::IDD, &m_tabSetting);
	m_pDungeonDlg->MoveWindow(x, y, width, height);
	m_pDungeonDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[1] = m_pDungeonDlg;

// 	m_pPartyDlg = new CPartyDlg;
// 	m_pPartyDlg->Create(CPartyDlg::IDD, &m_tabSetting);
// 	m_pPartyDlg->MoveWindow(x, y, width, height);
// 	m_pPartyDlg->ShowWindow(SW_HIDE);
// 	m_aryPageWnds[2] = m_pPartyDlg;

	m_pHuntDlg = new CHuntDlg;
	m_pHuntDlg->Create(CHuntDlg::IDD, &m_tabSetting);
	m_pHuntDlg->MoveWindow(x, y, width, height);
	m_pHuntDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[2] = m_pHuntDlg;

	m_pWorldHuntDlg = new CWorldHuntDlg;
	m_pWorldHuntDlg->Create(CWorldHuntDlg::IDD, &m_tabSetting);
	m_pWorldHuntDlg->MoveWindow(x, y, width, height);
	m_pWorldHuntDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[3] = m_pWorldHuntDlg;

	m_pItemDlg = new CItemDlg;
	m_pItemDlg->Create(CItemDlg::IDD, &m_tabSetting);
	m_pItemDlg->MoveWindow(x, y, width, height);
	m_pItemDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[4] = m_pItemDlg;

	m_pScheduleDlg = new CScheduleDlg;
	m_pScheduleDlg->Create(CScheduleDlg::IDD, &m_tabSetting);
	m_pScheduleDlg->MoveWindow(x, y, width, height);
	m_pScheduleDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[5] = m_pScheduleDlg;

	m_pAuctionDlg = new CAuctionDlg;
	m_pAuctionDlg->Create(CAuctionDlg::IDD, &m_tabSetting);
	m_pAuctionDlg->MoveWindow(x, y, width, height);
	m_pAuctionDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[6] = m_pAuctionDlg;

	m_pForgeDlg = new CForgeDlg;
	m_pForgeDlg->Create(CForgeDlg::IDD, &m_tabSetting);
	m_pForgeDlg->MoveWindow(x, y, width, height);
	m_pForgeDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[7] = m_pForgeDlg;

	/*m_pSkillDlg = new CSkillDlg;
	m_pSkillDlg->Create(CSkillDlg::IDD, &m_tabSetting);
	m_pSkillDlg->MoveWindow(x, y, width, height);
	m_pSkillDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[8] = m_pSkillDlg;*/

	m_pShopBuyDlg = new CShopBuyDlg;
	m_pShopBuyDlg->Create(CShopBuyDlg::IDD, &m_tabSetting);
	m_pShopBuyDlg->MoveWindow(x, y, width, height);
	m_pShopBuyDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[8] = m_pShopBuyDlg;
#if PRODUCT_LOG_MODE
	m_pDebugDlg = new CDebugDlg;
	m_pDebugDlg->Create(CDebugDlg::IDD, &m_tabSetting);
	m_pDebugDlg->MoveWindow(x, y, width, height);
	m_pDebugDlg->ShowWindow(SW_HIDE);
	m_aryPageWnds[9] = m_pDebugDlg;
#endif

	gCryString(GD_SETTING_PAGE_MAJOR);
	gCryString(GD_SETTING_PAGE_DUNGEON);
	gCryString(GD_SETTING_PAGE_PARTY);
	gCryString(GD_SETTING_PAGE_HUNT);
	gCryString(GD_SETTING_PAGE_WORLD);
	gCryString(GD_SETTING_PAGE_ITEM);
	gCryString(GD_SETTING_PAGE_SCHEDULE);
	gCryString(GD_SETTING_PAGE_AUCTION);
	gCryString(GD_SETTING_PAGE_FORGE);
	m_tabSetting.InsertItem(0, g_strGD_SETTING_PAGE_MAJOR);
	m_tabSetting.InsertItem(1, g_strGD_SETTING_PAGE_DUNGEON);
	//m_tabSetting.InsertItem(2, g_strGD_SETTING_PAGE_PARTY);
	m_tabSetting.InsertItem(2, g_strGD_SETTING_PAGE_HUNT);
	m_tabSetting.InsertItem(3, g_strGD_SETTING_PAGE_WORLD);
	m_tabSetting.InsertItem(4, g_strGD_SETTING_PAGE_ITEM);
	m_tabSetting.InsertItem(5, g_strGD_SETTING_PAGE_SCHEDULE);
	m_tabSetting.InsertItem(6, g_strGD_SETTING_PAGE_AUCTION);
	m_tabSetting.InsertItem(7, g_strGD_SETTING_PAGE_FORGE);
	//m_tabSetting.InsertItem(8, L"額外技能");
	m_tabSetting.InsertItem(8, L"商店");
#if PRODUCT_LOG_MODE
	m_tabSetting.InsertItem(9, _T("調試"));
#endif

	m_pCurShowWnd = m_pMajorDlg;
	m_pCurShowWnd->ShowWindow(SW_SHOW);
}

void CSettingDlg::ReleaseControls()
{
	if (m_pMajorDlg != NULL)
	{
		delete m_pMajorDlg;
		m_pMajorDlg = NULL;
	}

	if (m_pDungeonDlg != NULL)
	{
		delete m_pDungeonDlg;
		m_pDungeonDlg = NULL;
	}

// 	if (m_pPartyDlg != NULL)
// 	{
// 		delete m_pPartyDlg;
// 		m_pPartyDlg = NULL;
// 	}

	if (m_pHuntDlg != NULL)
	{
		delete m_pHuntDlg;
		m_pHuntDlg = NULL;
	}

	if (m_pSkillDlg != NULL)
	{
		delete m_pSkillDlg;
		m_pSkillDlg = NULL;
	}

	if (m_pWorldHuntDlg != NULL)
	{
		delete m_pWorldHuntDlg;
		m_pWorldHuntDlg = NULL;
	}

	if (m_pItemDlg != NULL)
	{
		delete m_pItemDlg;
		m_pItemDlg = NULL;
	}

	if (m_pScheduleDlg != NULL)
	{
		delete m_pScheduleDlg;
		m_pScheduleDlg = NULL;
	}

	if (m_pAuctionDlg != NULL)
	{
		delete m_pAuctionDlg;
		m_pAuctionDlg = NULL;
	}

	if (m_pForgeDlg != NULL)
	{
		delete m_pForgeDlg;
		m_pForgeDlg = NULL;
	}

	if (m_pDebugDlg != NULL)
	{
		delete m_pDebugDlg;
		m_pDebugDlg = NULL;
	}

	if (m_pShopBuyDlg != NULL)
	{
		delete m_pShopBuyDlg;
		m_pShopBuyDlg = NULL;
	}
}

void CSettingDlg::ResetSetting()
{
	ACCOUNT_INFO* pAccountInfo = theMainDlg->GetAccountInfo(m_nCurGameNo);
	if (pAccountInfo != NULL)
	{
		LoadSetting(pAccountInfo->szSettingName);
	}
}

void CSettingDlg::RefreshSettingNames()
{
	CString strSettingFolder;
	CString strFileName;
	gCryString(GD_STR_SETTING_DIRECTORY_NAME);
	CString strSettingName = g_strGD_STR_SETTING_DIRECTORY_NAME;
	strSettingFolder.Format(_T("%s\\%s\\%d\\*.*"), GetAppPath(), strSettingName.GetBuffer(), m_nCurGameNo);
	CFileFind finder;

	m_cboFileName.ResetContent();

	BOOL bWorking = finder.FindFile(strSettingFolder);

	while (bWorking == TRUE)
	{
		bWorking = finder.FindNextFile();

		if (finder.IsDirectory() == TRUE)
			continue;

		if (finder.IsDots() == TRUE)
			continue;

		strFileName = finder.GetFileName();
		if (strFileName.Find(_T(".sav")) > -1)
			continue;
		m_cboFileName.AddString(strFileName);
	}

	ACCOUNT_INFO* pAccountInfo = theMainDlg->GetAccountInfo(m_nCurGameNo);
	m_cboFileName.SelectString(0, pAccountInfo->szSettingName);
}

void CSettingDlg::SaveSetting(const TCHAR* szFileName)
{
	if (szFileName != NULL && _tcslen(szFileName) > 0)
	{
		AutoSetting* pAutoSetting = new AutoSetting;

		memset(pAutoSetting, 0, sizeof(AutoSetting));

		if (m_pMajorDlg != NULL)
			m_pMajorDlg->SaveSetting(pAutoSetting);

// 		if (m_pPartyDlg != NULL)
// 			m_pPartyDlg->SaveSetting(pAutoSetting);

		///////////////////////////////////////////////// 2019-01-08 Added By KCB
		AutoSetting* pOrgSetting = new AutoSetting;

		memset(pOrgSetting, 0, sizeof(AutoSetting));

		PACCOUNT_INFO pAccountInfo = theMainDlg->GetAccountInfo(m_nCurGameNo);
		gCryString(GD_STR_SETTING_DIRECTORY_NAME);
		CString strSettingName = g_strGD_STR_SETTING_DIRECTORY_NAME;
		if (LoadDataFromFile(strSettingName.GetBuffer(), pAccountInfo->szSettingName, pOrgSetting, sizeof(AutoSetting), m_nCurGameNo) == FALSE)
		{
			gCryString(GD_STR_DEFAULT_SETTING_NAME);
			CString strDefaultSettingName = g_strGD_STR_DEFAULT_SETTING_NAME;
			LoadDataFromFile(strSettingName.GetBuffer(), strDefaultSettingName.GetBuffer(), pOrgSetting, sizeof(AutoSetting), -1);
		}
		//////////////////////////////////////////////////////////////////////////

		if (m_pHuntDlg != NULL)
			m_pHuntDlg->SaveSetting(pAutoSetting, pOrgSetting);

		if (m_pDungeonDlg != NULL)
			m_pDungeonDlg->SaveSetting(pAutoSetting);

		pAutoSetting->stMajorSetting.dwContinent = pOrgSetting->stMajorSetting.dwContinent;
		pAutoSetting->stMajorSetting.dwServer = pOrgSetting->stMajorSetting.dwServer;

		if (pAutoSetting->stMajorSetting.dwContinent == e_ContinentType_America)
		{
			if (pAutoSetting->stMajorSetting.dwServer != 3 && pAutoSetting->stMajorSetting.dwServer != 6)
				pAutoSetting->stMajorSetting.dwServer = 3;
		}
		else if (pAutoSetting->stMajorSetting.dwContinent == e_ContinentType_Asia1)
		{
			if (pAutoSetting->stMajorSetting.dwServer == 0 || pAutoSetting->stMajorSetting.dwServer == 6)
				pAutoSetting->stMajorSetting.dwServer = 8;
			else if (pAutoSetting->stMajorSetting.dwServer == 2 || pAutoSetting->stMajorSetting.dwServer == 5)
				pAutoSetting->stMajorSetting.dwServer = 9;
		}
		
		if (m_pWorldHuntDlg != NULL)
			m_pWorldHuntDlg->SaveSetting(pAutoSetting);

		//pAutoSetting->stWorldHuntSetting.bAutoParty = pOrgSetting->stWorldHuntSetting.bAutoParty;
		pAutoSetting->stWorldHuntSetting.dwPartyHuntMode = pOrgSetting->stWorldHuntSetting.dwPartyHuntMode;


		if (m_pItemDlg != NULL)
			m_pItemDlg->SaveSetting(pAutoSetting);

		if (m_pScheduleDlg != NULL)
			m_pScheduleDlg->SaveSetting(pAutoSetting);

		if (m_pAuctionDlg != NULL)
			m_pAuctionDlg->SaveSetting(pAutoSetting);

		if (m_pForgeDlg != NULL)
			m_pForgeDlg->SaveSetting(pAutoSetting);

		if (m_pSkillDlg != NULL)
			m_pSkillDlg->SaveSetting(pAutoSetting, pOrgSetting);

		if (m_pShopBuyDlg != NULL)
			m_pShopBuyDlg->SaveSetting(pAutoSetting);

		if (pOrgSetting)
			delete pOrgSetting;

		SaveDataToFile(strSettingName.GetBuffer(), szFileName, pAutoSetting, sizeof(AutoSetting), m_nCurGameNo);

		delete pAutoSetting;
	}
}

void CSettingDlg::LoadSetting(const TCHAR* szFileName)
{
	AutoSetting* pAutoSetting = new AutoSetting;

	memset(pAutoSetting, 0, sizeof(AutoSetting));

	gCryString(GD_STR_SETTING_DIRECTORY_NAME);
	CString strSettingDirName = g_strGD_STR_SETTING_DIRECTORY_NAME;
	if (LoadDataFromFile(strSettingDirName.GetBuffer(), szFileName, pAutoSetting, sizeof(AutoSetting), m_nCurGameNo) == FALSE)
	{
		gCryString(GD_STR_DEFAULT_SETTING_NAME);
		CString strDefaultSettingName = g_strGD_STR_DEFAULT_SETTING_NAME;
		LoadDataFromFile(strSettingDirName.GetBuffer(), strDefaultSettingName.GetBuffer(), pAutoSetting, sizeof(AutoSetting), -1);
	}

	if (m_pMajorDlg != NULL)
		m_pMajorDlg->LoadSetting(pAutoSetting);

	if (m_pDungeonDlg != NULL)
		m_pDungeonDlg->LoadSetting(pAutoSetting);

// 	if (m_pPartyDlg != NULL)
// 		m_pPartyDlg->LoadSetting(pAutoSetting);

	if (m_pHuntDlg != NULL)
		m_pHuntDlg->LoadSetting(pAutoSetting);

	if (m_pWorldHuntDlg != NULL)
		m_pWorldHuntDlg->LoadSetting(pAutoSetting);

	if (m_pItemDlg != NULL)
		m_pItemDlg->LoadSetting(pAutoSetting);

	if (m_pScheduleDlg != NULL)
		m_pScheduleDlg->LoadScheduleSetting(pAutoSetting);

	if (m_pAuctionDlg != NULL)
		m_pAuctionDlg->LoadSetting(pAutoSetting);

	if (m_pForgeDlg != NULL)
		m_pForgeDlg->LoadSetting(pAutoSetting);

	if (m_pSkillDlg != NULL)
		m_pSkillDlg->LoadSetting(pAutoSetting);

	if (m_pShopBuyDlg != NULL)
		m_pShopBuyDlg->LoadSetting(pAutoSetting);

	delete pAutoSetting;
}

void CSettingDlg::UpdateUI()
{
	CAutoManager* pManager = theMainDlg->GetAutoManager();
	
	if (pManager->IsLogined(m_nCurGameNo) == TRUE)
	{
		if (pManager->IsAutoStart(m_nCurGameNo) == TRUE)
		{
			ENABLE_WINDOW(IDC_BTN_START, FALSE);
			ENABLE_WINDOW(IDC_BTN_STOP, TRUE);
		}
		else
		{
			ENABLE_WINDOW(IDC_BTN_START, TRUE);
			ENABLE_WINDOW(IDC_BTN_STOP, FALSE);
		}
	}
	else
	{
		ENABLE_WINDOW(IDC_BTN_START, FALSE);
		ENABLE_WINDOW(IDC_BTN_STOP, FALSE);
	}

	CString strCaption = _T("");
	strCaption.Format(_T("%d"), m_nCurGameNo + 1);
	SetWindowText(strCaption);
}

