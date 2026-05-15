
#include "stdafx.h"
#include "ColorEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CColorEdit

IMPLEMENT_DYNAMIC(CColorEdit, CEdit)

CColorEdit::CColorEdit()
{
	m_hBrush = NULL;
}

CColorEdit::~CColorEdit()
{
}


BEGIN_MESSAGE_MAP(CColorEdit, CButton)
	//	ON_WM_CTLCOLOR_REFLECT()
	//ON_WM_PAINT()
	//ON_MESSAGE(WM_SETTEXT,OnSetText)
	ON_WM_CTLCOLOR_REFLECT()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()



// CColorEdit 메시지 처리기입니다.

void CColorEdit::SetBackColor(COLORREF p_col)
{
	DWORD style = ((DWORD)GetWindowLong(m_hWnd, GWL_EXSTYLE));
	m_colBack = p_col;
}

HBRUSH CColorEdit::CtlColor(CDC* pDC, UINT /*nCtlColor*/)
{
	HBRUSH b;
	b = ::CreateSolidBrush(m_colBack);

	pDC->SetBkMode(TRANSPARENT);

	return b;
}

// LRESULT CColorEdit::OnSetText(WPARAM wParam,LPARAM lParam)
// {
// 	LRESULT Result = Default();
// 	CRect Rect;
// 	GetWindowRect(&Rect);
// 	GetParent()->ScreenToClient(&Rect);
// 	GetParent()->InvalidateRect(&Rect);
// 	GetParent()->UpdateWindow();
// 	return Result;
// }
// 
// 
// HBRUSH CColorEdit::CtlColor(CDC* pDC, UINT /*nCtlColor*/)
// {
// 	pDC->SetBkMode(TRANSPARENT);
// 	return (HBRUSH)GetStockObject(NULL_BRUSH);
// }
// 

void CColorEdit::OnLButtonDown(UINT nFlags, CPoint point)
{
	GetParent()->PostMessage(WM_LBUTTONDOWN);
	
	CEdit::OnLButtonDown(nFlags, point);
}
