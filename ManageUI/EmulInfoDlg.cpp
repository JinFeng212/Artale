// EmulInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ManageUI.h"
#include "ManageUIDlg.h"
#include "EmulInfoDlg.h"
#include "afxdialogex.h"
#include "ClientInfo.h"
#include "EmulatorInfo.h"
#include "PopupDlg.h"
#include "../common/dbg.h"
#include "../common/BaseFunc.h"

#define LD_CHECK_HUNTTING_TIMER_ID			0x8888
#define LD_CHECK_HUNTTING_TIMER_INTERVAL	10000
#define LD_CHECK_REFRESH_TIMER_ID			0x7777
#define LD_CHECK_REFRESH_TIMER_INTERVAL		10 * 1000 // 2000


CString GetAppPath();

// CEmulInfoDlg dialog

IMPLEMENT_DYNAMIC(CEmulInfoDlg, CDialogEx)

CEmulInfoDlg::CEmulInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_EMUL_DIALOG, pParent)
{
	m_bInitControls = FALSE;
	m_bUseFoldOnOff = FALSE;
}

CEmulInfoDlg::~CEmulInfoDlg()
{
}

void CEmulInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_EMULATOR_INFO, m_lstEmulatorInfo);
	DDX_Control(pDX, IDC_EDT_IDLE_TIME, m_edtIdleTime);
	DDX_Control(pDX, IDC_LBL_IDLE_TIME, m_lblIdleTime);
	DDX_Control(pDX, IDC_CHK_ALARM, m_chkAlarm);
	DDX_Control(pDX, IDC_BTN_TOGGLE_AUTO_TRADE_OFF, m_ctrBtnFoldOff);
	DDX_Control(pDX, IDC_BTN_TOGGLE_AUTO_TRADE_ON, m_ctrlBtnFoldOn);
}


BEGIN_MESSAGE_MAP(CEmulInfoDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_RECOVER_PET, &CEmulInfoDlg::OnBnClickedBtnRecoverPet)
	ON_BN_CLICKED(IDC_BTN_RESORT, &CEmulInfoDlg::OnBnClickedBtnResort)
//	ON_NOTIFY(HDN_ITEMDBLCLICK, 0, &CEmulInfoDlg::OnHdnItemdblclickLstEmulatorInfo)
ON_NOTIFY(NM_DBLCLK, IDC_LST_EMULATOR_INFO, &CEmulInfoDlg::OnNMDblclkLstEmulatorInfo)
ON_NOTIFY(NM_CLICK, IDC_LST_EMULATOR_INFO, &CEmulInfoDlg::OnNMClickLstEmulatorInfo)
ON_BN_CLICKED(IDC_BTN_TOGGLE_AUTO_TRADE_OFF, &CEmulInfoDlg::OnBnClickedBtnToggleAutoTradeOff)
ON_BN_CLICKED(IDC_BTN_TOGGLE_AUTO_TRADE_ON, &CEmulInfoDlg::OnBnClickedBtnToggleAutoTradeOn)
ON_BN_CLICKED(IDC_BTN_COLUMN_SETTING, &CEmulInfoDlg::OnBnClickedBtnColumnSetting)
ON_BN_CLICKED(IDC_CHK_PAUSE_UPDATE, &CEmulInfoDlg::OnBnClickedChkPauseUpdate)
ON_BN_CLICKED(IDC_DELETE_BLOCKED, &CEmulInfoDlg::OnBnClickedDeleteBlocked)
ON_BN_CLICKED(IDC_BTN_RESET_ALL, &CEmulInfoDlg::OnBnClickedBtnResetAll)
END_MESSAGE_MAP()


// CEmulInfoDlg message handlers


BOOL CEmulInfoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	InitControls();
	AdjustControls();
	m_bInitControls = TRUE;

	m_pPopupDlg = new CPopupDlg(this);
	m_pPopupDlg->Create(IDD_ACCOUNT_DATA, this);
	m_pPopupDlg->ShowWindow(SW_HIDE);

	return TRUE;  // return TRUE unless you set the focus to a control
}


void CEmulInfoDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: Add your message handler code here
	if (m_pPopupDlg)
		delete m_pPopupDlg;
}


void CEmulInfoDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (m_bInitControls == TRUE)
		AdjustControls();
}


void CEmulInfoDlg::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent)
	{
	case LD_CHECK_HUNTTING_TIMER_ID:
	{
		DWORD dwIdleTime = (DWORD)GetDlgItemInt(IDC_EDT_IDLE_TIME);
		dwIdleTime = dwIdleTime * 60 * 1000;
		CheckIdleEmulator(dwIdleTime);
		break;
	}
	case LD_CHECK_REFRESH_TIMER_ID:
	{
		RefreshListItemInfo();
		break;
	}
	default:
		break;
	}

	CDialogEx::OnTimer(nIDEvent);
}

WCHAR g_aryColumnString[EMUL_COL_BLOCK_TIME][MEDIUM_STRING_LEN] = {
	_T("序號"),_T("PC"),_T("窗口"),_T("卡號"),_T("地區"),_T("服務器"),
	_T("角色名"),_T("角色"),_T("等級"),_T("職業"),_T("戰鬥力"),_T("星力"),
	_T("藍星"),_T("冒險點數"),_T("黃幣"),_T("紅幣"),_T("存倉黃幣"),_T("存倉紅幣"),
	_T("單號黃幣"),_T("單號紅幣"),_T("角色黃幣產出"),_T("角色縂產出"),_T("單號縂產出"),_T("單窗縂產出"),
	_T("背包"),_T("組隊"),_T("頻道"),_T("預計啟動時間"),_T("所在地圖"),_T("到期時間"),_T("封號時間")
};

void CEmulInfoDlg::ResortDataColumn(BOOL bRemoveFirst/*=FALSE*/)
{
	if(bRemoveFirst == TRUE)
	{
		for (int i = m_lstEmulatorInfo.GetColumnCount(); i >= 0; i--)
			m_lstEmulatorInfo.DeleteColumn(i);
	}

	BYTE* m_aryIsColumnHidden = (BYTE*)theMainDlg->GetSetting()->aryIsColumnHidden;
	m_lstEmulatorInfo.InsertHiddenLabelColumn();
	if(m_aryIsColumnHidden[EMUL_COL_NO - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_NO, _T("序號"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40);
	if (m_aryIsColumnHidden[EMUL_COL_COM_NAME - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_COM_NAME, _T("PC"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 100);
	if (m_aryIsColumnHidden[EMUL_COL_SUB_NO - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_SUB_NO, _T("窗口"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40);
	if (m_aryIsColumnHidden[EMUL_COL_CARD - 1] == FALSE)
	{
		CGridColumnTraitText* pEmulatorTrait = new CGridColumnTraitText;
		pEmulatorTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_CARD, _T("卡號"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pEmulatorTrait);
	}
	if (m_aryIsColumnHidden[EMUL_COL_REGION - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_REGION, _T("地區"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 50);
	if (m_aryIsColumnHidden[EMUL_COL_SERVER - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_SERVER, _T("服務器"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 55);
	if (m_aryIsColumnHidden[EMUL_COL_CHAR_NAME - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_CHAR_NAME, _T("角色名"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 60);
	if (m_aryIsColumnHidden[EMUL_COL_CHAR_SLOT_NO - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_CHAR_SLOT_NO, _T("角色"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40);
	if (m_aryIsColumnHidden[EMUL_COL_LEVEL - 1] == FALSE)
	{
		CGridColumnTraitText* pLevelTrait = new CGridColumnTraitText;
		pLevelTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_LEVEL, _T("等級"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40, -1, pLevelTrait);
	}
	if (m_aryIsColumnHidden[EMUL_COL_JOBTYPE - 1] == FALSE)
	{
		CGridColumnTraitText* pJobTrait = new CGridColumnTraitText;
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_JOBTYPE, _T("職業"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 60, -1, pJobTrait);
	}
	if (m_aryIsColumnHidden[EMUL_COL_BATTLEPOINT - 1] == FALSE)
	{
		CGridColumnTraitText* pBattle = new CGridColumnTraitText;
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_BATTLEPOINT, _T("戰鬥力"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 50, -1, pBattle);
	}
	if (m_aryIsColumnHidden[EMUL_COL_STAR_POINT - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_STAR_POINT, _T("星力"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40);
	if (m_aryIsColumnHidden[EMUL_COL_GREEN_STAR_POINT - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_GREEN_STAR_POINT, _T("藍星"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40);
	if (m_aryIsColumnHidden[EMUL_COL_ADVENTURE_POINT - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_ADVENTURE_POINT, _T("冒險點數"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 60);
	//m_lstEmulatorInfo.InsertColumn(EMUL_COL_STOARGE_GOLD, _T("寵物狀態"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 70);
	if (m_aryIsColumnHidden[EMUL_COL_MONEY - 1] == FALSE)
	{
		CGridColumnTraitText* pMoneyTrait = new CGridColumnTraitText;
		pMoneyTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_MONEY, _T("黃幣"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pMoneyTrait);
	}

	if (m_aryIsColumnHidden[EMUL_COL_RED_MONEY - 1] == FALSE)
	{
		CGridColumnTraitText* pRedMoneyTrait = new CGridColumnTraitText;
		pRedMoneyTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_RED_MONEY, _T("紅幣"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pRedMoneyTrait);
	}

	if (m_aryIsColumnHidden[EMUL_COL_STOARGE_GOLD - 1] == FALSE)
	{
		CGridColumnTraitText* pStorageMoneyTrait = new CGridColumnTraitText();
		pStorageMoneyTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_STOARGE_GOLD, _T("存倉黃幣"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pStorageMoneyTrait);
	}

	if (m_aryIsColumnHidden[EMUL_COL_STOARGE_RED_GOLD - 1] == FALSE)
	{
		CGridColumnTraitText* pStorageRedTrait = new CGridColumnTraitText();
		pStorageRedTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_STOARGE_RED_GOLD, _T("存倉紅幣"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pStorageRedTrait);
	}

	if (m_aryIsColumnHidden[EMUL_COL_SUB_MOENY - 1] == FALSE)
	{
		CGridColumnTraitText* pMoneyTrait1 = new CGridColumnTraitText();
		pMoneyTrait1->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_SUB_MOENY, _T("單號黃幣"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pMoneyTrait1);
	}

	if (m_aryIsColumnHidden[EMUL_COL_SUB_RED_MOENY - 1] == FALSE)
	{
		CGridColumnTraitText* pMoneyTrait2 = new CGridColumnTraitText();
		pMoneyTrait2->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_SUB_RED_MOENY, _T("單號紅幣"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pMoneyTrait2);
	}

	if (m_aryIsColumnHidden[EMUL_COL_EARN_MONEY - 1] == FALSE)
	{
		CGridColumnTraitText* pMoneyTrait3 = new CGridColumnTraitText();
		pMoneyTrait3->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_EARN_MONEY, _T("角色黃幣產出"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 90, -1, pMoneyTrait3);
	}

	if (m_aryIsColumnHidden[EMUL_COL_EARN_ALLMONEY - 1] == FALSE)
	{
		CGridColumnTraitText* pMoneyTrait4 = new CGridColumnTraitText();
		pMoneyTrait4->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_EARN_ALLMONEY, _T("角色縂產出"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pMoneyTrait4);
	}

	if (m_aryIsColumnHidden[EMUL_COL_EARN_TOTAL_MONEY - 1] == FALSE)
	{
		CGridColumnTraitText* pMoneyTrait5 = new CGridColumnTraitText();
		pMoneyTrait5->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_EARN_TOTAL_MONEY, _T("單號縂產出"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pMoneyTrait5);
	}

	if (m_aryIsColumnHidden[EMUL_COL_EARN_TOTAL_REDMONEY - 1] == FALSE)
	{
		CGridColumnTraitText* pMoneyTrait6 = new CGridColumnTraitText();
		pMoneyTrait6->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_EARN_TOTAL_REDMONEY, _T("單窗縂產出"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80, -1, pMoneyTrait6);
	}

	if (m_aryIsColumnHidden[EMUL_COL_INVENTORY - 1] == FALSE)
	{
		CGridColumnTraitText* pInvenTrait = new CGridColumnTraitText;
		pInvenTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_INVENTORY, _T("背包"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40, -1, pInvenTrait);
	}
	if (m_aryIsColumnHidden[EMUL_COL_PARTY - 1] == FALSE)
	{
		CGridColumnTraitText* pPartyTrait = new CGridColumnTraitText;
		pPartyTrait->SetSortFormatNumber(true);
		m_lstEmulatorInfo.InsertColumnTrait(EMUL_COL_PARTY, _T("組隊"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40, -1, pPartyTrait);
	}

	if (m_aryIsColumnHidden[EMUL_COL_CHANNEL - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_CHANNEL, _T("頻道"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 40);
	if (m_aryIsColumnHidden[EMUL_COL_RUN_TIME - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_RUN_TIME, _T("預計啟動時間"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80);
	if (m_aryIsColumnHidden[EMUL_COL_CUR_POSITION - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_CUR_POSITION, _T("所在地圖"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 80);
	if (m_aryIsColumnHidden[EMUL_COL_EXPIRE_DATE - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_EXPIRE_DATE, _T("到期時間"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 90);
	if (m_aryIsColumnHidden[EMUL_COL_BLOCK_TIME - 1] == FALSE)
		m_lstEmulatorInfo.InsertColumn(EMUL_COL_BLOCK_TIME, _T("封號時間"), LVCFMT_LEFT | LVCFMT_FIXED_WIDTH, 90);
}

void CEmulInfoDlg::InitControls()
{
	DWORD dwStyle = m_lstEmulatorInfo.GetStyle();
	m_lstEmulatorInfo.SetExtendedStyle(dwStyle | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | TVS_EX_AUTOHSCROLL);

	ResortDataColumn(FALSE);

	m_lstEmulatorInfo.SetRowBackColor(RGB(255, 0, 0));
	SetDlgItemInt(IDC_EDT_IDLE_TIME, 10);


	m_ctrBtnFoldOff.LoadBitmaps(IDB_BTNOFF_IMAGE);
	m_ctrlBtnFoldOn.LoadBitmaps(IDB_BTNON_IMAGE);
	m_ctrBtnFoldOff.SizeToContent();
	m_ctrlBtnFoldOn.SizeToContent();
	SetFoldOnOff(FALSE);

	CString sExePath = GetAppPath();
	sExePath += _T("\\alarm.wav");
	m_AlarmSound.Load((LPTSTR)(LPCTSTR)sExePath);
}

void CEmulInfoDlg::AdjustControls()
{
	int x, y, width, height;
	CRect rcWindow;

	GetClientRect(rcWindow);

	x = 10;				y = 15;
	width = 50;			height = 20;
	m_edtIdleTime.MoveWindow(x, y, width, height);

	x += width + 5;		y = 18;
	width = 150;		height = 20;
	m_lblIdleTime.MoveWindow(x, y, width, height);

	x += width + 20;	y = 10;
	width = 100;		height = 30;
	m_chkAlarm.MoveWindow(x, y, width, height);

	x = 5;				y += height + 5;
	width = rcWindow.Width() - 10;	height = rcWindow.Height() - y - 5;
	m_lstEmulatorInfo.MoveWindow(x, y, width, height);

	CButton* pBtnSort = (CButton*)GetDlgItem(IDC_BTN_RESORT);
	x = rcWindow.Width() - 130;		y = 10;
	width = 80;		height = 25;
	pBtnSort->MoveWindow(x, y, width, height);
	
	CButton * pBtnNoUpdate = (CButton*)GetDlgItem(IDC_CHK_PAUSE_UPDATE);
	x = rcWindow.Width() - 350;		y = 10;
	width = 120;		height = 25;
	pBtnNoUpdate->MoveWindow(x, y, width, height);
	/*int nVisibleCount = 0;
	for (int i = 0; i < EMUL_COL_BLOCK_TIME; i++)
	{
		if (m_lstEmulatorInfo.IsColumnVisible(i))
			nVisibleCount++;
	}

	int nMinWidth = rcWindow.Width() / nVisibleCount;

	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_NO, nMinWidth * 1.11);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_COM_NAME, nMinWidth * 1.3);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_SUB_NO, nMinWidth * 1.11);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_CARD, nMinWidth * 1.5);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_REGION, nMinWidth * 1.3);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_SERVER, nMinWidth * 1.3);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_CHAR_NAME, nMinWidth * 1.3);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_CHAR_SLOT_NO, nMinWidth * 1.1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_LEVEL, nMinWidth * 1.1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_JOBTYPE, nMinWidth * 1.5);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_BATTLEPOINT, nMinWidth * 1.3);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_STAR_POINT, nMinWidth * 1.1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_GREEN_STAR_POINT, nMinWidth * 1.1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_ADVENTURE_POINT, nMinWidth * 1.5);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_MONEY, nMinWidth * 1.1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_RED_MONEY, nMinWidth * 1.1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_STOARGE_GOLD, nMinWidth * 1.7);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_STOARGE_RED_GOLD, nMinWidth * 1.7);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_SUB_MOENY, nMinWidth * 1.7);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_SUB_RED_MOENY, nMinWidth * 1.7);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_EARN_MONEY, nMinWidth * 2.22);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_EARN_ALLMONEY, nMinWidth * 2);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_EARN_TOTAL_MONEY, nMinWidth * 2);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_EARN_TOTAL_REDMONEY, nMinWidth * 2);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_INVENTORY, nMinWidth * 1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_PARTY, nMinWidth * 1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_CHANNEL, nMinWidth * 1);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_RUN_TIME, nMinWidth * 2.2);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_CUR_POSITION, nMinWidth * 1.7);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_EXPIRE_DATE, nMinWidth * 1.7);
	m_lstEmulatorInfo.SetColumnWidth(EMUL_COL_BLOCK_TIME, nMinWidth * 1.3);*/

}

CString CEmulInfoDlg::GetJobString(DWORD dwJob)
{
	int nJobNameIndex = 0;
	if (dwJob == e_JobType_SiaAstelle)
		nJobNameIndex = 38;
	else if (dwJob == e_JobType_Hoyoung)
		nJobNameIndex = 39;
	else if (dwJob == e_JobType_Kanna)
		nJobNameIndex = 40;
	else if (dwJob == e_JobType_Hayato)
		nJobNameIndex = 41;
	else if (dwJob == e_JobType_Lynn)
		nJobNameIndex = 42;
	else if (dwJob == e_JobType_Erel)
		nJobNameIndex = 43;
	else if (dwJob == e_JobType_Lel)
		nJobNameIndex = 44;
	else if (dwJob == e_JobType_Kain)
		nJobNameIndex = 45;
	else
		nJobNameIndex = dwJob;

	CString strJob = _T("");
	if(nJobNameIndex > 0 && nJobNameIndex < e_JobType_Num)
		strJob = g_aryCharacterJobString[nJobNameIndex];
	return strJob;
}

void CEmulInfoDlg::SetListItemInfo(int nListIndex, CEmulatorInfo* pEmulator)
{
	CString sItem = _T("");
	if (pEmulator != NULL)
	{
		CClientInfo* pClientInfo = pEmulator->GetClientInfo();
		if (pClientInfo != NULL)
		{
			sItem = pClientInfo->GetComName();
			CString strIndex;
			strIndex.Format(_T("【%d】"), pEmulator->GetEmulNo());
			m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_NO, strIndex);
			m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_COM_NAME, sItem);
		}

		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_CARD, pEmulator->GetCardName());
		sItem = pEmulator->GetRegion();
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_REGION, sItem);
		sItem = pEmulator->GetServer();
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_SERVER, sItem);
		sItem = pEmulator->GetCharName();
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_CHAR_NAME, sItem);
		sItem.Format(_T("%d"), pEmulator->GetCharacterSlotNo() + 1);
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_CHAR_SLOT_NO, sItem);
		sItem.Format(_T("%d"), pEmulator->GetLevel());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_LEVEL, sItem);
		
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_JOBTYPE, GetJobString(pEmulator->GetJob()));
		sItem.Format(_T("%d"), pEmulator->GetBattlePoint());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_BATTLEPOINT, sItem);
		sItem.Format(_T("%d"), pEmulator->GetStarForce());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_STAR_POINT, sItem);

		sItem.Format(_T("%d"), pEmulator->GetCurChannel());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_CHANNEL, sItem);
		sItem = theMainDlg->GetNumberFormatString(pEmulator->GetMoney());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_MONEY, sItem);
		sItem = theMainDlg->GetNumberFormatString(pEmulator->GetRedMoney());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_RED_MONEY, sItem);
		sItem = theMainDlg->GetNumberFormatString(pEmulator->GetStorageGold());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_STOARGE_GOLD, sItem);
		sItem.Format(_T("%d"), pEmulator->GetInventory());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_INVENTORY, sItem);
		sItem.Format(_T("%d"), pEmulator->GetParty());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_PARTY, sItem);

		BlockTime stBlockTime = pEmulator->GetAccountBlockTime();
		if (stBlockTime.dwYear > 0)
		{
			sItem.Format(_T("%d-%02d-%02d %02d:%02d:%02d"), stBlockTime.dwYear, stBlockTime.dwMonth, stBlockTime.dwDay, stBlockTime.dwHour, stBlockTime.dwMinute, stBlockTime.dwSecond);
			m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_BLOCK_TIME, sItem);
			m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("3"));
		}
		else
		{
			/*CString strState = m_lstEmulatorInfo.GetItemText(nListIndex, 0);
			if (strState.Compare(_T("1")) != 0)
			{
				if (pEmulator->GetIsStrangerExist())
					m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("2"));
				else
					m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("0"));
			}*/
		}

		int nRemainTime = pEmulator->GetCardRemainTime();
		if (nRemainTime == -1)
		{
			m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_EXPIRE_DATE, _T("Login Failed"));
		}
		else if (nRemainTime == -2)
		{
			m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_EXPIRE_DATE, _T("Card Error"));
		}
		else if (nRemainTime == -3)
		{
			m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_EXPIRE_DATE, _T("Exceed"));
		}
		else if (nRemainTime == -4)
		{
			m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_EXPIRE_DATE, _T("Expired"));
		}
		else if(nRemainTime > 0)
		{
			CString strEnd;
			myMap.Lookup(pEmulator->GetCardName(), strEnd);
			if (strEnd.IsEmpty())
			{
				strEnd.Format(_T("%d-%d-%d"), *((WORD*)&nRemainTime + 1), *((BYTE*)&nRemainTime + 1), *((BYTE*)&nRemainTime));
				myMap.SetAt(pEmulator->GetCardName(), strEnd);
			}

			m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), strEnd);
		}
		sItem.Format(_T("%d"), pEmulator->GetAdventurePoint());
		m_lstEmulatorInfo.SetItemText(nListIndex, EMUL_COL_ADVENTURE_POINT, sItem);
		if(pEmulator->GetCurChannel() == 0)
			m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("4"));
	}
}

int CEmulInfoDlg::GetCorrectColumnNo(int nColumnNo)
{
	int nCorrectNo = nColumnNo;
	for (int i = 0; i < nColumnNo - 1; i++)
	{
		if (theMainDlg->GetSetting()->aryIsColumnHidden[i] == TRUE)
			nCorrectNo--;
	}

	return nCorrectNo;
}

void CEmulInfoDlg::RefreshListItemInfo()
{
	int nUniqIdx = 0;
	int nEmulNo = 0;
	myMap.RemoveAll();

	CTime tmEnd = CTime::GetCurrentTime();

	int topIndex = m_lstEmulatorInfo.GetTopIndex();

	if (m_bUseFoldOnOff)
	{
		m_lstEmulatorInfo.DeleteAllItems();
		vector<CClientInfo*>* aryClientInfo = theMainDlg->GetClientInfoArray();
		for (vector<CClientInfo*>::iterator itor = aryClientInfo->begin(); itor != aryClientInfo->end(); itor++)
		{
			CClientInfo* pClientInfo = *itor;
			if (pClientInfo != NULL)
			{
				int nEmulCount = pClientInfo->GetEmulatorCount();
				for (int idxEmul = 0; idxEmul < nEmulCount; idxEmul++)
				{
					CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(idxEmul);
					if (pEmulator)
					{
						int nListIndex = m_lstEmulatorInfo.InsertItem(nUniqIdx, _T(""));

						CString sItem;
						CString strIndex;
						strIndex.Format(_T("%d"), nUniqIdx + 1);
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_NO), strIndex);
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_COM_NAME), pClientInfo->GetComName());
						if(pEmulator->GetSubGameNo() == -1)
							sItem.Format(_T("%d-1"), pEmulator->GetEmulNo());
						else
							sItem.Format(_T("%d-%d"), pEmulator->GetEmulNo(), pEmulator->GetSubGameNo() + 1);
						int nGameNo = pEmulator->GetEmulNo() - 1;
						int nSubNo = pEmulator->GetSubGameNo();
						if (nSubNo == -1)
							nSubNo = 0;

						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SUB_NO), sItem);

						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CARD), pEmulator->GetCardName());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_REGION), pEmulator->GetRegion());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SERVER), pEmulator->GetServer());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CHAR_NAME), pEmulator->GetCharName());
						sItem.Format(_T("%d"), pEmulator->GetCharacterSlotNo() + 1);
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CHAR_SLOT_NO), sItem);
						sItem.Format(_T("%d"), pEmulator->GetLevel());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_LEVEL), sItem);

						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_JOBTYPE), GetJobString(pEmulator->GetJob()));
						sItem.Format(_T("%d"), pEmulator->GetBattlePoint());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_BATTLEPOINT), sItem);
						sItem.Format(_T("%d"), pEmulator->GetStarForce());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_STAR_POINT), sItem);
						sItem.Format(_T("%d"), pEmulator->GetAraneForce());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_GREEN_STAR_POINT), sItem);
						sItem.Format(_T("%d"), pEmulator->GetAdventurePoint());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_ADVENTURE_POINT), sItem);

						sItem = theMainDlg->GetNumberFormatString(pEmulator->GetMoney());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_MONEY), sItem);
						sItem = theMainDlg->GetNumberFormatString(pEmulator->GetRedMoney());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_RED_MONEY), sItem);
						sItem = theMainDlg->GetNumberFormatString(pEmulator->GetStorageGold());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_STOARGE_GOLD), sItem);
						sItem = theMainDlg->GetNumberFormatString(pEmulator->GetStorageBonusGold());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_STOARGE_RED_GOLD), sItem);
						m_lstEmulatorInfo.SetItemData(nListIndex, (DWORD_PTR)pEmulator);

						PPCGameData pPCData = theMainDlg->GetAccountData(pClientInfo->GetComName().GetBuffer());
						int nAccMoney = 0;
						int nAccRedMoney = 0;
						for (int ii = 0; ii < 6; ii++)
						{
							nAccMoney += pPCData->m_aryAccountData[nGameNo][nSubNo].arySlotData[ii].nMoney;
							nAccRedMoney += pPCData->m_aryAccountData[nGameNo][nSubNo].arySlotData[ii].nRedMoney;
						}

						int nActiveCharNo = pPCData->m_aryAccountData[nGameNo][nSubNo].nActiveCharcNo;
						if (nActiveCharNo > 0)
							nActiveCharNo--;
						PEmulInfo pEmulInfo = &pPCData->m_aryAccountData[nGameNo][nSubNo].arySlotData[nActiveCharNo];
						if (pEmulInfo)
						{
							nAccMoney += pEmulInfo->nStorageGold;
							nAccRedMoney += pEmulInfo->nStorageBonusGold;
							sItem = theMainDlg->GetNumberFormatString(nAccMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SUB_MOENY), sItem);
							sItem = theMainDlg->GetNumberFormatString(nAccRedMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SUB_RED_MOENY), sItem);

							sItem = theMainDlg->GetNumberFormatString(pEmulInfo->nMoney - pEmulInfo->nStartMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_MONEY), sItem);
							sItem = theMainDlg->GetNumberFormatString(pEmulInfo->nMoney + pEmulInfo->nRedMoney - pEmulInfo->nStartMoney - pEmulInfo->nStartRedMoney);
						}

						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_ALLMONEY), sItem);

						nAccMoney = 0;
						for (int ii = 0; ii < 6; ii++)
						{
							nAccMoney += pPCData->m_aryAccountData[nGameNo][nSubNo].arySlotData[ii].nMoney - pPCData->m_aryAccountData[nGameNo][nSubNo].arySlotData[ii].nStartMoney;
						}
						sItem = theMainDlg->GetNumberFormatString(nAccMoney);
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_MONEY), sItem);

						nAccMoney = 0;
						for (int ii = 0; ii < MAX_ROTATE_COUNT; ii++)
						{
							if (!pPCData->m_aryAccountData[nGameNo][ii].wszAccountName[0]) continue;
							for (int jj = 0; jj < 6; jj++)
							{
								nAccMoney += pPCData->m_aryAccountData[nGameNo][ii].arySlotData[jj].nMoney - pPCData->m_aryAccountData[nGameNo][ii].arySlotData[jj].nStartRedMoney;
							}
						}
						sItem = theMainDlg->GetNumberFormatString(nAccMoney);
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_REDMONEY), sItem);

						sItem.Format(_T("%d"), pEmulator->GetInventory());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_INVENTORY), sItem);

						sItem.Format(_T("%d"), pEmulator->GetParty());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_PARTY), sItem);

						sItem.Format(_T("%d"), pEmulator->GetCurChannel());
						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CHANNEL), sItem);

						if (pEmulInfo && pEmulInfo->nWaitTimeToRun > 0)
						{
							sItem.Format(_T("%d:%d"), pEmulInfo->nWaitTimeToRun / 60, pEmulInfo->nWaitTimeToRun % 60);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_RUN_TIME), sItem);
						}

						m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CUR_POSITION), pEmulator->GetCurLocation());

						BlockTime stBlockTime = pEmulator->GetAccountBlockTime();
						if (stBlockTime.dwYear > 0)
						{
							sItem.Format(_T("%d-%02d-%02d %02d:%02d:%02d"), stBlockTime.dwYear, stBlockTime.dwMonth, stBlockTime.dwDay, stBlockTime.dwHour, stBlockTime.dwMinute, stBlockTime.dwSecond);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_BLOCK_TIME), sItem);
							m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("3"));
						}
						else
						{
							CString strState = m_lstEmulatorInfo.GetItemText(nListIndex, 0);
							if (strState.Compare(_T("1")) != 0 && pEmulator->GetCurChannel() > 0)
							{
								m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("2"));
								/*if (pEmulator->GetIsStrangerExist())
									m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("2"));
								else
									m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("0"));*/
							}
						}

						int nRemainTime = pEmulator->GetCardRemainTime();
						if (nRemainTime == -1)
						{
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Login Failed"));
						}
						else if (nRemainTime == -2)
						{
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Card Error"));
						}
						else if (nRemainTime == -3)
						{
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Exceed"));
						}
						else if (nRemainTime == -4)
						{
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Expired"));
						}
						else if (nRemainTime > 0)
						{
							CString strEnd;
							myMap.Lookup(pEmulator->GetCardName(), strEnd);
							if (strEnd.IsEmpty())
							{
								strEnd.Format(_T("%d-%d-%d"), *((WORD*)&nRemainTime + 1), *((BYTE*)&nRemainTime + 1), *((BYTE*)&nRemainTime));
								myMap.SetAt(pEmulator->GetCardName(), strEnd);
							}

							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), strEnd);
						}
						if (pEmulator->GetCurChannel() == 0)
							m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("4"));

						nUniqIdx++;
					}
				}
			}
		}
	}
	else
	{
		if (GET_CHECK(IDC_CHK_PAUSE_UPDATE))
			return;
		m_lstEmulatorInfo.DeleteAllItems();

		vector<PCGameData*>* aryPCInfo = theMainDlg->GetPCGameInfoArray();
		
		for (vector<PCGameData*>::iterator itor = aryPCInfo->begin(); itor != aryPCInfo->end(); itor++)
		{
			PCGameData* pGameData = *itor;
			for (int idxEmul = 0; idxEmul < MAX_DEVICE_NO_EX; idxEmul++)
			{
				for (int j = 0; j < MAX_ROTATE_COUNT; j++)
				{
					if (pGameData->m_aryAccountData[idxEmul][j].wszAccountName[0])
					{
						for (int nCharIdx = 0; nCharIdx < 6; nCharIdx++)
						{
							int nListIndex = m_lstEmulatorInfo.InsertItem(nUniqIdx, _T(""));

							PAccountData pAccountData = &pGameData->m_aryAccountData[idxEmul][j];
							CString sItem;
							CString strIndex;
							strIndex.Format(_T("%d"), nUniqIdx + 1);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_NO), strIndex);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_COM_NAME), pGameData->wszPCName);
							sItem.Format(_T("%d-%d"), idxEmul + 1, j + 1);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SUB_NO), sItem);

							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CARD), pAccountData->szCard);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_REGION), pAccountData->szRegion);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SERVER), pAccountData->szServer);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CHAR_NAME), pAccountData->arySlotData[nCharIdx].szCharName);
							sItem.Format(_T("%d"), nCharIdx + 1);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CHAR_SLOT_NO), sItem);
							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nLevel);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_LEVEL), sItem);

							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_JOBTYPE), GetJobString(pAccountData->arySlotData[nCharIdx].nJob));
							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nBattlePoint);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_BATTLEPOINT), sItem);
							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nStarForce);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_STAR_POINT), sItem);
							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nAraneForce);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_GREEN_STAR_POINT), sItem);
							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nAdventurePoint);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_ADVENTURE_POINT), sItem);

							sItem = theMainDlg->GetNumberFormatString(pAccountData->arySlotData[nCharIdx].nMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_MONEY), sItem);
							sItem = theMainDlg->GetNumberFormatString(pAccountData->arySlotData[nCharIdx].nRedMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_RED_MONEY), sItem);
							sItem = theMainDlg->GetNumberFormatString(pAccountData->arySlotData[nCharIdx].nStorageGold);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_STOARGE_GOLD), sItem);
							sItem = theMainDlg->GetNumberFormatString(pAccountData->arySlotData[nCharIdx].nStorageBonusGold);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_STOARGE_RED_GOLD), sItem);

							if (pAccountData->arySlotData[nCharIdx].nSaveDate != tmEnd.GetDay())
							{
								pAccountData->arySlotData[nCharIdx].nStartMoney = pAccountData->arySlotData[nCharIdx].nMoney;
								pAccountData->arySlotData[nCharIdx].nStartRedMoney = pAccountData->arySlotData[nCharIdx].nRedMoney;
								pAccountData->arySlotData[nCharIdx].nSaveDate = tmEnd.GetDay();
							}
							__int64 nAccMoney = 0;
							__int64 nAccRedMoney = 0;
							for (int ii = 0; ii < 6; ii++)
							{
								nAccMoney += pAccountData->arySlotData[ii].nMoney;
								nAccRedMoney += pAccountData->arySlotData[ii].nRedMoney;
							}
							nAccMoney += pAccountData->arySlotData[nCharIdx].nStorageGold;
							nAccRedMoney += pAccountData->arySlotData[nCharIdx].nStorageBonusGold;
							sItem = theMainDlg->GetNumberFormatString(nAccMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SUB_MOENY), sItem);
							sItem = theMainDlg->GetNumberFormatString(nAccRedMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_SUB_RED_MOENY), sItem);

							sItem = theMainDlg->GetNumberFormatString(pAccountData->arySlotData[nCharIdx].nMoney - pAccountData->arySlotData[nCharIdx].nStartMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_MONEY), sItem);
							sItem = theMainDlg->GetNumberFormatString(pAccountData->arySlotData[nCharIdx].nMoney + pAccountData->arySlotData[nCharIdx].nRedMoney - pAccountData->arySlotData[nCharIdx].nStartMoney - pAccountData->arySlotData[nCharIdx].nStartRedMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_ALLMONEY), sItem);

							CEmulatorInfo* pEmulInfo = GetEmulatorInfoOnline(pGameData->wszPCName, idxEmul, j, nCharIdx);
							if (pEmulInfo)
								m_lstEmulatorInfo.SetItemData(nListIndex, (DWORD_PTR)pEmulInfo);

							nAccMoney = 0;
							for (int ii = 0; ii < 6; ii++)
							{
								nAccMoney += pAccountData->arySlotData[ii].nMoney - pAccountData->arySlotData[ii].nStartMoney;
							}
							sItem = theMainDlg->GetNumberFormatString(nAccMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_MONEY), sItem);

							nAccMoney = 0;
							for (int ii = 0; ii < MAX_ROTATE_COUNT; ii++)
							{
								if (!pGameData->m_aryAccountData[idxEmul][ii].wszAccountName[0]) continue;
								for (int jj = 0; jj < 6; jj++)
								{
									nAccMoney += pGameData->m_aryAccountData[idxEmul][ii].arySlotData[jj].nMoney - pGameData->m_aryAccountData[idxEmul][ii].arySlotData[jj].nStartMoney;
								}
							}
							sItem = theMainDlg->GetNumberFormatString(nAccMoney);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_REDMONEY), sItem);

							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nInvenEmptySlot);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_INVENTORY), sItem);

							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nParty);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_PARTY), sItem);

							sItem.Format(_T("%d"), pAccountData->arySlotData[nCharIdx].nCurrentChannel);
							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CHANNEL), sItem);

							if (pAccountData->arySlotData[nCharIdx].nWaitTimeToRun > 0)
							{
								sItem.Format(_T("%d:%d"), pAccountData->arySlotData[nCharIdx].nWaitTimeToRun / 60, pAccountData->arySlotData[nCharIdx].nWaitTimeToRun % 60);
								m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_RUN_TIME), sItem);
							}

							m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_CUR_POSITION), pAccountData->arySlotData[nCharIdx].wszCurLocation);

							BlockTime stBlockTime = pAccountData->stBlockedTime;
							if (stBlockTime.dwYear > 0)
							{
								sItem.Format(_T("%d-%02d-%02d %02d:%02d:%02d"), stBlockTime.dwYear, stBlockTime.dwMonth, stBlockTime.dwDay, stBlockTime.dwHour, stBlockTime.dwMinute, stBlockTime.dwSecond);
								m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_BLOCK_TIME), sItem);
								m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("3"));
							}
							else
							{
								CString strState = m_lstEmulatorInfo.GetItemText(nListIndex, 0);
								if (strState.Compare(_T("1")) != 0)
								{
									if (pAccountData->nActiveCharcNo - 1 == nCharIdx)
										m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("2"));
									else
										m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("0"));
								}
							}

							int nRemainTime = pAccountData->arySlotData[nCharIdx].nRemainTime;
							//XMsg(L"RemainTime:%d", nRemainTime);
							if (nRemainTime == -1)
							{
								m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Login Failed"));
							}
							else if (nRemainTime == -2)
							{
								m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Card Error"));
							}
							else if (nRemainTime == -3)
							{
								m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Exceed"));
							}
							else if (nRemainTime == -4)
							{
								m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), _T("Expired"));
							}
							else
							{
								CString strEnd;
								myMap.Lookup(pAccountData->szCard, strEnd);
								//XMsg(L"Card:%s, %s", pAccountData->szCard, strEnd);
								if (strEnd.IsEmpty())
								{
									strEnd.Format(_T("%d-%d-%d"), *((WORD*)&nRemainTime + 1), *((BYTE*)&nRemainTime + 1), *((BYTE*)&nRemainTime));
									myMap.SetAt(pAccountData->szCard, strEnd);
								}

								m_lstEmulatorInfo.SetItemText(nListIndex, GetCorrectColumnNo(EMUL_COL_EXPIRE_DATE), strEnd);
							}
							if (pAccountData->arySlotData[nCharIdx].nCurrentChannel == 0)
								m_lstEmulatorInfo.SetItemText(nListIndex, 0, _T("4"));

							nUniqIdx++;
						}
					}
				}
				nEmulNo++;
			}
		}
	}

	/*int nListCount = m_lstEmulatorInfo.GetItemCount();
	for (int idxList = nListCount - 1; idxList >= 0; idxList--)
	{
		BOOL bExist = FALSE;
		CEmulatorInfo* pListEmulator = (CEmulatorInfo*)m_lstEmulatorInfo.GetItemData(idxList);
		vector<CClientInfo*>* aryClientInfo = theMainDlg->GetClientInfoArray();
		for (vector<CClientInfo*>::iterator itor = aryClientInfo->begin(); itor != aryClientInfo->end(); itor++)
		{
			CClientInfo* pClientInfo = *itor;
			if (pClientInfo != NULL)
			{
				int nEmulCount = pClientInfo->GetEmulatorCount();
				for (int idxEmul = 0; idxEmul < nEmulCount; idxEmul++)
				{
					CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(idxEmul);
					if (pListEmulator == pEmulator)
					{
						bExist = TRUE;
						break;
					}
				}
			}

			if (bExist == TRUE)
				break;
		}

		if (bExist == FALSE)
		{
			m_lstEmulatorInfo.DeleteItem(idxList);
		}
	}*/
	m_lstEmulatorInfo.EnsureVisible(m_lstEmulatorInfo.GetItemCount() - 1, FALSE); // Scroll down to the bottom
	m_lstEmulatorInfo.EnsureVisible(topIndex, FALSE);
}

CEmulatorInfo* CEmulInfoDlg::GetEmulatorInfoOnline(WCHAR* wszPCName, int nGameNo, int nSubNo, int nCharNo)
{
	CEmulatorInfo* pInfo = NULL;
	vector<CClientInfo*>* aryClientInfo = theMainDlg->GetClientInfoArray();
	for (vector<CClientInfo*>::iterator itor = aryClientInfo->begin(); itor != aryClientInfo->end(); itor++)
	{
		CClientInfo* pClientInfo = *itor;
		if (pClientInfo->GetComName().Compare(wszPCName) != 0)
			continue;

		int nEmulCount = pClientInfo->GetEmulatorCount();
		for (int i = 0; i < nEmulCount; i++)
		{
			CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(i);
			if (pEmulator != NULL && 
				(pEmulator->GetEmulNo() - 1) == nGameNo &&
				(pEmulator->GetSubGameNo() == nSubNo || (pEmulator->GetSubGameNo() == -1 && nSubNo == 0)) && 
				pEmulator->GetCharacterSlotNo() == nCharNo)
			{
				return pEmulator;
			}
		}
	}

	return NULL;
}

void CEmulInfoDlg::CheckIdleEmulator(DWORD dwIdleTime)
{
	DWORD dwCurTime = GetTickCount();
	int nListCount = m_lstEmulatorInfo.GetItemCount();
	for (int i = 0; i < nListCount; i++)
	{
		CString strState = m_lstEmulatorInfo.GetItemText(i, 0);
		if(strState.Compare(_T("1")) == 0)
			m_lstEmulatorInfo.SetItemText(i, 0, _T("0"));
	}

	vector<CClientInfo*>* aryClientInfo = theMainDlg->GetClientInfoArray();
	for (vector<CClientInfo*>::iterator itor = aryClientInfo->begin(); itor != aryClientInfo->end(); itor++)
	{
		CClientInfo* pClientInfo = *itor;
		int nEmulCount = pClientInfo->GetEmulatorCount();
		for (int i = 0; i < nEmulCount; i++)
		{
			CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(i);
			if (pEmulator != NULL)
			{
				DWORD dwChangeTime = pEmulator->GetChangeTime();
				if (dwChangeTime != 0 && dwCurTime - dwChangeTime > dwIdleTime)
				{
					OutputAlarm(pEmulator);
				}
			}
		}
	}
}

void CEmulInfoDlg::OutputAlarm(CEmulatorInfo* pEmulator)
{
	int nListCount = m_lstEmulatorInfo.GetItemCount();
	for (int i = 0; i < nListCount; i++)
	{
		CEmulatorInfo* pListEmulator = (CEmulatorInfo*)m_lstEmulatorInfo.GetItemData(i);
		if (pListEmulator == pEmulator)
		{
			m_lstEmulatorInfo.SetItemText(i, 0, _T("1"));
			break;
		}
	}
	if (m_chkAlarm.GetCheck() == BST_CHECKED)
	{
		m_AlarmSound.Stop();
		m_AlarmSound.Play();
	}
}

void CEmulInfoDlg::StartMonitor()
{
	SetTimer(LD_CHECK_HUNTTING_TIMER_ID, LD_CHECK_HUNTTING_TIMER_INTERVAL, NULL);
	SetTimer(LD_CHECK_REFRESH_TIMER_ID, LD_CHECK_REFRESH_TIMER_INTERVAL, NULL);
}

void CEmulInfoDlg::StopMonitor()
{
	KillTimer(LD_CHECK_HUNTTING_TIMER_ID);
	KillTimer(LD_CHECK_REFRESH_TIMER_ID);
	m_lstEmulatorInfo.DeleteAllItems();
}

void CEmulInfoDlg::Setting2UI()
{
	SetDlgItemInt(IDC_EDT_IDLE_TIME, theMainDlg->GetSetting()->nIdleTime);
	m_chkAlarm.SetCheck(theMainDlg->GetSetting()->bAlarm);
}

void CEmulInfoDlg::UI2Setting()
{
	theMainDlg->GetSetting()->nIdleTime = GetDlgItemInt(IDC_EDT_IDLE_TIME);
	theMainDlg->GetSetting()->bAlarm = m_chkAlarm.GetCheck();
}

void CEmulInfoDlg::UpdateAccountInfo()
{
	vector<CClientInfo*>* aryClientInfo = theMainDlg->GetClientInfoArray();
	for (vector<CClientInfo*>::iterator itor = aryClientInfo->begin(); itor != aryClientInfo->end(); itor++)
	{
		CClientInfo* pClientInfo = *itor;
		int nEmulCount = pClientInfo->GetEmulatorCount();
		for (int i = 0; i < nEmulCount; i++)
		{
			CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(i);
			if (pEmulator != NULL)
			{
			}
		}
	}
}

void CEmulInfoDlg::UpdateClientInfo(CClientInfo* pClientInfo)
{
	if (pClientInfo != NULL)
	{
		CString sItem;
		int nEmulCount = pClientInfo->GetEmulatorCount();
		
		for (int idxEmul = 0; idxEmul < nEmulCount; idxEmul++)
		{
			CEmulatorInfo* pEmulator = pClientInfo->GetEmulatorByIndex(idxEmul);
			if (pEmulator != NULL)
			{
				BOOL bExist = FALSE;
				int nListCount = m_lstEmulatorInfo.GetItemCount();

				for (int idxList = 0; idxList < nListCount; idxList++)
				{
					CEmulatorInfo* pListEmulator = (CEmulatorInfo*)m_lstEmulatorInfo.GetItemData(idxList);
					if (pEmulator == pListEmulator)
					{
						SetListItemInfo(idxList, pEmulator);
						bExist = TRUE;
						break;
					}
				}

				if (bExist == FALSE)
				{
					m_lstEmulatorInfo.InsertItem(nListCount, _T(""));
					m_lstEmulatorInfo.SetItemData(nListCount, (DWORD_PTR)pEmulator);
					SetListItemInfo(nListCount, pEmulator);
				}
			}
		}
	}
}

void CEmulInfoDlg::DeleteListItemInfo(CEmulatorInfo* pEmulator)
{
	if (pEmulator != NULL)
	{
		int nCount = m_lstEmulatorInfo.GetItemCount();
		for (int i = 0; i < nCount; i++)
		{
			CEmulatorInfo* pListEmulator = (CEmulatorInfo*)m_lstEmulatorInfo.GetItemData(i);
			if (pEmulator == pListEmulator)
			{
				m_lstEmulatorInfo.DeleteItem(i);
				break;
			}
		}
	}
}

void CEmulInfoDlg::UpdateNumber()
{
	CString sItem = _T("");
	int nListCount = m_lstEmulatorInfo.GetItemCount();
	for (int i = 0; i < nListCount; i++)
	{
		CEmulatorInfo* pEmulator = (CEmulatorInfo*)m_lstEmulatorInfo.GetItemData(i);
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_MONEY));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_MONEY), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_RED_MONEY));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_RED_MONEY), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_STOARGE_GOLD));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_STOARGE_GOLD), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_STOARGE_RED_GOLD));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_STOARGE_RED_GOLD), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_SUB_MOENY));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_SUB_MOENY), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_MONEY));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_MONEY), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_ALLMONEY));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_ALLMONEY), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_MONEY));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_MONEY), theMainDlg->GetNumberFormatString(sItem));
		sItem = m_lstEmulatorInfo.GetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_REDMONEY));
		m_lstEmulatorInfo.SetItemText(i, GetCorrectColumnNo(EMUL_COL_EARN_TOTAL_REDMONEY), theMainDlg->GetNumberFormatString(sItem));
	}
}

void CEmulInfoDlg::OnBnClickedBtnRecoverPet()
{
	POSITION pos = m_lstEmulatorInfo.GetFirstSelectedItemPosition();
	while (pos)
	{
		int index = m_lstEmulatorInfo.GetNextSelectedItem(pos);
		CEmulatorInfo* pEmulator = (CEmulatorInfo*)m_lstEmulatorInfo.GetItemData(index);
		m_lstEmulatorInfo.SetItemText(index, GetCorrectColumnNo(EMUL_COL_STOARGE_GOLD), L"正常");
		pEmulator->SetPetExpireSoon(FALSE);
		SetListItemInfo(index, pEmulator);
	}
}

void CEmulInfoDlg::OpenPopupDlg(int nGameNo)
{
	RECT rcPopup;
	::GetWindowRect(m_pPopupDlg->GetSafeHwnd(), &rcPopup);
	RECT rcMain;
	::GetWindowRect(GetSafeHwnd(), &rcMain);

	int x = rcMain.left + (rcMain.right - rcMain.left) / 2 - (rcPopup.right - rcPopup.left) / 2;

	XMsg(L"Selected Game No:%d", nGameNo);
	if (nGameNo > 0)
	{
		m_pPopupDlg->SetCurGameNo(nGameNo);
		m_pPopupDlg->RefreshData(nGameNo);
	}

	POINT p;
	GetCursorPos(&p);
	m_pPopupDlg->MoveWindow(x, p.y, rcPopup.right - rcPopup.left, rcPopup.bottom - rcPopup.top);
	m_pPopupDlg->ShowWindow(SW_SHOW);
	return;
}

void CEmulInfoDlg::OnBnClickedBtnResort()
{
	CHeaderCtrl* pHeaderCtrl = m_lstEmulatorInfo.GetHeaderCtrl();
	if (pHeaderCtrl != nullptr)
	{
		HDITEM hdItem = { 0 };
		hdItem.mask = HDI_FORMAT;

		// Fix the width of the first column (index 0)
		for (int i = 0; i < pHeaderCtrl->GetItemCount(); i++)
		{
			pHeaderCtrl->GetItem(i, &hdItem);
			hdItem.fmt &= ~HDF_FIXEDWIDTH; // Add the fixed width flag
			pHeaderCtrl->SetItem(i, &hdItem);
		}


		int nColCount = pHeaderCtrl->GetItemCount();

		for (int i = 0; i < nColCount; i++)
		{
			// Calculate width for content
			m_lstEmulatorInfo.SetColumnWidth(i, LVSCW_AUTOSIZE);
			int wcContent = m_lstEmulatorInfo.GetColumnWidth(i);

			// Calculate width for header
			m_lstEmulatorInfo.SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
			int wcHeader = m_lstEmulatorInfo.GetColumnWidth(i);

			// Use the greater of the two widths, or a custom value
			int wc = max(wcContent, wcHeader);
			// You can set 'wc' to be even larger here, e.g., wc + 50 pixels
			//wc += 20;

			m_lstEmulatorInfo.SetColumnWidth(i, wc);
			pHeaderCtrl->GetItem(i, &hdItem);
			hdItem.fmt |= HDF_FIXEDWIDTH; // Add the fixed width flag
			pHeaderCtrl->SetItem(i, &hdItem);
		}
		// The user will no longer be able to resize this specific column via dragging.
	}
	//m_lstEmulatorInfo.SetColumnWidthAuto(-1);



	//AdjustControls();
}
//void CEmulInfoDlg::OnHdnItemdblclickLstEmulatorInfo(NMHDR* pNMHDR, LRESULT* pResult)
//{
//	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	// TODO: Add your control notification handler code here

//	*pResult = 0;
//}

void CEmulInfoDlg::OnNMDblclkLstEmulatorInfo(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here

	int nSelIndex = m_lstEmulatorInfo.GetSelectionMark();

	if (nSelIndex >= 0 && nSelIndex < m_lstEmulatorInfo.GetItemCount())
	{
		OpenPopupDlg(nSelIndex + 1);
	}

	*pResult = 0;
}

void CEmulInfoDlg::OnNMClickLstEmulatorInfo(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	m_pPopupDlg->ShowWindow(SW_HIDE);
}

void CEmulInfoDlg::OnBnClickedBtnToggleAutoTradeOff()
{
	SetFoldOnOff(TRUE);
}

void CEmulInfoDlg::OnBnClickedBtnToggleAutoTradeOn()
{
	SetFoldOnOff(FALSE);
}

void CEmulInfoDlg::SetFoldOnOff(BOOL bUse)
{
	SHOW_WND(IDC_BTN_TOGGLE_AUTO_TRADE_ON, bUse);
	SHOW_WND(IDC_BTN_TOGGLE_AUTO_TRADE_OFF, !bUse);
	m_bUseFoldOnOff = bUse;
	//ResortDataColumn(TRUE);
	RefreshListItemInfo();
}

void CEmulInfoDlg::OnBnClickedBtnColumnSetting()
{
	// TODO: Add your control notification handler code here
	CPoint ptCurPos;
	::GetCursorPos(&ptCurPos);
	/*CMenu mnFunc;
	mnFunc.LoadMenu(IDR_COLUMN_SETTING_MENU);
	CMenu* pEmulMenu = mnFunc.GetSubMenu(0);
	pEmulMenu->TrackPopupMenu(TPM_LEFTALIGN, ptCurPos.x, ptCurPos.y, ::AfxGetMainWnd());*/

	CMenu mnFunc;
	mnFunc.CreatePopupMenu();
	UINT uFlags = MF_STRING;
	// Put check-box on context-menu
	for (int i = 0; i < EMUL_COL_BLOCK_TIME; i++)
	{
		uFlags = MF_STRING;
		if (theMainDlg->GetSetting()->aryIsColumnHidden[i])
			uFlags |= MF_UNCHECKED;
		else
			uFlags |= MF_CHECKED;

		mnFunc.AppendMenu(uFlags, GD_COLUMN_ID_BASE + i + 1, g_aryColumnString[i]);
		mnFunc.AppendMenu(MF_SEPARATOR);
	}

	mnFunc.TrackPopupMenu(TPM_LEFTALIGN, ptCurPos.x, ptCurPos.y, ::AfxGetMainWnd());
}

void CEmulInfoDlg::OnColumnMenuChanged(UINT uMenuID)
{
	if (theMainDlg->GetSetting()->aryIsColumnHidden[uMenuID - GD_COLUMN_ID_BASE - 1])
		theMainDlg->GetSetting()->aryIsColumnHidden[uMenuID - GD_COLUMN_ID_BASE - 1] = 0;
	else
		theMainDlg->GetSetting()->aryIsColumnHidden[uMenuID - GD_COLUMN_ID_BASE - 1] = 1;
	ResortDataColumn(TRUE);
	RefreshListItemInfo();
}

void CEmulInfoDlg::OnBnClickedChkPauseUpdate()
{
	// TODO: Add your control notification handler code here
}

void CEmulInfoDlg::OnBnClickedDeleteBlocked()
{
	theMainDlg->DeleteBlockedData();
}

void CEmulInfoDlg::OnBnClickedBtnResetAll()
{
	CString strAppPath = GetAppPath();
	strAppPath.Append(_T("\\Saved"));
	strAppPath += _T('\0');
	if (_taccess(strAppPath, 6) != -1)
	{
		DeleteDirectory(strAppPath.GetBuffer());
	}
	vector<PCGameData*>* pPcArray = theMainDlg->GetPCGameInfoArray();
	if (pPcArray)
		pPcArray->clear();
	RefreshListItemInfo();
}
