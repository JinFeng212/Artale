// HuntDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "AutoUIDlg.h"
#include "HuntDlg.h"
#include "afxdialogex.h"
#include "AutoManager.h"
#include "../common/StringDefine.h"
#include "../common/CryString.h"
#include "../common/BaseFunc.h"
#include "SettingDlg.h"
#include "AutoUIDlg.h"
#include "../common/BombAction.h"

// CHuntDlg dialog

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CHuntDlg, CDialogEx)

CHuntDlg::CHuntDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_HUNT_PAGE, pParent)
{
	InitVariables();
}

CHuntDlg::~CHuntDlg()
{
}

void CHuntDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_BUFF_0, m_cboBuff0);
	DDX_Control(pDX, IDC_CBO_BUFF_1, m_cboBuff1);
	DDX_Control(pDX, IDC_CBO_BUFF_2, m_cboBuff2);
	DDX_Control(pDX, IDC_CBO_BUFF_3, m_cboBuff3);
	DDX_Control(pDX, IDC_CBO_BUFF_4, m_cboBuff4);
	DDX_Control(pDX, IDC_CBO_BUFF_5, m_cboBuff5);
	DDX_Control(pDX, IDC_CBO_BUFF_6, m_cboBuff6);
	DDX_Control(pDX, IDC_CBO_BUFF_7, m_cboBuff7);
	DDX_Control(pDX, IDC_CBO_BUFF_8, m_cboBuff8);
	DDX_Control(pDX, IDC_CBO_SKILL_0, m_cboSkill0);
	DDX_Control(pDX, IDC_CBO_SKILL_1, m_cboSkill1);
	DDX_Control(pDX, IDC_CBO_SKILL_2, m_cboSkill2);
	DDX_Control(pDX, IDC_CBO_SKILL_3, m_cboSkill3);
	DDX_Control(pDX, IDC_CBO_SKILL_4, m_cboSkill4);
	DDX_Control(pDX, IDC_CBO_SKILL_5, m_cboSkill5);
	DDX_Control(pDX, IDC_CBO_SKILL_6, m_cboSkill6);
	DDX_Control(pDX, IDC_SDR_ACCESS_DISTANCE, m_sdrAccessDistance);
	DDX_Control(pDX, IDC_CBO_GAME_AUTO_LEVEL, m_cboGameAutoLevel);
	DDX_Control(pDX, IDC_CBO_CONVERT_GAMEAUTO_LEVEL, m_ctrlGameHuntConvertLevel);
}


BEGIN_MESSAGE_MAP(CHuntDlg, CDialogEx)
	ON_BN_CLICKED(IDC_RDO_USE_GAME_AUTO, &CHuntDlg::OnBnClickedRdoUseGameAuto)
	ON_BN_CLICKED(IDC_RDO_USE_MY_AUTO, &CHuntDlg::OnBnClickedRdoUseMyAuto)
	ON_EN_CHANGE(IDC_EDT_ACCESS_DISTANCE, &CHuntDlg::OnChangeEdtAccessDistance)
	ON_BN_CLICKED(IDC_RDO_USE_MIX_AUTO, &CHuntDlg::OnBnClickedRdoUseMixAuto)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CHuntDlg::OnBnClickedBtnSaveThisAll)
	ON_BN_CLICKED(IDC_CHK_USE_EQUIPED_SKILL, &CHuntDlg::OnBnClickedChkUseEquipedSkill)
	ON_BN_CLICKED(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, &CHuntDlg::OnBnClickedRdoUseGameautoAfterSelf)
	ON_BN_CLICKED(IDC_RDO_USE_TOGGLE_HUNT, &CHuntDlg::OnBnClickedRdoUseToggleHunt)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CHuntDlg message handlers


BOOL CHuntDlg::OnInitDialog()
{
	CChildPageDlg::OnInitDialog();

	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_AUTO_BUFF)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_PET_BUFF)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_EQUIPED_SKILL)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_LEVEL_0)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_LEVEL_1)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_LEVEL_2)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_LEVEL_3)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_LEVEL_4)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_LEVEL_5)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_USE_LEVEL_6)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_100LV_MOUNT_SKILL_1)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_100LV_MOUNT_SKILL_2)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_100LV_MOUNT_SKILL_3)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_100LV_MOUNT_SKILL_4)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_100LV_MOUNT_SKILL_5)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_100LV_MOUNT_SKILL_6)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_100LV_MOUNT_SKILL_7)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_RDO_USE_MY_AUTO)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_RDO_USE_MIX_AUTO)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_RDO_USE_TOGGLE_HUNT)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_TOGGLE_HUNT_USE_SLEEP)->GetSafeHwnd(), L"", L"");
	::SetWindowTheme(GetDlgItem(IDC_CHK_TOGGLE_USE_MANUAL_HUNT)->GetSafeHwnd(), L"", L"");

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CHuntDlg::OnBnClickedRdoUseGameAuto()
{
	SET_CHECK(IDC_RDO_USE_GAME_AUTO, TRUE);
	SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
	SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	UpdateAutoHuntUI();
}


void CHuntDlg::OnBnClickedRdoUseMyAuto()
{
	SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MY_AUTO, TRUE);
	SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
	SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	UpdateAutoHuntUI();
}

void CHuntDlg::OnBnClickedRdoUseMixAuto()
{
	SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MIX_AUTO, TRUE);
	SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
	SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	UpdateAutoHuntUI();
}

void CHuntDlg::OnBnClickedRdoUseGameautoAfterSelf()
{
	SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, TRUE);
	SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	UpdateAutoHuntUI();
}

void CHuntDlg::OnChangeEdtAccessDistance()
{
	int nPos = GET_WND_INT(IDC_EDT_ACCESS_DISTANCE) - MIN_ACCESS_DISTANCE;
	if (nPos < 0)
		nPos = 0;
	m_sdrAccessDistance.SetPos(nPos);
}

void CHuntDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	if (pScrollBar != NULL && pScrollBar == (CScrollBar*)&m_sdrAccessDistance)
	{
		int nPos = m_sdrAccessDistance.GetPos();
		SET_WND_INT(IDC_EDT_ACCESS_DISTANCE, nPos + MIN_ACCESS_DISTANCE);
	}
	CChildPageDlg::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CHuntDlg::InitControls()
{
	LoadAllBuff();

	for (int i = e_PotionBuyType_Equal; i < e_PotionBuyType_Num; i++)
	{
		((CComboBox*)GetDlgItem(IDC_CBO_HP_POTION_LEVEL))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MP_POTION_LEVEL))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_HP_POTION_LEVEL1))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_HP_POTION_LEVEL2))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_HP_POTION_LEVEL3))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_HP_POTION_LEVEL4))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MP_POTION_LEVEL1))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MP_POTION_LEVEL2))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MP_POTION_LEVEL3))->AddString(g_aryBuyPotionLevelString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MP_POTION_LEVEL4))->AddString(g_aryBuyPotionLevelString[i]);
	}
	SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL, 0);
	SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL, 0);

	m_sdrAccessDistance.SetRange(0, MAX_ACCESS_DISTANCE - MIN_ACCESS_DISTANCE);
	m_sdrAccessDistance.SetPos(0);
	m_sdrAccessDistance.SetLineSize(1);
	m_sdrAccessDistance.SetPageSize(2);
	m_sdrAccessDistance.SetTicFreq(1);
	SET_WND_INT(IDC_EDT_ACCESS_DISTANCE, MIN_ACCESS_DISTANCE);

	CString strItem;
	gCryString(GD_INT_FORMAT_STR);
	CString strIntFormat = g_strGD_INT_FORMAT_STR;
	for (int i = GD_MIN_THRESHOLD_LEVEL; i <= GD_MAX_THRESHOLD_LEVEL; i++)
	{
		strItem.Format(strIntFormat, i);
		m_cboGameAutoLevel.AddString(strItem);
		m_ctrlGameHuntConvertLevel.AddString(strItem);
	}
	m_cboGameAutoLevel.SetCurSel(119);
	m_ctrlGameHuntConvertLevel.SetCurSel(119);
}

void CHuntDlg::InitVariables()
{
	memset(m_aryBuffNames, 0, sizeof(m_aryBuffNames));
	memset(m_arySkillNames, 0, sizeof(m_arySkillNames));
}

void CHuntDlg::UpdateAutoHuntUI()
{
	if (GET_CHECK(IDC_RDO_USE_GAME_AUTO) == TRUE)
	{
		ENABLE_WINDOW(IDC_EDT_ACCESS_DISTANCE, FALSE);
		ENABLE_WINDOW(IDC_SDR_ACCESS_DISTANCE, FALSE);
		ENABLE_WINDOW(IDC_CBO_GAME_AUTO_LEVEL, FALSE);
		ENABLE_WINDOW(IDC_CBO_CONVERT_GAMEAUTO_LEVEL, FALSE);
	}
	else if (GET_CHECK(IDC_RDO_USE_MY_AUTO) == TRUE)
	{
		ENABLE_WINDOW(IDC_EDT_ACCESS_DISTANCE, TRUE);
		ENABLE_WINDOW(IDC_SDR_ACCESS_DISTANCE, TRUE);
		ENABLE_WINDOW(IDC_CBO_GAME_AUTO_LEVEL, FALSE);
		ENABLE_WINDOW(IDC_CBO_CONVERT_GAMEAUTO_LEVEL, FALSE);
	}
	else if (GET_CHECK(IDC_RDO_USE_MIX_AUTO) == TRUE)
	{
		ENABLE_WINDOW(IDC_EDT_ACCESS_DISTANCE, TRUE);
		ENABLE_WINDOW(IDC_SDR_ACCESS_DISTANCE, TRUE);
		ENABLE_WINDOW(IDC_CBO_GAME_AUTO_LEVEL, TRUE);
		ENABLE_WINDOW(IDC_CBO_CONVERT_GAMEAUTO_LEVEL, FALSE);
	}
	else if (GET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF) == TRUE)
	{
		ENABLE_WINDOW(IDC_EDT_ACCESS_DISTANCE, TRUE);
		ENABLE_WINDOW(IDC_SDR_ACCESS_DISTANCE, TRUE);
		ENABLE_WINDOW(IDC_CBO_GAME_AUTO_LEVEL, FALSE);
		ENABLE_WINDOW(IDC_CBO_CONVERT_GAMEAUTO_LEVEL, TRUE);
	}
	else if (GET_CHECK(IDC_RDO_USE_TOGGLE_HUNT) == TRUE)
	{
		ENABLE_WINDOW(IDC_EDT_ACCESS_DISTANCE, FALSE);
		ENABLE_WINDOW(IDC_SDR_ACCESS_DISTANCE, FALSE);
		ENABLE_WINDOW(IDC_CBO_GAME_AUTO_LEVEL, FALSE);
		ENABLE_WINDOW(IDC_CBO_CONVERT_GAMEAUTO_LEVEL, FALSE);
	}

	BOOL bToggleHunt = GET_CHECK(IDC_RDO_USE_TOGGLE_HUNT);
	ENABLE_WINDOW(IDC_EDT_TOGGLE_AUTO_HUNT_MIN, bToggleHunt);
	ENABLE_WINDOW(IDC_EDT_TOGGLE_AUTO_HUNT_MAX, bToggleHunt);
	ENABLE_WINDOW(IDC_CHK_TOGGLE_HUNT_USE_SLEEP, bToggleHunt);
	ENABLE_WINDOW(IDC_CHK_TOGGLE_USE_MANUAL_HUNT, bToggleHunt);
	ENABLE_WINDOW(IDC_EDT_TOGGLE_HUNT_SLEEP_TIME, bToggleHunt);
	ENABLE_WINDOW(IDC_EDT_TOGGLE_HUNT_MANUAL_TIME, bToggleHunt);

	BOOL bUseRandomSkill = GET_CHECK(IDC_CHK_USE_EQUIPED_SKILL);

	ENABLE_WINDOW(IDC_EDT_EQUIPED_SKILL_LEVEL, bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_COOLLTIME_FROM_MS, bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_COOLLTIME_TO_MS, bUseRandomSkill);

	ENABLE_WINDOW(IDC_CHK_USE_SKILL_0, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_SKILL_1, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_SKILL_2, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_SKILL_3, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_SKILL_4, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_SKILL_5, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_SKILL_6, !bUseRandomSkill);

	/*ENABLE_WINDOW(IDC_CBO_SKILL_0, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CBO_SKILL_1, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CBO_SKILL_2, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CBO_SKILL_3, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CBO_SKILL_4, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CBO_SKILL_5, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CBO_SKILL_6, !bUseRandomSkill);*/

	ENABLE_WINDOW(IDC_EDT_SKILL_TIME_0, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_SKILL_TIME_1, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_SKILL_TIME_2, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_SKILL_TIME_3, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_SKILL_TIME_4, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_SKILL_TIME_5, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_EDT_SKILL_TIME_6, !bUseRandomSkill);

	ENABLE_WINDOW(IDC_CHK_USE_LEVEL_0, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_LEVEL_1, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_LEVEL_2, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_LEVEL_3, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_LEVEL_4, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_LEVEL_5, !bUseRandomSkill);
	ENABLE_WINDOW(IDC_CHK_USE_LEVEL_6, !bUseRandomSkill);
}

void CHuntDlg::SaveSetting(AutoSetting* pAutoSetting, AutoSetting* pOrgSetting/*=NULL*/)
{
	BOOL bEnabled = FALSE;

	HuntSetting* pHuntSetting = &pAutoSetting->stHuntSetting;
	AdditionalSetting* pAdditionalSetting = &pAutoSetting->stAdditionalSetting;
	HuntSetting* pOrgHuntSetting = &pOrgSetting->stHuntSetting;

	memset(pHuntSetting, 0, sizeof(HuntSetting));
	memset(pAdditionalSetting, 0, sizeof(AdditionalSetting));

	pHuntSetting->bBuyHpPotion = GET_CHECK(IDC_CHK_BUY_HP_POTION);
	pHuntSetting->dwHpPotionLevel = GET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL);
	pHuntSetting->dwHpPotionCount = GET_WND_INT(IDC_EDT_HP_POTION_COUNT);
	if (pHuntSetting->dwHpPotionCount < 10 || pHuntSetting->dwHpPotionCount > 20000)
		pHuntSetting->dwHpPotionCount = 99;

	pHuntSetting->bUseHpPotion = GET_CHECK(IDC_CHK_USE_HP_POTION);
	pHuntSetting->dwHpValue = GET_WND_INT(IDC_EDT_HP_VALUE);

	pHuntSetting->bBuyMpPotion = GET_CHECK(IDC_CHK_BUY_MP_POTION);
	pHuntSetting->dwMpPotionLevel = GET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL);
	pHuntSetting->dwMpPotionCount = GET_WND_INT(IDC_EDT_MP_POTION_COUNT);
	if (pHuntSetting->dwMpPotionCount < 10 || pHuntSetting->dwMpPotionCount > 20000)
		pHuntSetting->dwMpPotionCount = 99;

	pHuntSetting->bUseMpPotion = GET_CHECK(IDC_CHK_USE_MP_POTION);
	pHuntSetting->dwMpValue = GET_WND_INT(IDC_EDT_MP_VALUE);

	pHuntSetting->bAutoBuff = GET_CHECK(IDC_CHK_USE_AUTO_BUFF);

	pHuntSetting->aryBuffSkill[0].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_0);
	bEnabled = m_cboBuff0.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff0, pHuntSetting->aryBuffSkill[0].szBuffName);
		//m_cboBuff0.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[0].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[0].szBuffName, m_aryBuffNames[0]);
		wcscpy(pHuntSetting->aryBuffSkill[0].szBuffName, pOrgHuntSetting->aryBuffSkill[0].szBuffName);

	if (_tcscmp(pHuntSetting->aryBuffSkill[0].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[0].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[0].szBuffName, m_aryBuffNames[0]);

	pHuntSetting->aryBuffSkill[1].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_1);
	bEnabled = m_cboBuff1.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff1, pHuntSetting->aryBuffSkill[1].szBuffName);
	//m_cboBuff1.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[1].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[1].szBuffName, m_aryBuffNames[1]);
		wcscpy(pHuntSetting->aryBuffSkill[1].szBuffName, pOrgHuntSetting->aryBuffSkill[1].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[1].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[1].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[1].szBuffName, m_aryBuffNames[1]);

	pHuntSetting->aryBuffSkill[2].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_2);
	bEnabled = m_cboBuff2.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff2, pHuntSetting->aryBuffSkill[2].szBuffName);
	//m_cboBuff2.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[2].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[2].szBuffName, m_aryBuffNames[2]);
		wcscpy(pHuntSetting->aryBuffSkill[2].szBuffName, pOrgHuntSetting->aryBuffSkill[2].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[2].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[2].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[2].szBuffName, m_aryBuffNames[2]);

	pHuntSetting->aryBuffSkill[3].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_3);
	bEnabled = m_cboBuff3.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff3, pHuntSetting->aryBuffSkill[3].szBuffName);
	//m_cboBuff3.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[3].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[3].szBuffName, m_aryBuffNames[3]);
		wcscpy(pHuntSetting->aryBuffSkill[3].szBuffName, pOrgHuntSetting->aryBuffSkill[3].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[3].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[3].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[3].szBuffName, m_aryBuffNames[3]);

	pHuntSetting->aryBuffSkill[4].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_4);
	bEnabled = m_cboBuff4.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff4, pHuntSetting->aryBuffSkill[4].szBuffName);
	//m_cboBuff4.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[4].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[4].szBuffName, m_aryBuffNames[4]);
		wcscpy(pHuntSetting->aryBuffSkill[4].szBuffName, pOrgHuntSetting->aryBuffSkill[4].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[4].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[4].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[4].szBuffName, m_aryBuffNames[4]);

	pHuntSetting->aryBuffSkill[5].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_5);
	bEnabled = m_cboBuff5.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff5, pHuntSetting->aryBuffSkill[5].szBuffName);
	//m_cboBuff5.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[5].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[5].szBuffName, m_aryBuffNames[5]);
		wcscpy(pHuntSetting->aryBuffSkill[5].szBuffName, pOrgHuntSetting->aryBuffSkill[5].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[5].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[5].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[5].szBuffName, m_aryBuffNames[5]);

	pHuntSetting->aryBuffSkill[6].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_6);
	bEnabled = m_cboBuff6.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff6, pHuntSetting->aryBuffSkill[6].szBuffName);
	//m_cboBuff6.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[6].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[6].szBuffName, m_aryBuffNames[6]);
		wcscpy(pHuntSetting->aryBuffSkill[6].szBuffName, pOrgHuntSetting->aryBuffSkill[6].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[6].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[6].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[6].szBuffName, m_aryBuffNames[6]);

	pHuntSetting->aryBuffSkill[7].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_7);
	bEnabled = m_cboBuff7.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff7, pHuntSetting->aryBuffSkill[7].szBuffName);
	//m_cboBuff7.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[7].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[7].szBuffName, m_aryBuffNames[7]);
		wcscpy(pHuntSetting->aryBuffSkill[7].szBuffName, pOrgHuntSetting->aryBuffSkill[7].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[7].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[7].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[7].szBuffName, m_aryBuffNames[7]);

	pHuntSetting->aryBuffSkill[8].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_8);
	bEnabled = m_cboBuff8.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboBuff8, pHuntSetting->aryBuffSkill[8].szBuffName);
	//m_cboBuff8.GetLBText(nCurSel, pHuntSetting->aryBuffSkill[8].szBuffName);
	else
		//wcscpy(pHuntSetting->aryBuffSkill[8].szBuffName, m_aryBuffNames[8]);
		wcscpy(pHuntSetting->aryBuffSkill[8].szBuffName, pOrgHuntSetting->aryBuffSkill[8].szBuffName);
	if (_tcscmp(pHuntSetting->aryBuffSkill[8].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryBuffSkill[8].szBuffName) == 0)
		_tcscpy(pHuntSetting->aryBuffSkill[8].szBuffName, m_aryBuffNames[8]);

	pHuntSetting->aryAttackSkill[0].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_0);
	pHuntSetting->aryAttackSkill[0].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_0);
	bEnabled = m_cboSkill0.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboSkill0, pHuntSetting->aryAttackSkill[0].szSkillName);
	//m_cboSkill0.GetLBText(nCurSel, pHuntSetting->aryAttackSkill[0].szSkillName);
	else
		//wcscpy(pHuntSetting->aryAttackSkill[0].szSkillName, m_arySkillNames[0]);
		wcscpy(pHuntSetting->aryAttackSkill[0].szSkillName, pOrgHuntSetting->aryAttackSkill[0].szSkillName);

	if (_tcscmp(pHuntSetting->aryAttackSkill[0].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryAttackSkill[0].szSkillName) == 0)
		_tcscpy(pHuntSetting->aryAttackSkill[0].szSkillName, m_arySkillNames[0]);

	pHuntSetting->aryAttackSkill[0].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_0);

	pHuntSetting->aryAttackSkill[1].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_1);
	pHuntSetting->aryAttackSkill[1].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_1);
	bEnabled = m_cboSkill1.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboSkill1, pHuntSetting->aryAttackSkill[1].szSkillName);
	//m_cboSkill1.GetLBText(nCurSel, pHuntSetting->aryAttackSkill[1].szSkillName);
	else
		//wcscpy(pHuntSetting->aryAttackSkill[1].szSkillName, m_arySkillNames[1]);
		wcscpy(pHuntSetting->aryAttackSkill[1].szSkillName, pOrgHuntSetting->aryAttackSkill[1].szSkillName);

	if (_tcscmp(pHuntSetting->aryAttackSkill[1].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryAttackSkill[1].szSkillName) == 0)
		_tcscpy(pHuntSetting->aryAttackSkill[1].szSkillName, m_arySkillNames[1]);

	pHuntSetting->aryAttackSkill[1].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_1);

	pHuntSetting->aryAttackSkill[2].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_2);
	pHuntSetting->aryAttackSkill[2].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_2);
	bEnabled = m_cboSkill2.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboSkill2, pHuntSetting->aryAttackSkill[2].szSkillName);
	//m_cboSkill2.GetLBText(nCurSel, pHuntSetting->aryAttackSkill[2].szSkillName);
	else
		//wcscpy(pHuntSetting->aryAttackSkill[2].szSkillName, m_arySkillNames[2]);
		wcscpy(pHuntSetting->aryAttackSkill[2].szSkillName, pOrgHuntSetting->aryAttackSkill[2].szSkillName);

	if (_tcscmp(pHuntSetting->aryAttackSkill[2].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryAttackSkill[2].szSkillName) == 0)
		_tcscpy(pHuntSetting->aryAttackSkill[2].szSkillName, m_arySkillNames[2]);

	pHuntSetting->aryAttackSkill[2].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_2);

	pHuntSetting->aryAttackSkill[3].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_3);
	pHuntSetting->aryAttackSkill[3].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_3);
	bEnabled = m_cboSkill3.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboSkill3, pHuntSetting->aryAttackSkill[3].szSkillName);
	//m_cboSkill3.GetLBText(nCurSel, pHuntSetting->aryAttackSkill[3].szSkillName);
	else
		//wcscpy(pHuntSetting->aryAttackSkill[3].szSkillName, m_arySkillNames[3]);
		wcscpy(pHuntSetting->aryAttackSkill[3].szSkillName, pOrgHuntSetting->aryAttackSkill[3].szSkillName);

	if (_tcscmp(pHuntSetting->aryAttackSkill[3].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryAttackSkill[3].szSkillName) == 0)
		_tcscpy(pHuntSetting->aryAttackSkill[3].szSkillName, m_arySkillNames[3]);

	pHuntSetting->aryAttackSkill[3].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_3);
	pHuntSetting->aryAttackSkill[3].bPerfectAttack = GET_CHECK(IDC_CHK_PERFECT_ATTACK);

	pHuntSetting->aryAttackSkill[4].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_4);
	pHuntSetting->aryAttackSkill[4].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_4);
	bEnabled = m_cboSkill4.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboSkill4, pHuntSetting->aryAttackSkill[4].szSkillName);
	//m_cboSkill4.GetLBText(nCurSel, pHuntSetting->aryAttackSkill[4].szSkillName);
	else
		//wcscpy(pHuntSetting->aryAttackSkill[4].szSkillName, m_arySkillNames[4]);
		wcscpy(pHuntSetting->aryAttackSkill[4].szSkillName, pOrgHuntSetting->aryAttackSkill[4].szSkillName);

	if (_tcscmp(pHuntSetting->aryAttackSkill[4].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryAttackSkill[4].szSkillName) == 0)
		_tcscpy(pHuntSetting->aryAttackSkill[4].szSkillName, m_arySkillNames[4]);

	pHuntSetting->aryAttackSkill[4].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_4);
	pHuntSetting->aryAttackSkill[4].bContinueAttack = GET_CHECK(IDC_CHK_CONTINUE_ATTACK);

	pHuntSetting->aryAttackSkill[5].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_5);
	pHuntSetting->aryAttackSkill[5].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_5);
	bEnabled = m_cboSkill5.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboSkill5, pHuntSetting->aryAttackSkill[5].szSkillName);
	//m_cboSkill5.GetLBText(nCurSel, pHuntSetting->aryAttackSkill[5].szSkillName);
	else
		//wcscpy(pHuntSetting->aryAttackSkill[2].szSkillName, m_arySkillNames[2]);
		wcscpy(pHuntSetting->aryAttackSkill[5].szSkillName, pOrgHuntSetting->aryAttackSkill[5].szSkillName);

	if (_tcscmp(pHuntSetting->aryAttackSkill[5].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryAttackSkill[5].szSkillName) == 0)
		_tcscpy(pHuntSetting->aryAttackSkill[5].szSkillName, m_arySkillNames[5]);

	pHuntSetting->aryAttackSkill[5].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_5);

	pHuntSetting->aryAttackSkill[6].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_6);
	pHuntSetting->aryAttackSkill[6].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_6);
	bEnabled = m_cboSkill6.IsWindowEnabled();
	if (bEnabled != FALSE)
		GetRealSkillName(&m_cboSkill6, pHuntSetting->aryAttackSkill[6].szSkillName);
	//m_cboSkill6.GetLBText(nCurSel, pHuntSetting->aryAttackSkill[6].szSkillName);
	else
		//wcscpy(pHuntSetting->aryAttackSkill[2].szSkillName, m_arySkillNames[2]);
		wcscpy(pHuntSetting->aryAttackSkill[6].szSkillName, pOrgHuntSetting->aryAttackSkill[6].szSkillName);

	if (_tcscmp(pHuntSetting->aryAttackSkill[6].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pHuntSetting->aryAttackSkill[6].szSkillName) == 0)
		_tcscpy(pHuntSetting->aryAttackSkill[6].szSkillName, m_arySkillNames[6]);

	pHuntSetting->aryAttackSkill[6].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_6);

	if (GET_CHECK(IDC_RDO_USE_GAME_AUTO) == TRUE)
		pHuntSetting->dwAutoHuntType = e_AutoHuntType_Game;
	else if (GET_CHECK(IDC_RDO_USE_MY_AUTO) == TRUE)
		pHuntSetting->dwAutoHuntType = e_AutoHuntType_Self;
	else if (GET_CHECK(IDC_RDO_USE_MIX_AUTO) == TRUE)
		pHuntSetting->dwAutoHuntType = e_AutoHuntType_Mix;
	else if (GET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF) == TRUE)
		pHuntSetting->dwAutoHuntType = e_AutoHuntType_Convert;
	else if (GET_CHECK(IDC_RDO_USE_TOGGLE_HUNT) == TRUE)
		pHuntSetting->dwAutoHuntType = e_AutoHuntType_Toggle;

	pHuntSetting->dwAccessDistance = GET_WND_INT(IDC_EDT_ACCESS_DISTANCE);
	if (pHuntSetting->dwAccessDistance < 6)
		pHuntSetting->dwAccessDistance = 6;
	
	pHuntSetting->dwGameAutoLevel = m_cboGameAutoLevel.GetCurSel() + GD_MIN_THRESHOLD_LEVEL;

	pHuntSetting->bUseEquipedSkill = GET_CHECK(IDC_CHK_USE_EQUIPED_SKILL);
	pHuntSetting->dwUseEquipedSkillLevel = GetDlgItemInt(IDC_EDT_EQUIPED_SKILL_LEVEL);
	pHuntSetting->dwUseEquipedSkillCoolTimeFrom = GetDlgItemInt(IDC_EDT_COOLLTIME_FROM_MS);
	pHuntSetting->dwUseEquipedSkillCoolTimeTo = GetDlgItemInt(IDC_EDT_COOLLTIME_TO_MS);

	pHuntSetting->aryMount100LvSkill[0] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_1);
	pHuntSetting->aryMount100LvSkill[1] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_2);
	pHuntSetting->aryMount100LvSkill[2] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_3);
	pHuntSetting->aryMount100LvSkill[3] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_4);
	pHuntSetting->aryMount100LvSkill[4] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_5);
	pHuntSetting->aryMount100LvSkill[5] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_6);
	pHuntSetting->aryMount100LvSkill[6] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_7);

	pHuntSetting->dwConvertAutoLevel = m_ctrlGameHuntConvertLevel.GetCurSel() + GD_MIN_THRESHOLD_LEVEL;
	pHuntSetting->bMountPetBuff = GET_CHECK(IDC_CHK_USE_PET_BUFF);

	pAdditionalSetting->dwToggleAutoHuntMin = GetDlgItemInt(IDC_EDT_TOGGLE_AUTO_HUNT_MIN);
	pAdditionalSetting->dwToggleAutoHuntMax = GetDlgItemInt(IDC_EDT_TOGGLE_AUTO_HUNT_MAX);
	pAdditionalSetting->bUseToggleHuntSleep = GET_CHECK(IDC_CHK_TOGGLE_HUNT_USE_SLEEP);
	pAdditionalSetting->dwToggleSleepTime = GetDlgItemInt(IDC_EDT_TOGGLE_HUNT_SLEEP_TIME);
	pAdditionalSetting->bUseToggleHuntManual = GET_CHECK(IDC_CHK_TOGGLE_USE_MANUAL_HUNT);
	pAdditionalSetting->dwToggleManualTime = GetDlgItemInt(IDC_EDT_TOGGLE_HUNT_MANUAL_TIME);

	pAdditionalSetting->bUseContinuousSkillLimit = GET_CHECK(IDC_CHK_USE_LIMIT_CONTINUOS_SKILL);
	pAdditionalSetting->dwContinuosSkillUseMin = GetDlgItemInt(IDC_EDT_CONTINUOS_SKILL_LIMIT_MIN);
	pAdditionalSetting->dwContinuosSkillUseMax = GetDlgItemInt(IDC_EDT_CONTINUOS_SKILL_LIMIT_MAX);

	pAdditionalSetting->bUseStationHunt = GET_CHECK(IDC_CHK_STATION_HUNT);
	pAdditionalSetting->bUse75StarforceStationHunt = GET_CHECK(IDC_CHK_75_STARFORCE_STATION_HUNT);

	pAdditionalSetting->dwHPPotionStep1 = GET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL1);
	pAdditionalSetting->dwHPPotionStep2 = GET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL2);
	pAdditionalSetting->dwHPPotionStep3 = GET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL3);
	pAdditionalSetting->dwHPPotionStep4 = GET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL4);
	pAdditionalSetting->dwHPPotionStepLevel1 = GET_WND_INT(IDC_EDT_POTION_CHAR_LV1);
	pAdditionalSetting->dwHPPotionStepLevel2 = GET_WND_INT(IDC_EDT_POTION_CHAR_LV2);
	pAdditionalSetting->dwHPPotionStepLevel3 = GET_WND_INT(IDC_EDT_POTION_CHAR_LV3);

	pAdditionalSetting->dwMPPotionStep1 = GET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL1);
	pAdditionalSetting->dwMPPotionStep2 = GET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL2);
	pAdditionalSetting->dwMPPotionStep3 = GET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL3);
	pAdditionalSetting->dwMPPotionStep4 = GET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL4);
	pAdditionalSetting->dwMPPotionStepLevel1 = GET_WND_INT(IDC_EDT_POTION_CHAR_LV4);
	pAdditionalSetting->dwMPPotionStepLevel2 = GET_WND_INT(IDC_EDT_POTION_CHAR_LV5);
	pAdditionalSetting->dwMPPotionStepLevel3 = GET_WND_INT(IDC_EDT_POTION_CHAR_LV6);
}

void CHuntDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	HuntSetting* pHuntSetting = &pAutoSetting->stHuntSetting;
	AdditionalSetting* pAdditionalSetting = &pAutoSetting->stAdditionalSetting;

	SET_CHECK(IDC_CHK_BUY_HP_POTION, pHuntSetting->bBuyHpPotion);
	SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL, pHuntSetting->dwHpPotionLevel);
	SET_WND_INT(IDC_EDT_HP_POTION_COUNT, pHuntSetting->dwHpPotionCount);

	SET_CHECK(IDC_CHK_USE_HP_POTION, pHuntSetting->bUseHpPotion);
	SET_WND_INT(IDC_EDT_HP_VALUE, pHuntSetting->dwHpValue);

	SET_CHECK(IDC_CHK_BUY_MP_POTION, pHuntSetting->bBuyMpPotion);
	SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL, pHuntSetting->dwMpPotionLevel);
	SET_WND_INT(IDC_EDT_MP_POTION_COUNT, pHuntSetting->dwMpPotionCount);

	SET_CHECK(IDC_CHK_USE_MP_POTION, pHuntSetting->bUseMpPotion);
	SET_WND_INT(IDC_EDT_MP_VALUE, pHuntSetting->dwMpValue);

	SET_CHECK(IDC_CHK_USE_AUTO_BUFF, pHuntSetting->bAutoBuff);

	InitVariables();

	for (int i = 0; i < GD_BUFF_SKILL_COUNT; i++)
		_tcscpy(m_aryBuffNames[i], pHuntSetting->aryBuffSkill[i].szBuffName);

	for (int i = 0; i < GD_ATTACK_SKILL_COUNT; i++)
		_tcscpy(m_arySkillNames[i], pHuntSetting->aryAttackSkill[i].szSkillName);

	SET_CHECK(IDC_CHK_USE_BUFF_0, pHuntSetting->aryBuffSkill[0].bUseBuff);
	m_cboBuff0.SelectString(0, pHuntSetting->aryBuffSkill[0].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_1, pHuntSetting->aryBuffSkill[1].bUseBuff);
	m_cboBuff1.SelectString(0, pHuntSetting->aryBuffSkill[1].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_2, pHuntSetting->aryBuffSkill[2].bUseBuff);
	m_cboBuff2.SelectString(0, pHuntSetting->aryBuffSkill[2].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_3, pHuntSetting->aryBuffSkill[3].bUseBuff);
	m_cboBuff3.SelectString(0, pHuntSetting->aryBuffSkill[3].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_4, pHuntSetting->aryBuffSkill[4].bUseBuff);
	m_cboBuff4.SelectString(0, pHuntSetting->aryBuffSkill[4].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_5, pHuntSetting->aryBuffSkill[5].bUseBuff);
	m_cboBuff5.SelectString(0, pHuntSetting->aryBuffSkill[5].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_6, pHuntSetting->aryBuffSkill[6].bUseBuff);
	m_cboBuff6.SelectString(0, pHuntSetting->aryBuffSkill[6].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_7, pHuntSetting->aryBuffSkill[7].bUseBuff);
	m_cboBuff7.SelectString(0, pHuntSetting->aryBuffSkill[7].szBuffName);
	SET_CHECK(IDC_CHK_USE_BUFF_8, pHuntSetting->aryBuffSkill[8].bUseBuff);
	m_cboBuff8.SelectString(0, pHuntSetting->aryBuffSkill[8].szBuffName);

	SET_CHECK(IDC_CHK_USE_SKILL_0, pHuntSetting->aryAttackSkill[0].bUseSkill);
	SET_WND_INT(IDC_EDT_SKILL_TIME_0, pHuntSetting->aryAttackSkill[0].dwSkillInterval);
	m_cboSkill0.SelectString(0, pHuntSetting->aryAttackSkill[0].szSkillName);
	SET_CHECK(IDC_CHK_USE_LEVEL_0, pHuntSetting->aryAttackSkill[0].bUseLevel);

	SET_CHECK(IDC_CHK_USE_SKILL_1, pHuntSetting->aryAttackSkill[1].bUseSkill);
	SET_WND_INT(IDC_EDT_SKILL_TIME_1, pHuntSetting->aryAttackSkill[1].dwSkillInterval);
	m_cboSkill1.SelectString(0, pHuntSetting->aryAttackSkill[1].szSkillName);
	SET_CHECK(IDC_CHK_USE_LEVEL_1, pHuntSetting->aryAttackSkill[1].bUseLevel);

	SET_CHECK(IDC_CHK_USE_SKILL_2, pHuntSetting->aryAttackSkill[2].bUseSkill);
	SET_WND_INT(IDC_EDT_SKILL_TIME_2, pHuntSetting->aryAttackSkill[2].dwSkillInterval);
	m_cboSkill2.SelectString(0, pHuntSetting->aryAttackSkill[2].szSkillName);
	SET_CHECK(IDC_CHK_USE_LEVEL_2, pHuntSetting->aryAttackSkill[2].bUseLevel);

	SET_CHECK(IDC_CHK_USE_SKILL_3, pHuntSetting->aryAttackSkill[3].bUseSkill);
	SET_WND_INT(IDC_EDT_SKILL_TIME_3, pHuntSetting->aryAttackSkill[3].dwSkillInterval);
	m_cboSkill3.SelectString(0, pHuntSetting->aryAttackSkill[3].szSkillName);
	SET_CHECK(IDC_CHK_USE_LEVEL_3, pHuntSetting->aryAttackSkill[3].bUseLevel);
	SET_CHECK(IDC_CHK_PERFECT_ATTACK, pHuntSetting->aryAttackSkill[3].bPerfectAttack);

	SET_CHECK(IDC_CHK_USE_SKILL_4, pHuntSetting->aryAttackSkill[4].bUseSkill);
	SET_WND_INT(IDC_EDT_SKILL_TIME_4, pHuntSetting->aryAttackSkill[4].dwSkillInterval);
	m_cboSkill4.SelectString(0, pHuntSetting->aryAttackSkill[4].szSkillName);
	SET_CHECK(IDC_CHK_USE_LEVEL_4, pHuntSetting->aryAttackSkill[4].bUseLevel);
	SET_CHECK(IDC_CHK_CONTINUE_ATTACK, pHuntSetting->aryAttackSkill[4].bContinueAttack);

	SET_CHECK(IDC_CHK_USE_SKILL_5, pHuntSetting->aryAttackSkill[5].bUseSkill);
	SET_WND_INT(IDC_EDT_SKILL_TIME_5, pHuntSetting->aryAttackSkill[5].dwSkillInterval);
	m_cboSkill5.SelectString(0, pHuntSetting->aryAttackSkill[5].szSkillName);
	SET_CHECK(IDC_CHK_USE_LEVEL_5, pHuntSetting->aryAttackSkill[5].bUseLevel);

	SET_CHECK(IDC_CHK_USE_SKILL_6, pHuntSetting->aryAttackSkill[6].bUseSkill);
	SET_WND_INT(IDC_EDT_SKILL_TIME_6, pHuntSetting->aryAttackSkill[6].dwSkillInterval);
	m_cboSkill6.SelectString(0, pHuntSetting->aryAttackSkill[6].szSkillName);
	SET_CHECK(IDC_CHK_USE_LEVEL_6, pHuntSetting->aryAttackSkill[6].bUseLevel);

	SET_CHECK(IDC_RDO_USE_GAME_AUTO, TRUE);
	SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
	if (pHuntSetting->dwAutoHuntType == e_AutoHuntType_Game)
	{
		SET_CHECK(IDC_RDO_USE_GAME_AUTO, TRUE);
		SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
		SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	}
	else if (pHuntSetting->dwAutoHuntType == e_AutoHuntType_Self)
	{
		SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MY_AUTO, TRUE);
		SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
		SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	}
	else if (pHuntSetting->dwAutoHuntType == e_AutoHuntType_Mix)
	{
		SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MIX_AUTO, TRUE);
		SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
		SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	}
	else if (pHuntSetting->dwAutoHuntType == e_AutoHuntType_Convert)
	{
		SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, TRUE);
		SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, FALSE);
	}
	else if (pHuntSetting->dwAutoHuntType == e_AutoHuntType_Toggle)
	{
		SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
		SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
		SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, TRUE);
	}

	if (pHuntSetting->dwAccessDistance < 6)
		pHuntSetting->dwAccessDistance = 6;
	SET_WND_INT(IDC_EDT_ACCESS_DISTANCE, pHuntSetting->dwAccessDistance);

	m_cboGameAutoLevel.SetCurSel(pHuntSetting->dwGameAutoLevel - GD_MIN_THRESHOLD_LEVEL);

	SET_CHECK(IDC_CHK_USE_EQUIPED_SKILL, pHuntSetting->bUseEquipedSkill);
	SetDlgItemInt(IDC_EDT_EQUIPED_SKILL_LEVEL, pHuntSetting->dwUseEquipedSkillLevel);
	SetDlgItemInt(IDC_EDT_COOLLTIME_FROM_MS, pHuntSetting->dwUseEquipedSkillCoolTimeFrom);
	SetDlgItemInt(IDC_EDT_COOLLTIME_TO_MS, pHuntSetting->dwUseEquipedSkillCoolTimeTo);

	SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_1, pHuntSetting->aryMount100LvSkill[0]);
	SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_2, pHuntSetting->aryMount100LvSkill[1]);
	SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_3, pHuntSetting->aryMount100LvSkill[2]);
	SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_4, pHuntSetting->aryMount100LvSkill[3]);
	SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_5, pHuntSetting->aryMount100LvSkill[4]);
	SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_6, pHuntSetting->aryMount100LvSkill[5]);
	SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_7, pHuntSetting->aryMount100LvSkill[6]);

	SET_CHECK(IDC_CHK_USE_PET_BUFF, pHuntSetting->bMountPetBuff);

	m_ctrlGameHuntConvertLevel.SetCurSel(pHuntSetting->dwConvertAutoLevel - GD_MIN_THRESHOLD_LEVEL);

	SetDlgItemInt(IDC_EDT_TOGGLE_AUTO_HUNT_MIN, pAdditionalSetting->dwToggleAutoHuntMin);
	SetDlgItemInt(IDC_EDT_TOGGLE_AUTO_HUNT_MAX, pAdditionalSetting->dwToggleAutoHuntMax);
	SET_CHECK(IDC_CHK_TOGGLE_HUNT_USE_SLEEP, pAdditionalSetting->bUseToggleHuntSleep);
	SetDlgItemInt(IDC_EDT_TOGGLE_HUNT_SLEEP_TIME, pAdditionalSetting->dwToggleSleepTime);
	SET_CHECK(IDC_CHK_TOGGLE_USE_MANUAL_HUNT, pAdditionalSetting->bUseToggleHuntManual);
	SetDlgItemInt(IDC_EDT_TOGGLE_HUNT_MANUAL_TIME, pAdditionalSetting->dwToggleManualTime);

	SET_CHECK(IDC_CHK_USE_LIMIT_CONTINUOS_SKILL, pAdditionalSetting->bUseContinuousSkillLimit);
	if (pAdditionalSetting->dwContinuosSkillUseMin >= pAdditionalSetting->dwContinuosSkillUseMax)
	{
		pAdditionalSetting->dwContinuosSkillUseMax = 10;
		pAdditionalSetting->dwContinuosSkillUseMin = 5;
	}
	SetDlgItemInt(IDC_EDT_CONTINUOS_SKILL_LIMIT_MIN, pAdditionalSetting->dwContinuosSkillUseMin);
	SetDlgItemInt(IDC_EDT_CONTINUOS_SKILL_LIMIT_MAX, pAdditionalSetting->dwContinuosSkillUseMax);

	SET_CHECK(IDC_CHK_STATION_HUNT, pAdditionalSetting->bUseStationHunt);
	SET_CHECK(IDC_CHK_75_STARFORCE_STATION_HUNT, pAdditionalSetting->bUse75StarforceStationHunt);

	if (pAdditionalSetting->dwHPPotionStepLevel1 == 0)
	{
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL1, 1);
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL2, 1);
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL3, 1);
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL4, 1);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV1, 140);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV2, 160);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV3, 300);

		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL1, 1);
		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL2, 1);
		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL3, 1);
		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL4, 1);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV4, 140);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV5, 160);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV6, 300);
	}
	else
	{
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL1, pAdditionalSetting->dwHPPotionStep1);
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL2, pAdditionalSetting->dwHPPotionStep2);
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL3, pAdditionalSetting->dwHPPotionStep3);
		SET_CUR_SEL(IDC_CBO_HP_POTION_LEVEL4, pAdditionalSetting->dwHPPotionStep4);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV1, pAdditionalSetting->dwHPPotionStepLevel1);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV2, pAdditionalSetting->dwHPPotionStepLevel2);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV3, pAdditionalSetting->dwHPPotionStepLevel3);

		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL1, pAdditionalSetting->dwMPPotionStep1);
		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL2, pAdditionalSetting->dwMPPotionStep2);
		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL3, pAdditionalSetting->dwMPPotionStep3);
		SET_CUR_SEL(IDC_CBO_MP_POTION_LEVEL4, pAdditionalSetting->dwMPPotionStep4);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV4, pAdditionalSetting->dwMPPotionStepLevel1);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV5, pAdditionalSetting->dwMPPotionStepLevel2);
		SET_WND_INT(IDC_EDT_POTION_CHAR_LV6, pAdditionalSetting->dwMPPotionStepLevel3);
	}


	UpdateAutoHuntUI();
}

void CHuntDlg::LoadAllBuff()
{
	m_cboBuff0.ResetContent();
	m_cboBuff1.ResetContent();
	m_cboBuff2.ResetContent();
	m_cboBuff3.ResetContent();
	m_cboBuff4.ResetContent();
	m_cboBuff5.ResetContent();
	m_cboBuff6.ResetContent();
	m_cboBuff7.ResetContent();
	m_cboBuff8.ResetContent();
	m_cboSkill0.ResetContent();
	m_cboSkill1.ResetContent();
	m_cboSkill2.ResetContent();
	m_cboSkill3.ResetContent();
	m_cboSkill4.ResetContent();
	m_cboSkill5.ResetContent();
	m_cboSkill6.ResetContent();

	m_cboBuff0.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff1.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff2.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff3.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff4.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff5.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff6.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff7.AddString(GD_STR_SKILL_LOADING);
	m_cboBuff8.AddString(GD_STR_SKILL_LOADING);
	m_cboSkill0.AddString(GD_STR_SKILL_LOADING);
	m_cboSkill1.AddString(GD_STR_SKILL_LOADING);
	m_cboSkill2.AddString(GD_STR_SKILL_LOADING);
	m_cboSkill3.AddString(GD_STR_SKILL_LOADING);
	m_cboSkill4.AddString(GD_STR_SKILL_LOADING);
	m_cboSkill5.AddString(GD_STR_SKILL_LOADING);
	m_cboSkill6.AddString(GD_STR_SKILL_LOADING);

	m_cboBuff0.SetCurSel(0);
	m_cboBuff1.SetCurSel(0);
	m_cboBuff2.SetCurSel(0);
	m_cboBuff3.SetCurSel(0);
	m_cboBuff4.SetCurSel(0);
	m_cboBuff5.SetCurSel(0);
	m_cboBuff6.SetCurSel(0);
	m_cboBuff7.SetCurSel(0);
	m_cboBuff8.SetCurSel(0);
	m_cboSkill0.SetCurSel(0);
	m_cboSkill1.SetCurSel(0);
	m_cboSkill2.SetCurSel(0);
	m_cboSkill3.SetCurSel(0);
	m_cboSkill4.SetCurSel(0);
	m_cboSkill5.SetCurSel(0);
	m_cboSkill6.SetCurSel(0);

	m_cboBuff0.EnableWindow(FALSE);
	m_cboBuff1.EnableWindow(FALSE);
	m_cboBuff2.EnableWindow(FALSE);
	m_cboBuff3.EnableWindow(FALSE);
	m_cboBuff4.EnableWindow(FALSE);
	m_cboBuff5.EnableWindow(FALSE);
	m_cboBuff6.EnableWindow(FALSE);
	m_cboBuff7.EnableWindow(FALSE);
	m_cboBuff8.EnableWindow(FALSE);
	m_cboSkill0.EnableWindow(FALSE);
	m_cboSkill1.EnableWindow(FALSE);
	m_cboSkill2.EnableWindow(FALSE);
	m_cboSkill3.EnableWindow(FALSE);
	m_cboSkill4.EnableWindow(FALSE);
	m_cboSkill5.EnableWindow(FALSE);
	m_cboSkill6.EnableWindow(FALSE);
// 	for (int i = 0; i < sizeof(g_arySkillData) / sizeof(SKILL_NAME); i++)
// 	{
// 		if (_tcslen(g_arySkillData[i].szName) > 0)
// 		{
// 			if (_tcscmp(g_arySkillData[i].szTypeName, GD_KR_STR_SKILL_TYPE_ACTIVE) == 0)
// 			{
// 				m_cboSkill0.AddString(g_arySkillData[i].szName);
// 				m_cboSkill1.AddString(g_arySkillData[i].szName);
// 				m_cboSkill2.AddString(g_arySkillData[i].szName);
// 				m_cboSkill3.AddString(g_arySkillData[i].szName);
// 				m_cboSkill4.AddString(g_arySkillData[i].szName);
// 			}
// 			else if (_tcscmp(g_arySkillData[i].szTypeName, GD_KR_STR_SKILL_TYPE_BUFF) == 0)
// 			{
// 				m_cboBuff0.AddString(g_arySkillData[i].szName);
// 				m_cboBuff1.AddString(g_arySkillData[i].szName);
// 				m_cboBuff2.AddString(g_arySkillData[i].szName);
// 				m_cboBuff3.AddString(g_arySkillData[i].szName);
// 				m_cboBuff4.AddString(g_arySkillData[i].szName);
// 				m_cboBuff5.AddString(g_arySkillData[i].szName);
// 				m_cboBuff6.AddString(g_arySkillData[i].szName);
// 				m_cboBuff7.AddString(g_arySkillData[i].szName);
// 				m_cboBuff8.AddString(g_arySkillData[i].szName);
// 			}
// 		}
// 	}
// 
// 	m_cboBuff0.SelectString(0, m_aryBuffNames[0]);
// 	m_cboBuff1.SelectString(0, m_aryBuffNames[1]);
// 	m_cboBuff2.SelectString(0, m_aryBuffNames[2]);
// 	m_cboBuff3.SelectString(0, m_aryBuffNames[3]);
// 	m_cboBuff4.SelectString(0, m_aryBuffNames[4]);
// 	m_cboBuff5.SelectString(0, m_aryBuffNames[5]);
// 	m_cboBuff6.SelectString(0, m_aryBuffNames[6]);
// 	m_cboBuff7.SelectString(0, m_aryBuffNames[7]);
// 	m_cboBuff8.SelectString(0, m_aryBuffNames[8]);
// 	m_cboSkill0.SelectString(0, m_arySkillNames[0]);
// 	m_cboSkill1.SelectString(0, m_arySkillNames[1]);
// 	m_cboSkill2.SelectString(0, m_arySkillNames[2]);
// 	m_cboSkill3.SelectString(0, m_arySkillNames[3]);
// 	m_cboSkill4.SelectString(0, m_arySkillNames[4]);
}

void CHuntDlg::ReloadSkillInfo()
{
	m_cboBuff0.ResetContent();
	m_cboBuff1.ResetContent();
	m_cboBuff2.ResetContent();
	m_cboBuff3.ResetContent();
	m_cboBuff4.ResetContent();
	m_cboBuff5.ResetContent();
	m_cboBuff6.ResetContent();
	m_cboBuff7.ResetContent();
	m_cboBuff8.ResetContent();
	m_cboSkill0.ResetContent();
	m_cboSkill1.ResetContent();
	m_cboSkill2.ResetContent();
	m_cboSkill3.ResetContent();
	m_cboSkill4.ResetContent();
	m_cboSkill5.ResetContent();
	m_cboSkill6.ResetContent();

	m_cboBuff0.EnableWindow(TRUE);
	m_cboBuff1.EnableWindow(TRUE);
	m_cboBuff2.EnableWindow(TRUE);
	m_cboBuff3.EnableWindow(TRUE);
	m_cboBuff4.EnableWindow(TRUE);
	m_cboBuff5.EnableWindow(TRUE);
	m_cboBuff6.EnableWindow(TRUE);
	m_cboBuff7.EnableWindow(TRUE);
	m_cboBuff8.EnableWindow(TRUE);
	m_cboSkill0.EnableWindow(TRUE);
	m_cboSkill1.EnableWindow(TRUE);
	m_cboSkill2.EnableWindow(TRUE);
	m_cboSkill3.EnableWindow(TRUE);
	m_cboSkill4.EnableWindow(TRUE);
	m_cboSkill5.EnableWindow(TRUE);
	m_cboSkill6.EnableWindow(TRUE);

	CAutoManager* pAutoManager = theMainDlg->GetAutoManager();
	int nSkillCount = pAutoManager->GetSkillCount(m_nGameNo);

	for (int dwIndex = 0; dwIndex < nSkillCount; dwIndex++)
	{
		PSkillInfo pSkillInfo = pAutoManager->GetSkillInfo(m_nGameNo, dwIndex);
		if (pSkillInfo->IsBuff() == TRUE)
		{
			m_cboBuff0.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff1.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff2.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff3.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff4.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff5.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff6.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff7.AddString((WCHAR*)pSkillInfo->szKrName);
			m_cboBuff8.AddString((WCHAR*)pSkillInfo->szKrName);
		}
		else if (pSkillInfo->IsActive() == TRUE)
		{
			m_cboSkill0.AddString(pSkillInfo->szKrName);
			m_cboSkill1.AddString(pSkillInfo->szKrName);
			m_cboSkill2.AddString(pSkillInfo->szKrName);
			m_cboSkill3.AddString(pSkillInfo->szKrName);
			m_cboSkill4.AddString(pSkillInfo->szKrName);
			m_cboSkill5.AddString(pSkillInfo->szKrName);
			m_cboSkill6.AddString(pSkillInfo->szKrName);
		}
	}

	SetSkillNameToCombo(&m_cboBuff0, m_aryBuffNames[0]);
	SetSkillNameToCombo(&m_cboBuff1, m_aryBuffNames[1]);
	SetSkillNameToCombo(&m_cboBuff2, m_aryBuffNames[2]);
	SetSkillNameToCombo(&m_cboBuff3, m_aryBuffNames[3]);
	SetSkillNameToCombo(&m_cboBuff4, m_aryBuffNames[4]);
	SetSkillNameToCombo(&m_cboBuff5, m_aryBuffNames[5]);
	SetSkillNameToCombo(&m_cboBuff6, m_aryBuffNames[6]);
	SetSkillNameToCombo(&m_cboBuff7, m_aryBuffNames[7]);
	SetSkillNameToCombo(&m_cboBuff8, m_aryBuffNames[8]);
	SetSkillNameToCombo(&m_cboSkill0, m_arySkillNames[0]);
	SetSkillNameToCombo(&m_cboSkill1, m_arySkillNames[1]);
	SetSkillNameToCombo(&m_cboSkill2, m_arySkillNames[2]);
	SetSkillNameToCombo(&m_cboSkill3, m_arySkillNames[3]);
	SetSkillNameToCombo(&m_cboSkill4, m_arySkillNames[4]);
	SetSkillNameToCombo(&m_cboSkill5, m_arySkillNames[5]);
	SetSkillNameToCombo(&m_cboSkill6, m_arySkillNames[6]);
}

void CHuntDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = (CSettingDlg*)theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_Hunt);
}


void CHuntDlg::OnBnClickedChkUseEquipedSkill()
{
	UpdateAutoHuntUI();
}


void CHuntDlg::OnBnClickedRdoUseToggleHunt()
{
	SET_CHECK(IDC_RDO_USE_GAME_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MY_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_MIX_AUTO, FALSE);
	SET_CHECK(IDC_RDO_USE_GAMEAUTO_AFTER_SELF, FALSE);
	SET_CHECK(IDC_RDO_USE_TOGGLE_HUNT, TRUE);
	UpdateAutoHuntUI();
}


HBRUSH CHuntDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CChildPageDlg::OnCtlColor(pDC, pWnd, nCtlColor);

	switch (nCtlColor)
	{
	case CTLCOLOR_BTN:
	case CTLCOLOR_STATIC:
	{
		if (pWnd->GetDlgCtrlID() != IDC_STATIC)
		{
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(RGB(255, 0, 0));
		}
		//hbr = (HBRUSH)::GetStockObject(NULL_BRUSH);
		break;
	}
	}
	// TODO:  Change any attributes of the DC here

	// TODO:  Return a different brush if the default is not desired
	return hbr;
}
