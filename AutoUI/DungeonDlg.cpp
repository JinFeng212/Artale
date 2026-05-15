// DungeonDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "DungeonDlg.h"
#include "afxdialogex.h"
#include "SettingDlg.h"
#include "AutoUIDlg.h"
#include "../common/StringDefine.h"
#include "../common/BaseFunc.h"
#include "../common/SF_StrConv.h"
#include "../Gmerteb/data/data.h"

// CDungeonDlg dialog

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CDungeonDlg, CDialogEx)

CDungeonDlg::CDungeonDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_DUNGEON_PAGE, pParent)
{
	memset(m_aryStealNames, 0, sizeof(m_aryStealNames));
}

CDungeonDlg::~CDungeonDlg()
{
}

void CDungeonDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBO_DAILY_WEEKEND, m_cboDailyWeekend);
	DDX_Control(pDX, IDC_CBO_ELITE_DIFFICULTY, m_cboEliteDifficulty);
	DDX_Control(pDX, IDC_CBO_ZAKUM_DIFFICULTY, m_cboZakumDifficulty);
	DDX_Control(pDX, IDC_CBO_PINK_DIFFICULTY, m_cboPinkDifficulty);
	DDX_Control(pDX, IDC_CBO_HORNTAIL_DIFFICULTY, m_cboHorntailDifficulty);
	DDX_Control(pDX, IDC_CBO_FEMALE_DIFFICULTY, m_cboFemalDifficulty);
	DDX_Control(pDX, IDC_CBO_DAILY_DIFFICULTY, m_cboDailyDifficulty);
	DDX_Control(pDX, IDC_CBO_PYRAMID_DIFFICULTY, m_cboPyramidDifficulty);
	DDX_Control(pDX, IDC_CBO_MINI_TIME, m_cboMiniTime);
	DDX_Control(pDX, IDC_CBO_STEAL_SKILL_LV1, m_ctrlStealSkillLv1);
	DDX_Control(pDX, IDC_CBO_STEAL_SKILL_LV30, m_ctrlStealSkillLv30);
	DDX_Control(pDX, IDC_CBO_STEAL_SKILL_LV60, m_ctrlStealSkillLv60);
	DDX_Control(pDX, IDC_CBO_STEAL_SKILL_LV100, m_ctrlStealSkillLv100);
}


BEGIN_MESSAGE_MAP(CDungeonDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CDungeonDlg::OnBnClickedBtnSaveThisAll)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_ELIITE_DUNGEON_START_TIME_12, &CDungeonDlg::OnDtnDatetimechangeEliiteDungeonStartTime12)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_ELIITE_DUNGEON_START_TIME_20, &CDungeonDlg::OnDtnDatetimechangeEliiteDungeonStartTime20)
END_MESSAGE_MAP()


// CDungeonDlg message handlers


BOOL CDungeonDlg::OnInitDialog()
{
	CChildPageDlg::OnInitDialog();

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CDungeonDlg::InitControls()
{
	for (int i = e_Day_Monday; i < e_Day_Week_Num; i++)
	{
		int nAddIndex = m_cboDailyWeekend.AddString(g_aryWeekTypeString[i]);
		m_cboDailyWeekend.SetItemData(nAddIndex, i);
	}
	m_cboDailyWeekend.SetCurSel(0);

	for (int i = e_DailyDifficulty_Normal; i < e_DailyDifficulty_Num; i++)
	{
		m_cboDailyDifficulty.AddString(g_aryDailyDifficulty[i]);
	}
	m_cboDailyDifficulty.SetCurSel(0);

	for (int i = 0; i < e_Mini_PlayTime_Num; i++)
	{
		m_cboMiniTime.AddString(g_aryMiniTimeString[i]);
	}
	m_cboMiniTime.SetCurSel(0);

	for (int i = e_EliteDifficulty_Normal; i < e_EliteDifficulty_Num; i++)
	{
		m_cboEliteDifficulty.AddString(g_aryEliteDifficulty[i]);
	}
	m_cboEliteDifficulty.SetCurSel(0);

	for (int i = e_NetPyramid_Hard; i < e_NetPyramid_Difficulty_Num; i++)
	{
		m_cboPyramidDifficulty.AddString(g_aryPyramidDifficulty[i]);
	}
	m_cboPyramidDifficulty.SetCurSel(0);

	for (int i = e_ExpeditionDifficulty_Normal; i < e_ExpeditionDifficulty_Num; i++)
	{
		m_cboZakumDifficulty.AddString(g_aryExpeditionDifficulty[i]);
		m_cboHorntailDifficulty.AddString(g_aryExpeditionDifficulty[i]);
		m_cboFemalDifficulty.AddString(g_aryExpeditionDifficulty[i]);
	}
	m_cboZakumDifficulty.SetCurSel(0);
	m_cboHorntailDifficulty.SetCurSel(0);
	m_cboFemalDifficulty.SetCurSel(0);

	m_cboPinkDifficulty.AddString(_T("默認"));
	m_cboPinkDifficulty.AddString(_T("140~149"));
	m_cboPinkDifficulty.AddString(_T("150~159"));
	m_cboPinkDifficulty.AddString(_T("160~169"));
	m_cboPinkDifficulty.AddString(_T("170~179"));
	m_cboPinkDifficulty.AddString(_T("180~189"));
	m_cboPinkDifficulty.SetCurSel(0);

	for (int i = e_DungeonEnterType_One; i < e_DungeonEnterType_Num; i++)
	{
		((CComboBox*)GetDlgItem(IDC_CBO_DAILY_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MINI_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_ELITE_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_PYRAMID_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MULUNG_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_PIRATE_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MONSTER_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_EVOLVING_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_COOKING_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_MPARK_COUNT))->AddString(g_aryDungeonEnterString[i]);
		((CComboBox*)GetDlgItem(IDC_CBO_DIMENSION_COUNT))->AddString(g_aryDungeonEnterString[i]);
	}
	((CComboBox*)GetDlgItem(IDC_CBO_DAILY_COUNT))->AddString(_T("全部含混沌"));
	((CComboBox*)GetDlgItem(IDC_CBO_DAILY_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_MINI_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_ELITE_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_PYRAMID_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_MULUNG_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_PIRATE_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_MONSTER_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_EVOLVING_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_COOKING_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_DIMENSION_COUNT))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_CBO_MPARK_COUNT))->SetCurSel(0);

	((CComboBox*)GetDlgItem(IDC_CBO_MTOWER_COUNT))->AddString(_T("只刷壹次"));
	((CComboBox*)GetDlgItem(IDC_CBO_MTOWER_COUNT))->SetCurSel(0);

	LoadStealSkills(&m_ctrlStealSkillLv1, 1);
	LoadStealSkills(&m_ctrlStealSkillLv30, 30);
	LoadStealSkills(&m_ctrlStealSkillLv60, 60);
	LoadStealSkills(&m_ctrlStealSkillLv100, 100);

	CDateTimeCtrl* pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DAILY_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DAILY_DUNGEON_END_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MINI_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELITE_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MULUNG_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_EVOLVING_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_PYRAMID_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MONSTER_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_COOKING_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_12);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_20);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MPARK_DUNGEON_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DIMENSION_INVADE_START_TIME);
	pTimeCtrl->SetFormat(_T("HH:mm"));
}

void CDungeonDlg::SaveSetting(AutoSetting* pAutoSetting)
{
	DungeonSetting* pDungeonSetting = &pAutoSetting->stDungeonSetting;
	AdditionalSetting *pAdditionalSetting = &pAutoSetting->stAdditionalSetting;

	memset(pDungeonSetting, 0, sizeof(DungeonSetting));

	pDungeonSetting->dwDailyDifficulty = m_cboDailyDifficulty.GetCurSel();
	pDungeonSetting->dwDailyWeekEnd = m_cboDailyWeekend.GetItemData(m_cboDailyWeekend.GetCurSel());
	pDungeonSetting->dwDailyCount = GET_CUR_SEL(IDC_CBO_DAILY_COUNT);

	pDungeonSetting->dwMiniLevel = GET_WND_INT(IDC_EDT_MINI_LEVEL);
	pDungeonSetting->dwMiniTime = m_cboMiniTime.GetCurSel();
	pDungeonSetting->dwMiniCount = GET_CUR_SEL(IDC_CBO_MINI_COUNT);

	pDungeonSetting->dwEliteLevel = GET_WND_INT(IDC_EDT_ELITE_LEVEL);
	pDungeonSetting->dwEliteDifficulty = m_cboEliteDifficulty.GetCurSel();
	pDungeonSetting->dwEliteCount = GET_CUR_SEL(IDC_CBO_ELITE_COUNT);

	pDungeonSetting->dwPyramidDifficulty = m_cboPyramidDifficulty.GetCurSel();
	pDungeonSetting->dwPyramidCount = GET_CUR_SEL(IDC_CBO_PYRAMID_COUNT);
	pDungeonSetting->dwPyramidPerson = GET_WND_INT(IDC_EDT_PYRAMID_PERSON);
	if (pDungeonSetting->dwPyramidPerson <= 0 || pDungeonSetting->dwPyramidPerson > 4)
		pDungeonSetting->dwPyramidPerson = 4;

	pDungeonSetting->dwMulungCount = GET_CUR_SEL(IDC_CBO_MULUNG_COUNT);

	pDungeonSetting->dwPirateCount = GET_CUR_SEL(IDC_CBO_PIRATE_COUNT);
	pDungeonSetting->dwPiratePerson = GET_WND_INT(IDC_EDT_PIRATE_PERSON);

	pDungeonSetting->bExpedition = GET_CHECK(IDC_CHK_EXPEDITION);
	pDungeonSetting->dwExpeditionFail = GET_WND_INT(IDC_EDT_EXPEDITION_FAIL);
	pDungeonSetting->bZakum = GET_CHECK(IDC_CHK_ZAKUM);
	pDungeonSetting->dwZakumDifficulty = m_cboZakumDifficulty.GetCurSel();
	pDungeonSetting->bHorntail = GET_CHECK(IDC_CHK_HORNTAIL);
	pDungeonSetting->dwHorntailDifficulty = m_cboHorntailDifficulty.GetCurSel();
	pDungeonSetting->bPink = GET_CHECK(IDC_CHK_PINK);
	pDungeonSetting->dwPinkDifficulty = m_cboPinkDifficulty.GetCurSel();
	pDungeonSetting->bFemal = GET_CHECK(IDC_CHK_FEMALE);
	pDungeonSetting->dwFemalDifficulty = m_cboFemalDifficulty.GetCurSel();

	pDungeonSetting->dwMonsterCount = GET_CUR_SEL(IDC_CBO_MONSTER_COUNT);
	pDungeonSetting->dwMonsterPerson = GET_WND_INT(IDC_EDT_MONSTER_PERSON);
	if (pDungeonSetting->dwMonsterPerson <= 0 || pDungeonSetting->dwMonsterPerson > 4)
		pDungeonSetting->dwMonsterPerson = 2;

	pDungeonSetting->dwCookingCount = GET_CUR_SEL(IDC_CBO_COOKING_COUNT);
	pDungeonSetting->dwDimensionCount = GET_CUR_SEL(IDC_CBO_DIMENSION_COUNT);
	pDungeonSetting->dwMTowerCount = GET_CUR_SEL(IDC_CBO_MTOWER_COUNT);

	pDungeonSetting->bBuyDailyDGTicket = GET_CHECK(IDC_CHK_BUY_DAILY_TICKET);
	pDungeonSetting->dwEvolvingCount = GET_CUR_SEL(IDC_CBO_EVOLVING_COUNT);
	pDungeonSetting->bAutoCore = GET_CHECK(IDC_CHK_AUTO_CORE);
	pDungeonSetting->bBuyExp = GET_CHECK(IDC_CHK_EXP);
	pDungeonSetting->bBuyCoin = GET_CHECK(IDC_CHK_COIN);
	pDungeonSetting->bBuyMonsterLevel = GET_CHECK(IDC_CHK_MONSTER_LEVEL);
	pDungeonSetting->bBuyBossMonster = GET_CHECK(IDC_CHK_BOSS_MONSTER);
	pAdditionalSetting->dwMParkEnterCount = GET_CUR_SEL(IDC_CBO_MPARK_COUNT);

	//pDungeonSetting->bAutoEnterMinChannel = GET_CHECK(IDC_CHK_SELECT_MIN_CHANNEL); 

	COleDateTime dgTime;

	CDateTimeCtrl* pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DAILY_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwDailyDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DAILY_DUNGEON_END_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwDailyDGEndTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MINI_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwMiniDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELITE_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwEliteDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MULUNG_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwMulungDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_EVOLVING_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwEvolvingDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_PYRAMID_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwPyramidDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MONSTER_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwMonsterDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_COOKING_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwCookingDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DIMENSION_INVADE_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pDungeonSetting->dwMTowerDGStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MPARK_DUNGEON_START_TIME);
	pTimeCtrl->GetTime(dgTime);
	pAdditionalSetting->dwMParkStartTime = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());
	
	pAdditionalSetting->bUseSetStealSkill = GET_CHECK(IDC_CHK_USE_STEAL_SETTING);

	pAdditionalSetting->bUseLv1StealSkill = GET_CHECK(IDC_CHK_STEAL_SETTING_Lv1);
	pAdditionalSetting->dwLv1StealSkillID = m_ctrlStealSkillLv1.GetItemData(m_ctrlStealSkillLv1.GetCurSel());

	pAdditionalSetting->bUseLv30StealSkill = GET_CHECK(IDC_CHK_STEAL_SETTING_Lv30);
	pAdditionalSetting->dwLv30StealSkillID = m_ctrlStealSkillLv30.GetItemData(m_ctrlStealSkillLv30.GetCurSel());

	pAdditionalSetting->bUseLv60StealSkill = GET_CHECK(IDC_CHK_STEAL_SETTING_Lv60);
	pAdditionalSetting->dwLv60StealSkillID = m_ctrlStealSkillLv60.GetItemData(m_ctrlStealSkillLv60.GetCurSel());

	pAdditionalSetting->bUseLv100StealSkill = GET_CHECK(IDC_CHK_STEAL_SETTING_Lv100);
	pAdditionalSetting->dwLv100StealSkillID = m_ctrlStealSkillLv100.GetItemData(m_ctrlStealSkillLv100.GetCurSel());

	pAdditionalSetting->bUseEpisodeDealy = GET_CHECK(IDC_CHK_EPISODE_DUNGEON_DELAY);
	pAdditionalSetting->dwEpisodeDelayFrom = GetDlgItemInt(IDC_EDT_EPISODE_DELAY_FROM);
	if (pAdditionalSetting->dwEpisodeDelayFrom < 10)
		pAdditionalSetting->dwEpisodeDelayFrom = 10;
	pAdditionalSetting->dwEpisodeDelayTo = GetDlgItemInt(IDC_EDT_EPISODE_DELAY_TO);
	if (pAdditionalSetting->dwEpisodeDelayTo < pAdditionalSetting->dwEpisodeDelayFrom)
		pAdditionalSetting->dwEpisodeDelayTo = pAdditionalSetting->dwEpisodeDelayFrom;

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_12);
	pTimeCtrl->GetTime(dgTime);
	pAdditionalSetting->dwExpeditionDGStartTime12 = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_20);
	pTimeCtrl->GetTime(dgTime);
	pAdditionalSetting->dwExpeditionDGStartTime20 = MAKELPARAM(dgTime.GetHour(), dgTime.GetMinute());
	pAdditionalSetting->dwEliteDGPartyMemberCnt = GetDlgItemInt(IDC_EDT_ELITE_PERSON);
	if (pAdditionalSetting->dwEliteDGPartyMemberCnt == 0)
		pAdditionalSetting->dwEliteDGPartyMemberCnt = 1;
	pAdditionalSetting->bEliteGetAddReward = GET_CHECK(IDC_CHK_ELITE_ADD_REWARD);
	pAdditionalSetting->dwEliteAddRewardAmount = GetDlgItemInt(IDC_EDT_ELITE_ADD_REWARD_AMOUNT);
	pAdditionalSetting->bEliteEnterChaos = GET_CHECK(IDC_CHK_ELITE_ENTER_CHAOS);

	pAdditionalSetting->bEliteQuickEnter = GET_CHECK(IDC_CHK_USE_QUICK_PARTY_MODE);
	pAdditionalSetting->bEliteRetryOnReward = GET_CHECK(IDC_CHK_ELITE_RETRY_DUNGEON);

	pAdditionalSetting->bDoExpCircuit = GET_CHECK(IDC_CHK_DO_EXP_CIRCUIT);
	pAdditionalSetting->aryGoExpDungeon[0] = GET_CHECK(IDC_CHK_EXP_DG_1);
	pAdditionalSetting->aryGoExpDungeon[1] = GET_CHECK(IDC_CHK_EXP_DG_2);
	pAdditionalSetting->aryGoExpDungeon[2] = GET_CHECK(IDC_CHK_EXP_DG_3);
	pAdditionalSetting->aryGoExpDungeon[3] = GET_CHECK(IDC_CHK_EXP_DG_4);
	pAdditionalSetting->dwMinPartyMemberCnt = GetDlgItemInt(IDC_EDT_EXP_MIN_PARTY_COUNT);
}

void CDungeonDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	DungeonSetting* pDungeonSetting = &pAutoSetting->stDungeonSetting;
	AdditionalSetting* pAdditionalSetting = &pAutoSetting->stAdditionalSetting;

	m_cboDailyDifficulty.SetCurSel(pDungeonSetting->dwDailyDifficulty);
	for (int i = 0; i < m_cboDailyWeekend.GetCount(); i++)
	{
		DWORD dwWeek = m_cboDailyWeekend.GetItemData(i);
		if (dwWeek == pDungeonSetting->dwDailyWeekEnd)
		{
			m_cboDailyWeekend.SetCurSel(i);
			break;
		}
	}

	SET_CUR_SEL(IDC_CBO_DAILY_COUNT, pDungeonSetting->dwDailyCount);

	SET_WND_INT(IDC_EDT_MINI_LEVEL, pDungeonSetting->dwMiniLevel);
	m_cboMiniTime.SetCurSel(pDungeonSetting->dwMiniTime);
	SET_CUR_SEL(IDC_CBO_MINI_COUNT, pDungeonSetting->dwMiniCount);

	SET_WND_INT(IDC_EDT_ELITE_LEVEL, pDungeonSetting->dwEliteLevel);
	m_cboEliteDifficulty.SetCurSel(pDungeonSetting->dwEliteDifficulty);
	SET_CUR_SEL(IDC_CBO_ELITE_COUNT, pDungeonSetting->dwEliteCount);

	m_cboPyramidDifficulty.SetCurSel(pDungeonSetting->dwPyramidDifficulty);
	SET_CUR_SEL(IDC_CBO_PYRAMID_COUNT, pDungeonSetting->dwPyramidCount);
	if (pDungeonSetting->dwPyramidPerson <= 0 || pDungeonSetting->dwPyramidPerson > 4)
		pDungeonSetting->dwPyramidPerson = 4;
	SET_WND_INT(IDC_EDT_PYRAMID_PERSON, pDungeonSetting->dwPyramidPerson);

	SET_CUR_SEL(IDC_CBO_MULUNG_COUNT, pDungeonSetting->dwMulungCount);

	SET_CUR_SEL(IDC_CBO_PIRATE_COUNT, pDungeonSetting->dwPirateCount);
	SET_WND_INT(IDC_EDT_PIRATE_PERSON, pDungeonSetting->dwPiratePerson);

	SET_CHECK(IDC_CHK_EXPEDITION, pDungeonSetting->bExpedition);
	SET_WND_INT(IDC_EDT_EXPEDITION_FAIL, pDungeonSetting->dwExpeditionFail);
	SET_CHECK(IDC_CHK_ZAKUM, pDungeonSetting->bZakum);
	m_cboZakumDifficulty.SetCurSel(pDungeonSetting->dwZakumDifficulty);
	SET_CHECK(IDC_CHK_HORNTAIL, pDungeonSetting->bHorntail);
	m_cboHorntailDifficulty.SetCurSel(pDungeonSetting->dwHorntailDifficulty);
	SET_CHECK(IDC_CHK_PINK, pDungeonSetting->bPink);
	m_cboPinkDifficulty.SetCurSel(pDungeonSetting->dwPinkDifficulty);
	SET_CHECK(IDC_CHK_FEMALE, pDungeonSetting->bFemal);
	m_cboFemalDifficulty.SetCurSel(pDungeonSetting->dwFemalDifficulty);

	SET_CUR_SEL(IDC_CBO_MONSTER_COUNT, pDungeonSetting->dwMonsterCount);
	if (pDungeonSetting->dwMonsterPerson <= 0 || pDungeonSetting->dwMonsterPerson > 4)
		pDungeonSetting->dwMonsterPerson = 2;
	SET_WND_INT(IDC_EDT_MONSTER_PERSON, pDungeonSetting->dwMonsterPerson);

	SET_CHECK(IDC_CHK_BUY_DAILY_TICKET, pDungeonSetting->bBuyDailyDGTicket);
	SET_CUR_SEL(IDC_CBO_EVOLVING_COUNT, pDungeonSetting->dwEvolvingCount);
	SET_CHECK(IDC_CHK_AUTO_CORE, pDungeonSetting->bAutoCore);
	SET_CHECK(IDC_CHK_EXP, pDungeonSetting->bBuyExp);
	SET_CHECK(IDC_CHK_COIN, pDungeonSetting->bBuyCoin);
	SET_CHECK(IDC_CHK_MONSTER_LEVEL, pDungeonSetting->bBuyMonsterLevel);
	SET_CHECK(IDC_CHK_BOSS_MONSTER, pDungeonSetting->bBuyBossMonster);

	SET_CUR_SEL(IDC_CBO_COOKING_COUNT, pDungeonSetting->dwCookingCount);
	SET_CUR_SEL(IDC_CBO_DIMENSION_COUNT, pDungeonSetting->dwDimensionCount);
	SET_CUR_SEL(IDC_CBO_MTOWER_COUNT, pDungeonSetting->dwMTowerCount);
	SET_CUR_SEL(IDC_CBO_MPARK_COUNT, pAdditionalSetting->dwMParkEnterCount);

	//SET_CHECK(IDC_CHK_SELECT_MIN_CHANNEL, pDungeonSetting->bAutoEnterMinChannel);

	SYSTEMTIME stTime;
	GetSystemTime(&stTime);
	stTime.wSecond = 0;

	CDateTimeCtrl* pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DAILY_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwDailyDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwDailyDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DAILY_DUNGEON_END_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwDailyDGEndTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwDailyDGEndTime);
	if (stTime.wHour == 0)
		stTime.wHour = 23;
	if (stTime.wMinute == 0)
		stTime.wMinute = 59;
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MINI_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwMiniDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwMiniDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELITE_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwEliteDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwEliteDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MULUNG_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwMulungDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwMulungDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_EVOLVING_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwEvolvingDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwEvolvingDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_PYRAMID_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwPyramidDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwPyramidDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MONSTER_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwMonsterDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwMonsterDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_COOKING_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwCookingDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwCookingDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_DIMENSION_INVADE_START_TIME);
	stTime.wHour = LOWORD(pDungeonSetting->dwMTowerDGStartTime);
	stTime.wMinute = HIWORD(pDungeonSetting->dwMTowerDGStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_MPARK_DUNGEON_START_TIME);
	stTime.wHour = LOWORD(pAdditionalSetting->dwMParkStartTime);
	stTime.wMinute = HIWORD(pAdditionalSetting->dwMParkStartTime);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	SET_CHECK(IDC_CHK_USE_STEAL_SETTING, pAdditionalSetting->bUseSetStealSkill);

	SET_CHECK(IDC_CHK_STEAL_SETTING_Lv1, pAdditionalSetting->bUseLv1StealSkill);
	ComboSelectByItemData(&m_ctrlStealSkillLv1, pAdditionalSetting->dwLv1StealSkillID);

	SET_CHECK(IDC_CHK_STEAL_SETTING_Lv30, pAdditionalSetting->bUseLv30StealSkill);
	ComboSelectByItemData(&m_ctrlStealSkillLv30, pAdditionalSetting->dwLv30StealSkillID);

	SET_CHECK(IDC_CHK_STEAL_SETTING_Lv60, pAdditionalSetting->bUseLv60StealSkill);
	ComboSelectByItemData(&m_ctrlStealSkillLv60, pAdditionalSetting->dwLv60StealSkillID);

	SET_CHECK(IDC_CHK_STEAL_SETTING_Lv100, pAdditionalSetting->bUseLv100StealSkill);
	ComboSelectByItemData(&m_ctrlStealSkillLv100, pAdditionalSetting->dwLv100StealSkillID);

	if (pAdditionalSetting->dwEpisodeDelayFrom < 10)
		pAdditionalSetting->dwEpisodeDelayFrom = 10;
	if (pAdditionalSetting->dwEpisodeDelayTo < pAdditionalSetting->dwEpisodeDelayFrom)
		pAdditionalSetting->dwEpisodeDelayTo = pAdditionalSetting->dwEpisodeDelayFrom;
	SET_CHECK(IDC_CHK_EPISODE_DUNGEON_DELAY, pAdditionalSetting->bUseEpisodeDealy);
	SetDlgItemInt(IDC_EDT_EPISODE_DELAY_FROM, pAdditionalSetting->dwEpisodeDelayFrom);
	SetDlgItemInt(IDC_EDT_EPISODE_DELAY_TO, pAdditionalSetting->dwEpisodeDelayTo);

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_12);
	stTime.wHour = 12;
	stTime.wMinute = HIWORD(pAdditionalSetting->dwExpeditionDGStartTime12);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_20);
	stTime.wHour = 20;
	stTime.wMinute = HIWORD(pAdditionalSetting->dwExpeditionDGStartTime20);
	VERIFY(pTimeCtrl->SetTime(&stTime));

	if (pAdditionalSetting->dwEliteDGPartyMemberCnt == 0)
		pAdditionalSetting->dwEliteDGPartyMemberCnt = 1;
	SetDlgItemInt(IDC_EDT_ELITE_PERSON, pAdditionalSetting->dwEliteDGPartyMemberCnt);
	SET_CHECK(IDC_CHK_ELITE_ADD_REWARD, pAdditionalSetting->bEliteGetAddReward);
	if (pAdditionalSetting->dwEliteAddRewardAmount == 0)
		pAdditionalSetting->dwEliteAddRewardAmount = 1000;
	SetDlgItemInt(IDC_EDT_ELITE_ADD_REWARD_AMOUNT, pAdditionalSetting->dwEliteAddRewardAmount);
	SET_CHECK(IDC_CHK_ELITE_ENTER_CHAOS, pAdditionalSetting->bEliteEnterChaos);

	SET_CHECK(IDC_CHK_USE_QUICK_PARTY_MODE, pAdditionalSetting->bEliteQuickEnter);
	SET_CHECK(IDC_CHK_ELITE_RETRY_DUNGEON, pAdditionalSetting->bEliteRetryOnReward);

	SET_CHECK(IDC_CHK_DO_EXP_CIRCUIT, pAdditionalSetting->bDoExpCircuit);
	SET_CHECK(IDC_CHK_EXP_DG_1, pAdditionalSetting->aryGoExpDungeon[0]);
	SET_CHECK(IDC_CHK_EXP_DG_2, pAdditionalSetting->aryGoExpDungeon[1]);
	SET_CHECK(IDC_CHK_EXP_DG_3, pAdditionalSetting->aryGoExpDungeon[2]);
	SET_CHECK(IDC_CHK_EXP_DG_4, pAdditionalSetting->aryGoExpDungeon[3]);
	SetDlgItemInt(IDC_EDT_EXP_MIN_PARTY_COUNT, pAdditionalSetting->dwMinPartyMemberCnt);
}

void CDungeonDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = (CSettingDlg*)theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_Dungeon);
}

void CDungeonDlg::LoadStealSkills(CComboBox *pComboCtrl, int nLevel)
{
	pComboCtrl->ResetContent();

	int nCount = sizeof(g_aryStealableSkills) / sizeof(_stSkillData);
	int nIdx = 0;
	for (int i = 0; i < nCount; i++)
	{
		_stSkillData* pSkillData = &g_aryStealableSkills[i];
		if (pSkillData->dwId == 0)
			break;

		BOOL bRegister = FALSE;
		if (wcsstr(pSkillData->wszTwSkillName, L"猴子的魔法") != NULL)
		{
			if (nLevel == 30 || nLevel == 60 || nLevel == 100)
				bRegister = TRUE;
		}

		/*if (bRegister == FALSE)
		{
			if (wcsstr(pSkillData->wszTwSkillName, L"擷取心靈2") != NULL || wcsstr(pSkillData->wszTwSkillName, L"終極技 - 火車扔擲") != NULL)
			{
				if (nLevel == 60 || nLevel == 100)
				{
					bRegister = TRUE;
				}
			}
		}*/

		if (bRegister == FALSE)
		{
			if ((nLevel == 1 && (pSkillData->nLearnLevel == 1 || pSkillData->nLearnLevel == 3)) ||
				((nLevel == 30 || nLevel == 60) && (pSkillData->nLearnLevel == nLevel)) ||
				nLevel == 100)
			{
				bRegister = TRUE;
			}
		}

		if(bRegister)
		{
			pComboCtrl->AddString(pSkillData->wszTwSkillName);
			pComboCtrl->SetItemData(nIdx, pSkillData->dwId);
			nIdx++;
		}
	}
	pComboCtrl->SetCurSel(0);
}



void CDungeonDlg::OnDtnDatetimechangeEliiteDungeonStartTime12(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	// TODO: Add your control notification handler code here
	if (pDTChange->st.wHour != 12)
	{
		CDateTimeCtrl* pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_12);

		SYSTEMTIME stTime;
		GetSystemTime(&stTime);
		stTime.wSecond = 0;
		stTime.wHour = 12;
		stTime.wMinute = pDTChange->st.wMinute;

		pTimeCtrl->SetTime(stTime);
	}
	*pResult = 0;
}


void CDungeonDlg::OnDtnDatetimechangeEliiteDungeonStartTime20(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	// TODO: Add your control notification handler code here
	if (pDTChange->st.wHour != 20)
	{
		CDateTimeCtrl* pTimeCtrl = (CDateTimeCtrl*)GetDlgItem(IDC_ELIITE_DUNGEON_START_TIME_20);

		SYSTEMTIME stTime;
		GetSystemTime(&stTime);
		stTime.wSecond = 0;
		stTime.wHour = 20;
		stTime.wMinute = pDTChange->st.wMinute;

		pTimeCtrl->SetTime(stTime);
	}
	*pResult = 0;
}