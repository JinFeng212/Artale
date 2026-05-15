// HuntDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "AutoUIDlg.h"
#include "SkillDlg.h"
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

IMPLEMENT_DYNAMIC(CSkillDlg, CDialogEx)

CSkillDlg::CSkillDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_HUNT_PAGE, pParent)
{
	InitVariables();
}

CSkillDlg::~CSkillDlg()
{
}

void CSkillDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSkillDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_SAVE_THIS_ALL, &CSkillDlg::OnBnClickedBtnSaveThisAll)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CHuntDlg message handlers


BOOL CSkillDlg::OnInitDialog()
{
	CChildPageDlg::OnInitDialog();

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CSkillDlg::InitControls()
{
	LoadAllSkill();
}


void CSkillDlg::LoadAllSkill()
{
	for (int i = 0; i < GD_ATTACK_EX_SKILL_COUNT; i++)
	{
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_SKILL_7 + i);
		pCombo->ResetContent();
		pCombo->AddString(GD_STR_SKILL_LOADING);
		pCombo->SetCurSel(0);
		pCombo->EnableWindow(FALSE);
	}
	for (int i = 0; i < GD_BUFF_EX_SKILL_COUNT; i++)
	{
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_BUFF_EX0 + i);
		pCombo->ResetContent();
		pCombo->AddString(GD_STR_SKILL_LOADING);
		pCombo->SetCurSel(0);
		pCombo->EnableWindow(FALSE);
	}
}

void CSkillDlg::InitVariables()
{
	memset(m_arySkillNames, 0, sizeof(m_arySkillNames));
	memset(m_aryBuffExNames, 0, sizeof(m_aryBuffExNames));
}

void CSkillDlg::SaveSetting(AutoSetting* pAutoSetting, AutoSetting* pOrgSetting/*=NULL*/)
{
	AdditionalSetting* pAddSetting = &pAutoSetting->stAdditionalSetting;
	AdditionalSetting* pOrgAddSetting = &pAutoSetting->stAdditionalSetting;

	for (int i = 0; i < GD_ATTACK_EX_SKILL_COUNT; i++)
	{
		pAddSetting->aryAttackExSkill[i].bUseSkill = GET_CHECK(IDC_CHK_USE_SKILL_7 + i);
		pAddSetting->aryAttackExSkill[i].dwSkillInterval = GET_WND_INT(IDC_EDT_SKILL_TIME_7 + i);
		pAddSetting->aryMount100LvSkill[i] = GET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_7 + i);

		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_SKILL_7 + i);
		if(pCombo->IsWindowEnabled())
			GetRealSkillName(pCombo, pAddSetting->aryAttackExSkill[i].szSkillName);
		else
			wcscpy(pAddSetting->aryAttackExSkill[i].szSkillName, pOrgAddSetting->aryAttackExSkill[i].szSkillName);

		if (_tcscmp(pAddSetting->aryAttackExSkill[i].szSkillName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pAddSetting->aryAttackExSkill[i].szSkillName) == 0)
			_tcscpy(pAddSetting->aryAttackExSkill[i].szSkillName, m_arySkillNames[i]);
		pAddSetting->aryAttackExSkill[i].bUseLevel = GET_CHECK(IDC_CHK_USE_LEVEL_7 + i);
	}

	for (int i = 0; i < GD_BUFF_EX_SKILL_COUNT; i++)
	{
		pAddSetting->aryBuffExSkill[i].bUseBuff = GET_CHECK(IDC_CHK_USE_BUFF_EX0 + i);
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_BUFF_EX0 + i);
		BOOL bEnabled = pCombo->IsWindowEnabled();
		memset(pAddSetting->aryBuffExSkill[i].szBuffName, 0, sizeof(pAddSetting->aryBuffExSkill[i].szBuffName));
		if (bEnabled != FALSE)
			GetRealSkillName(pCombo, pAddSetting->aryBuffExSkill[i].szBuffName);
		else if(pOrgSetting && !IsBadReadPtr((void*)pOrgSetting->stAdditionalSetting.aryBuffExSkill[i].szBuffName, 4))
			wcscpy(pAddSetting->aryBuffExSkill[i].szBuffName, pOrgSetting->stAdditionalSetting.aryBuffExSkill[i].szBuffName);

		if (_tcscmp(pAddSetting->aryBuffExSkill[i].szBuffName, GD_STR_SKILL_LOADING) == 0 || _tcslen(pAddSetting->aryBuffExSkill[i].szBuffName) == 0)
			_tcscpy(pAddSetting->aryBuffExSkill[i].szBuffName, m_aryBuffExNames[i]);
	}
}

void CSkillDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	AdditionalSetting* pAddSetting = &pAutoSetting->stAdditionalSetting;

	for (int i = 0; i < GD_ATTACK_EX_SKILL_COUNT; i++)
		_tcscpy(m_arySkillNames[i], pAddSetting->aryAttackExSkill[i].szSkillName);

	for (int i = 0; i < GD_ATTACK_EX_SKILL_COUNT; i++)
	{
		SET_CHECK(IDC_CHK_USE_SKILL_7 + i, pAddSetting->aryAttackExSkill[i].bUseSkill);
		SET_WND_INT(IDC_EDT_SKILL_TIME_7 + i, pAddSetting->aryAttackExSkill[i].dwSkillInterval);
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_SKILL_7 + i);
		pCombo->SelectString(0, pAddSetting->aryAttackExSkill[i].szSkillName);
		SET_CHECK(IDC_CHK_USE_LEVEL_7 + i, pAddSetting->aryAttackExSkill[i].bUseLevel);
		SET_CHECK(IDC_CHK_100LV_MOUNT_SKILL_7 + i, pAddSetting->aryMount100LvSkill[i]);
	}

	for (int i = 0; i < GD_BUFF_EX_SKILL_COUNT; i++)
		_tcscpy(m_aryBuffExNames[i], pAddSetting->aryBuffExSkill[i].szBuffName);

	for (int i = 0; i < GD_BUFF_EX_SKILL_COUNT; i++)
	{
		SET_CHECK(IDC_CHK_USE_BUFF_EX0 + i, pAddSetting->aryBuffExSkill[i].bUseBuff);
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_BUFF_EX0 + i);
		pCombo->SelectString(0, pAddSetting->aryBuffExSkill[i].szBuffName);
	}
}

void CSkillDlg::ReloadSkillInfo()
{
	CAutoManager* pAutoManager = theMainDlg->GetAutoManager();
	int nSkillCount = pAutoManager->GetSkillCount(m_nGameNo);

	for (int i = 0; i < GD_ATTACK_EX_SKILL_COUNT; i++)
	{
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_SKILL_7 + i);
		pCombo->ResetContent();
		pCombo->EnableWindow(TRUE);
		for (int dwIndex = 0; dwIndex < nSkillCount; dwIndex++)
		{
			PSkillInfo pSkillInfo = pAutoManager->GetSkillInfo(m_nGameNo, dwIndex);
			if (pSkillInfo->IsActive() == TRUE)
				pCombo->AddString(pSkillInfo->szKrName);
		}
		SetSkillNameToCombo(pCombo, m_arySkillNames[i]);
	}


	for (int i = 0; i < GD_BUFF_EX_SKILL_COUNT; i++)
	{
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CBO_BUFF_EX0 + i);
		pCombo->ResetContent();
		pCombo->EnableWindow(TRUE);
		for (int dwIndex = 0; dwIndex < nSkillCount; dwIndex++)
		{
			PSkillInfo pSkillInfo = pAutoManager->GetSkillInfo(m_nGameNo, dwIndex);
			if (pSkillInfo->IsBuff() == TRUE)
				pCombo->AddString(pSkillInfo->szKrName);
		}
		SetSkillNameToCombo(pCombo, m_aryBuffExNames[i]);
	}
}

void CSkillDlg::OnBnClickedBtnSaveThisAll()
{
	CSettingDlg* pSettingDlg = (CSettingDlg*)theMainDlg->GetSettingDlg();
	pSettingDlg->SaveThisSettingToAll(e_Setting_Skill);
}
