// PartyDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoUI.h"
#include "PartyDlg.h"
#include "afxdialogex.h"
#include "../common/StringDefine.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CPartyDlg dialog

IMPLEMENT_DYNAMIC(CPartyDlg, CDialogEx)

CPartyDlg::CPartyDlg(CWnd* pParent /*=NULL*/)
	: CChildPageDlg(IDD_PARTY_PAGE, pParent)
{
	m_nPartyMemberCnt = 0;
	memset(m_aryPartyMemberInfo, 0, sizeof(m_aryPartyMemberInfo));
}

CPartyDlg::~CPartyDlg()
{
}

void CPartyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_PARTY_MEMBER, m_ctrlPartyMemberList);
}


BEGIN_MESSAGE_MAP(CPartyDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_ADD_MEMBER, &CPartyDlg::OnBnClickedBtnAddMember)
	ON_BN_CLICKED(IDC_BTN_DELETE_MEMBER, &CPartyDlg::OnBnClickedBtnDeleteMember)
	ON_BN_CLICKED(IDC_RDO_JOIN_PARTY, &CPartyDlg::OnBnClickedRdoJoinParty)
	ON_BN_CLICKED(IDC_RDO_CREATE_PARTY, &CPartyDlg::OnBnClickedRdoCreateParty)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LST_PARTY_MEMBER, &CPartyDlg::OnItemchangedLstPartyMember)
END_MESSAGE_MAP()


// CPartyDlg message handlers


BOOL CPartyDlg::OnInitDialog()
{
	CChildPageDlg::OnInitDialog();

	InitControls();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CPartyDlg::RefreshPartyMemberInfo()
{
	m_ctrlPartyMemberList.DeleteAllItems();
	for (int i = 0; i < m_nPartyMemberCnt; i++)
	{
		PPartyMemInfo pPartyMemInfo = &m_aryPartyMemberInfo[i];
		m_ctrlPartyMemberList.InsertItem(i, pPartyMemInfo->szName);
		if (pPartyMemInfo->dwChannel)
			m_ctrlPartyMemberList.SetItemText(i, 1, GD_STR_PARTY_LEADER);
		else
			m_ctrlPartyMemberList.SetItemText(i, 1, GD_STR_PARTY_MEMBER);
	}
}

void CPartyDlg::OnBnClickedBtnAddMember()
{
	CString strUser = _T("");
	GetDlgItemText(IDC_EDT_PARTY_MEMBER_NAME, strUser);

	if (strUser.IsEmpty() == FALSE)
	{
		AddPartyMember(strUser.GetBuffer(), GET_CHECK(IDC_CHK_IS_PARTY_LEADER));
		RefreshPartyMemberInfo();
	}
}

void CPartyDlg::AddPartyMember(WCHAR* wszName, BOOL bLeader)
{
	if (bLeader == TRUE)
	{
		for (int i = 0; i < m_nPartyMemberCnt; i++)
		{
			PPartyMemInfo pMemInfo = &m_aryPartyMemberInfo[i];
			if (pMemInfo->dwChannel && wcscmp(pMemInfo->szName, wszName) != 0)
			{
				pMemInfo->dwChannel = FALSE;
				break;
			}
		}
	}


	for (int i = 0; i < m_nPartyMemberCnt; i++)
	{
		PPartyMemInfo pMemInfo = &m_aryPartyMemberInfo[i];
		if (wcscmp(pMemInfo->szName, wszName) == 0)
		{
			pMemInfo->dwChannel = bLeader;
			return;
		}
	}

	PPartyMemInfo pPartyMemInfo = &m_aryPartyMemberInfo[m_nPartyMemberCnt];
	memset(pPartyMemInfo, 0, sizeof(PartyMemInfo));
	wcscpy(pPartyMemInfo->szName, wszName);
	pPartyMemInfo->dwChannel = bLeader;
	m_nPartyMemberCnt++;
}

void CPartyDlg::DeletePartyMember(WCHAR* wszName)
{
	if (m_nPartyMemberCnt > 0)
	{
		for (int i = 0; i < m_nPartyMemberCnt; i++)
		{
			if (wcscmp(m_aryPartyMemberInfo[i].szName, wszName) == 0)
			{
				for (int j = i; j < m_nPartyMemberCnt - 1; j++)
					m_aryPartyMemberInfo[j] = m_aryPartyMemberInfo[j + 1];
				break;
			}
		}
		m_nPartyMemberCnt--;
	}
}

void CPartyDlg::OnBnClickedBtnDeleteMember()
{
	for (int i = 0; i < m_ctrlPartyMemberList.GetItemCount(); i++)
	{
		if (m_ctrlPartyMemberList.GetItemState(i, LVIS_SELECTED) & LVIS_SELECTED)
		{
			CString strMemberName;
			strMemberName = m_ctrlPartyMemberList.GetItemText(i, 0);
			DeletePartyMember(strMemberName.GetBuffer());
		}
	}
	RefreshPartyMemberInfo();
}

void CPartyDlg::OnBnClickedRdoJoinParty()
{
	SET_CHECK(IDC_RDO_JOIN_PARTY, TRUE);
	SET_CHECK(IDC_RDO_CREATE_PARTY, FALSE);
	ENABLE_WINDOW(IDC_CHK_AUTO_RECRUIT, FALSE);
}

void CPartyDlg::OnBnClickedRdoCreateParty()
{
	SET_CHECK(IDC_RDO_JOIN_PARTY, FALSE);
	SET_CHECK(IDC_RDO_CREATE_PARTY, TRUE);
	ENABLE_WINDOW(IDC_CHK_AUTO_RECRUIT, TRUE);
}

void CPartyDlg::InitControls()
{
	m_ctrlPartyMemberList.InsertColumn(0, _T("名稱"), LVCFMT_CENTER, 200);
	m_ctrlPartyMemberList.InsertColumn(1, _T("職位"), LVCFMT_CENTER, 100);
	DWORD dwStyle = m_ctrlPartyMemberList.GetExtendedStyle();
	m_ctrlPartyMemberList.SetExtendedStyle(dwStyle | LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
}

void CPartyDlg::SaveSetting(AutoSetting* pAutoSetting)
{
	StarForceSetting* pStarForceSetting = &pAutoSetting->stStarForceSetting;
	PartySetting* pPartySetting = &pAutoSetting->stPartySetting;
	memset(pStarForceSetting, 0, sizeof(StarForceSetting));
	memset(pPartySetting, 0, sizeof(PartySetting));

	if (GET_CHECK(IDC_RDO_JOIN_PARTY) == TRUE)
	{
		pStarForceSetting->dwStarForcePartyType = 0;
	}
	else if (GET_CHECK(IDC_RDO_CREATE_PARTY) == TRUE)
	{
		pStarForceSetting->dwStarForcePartyType = 1;
	}

	pStarForceSetting->bStarForceAutoRecruit = GET_CHECK(IDC_CHK_AUTO_RECRUIT);

	pPartySetting->dwPartyMemberCount = m_nPartyMemberCnt;
	memcpy(pPartySetting->aryPartyMember, m_aryPartyMemberInfo, sizeof(m_aryPartyMemberInfo));
}

void CPartyDlg::LoadSetting(AutoSetting* pAutoSetting)
{
	StarForceSetting* pStarForceSetting = &pAutoSetting->stStarForceSetting;
	PartySetting* pPartySetting = &pAutoSetting->stPartySetting;

	SET_CHECK(IDC_CHK_STAR_FORCE, pStarForceSetting->bStarForce);
	SET_WND_INT(IDC_EDT_STAR_FORCE_LEVEL, pStarForceSetting->dwStarForceLevel);

	if (pStarForceSetting->dwStarForcePartyType == 0)
	{
		SET_CHECK(IDC_RDO_JOIN_PARTY, TRUE);
		SET_CHECK(IDC_RDO_CREATE_PARTY, FALSE);
		ENABLE_WINDOW(IDC_CHK_AUTO_RECRUIT, FALSE);
	}
	else if (pStarForceSetting->dwStarForcePartyType == 1)
	{
		SET_CHECK(IDC_RDO_JOIN_PARTY, FALSE);
		SET_CHECK(IDC_RDO_CREATE_PARTY, TRUE);
		ENABLE_WINDOW(IDC_CHK_AUTO_RECRUIT, TRUE);
	}

	SET_CHECK(IDC_CHK_AUTO_RECRUIT, pStarForceSetting->bStarForceAutoRecruit);
	m_nPartyMemberCnt = pPartySetting->dwPartyMemberCount;
	memcpy(m_aryPartyMemberInfo, pPartySetting->aryPartyMember, sizeof(m_aryPartyMemberInfo));

	RefreshPartyMemberInfo();
}

void CPartyDlg::OnItemchangedLstPartyMember(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	int nItemIdx = pNMLV->iItem;
	CString strName = m_ctrlPartyMemberList.GetItemText(nItemIdx, 0);
	for (int i = 0; i < m_nPartyMemberCnt; i++)
	{
		PPartyMemInfo pMemInfo = &m_aryPartyMemberInfo[i];
		if (!wcscmp(pMemInfo->szName, strName.GetBuffer()))
		{
			SetDlgItemText(IDC_EDT_PARTY_MEMBER_NAME, pMemInfo->szName);
			SET_CHECK(IDC_CHK_IS_PARTY_LEADER, pMemInfo->dwChannel);
		}
	}
	*pResult = 0;
}