#include "stdafx.h"
#include "CustomHeader.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CCustomHeader::CCustomHeader()
{
	m_clrBk = RGB(255, 255, 204);
	m_clrBorder = RGB(204,204,204);
	m_clrText = RGB(0,0,0);
}

CCustomHeader::~CCustomHeader()
{
}

BEGIN_MESSAGE_MAP(CCustomHeader, CHeaderCtrl)
	//{{AFX_MSG_MAP(CColorHeader)
	//ON_WM_ERASEBKGND()
	//ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, OnCustomDraw)
	ON_MESSAGE(HDM_LAYOUT, OnLayout)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

LRESULT CCustomHeader::OnLayout( WPARAM wParam, LPARAM lParam ) {

	LRESULT lResult = CHeaderCtrl::DefWindowProc(HDM_LAYOUT, 0, lParam);

	HD_LAYOUT &hdl = *( HD_LAYOUT * ) lParam;
	RECT *prc = hdl.prc;
	WINDOWPOS *pwpos = hdl.pwpos;

	int nHeight = (int)(pwpos->cy * 2.30);

	pwpos->cy = nHeight;
	prc->top = nHeight;

	return lResult;
}

void CCustomHeader::PreSubclassWindow()
{
	CHeaderCtrl::PreSubclassWindow();

	//m_pFont = GetFont();
	//CFont NewFont;
	//NewFont.CreatePointFont(120,"±¼¸²");
	//SetFont(&NewFont);
}

void CCustomHeader::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// This code only works with header controls.
	ASSERT(lpDrawItemStruct->CtlType == ODT_HEADER);

	HDITEM hdi;
	const int c_cchBuffer = 256;
	TCHAR  lpBuffer[c_cchBuffer] = L"sfadd";

	hdi.mask = HDI_TEXT;
	hdi.pszText = lpBuffer;
	hdi.cchTextMax = c_cchBuffer;

	GetItem(lpDrawItemStruct->itemID, &hdi);

	// Draw the button frame.
	::DrawFrameControl(lpDrawItemStruct->hDC, 
		&lpDrawItemStruct->rcItem, DFC_BUTTON, DFCS_BUTTONPUSH);

	// Draw the items text using the text color red.
	COLORREF crOldColor = ::SetTextColor(lpDrawItemStruct->hDC, 
		RGB(255,0,0));
	::DrawText(lpDrawItemStruct->hDC, lpBuffer, 
		(int)_tcsnlen(lpBuffer, c_cchBuffer), 
		&lpDrawItemStruct->rcItem, DT_SINGLELINE|DT_VCENTER|DT_CENTER);
	::SetTextColor(lpDrawItemStruct->hDC, crOldColor);
}
