// WorldHuntDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "WorldHuntDlg.h"
#include "afxdialogex.h"
#include "SettingDlg.h"
#include "AutoUIDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include "../Gmerteb/data/data.h"

// CWorldHuntDlg dialog

IMPLEMENT_DYNAMIC(CWorldHuntDlg, CDialogEx)

CWorldHuntDlg::CWorldHuntDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_WORLD_HUNT_PAGE, pParent)
{

}

CWorldHuntDlg::~CWorldHuntDlg()
{
}

void CWorldHuntDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_WORD_MAP, m_lstWorldMap);
}


BEGIN_MESSAGE_MAP(CWorldHuntDlg, CDialogEx)
	ON_BN_CLICKED(IDC_RDO_NOHUNT_WITH_PARTY, &CWorldHuntDlg::OnBnClickedRdoNohuntWithParty)
	ON_BN_CLICKED(IDC_RDO_SETTING_PARTY, &CWorldHuntDlg::OnBnClickedRdoSettingParty)
	ON_BN_CLICKED(IDC_RDO_RANDOM_PARTY, &CWorldHuntDlg::OnBnClickedRdoRandomParty)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CWorldHuntDlg::OnBnClickedBtnSaveThisAll)
	ON_BN_CLICKED(IDC_CHK_STAR_FORCE, &CWorldHuntDlg::OnBnClickedChkStarForce)
	ON_BN_CLICKED(IDC_CHK_ENTER_BEST_STARFORCE, &CWorldHuntDlg::OnBnClickedChkEnterBestStarforce)
	ON_BN_CLICKED(IDC_RDO_STARFORCE_PARTY, &CWorldHuntDlg::OnBnClickedRdoStarforceParty)
	ON_BN_CLICKED(IDC_RDO_EMUALTER_PARTY, &CWorldHuntDlg::OnBnClickedRdoEmualterParty)
END_MESSAGE_MAP()


// CWorldHuntDlg message handlers


BOOL CWorldHuntDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CWorldHuntDlg::OnBnClickedRdoNohuntWithParty()
{
	SET_CHECK(IDC_RDO_NOHUNT_WITH_PARTY, TRUE);
	SET_CHECK(IDC_RDO_RANDOM_PARTY, FALSE);
	SET_CHECK(IDC_RDO_SETTING_PARTY, FALSE);
}


void CWorldHuntDlg::OnBnClickedRdoSettingParty()
{
	SET_CHECK(IDC_RDO_NOHUNT_WITH_PARTY, FALSE);
	SET_CHECK(IDC_RDO_RANDOM_PARTY, FALSE);
	SET_CHECK(IDC_RDO_SETTING_PARTY, TRUE);
}


void CWorldHuntDlg::OnBnClickedRdoRandomParty()
{
	SET_CHECK(IDC_RDO_NOHUNT_WITH_PARTY, FALSE);
	SET_CHECK(IDC_RDO_RANDOM_PARTY, TRUE);
	SET_CHECK(IDC_RDO_SETTING_PARTY, FALSE);
}

HBRUSH CWorldHuntDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CChildPageDlg::OnCtlColor(pDC, pWnd, nCtlColor);

	if (nCtlColor == CTLCOLOR_STATIC)
	{
		if (pWnd->GetDlgCtrlID() == IDC_LBL_MAP_ATTENTION)
		{
			pDC->SetTextColor(RGB(255, 0, 0));
		}
	}

	return hbr;
}

void CWorldHuntDlg::InitControls()
{
	DWORD dwStyle = m_lstWorldMap.GetStyle();
	m_lstWorldMap.SetExtendedStyle(dwStyle | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_lstWorldMap.InsertColumn(0, _T("序號"), LVCFMT_LEFT, 40);
	m_lstWorldMap.InsertColumn(1, _T("本地名稱"), LVCFMT_LEFT, 120);
	m_lstWorldMap.InsertColumn(2, _T("狩獵的名字"), LVCFMT_LEFT, 150);
	CGridColumnTraitEdit* pTraitLevel = new CGridColumnTraitEdit;
	m_lstWorldMap.InsertColumnTrait(3, _T("Level"), LVCFMT_LEFT, 40, -1, pTraitLevel);
	m_lstWorldMap.SetSortable(FALSE);
	
	CString strItem;
	for (int i = 0; i < sizeof(g_aryWorldMapName) / sizeof(WorldMapName); i++)
	{
		if (g_aryWorldMapName[i].szWorld[0] == 0)
			break;

 		m_lstWorldMap.InsertItem(i, _T(""));
		strItem.Format(_T("%d"), i + 1);
		m_lstWorldMap.SetItemText(i, 0, strItem);
		m_lstWorldMap.SetItemText(i, 1, g_aryWorldMapName[i].szWorldGroup);
		m_lstWorldMap.SetItemText(i, 2, g_aryWorldMapName[i].szWorld);
		m_lstWorldMap.SetItemText(i, 3, _T("0"));
	}
}

void CWorldHuntDlg::SaveSetting(AutoSetting* pAutoSetting)
{
	WorldHuntSetting* pWorldHuntSetting = &pAutoSetting->stWorldHuntSetting;
	StarForceSetting* pStarForceSetting = &pAutoSetting->stStarForceSetting;
	AdditionalSetting* pAdditionalSetting = &pAutoSetting->stAdditionalSetting;
	PartySetting* pPartySetting = &pAutoSetting->stPartySetting;
	memset(pWorldHuntSetting, 0, sizeof(WorldHuntSetting));
	memset(pStarForceSetting, 0, sizeof(StarForceSetting));
	memset(pPartySetting, 0, sizeof(PartySetting));

	for (int i = 0; i < m_lstWorldMap.GetItemCount(); i++)
	{
		CString strLevel = m_lstWorldMap.GetItemText(i, 3);
		PHuntMapInfo pMapInfo = NULL;
		if (i < MAX_WORLD_MAP_COUNT)
			pMapInfo = &pWorldHuntSetting->aryHuntMapInfo[i];
		else
			pMapInfo = &pAdditionalSetting->aryHuntMapExInfo[i - MAX_WORLD_MAP_COUNT];
		pMapInfo->dwHuntLevel = _tcstol(strLevel, NULL, 10);
		pMapInfo->dwMapIndex = i;
	}
	pWorldHuntSetting->dwHuntMapCount = m_lstWorldMap.GetItemCount();
	pStarForceSetting->bStarForce = GET_CHECK(IDC_CHK_STAR_FORCE);
	pStarForceSetting->bEnterBestStarForce = GET_CHECK(IDC_CHK_ENTER_BEST_STARFORCE);
	pStarForceSetting->dwStarForceLevel = GET_WND_INT(IDC_EDT_STAR_FORCE_LEVEL);
	pStarForceSetting->dwMaxStarLevel = GET_WND_INT(IDC_EDT_MAX_STAR_LEVEL);


	pPartySetting->bBanishIdlePlayer = GET_CHECK(IDC_CHK_PARTY_RECRUIT_TIME);
/*
	pPartySetting->bReorganizeParty = GET_CHECK(IDC_CHK_PARTY_REORGNIZE);
	pPartySetting->dwReoganizePartyInterval = GetDlgItemInt(IDC_EDT_PARTY_REORGANIZE_INTERVAL);
	if (pPartySetting->dwReoganizePartyInterval < 5 || pPartySetting->dwReoganizePartyInterval > 1000)
		pPartySetting->dwReoganizePartyInterval = 60;*/
	pWorldHuntSetting->dwAutoUserCount = GET_WND_INT(IDC_EDT_AUTO_USER_COUNT);

	//pStarForceSetting->bUseStarForceParty = GET_CHECK(IDC_RDO_STARFORCE_PARTY);
	//pStarForceSetting->bUseStarForceParty = FALSE;

	pWorldHuntSetting->bUseNoHuntTeleport = GET_CHECK(IDC_CHK_USE_NO_HUNT_TELEPORT);
	pWorldHuntSetting->dwNoHuntTelportTimeFrom = GetDlgItemInt(IDC_EDT_NO_HUNT_TELEPORT_FROM);
	if (pWorldHuntSetting->dwNoHuntTelportTimeFrom == 0)
		pWorldHuntSetting->dwNoHuntTelportTimeFrom = 10;
	pWorldHuntSetting->dwNoHuntTelportTimeTo = GetDlgItemInt(IDC_EDT_NO_HUNT_TELEPORT_TO);
	if (pWorldHuntSetting->dwNoHuntTelportTimeTo == 0)
		pWorldHuntSetting->dwNoHuntTelportTimeTo = 20;
	if (pWorldHuntSetting->dwNoHuntTelportTimeFrom > pWorldHuntSetting->dwNoHuntTelportTimeTo)
		pWorldHuntSetting->dwNoHuntTelportTimeTo = pWorldHuntSetting->dwNoHuntTelportTimeFrom;
}

void CWorldHuntDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	WorldHuntSetting* pWorldHuntSetting = &pAutoSetting->stWorldHuntSetting;
	StarForceSetting* pStarForceSetting = &pAutoSetting->stStarForceSetting;
	AdditionalSetting* pAddtionalSetting = &pAutoSetting->stAdditionalSetting;
	PartySetting* pPartySetting = &pAutoSetting->stPartySetting;
	CString strLevel = _T("");

	int nItemCount = m_lstWorldMap.GetItemCount();
	for (int i = 0; i < m_lstWorldMap.GetItemCount(); i++)
	{
		m_lstWorldMap.SetItemText(i, 3, _T(""));
	}

	for (DWORD dwIndex = 0; dwIndex < m_lstWorldMap.GetItemCount(); dwIndex++)
	{
		PHuntMapInfo pMapInfo = NULL;
		if (dwIndex < MAX_WORLD_MAP_COUNT)
			pMapInfo = &pWorldHuntSetting->aryHuntMapInfo[dwIndex];
		else
			pMapInfo = &pAddtionalSetting->aryHuntMapExInfo[dwIndex - MAX_WORLD_MAP_COUNT];
		strLevel.Format(_T("%d"), pMapInfo->dwHuntLevel);
		m_lstWorldMap.SetItemText(dwIndex, 3, strLevel);
	}
	SET_CHECK(IDC_CHK_STAR_FORCE, pStarForceSetting->bStarForce);
	/*ENABLE_WINDOW(IDC_CHK_ENTER_BEST_STARFORCE, pStarForceSetting->bStarForce);
	ENABLE_WINDOW(IDC_EDT_STAR_FORCE_LEVEL, pStarForceSetting->bStarForce);*/

	SET_CHECK(IDC_CHK_ENTER_BEST_STARFORCE, pStarForceSetting->bEnterBestStarForce);
	if(pStarForceSetting->bStarForce == TRUE)
		ENABLE_WINDOW(IDC_EDT_STAR_FORCE_LEVEL, !pStarForceSetting->bEnterBestStarForce);
	SET_WND_INT(IDC_EDT_STAR_FORCE_LEVEL, pStarForceSetting->dwStarForceLevel);
	SET_WND_INT(IDC_EDT_MAX_STAR_LEVEL, pStarForceSetting->dwMaxStarLevel);

	SET_CHECK(IDC_CHK_PARTY_RECRUIT_TIME, pPartySetting->bBanishIdlePlayer);
	SET_WND_INT(IDC_EDT_AUTO_USER_COUNT, pWorldHuntSetting->dwAutoUserCount);

	SET_CHECK(IDC_RDO_STARFORCE_PARTY, pStarForceSetting->bUseStarForceParty);
	SET_CHECK(IDC_RDO_EMUALTER_PARTY, !pStarForceSetting->bUseStarForceParty);

	SET_CHECK(IDC_CHK_USE_NO_HUNT_TELEPORT, pWorldHuntSetting->bUseNoHuntTeleport);;
	if (pWorldHuntSetting->dwNoHuntTelportTimeFrom == 0)
		pWorldHuntSetting->dwNoHuntTelportTimeFrom = 10;
	SetDlgItemInt(IDC_EDT_NO_HUNT_TELEPORT_FROM, pWorldHuntSetting->dwNoHuntTelportTimeFrom);
	if (pWorldHuntSetting->dwNoHuntTelportTimeTo == 0)
		pWorldHuntSetting->dwNoHuntTelportTimeTo = 20;
	if (pWorldHuntSetting->dwNoHuntTelportTimeFrom > pWorldHuntSetting->dwNoHuntTelportTimeTo)
		pWorldHuntSetting->dwNoHuntTelportTimeTo = pWorldHuntSetting->dwNoHuntTelportTimeFrom;
	SetDlgItemInt(IDC_EDT_NO_HUNT_TELEPORT_TO, pWorldHuntSetting->dwNoHuntTelportTimeTo);
/*
	SET_CHECK(IDC_CHK_PARTY_REORGNIZE, pPartySetting->bReorganizeParty);
	if (pPartySetting->dwReoganizePartyInterval < 5 || pPartySetting->dwReoganizePartyInterval > 1000)
		pPartySetting->dwReoganizePartyInterval = 60;
	SetDlgItemInt(IDC_EDT_PARTY_REORGANIZE_INTERVAL, pPartySetting->dwReoganizePartyInterval);*/
}


void CWorldHuntDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = (CSettingDlg*)theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_World_Hunt);
}


void CWorldHuntDlg::OnBnClickedChkStarForce()
{
	if (GET_CHECK(IDC_CHK_STAR_FORCE))
	{
		ENABLE_WINDOW(IDC_CHK_ENTER_BEST_STARFORCE, TRUE);
		ENABLE_WINDOW(IDC_EDT_STAR_FORCE_LEVEL, !GET_CHECK(IDC_CHK_ENTER_BEST_STARFORCE));
	}
	else
	{
		ENABLE_WINDOW(IDC_CHK_ENTER_BEST_STARFORCE, FALSE);
		ENABLE_WINDOW(IDC_EDT_STAR_FORCE_LEVEL, FALSE);
	}
}


void CWorldHuntDlg::OnBnClickedChkEnterBestStarforce()
{
	if (GET_CHECK(IDC_CHK_ENTER_BEST_STARFORCE))
		ENABLE_WINDOW(IDC_EDT_STAR_FORCE_LEVEL, FALSE);
	else
		ENABLE_WINDOW(IDC_EDT_STAR_FORCE_LEVEL, TRUE);
}

void CWorldHuntDlg::OnBnClickedRdoEmualterParty()
{
	SET_CHECK(IDC_RDO_EMUALTER_PARTY, TRUE);
	SET_CHECK(IDC_RDO_STARFORCE_PARTY, FALSE);
}

void CWorldHuntDlg::OnBnClickedRdoStarforceParty()
{
	SET_CHECK(IDC_RDO_EMUALTER_PARTY, FALSE);
	SET_CHECK(IDC_RDO_STARFORCE_PARTY, TRUE);
}