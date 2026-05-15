// ChildPageDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ChildPageDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CChildPageDlg dialog

IMPLEMENT_DYNAMIC(CChildPageDlg, CDialogEx)

CChildPageDlg::CChildPageDlg(UINT nIDTemplate, CWnd* pParentWnd)
	: CDialogEx(nIDTemplate, pParentWnd)
{
	m_nGameNo = -1;
}

CChildPageDlg::~CChildPageDlg()
{
}

int CChildPageDlg::GetGameNo()
{
	return m_nGameNo;
}

void CChildPageDlg::SetGameNo(int nGameNo)
{
	m_nGameNo = nGameNo;
}

void CChildPageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BOOL CChildPageDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CChildPageDlg, CDialogEx)
END_MESSAGE_MAP()


// CChildPageDlg message handlers
void CChildPageDlg::OnOK()
{
	return;
}

void CChildPageDlg::OnCancel()
{
	return;
}