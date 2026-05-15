#include "stdafx.h"
#include "ListCtrlEx.h"
#include "ListCtrlExEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

///////////////////////////////////////////////////////////////////////////////////////
// CComboBoxExt
#define IDC_EDITCELL_EX 1002

CComboBoxExt::CComboBoxExt()
{
}

CComboBoxExt::~CComboBoxExt()
{
}


BEGIN_MESSAGE_MAP(CComboBoxExt, CComboBox)
    //{{AFX_MSG_MAP(CComboBoxExt)
    ON_CONTROL_REFLECT( CBN_KILLFOCUS, OnKillFocusCombo )
    ON_CONTROL_REFLECT( CBN_SELCHANGE, OnSelChangeCombo )
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CComboBoxExt::OnKillFocusCombo()
{
    CString csText = _T("");
    GetWindowText(csText);
    CListCtrlEx* pList = static_cast<CListCtrlEx*>(GetParent());
    int nRow = -1;
    int nCol = -1;
    pList->GetCellInfo(nRow, nCol);
    //pList->SetItemText(nRow, nCol, csText);
	pList->SetText(nRow, nCol, csText);
    ShowWindow(SW_HIDE);
	UpdateWindow();
	RedrawWindow();
    PostMessage(WM_DESTROY);

    return;
}


void CComboBoxExt::OnSelChangeCombo()
{
    CString csText = _T("");
    GetWindowText(csText);
    CListCtrlEx* pList = static_cast<CListCtrlEx*>(GetParent());
    int nRow = -1;
    int nCol = -1;
    pList->GetCellInfo(nRow, nCol);
    //pList->SetItemText(nRow, nCol, csText);
	pList->SetText2(nRow, nCol, csText);
	//ShowWindow(SW_HIDE);
	//UpdateWindow();
	//RedrawWindow();
    PostMessage(WM_DESTROY);

    return;
}


///////////////////////////////////////////////////////////////////////////////////////
// CCheckBoxExt

CCheckBoxExt::CCheckBoxExt()
{
}

CCheckBoxExt::~CCheckBoxExt()
{
}


BEGIN_MESSAGE_MAP(CCheckBoxExt, CButton)
	//{{AFX_MSG_MAP(CComboBoxExt)
	//}}AFX_MSG_MAP
	ON_CONTROL_REFLECT(BN_CLICKED, OnBnClicked)
END_MESSAGE_MAP()

void CCheckBoxExt::OnBnClicked()
{
	// TODO: Add your control notification handler code here
	GetParent()->SendNotifyMessage(BM_NOTIFY_CHECKBOX, NULL, NULL);
}


///////////////////////////////////////////////////////////////////////////////////////
// CListCtrlEx

BEGIN_MESSAGE_MAP(CListCtrlEx, CListCtrl)
    ON_WM_LBUTTONDOWN()
    ON_WM_HSCROLL()
    ON_WM_VSCROLL()
	ON_MESSAGE(WM_SETCOMBOTEXT,		OnNotifyRefreshSetText)
	ON_MESSAGE(BM_NOTIFY_CHECKBOX,	OnNotifySubItemCheckBox)
	ON_WM_LBUTTONUP()
	ON_NOTIFY_REFLECT(LVN_BEGINDRAG, OnLvnBegindrag)
	ON_NOTIFY_REFLECT(LVN_BEGINRDRAG, OnLvnBeginrdrag)
	ON_NOTIFY_REFLECT(LVN_ENDLABELEDIT, OnEndLabelEdit)
	ON_NOTIFY(HDN_BEGINDRAG, 0, OnHdnBegindrag)
	ON_NOTIFY(HDN_BEGINTRACKA, 0, OnHdnBegintrack)
	ON_NOTIFY(HDN_BEGINTRACKW, 0, OnHdnBegintrack)
	ON_NOTIFY(HDN_DIVIDERDBLCLICKA, 0, OnHdnDividerdblclick)
	ON_NOTIFY(HDN_DIVIDERDBLCLICKW, 0, OnHdnDividerdblclick)
	ON_NOTIFY(HDN_ENDDRAG, 0, OnHdnEnddrag)
	ON_NOTIFY(HDN_ENDTRACKA, 0, OnHdnEndtrack)
	ON_NOTIFY(HDN_ENDTRACKW, 0, OnHdnEndtrack)
	ON_NOTIFY(HDN_TRACKA, 0, OnHdnTrack)
	ON_NOTIFY(HDN_TRACKW, 0, OnHdnTrack)
	ON_NOTIFY_REFLECT(NM_HOVER, OnNMHover)
END_MESSAGE_MAP()

CListCtrlEx::CListCtrlEx()
{
    // Initialize members
    mnCurrentRowNo     = 0;
    mnCurrentColumnNo  = 0;
    mpcomboListCombo   = NULL;
	m_nListCtrlIndex   = 0;
	m_nCreateCtrlStyle = CREATECOMBOBOX;
	m_bTrackDisable	   = FALSE;
	m_bListEdit		   = FALSE;

	for ( int i = 0; i < CHECKBOXROWCOUNT; i ++ )
	{
		for ( int j = 0; j < CHECKBOXCOLUMNCOUNT; j ++)
		{
			mpCheckBox[i][j] = NULL;
		}
	}	
}

CListCtrlEx::~CListCtrlEx()
{
	if ( mpcomboListCombo )
	{
		// Delete combo box
		delete mpcomboListCombo;
		mpcomboListCombo = NULL;
	}

	for ( int i = 0; i < CHECKBOXROWCOUNT; i ++ )
	{
		for ( int j = 0; j < CHECKBOXCOLUMNCOUNT; j ++)
		{
			if ( mpCheckBox[i][j] )
			{
				delete mpCheckBox[i][j];
				mpCheckBox[i][j] = NULL;
			}
		}
	}	
}

void CListCtrlEx::SetComboBox(int nRow_i,
                              int nCol_i,
                              CStringArray& csarValues_i,
							  BOOL bReset)
{
	CString csComboValues;
	AddComboStrings(csComboValues, csarValues_i);
    SComboCell stCombo;
    stCombo.nRow = nRow_i;
    stCombo.nCol = nCol_i;
    stCombo.csItem = csComboValues;

	// Taking each columns from the array
	if ( bReset )
	{
		for( int nIndex = 0; nIndex < mastComboItems.GetSize(); nIndex++ )
		{
			SComboCell stComboTemp = mastComboItems.GetAt( nIndex );      
			// Check whether editable
			if ( stCombo.nCol == stComboTemp.nCol &&
				stCombo.nRow == stComboTemp.nRow )
			{
				mastComboItems.RemoveAt(nIndex);
				break;
			}
		}
	}

    mastComboItems.Add(stCombo);
    return;
}

void CListCtrlEx::Clear(int nCoulmn_i)
{
    for ( int nIndex = 0; nIndex < GetItemCount(); ++nIndex)
    {
        CString csText = _T("");
        SetItemText(nIndex, nCoulmn_i, csText);
    }
    return;
}

void CListCtrlEx::OnVScroll(UINT nSBCode_i,
                            UINT nPos_i,
                            CScrollBar* pScrollBar_i)
{
    if (GetFocus() != this)
    {
        // Set the focus to the list
        SetFocus();
    }
    CListCtrl::OnVScroll(nSBCode_i, nPos_i, pScrollBar_i);
    return;
}

void CListCtrlEx::OnHScroll(UINT nSBCode_i,
                            UINT nPos_i,
                            CScrollBar* pScrollBar_i )
{
    if (GetFocus() != this)
    {
        // Set the focus to the list
        SetFocus();
    }
    CListCtrl::OnHScroll(nSBCode_i, nPos_i, pScrollBar_i);
    return;
}

void CListCtrlEx::OnLButtonDown(UINT nFlags_i, CPoint Point_i )
{
	int Index;
	int ColNum;
	if ( (Index = HitTestEx(Point_i, &ColNum)) != -1 )
	{
		if ( m_bListEdit && m_bFixedColumn )
		{
			//if ( ColNum == m_nFixedCol )
			if ( ColNum >= m_nFixedCol && ColNum <= m_nEndCol )
			{
				EditSubItem (Index, ColNum);
				return;
			}
		}
	}

	if ( m_nCreateCtrlStyle == CREATECHECKBOX )
	{
		CListCtrl::OnLButtonDblClk(nFlags_i, Point_i);
		return;
	}

	Invalidate();

    CListCtrl::OnLButtonDblClk(nFlags_i, Point_i);

    LVHITTESTINFO lvHitTestInfo;
    lvHitTestInfo.pt = Point_i;
    // Get the information about the selected sub item
    int nError = SubItemHitTest(&lvHitTestInfo);
    if (-1 != nError)
    {
        CRect cRect;
        // Get the boundary of the selected cell
        GetSubItemRect(lvHitTestInfo.iItem,
                       lvHitTestInfo.iSubItem,
                       LVIR_LABEL,
                       cRect);
        mnCurrentRowNo = lvHitTestInfo.iItem;
        mnCurrentColumnNo = lvHitTestInfo.iSubItem;
        // Modify the rectangle to adjust the size
        if ( 0 == lvHitTestInfo.iSubItem)
        {
            cRect.right = cRect.left + GetColumnWidth(0);
        }

		//if ( m_nCreateCtrlStyle == CREATECHECKBOX )
		//{
		//	DisplayCheckBox(lvHitTestInfo.iItem, lvHitTestInfo.iSubItem, cRect);
		//}

		if ( m_nCreateCtrlStyle != CREATECHECKBOX )
		{
			// Get the current font
			// Is the Selected column is editable?
			CString csComboStrings = _T("");
			if (IsComboSet(mnCurrentRowNo, mnCurrentColumnNo, csComboStrings)) 
			{
				DisplayComboBox(cRect, csComboStrings);
				m_rtCombo = cRect;
				m_rtCombo.bottom += 100;
			}
		}
    }

	GetParent()->SendNotifyMessage(WM_NOTIFY_HWND, (WPARAM)m_hWnd, 0);
    return;
}

void CListCtrlEx::DisplayComboBox( CRect& crRect_i, CString csValues_i )
{
    // Is already combo box is there?
    if ( mpcomboListCombo )
    {
        // Kill the focus of combo box
        SetFocus();
        // Delete combo box
        delete mpcomboListCombo;
        mpcomboListCombo = NULL;
    }
    // Get the current font
    CFont* pFont = GetFont();
    // Create combo box
    mpcomboListCombo = new CComboBoxExt;
    crRect_i.bottom += COMBO_HEIGHT;
    mpcomboListCombo->Create(WS_CHILD |
                             WS_VISIBLE |
                             WS_TABSTOP |
                             CBS_DROPDOWNLIST |
                             WS_VSCROLL |
                             WS_HSCROLL,
                             crRect_i,
                             this,
                             ID_COMBO);

    // Get the Values needed to display in the combo box and add into the combo
    // box
    CStringArray csarValues;
    Tokenize(csValues_i,SEPERATOR_STRING,csarValues );
    for( int nIndex = 0 ;nIndex < csarValues.GetSize(); nIndex++ )
    {
		CString s = csarValues.GetAt( nIndex );
		if ( s.IsEmpty() )
			continue;
		
        mpcomboListCombo->AddString(s);
    }
    // Show the combo box Set font and Set focus
    mpcomboListCombo->SetFont( pFont );
    //mpcomboListCombo->ShowDropDown( SW_SHOW );
    mpcomboListCombo->SetFocus();
    CString csCurrentItem = GetItemText( mnCurrentRowNo, mnCurrentColumnNo );

    // Select the current string in the combo box
    if ( CB_ERR == mpcomboListCombo->SelectString( -1, csCurrentItem ))
    {
        mpcomboListCombo->SetCurSel ( mpcomboListCombo->AddString( csCurrentItem ));
    }

    return;
}

void CListCtrlEx::DisplayCheckBox(int nRow, int nCol, CRect& crRect_i)
{
	BOOL bCheck = FALSE;

	if ( mpCheckBox[nRow][nCol] == NULL )
	{
		return;
		//// Get the current font
		//CFont* pFont = GetFont();
		//
		//CRect rt;

		//int checkWidth = crRect_i.Height();

		//rt.left = crRect_i.CenterPoint().x - (checkWidth)/2;
		//rt.right = crRect_i.CenterPoint().x + (checkWidth+1)/2;
	
		//// Create CheckBox
		//mpCheckBox[nRow][nCol] = new CCheckBoxExt;

		//mpCheckBox[nRow][nCol]->Create(_T(""), BS_AUTOCHECKBOX | WS_CHILD | WS_VISIBLE | WS_TABSTOP, rt, this, ID_CHECKBOX);

		//mpCheckBox[nRow][nCol]->SetFont( pFont );
	}
	else
	{
		if ( mpCheckBox[nRow][nCol] )
			bCheck = mpCheckBox[nRow][nCol]->GetCheck();
	}

	if ( mpCheckBox[nRow][nCol] )
		mpCheckBox[nRow][nCol]->SetCheck(!bCheck);

	return;
}

bool CListCtrlEx::IsComboSet(int nRow_i, int nCol_i, CString& csValue_o)
{
    bool bReturn =  false;
    SComboCell stCombo;
    stCombo.nRow = nRow_i;
    stCombo.nCol = nCol_i;
    // Taking each columns from the array
    for( int nIndex = 0; nIndex < mastComboItems.GetSize(); nIndex++ )
    {
        SComboCell stComboTemp = mastComboItems.GetAt( nIndex );      
        // Check whether editable
        if ( stCombo == stComboTemp)
        {
            csValue_o = stComboTemp.csItem;
            bReturn = true;
            break;
        }
    }
    return bReturn;
}

// SortTextItems	- Sort the list based on column text
// Returns		- Returns true for success
// nCol			- column that contains the text to be sorted
// bAscending		- indicate sort order
// low			- row to start scanning from - default row is 0
// high			- row to end scan. -1 indicates last row
BOOL CListCtrlEx::SortTextItems( int nCol, BOOL bAscending, 
								int low /*= 0*/, int high /*= -1*/)
{
	if ( nCol >= ((CHeaderCtrl*)GetDlgItem(0))->GetItemCount() )
	return FALSE;

	if ( high == -1 ) high = GetItemCount() - 1;

	int lo = low;
	int hi = high;
	CString midItem;

	if ( hi <= lo ) return FALSE;

	midItem = GetItemText( (lo+hi)/2, nCol );

	// loop through the list until indices cross
	while( lo <= hi )
	{
	// rowText will hold all column text for one row
	CStringArray rowText;

	// find the first element that is greater than or equal to 
	// the partition element starting from the left Index.
	if ( bAscending )
	while( ( lo < high ) && ( GetItemText(lo, nCol) < midItem ) )
	++lo;
	else
	while( ( lo < high ) && ( GetItemText(lo, nCol) > midItem ) )
	++lo;

	// find an element that is smaller than or equal to 
	// the partition element starting from the right Index.
	if ( bAscending )
	while( ( hi > low ) && ( GetItemText(hi, nCol) > midItem ) )
	--hi;
	else
	while( ( hi > low ) && ( GetItemText(hi, nCol) < midItem ) )
	--hi;

	// if the indexes have not crossed, swap
	// and if the items are not equal
	if ( lo <= hi )
	{
		// swap only if the items are not equal
		if ( GetItemText(lo, nCol) != GetItemText(hi, nCol))
		{
		// swap the rows
		LV_ITEM lvitemlo, lvitemhi;
		int nColCount = 
		((CHeaderCtrl*)GetDlgItem(0))->GetItemCount();
		rowText.SetSize( nColCount );
		int i;
		for( i=0; i<nColCount; i++)
		rowText[i] = GetItemText(lo, i);
		lvitemlo.mask = LVIF_IMAGE | LVIF_PARAM | LVIF_STATE;
		lvitemlo.iItem = lo;
		lvitemlo.iSubItem = 0;
		lvitemlo.stateMask = LVIS_CUT | LVIS_DROPHILITED | 
		LVIS_FOCUSED |  LVIS_SELECTED | 
		LVIS_OVERLAYMASK | LVIS_STATEIMAGEMASK;

		lvitemhi = lvitemlo;
		lvitemhi.iItem = hi;

		GetItem( &lvitemlo );
		GetItem( &lvitemhi );

		for( i=0; i<nColCount; i++)
		SetItemText(lo, i, GetItemText(hi, i));

		lvitemhi.iItem = lo;
		SetItem( &lvitemhi );

		for( i=0; i<nColCount; i++)
		SetItemText(hi, i, rowText[i]);

		lvitemlo.iItem = hi;
		SetItem( &lvitemlo );
		}

		++lo;
		--hi;
		}
	}

	// If the right index has not reached the left side of array
	// must now sort the left partition.
	if ( low < hi )
	SortTextItems( nCol, bAscending , low, hi);

	// If the left index has not reached the right side of array
	// must now sort the right partition.
	if ( lo < high )
	SortTextItems( nCol, bAscending , lo, high );

	return TRUE;
}

void CListCtrlEx::GetCellInfo(int& nRow_o, int& nCol_o)
{
    nRow_o = mnCurrentRowNo;
    nCol_o = mnCurrentColumnNo;
    return;
}

void CListCtrlEx::AddComboStrings(CString& csValues_o, CStringArray& csarValues_i)
{
	int nIndex;
    csValues_o = _T("");
	for (nIndex = 0; nIndex < csarValues_i.GetSize()-1; ++nIndex)
	{
		csValues_o += csarValues_i[nIndex];
		csValues_o += SEPERATOR_STRING;
	}
	csValues_o += csarValues_i[nIndex];
	return;
}

void CListCtrlEx::Tokenize(const CString& csToken_i,
                           TCHAR* pwcDelimit_i,
                           CStringArray& csarData_o)
{
	TCHAR* next_token = NULL;
    csarData_o.RemoveAll();
    int nSize = csToken_i.GetLength() + 1;
    LPTSTR pwcToken = new TCHAR[nSize];
	_tcscpy_s(pwcToken, nSize, (LPTSTR)(LPCTSTR)csToken_i);
	CString csData = _tcstok_s(pwcToken, pwcDelimit_i, &next_token);
    while (false == csData.IsEmpty())
    {
        csarData_o.Add(csData);
		csData = _tcstok_s(NULL, pwcDelimit_i, &next_token);
    }
    delete []pwcToken;
    return;
}

LRESULT CListCtrlEx::OnNotifyRefreshSetText(WPARAM wParam, LPARAM lParam)
{
	WORD wRow = (WORD)wParam;
	WORD wCol = (WORD)lParam;

	LPARAM lValue = MAKELPARAM(wRow, wCol);
	WPARAM wValue = (WPARAM)m_nListCtrlIndex;

	//GetParent()->SendNotifyMessage(WM_SETNOTIFYTEXT, wValue, lValue);

	return 0L;
}

LRESULT CListCtrlEx::OnNotifySubItemCheckBox(WPARAM wParam, LPARAM lParam)
{
	//int nRow = (int)wParam;
	//int nCol = (int)lParam;

	LVHITTESTINFO lvHitTestInfo;

	POINT Point_i;
	GetCursorPos(&Point_i);
	ScreenToClient(&Point_i);

	lvHitTestInfo.pt = Point_i;

	// Get the information about the selected sub item
	int nError = SubItemHitTest(&lvHitTestInfo);
	if (  nError != -1 )
	{
		CRect cRect;
		GetSubItemRect(lvHitTestInfo.iItem,	lvHitTestInfo.iSubItem,	LVIR_LABEL,	cRect);

		// Modify the rectangle to adjust the size
		if ( lvHitTestInfo.iSubItem > 0 )
		{
			DisplayCheckBox(lvHitTestInfo.iItem, lvHitTestInfo.iSubItem - 3, cRect);
		}
	}

	return 0L;
}

void CListCtrlEx::SetText(int nRow, int nCol, CString sr)
{
	SetItemText(nRow, nCol, sr);

	WORD wRow = (WORD)nRow;
	WORD wCol = (WORD)nCol;

	LPARAM lValue = MAKELPARAM(wRow, wCol);
	WPARAM wValue = (WPARAM)m_nListCtrlIndex;

	//GetParent()->SendNotifyMessage(WM_SETNOTIFYTEXT, wValue, lValue);
}

void CListCtrlEx::SetText2(int nRow, int nCol, CString sr)
{
	SetFocus();

	SetItemText(nRow, nCol, sr);
	WORD wRow = (WORD)nRow;
	WORD wCol = (WORD)nCol;
	LPARAM lValue = MAKELPARAM(wRow, wCol);

	if ( mpcomboListCombo )
	{
		mpcomboListCombo->ShowWindow(SW_HIDE);
		mpcomboListCombo->UpdateWindow();
	}

	SetItemState(nRow, LVIS_SELECTED, LVIS_SELECTED);

	int nID = this->GetDlgCtrlID();
	GetParent()->SendNotifyMessage(WM_SETNOTIFYTEXT, (WPARAM)nID, lValue);

	Invalidate();

}

void CListCtrlEx::OnLButtonUp(UINT nFlags, CPoint point)
{
	SetFocus();

	Invalidate();

	CListCtrl::OnLButtonUp(nFlags, point);
}

void CListCtrlEx::InsertBoxItem(int nItem, LPCTSTR strItem, LPCTSTR strThird)
{
	InsertItem(nItem, strItem);

	CHeaderCtrl *pHeader = GetHeaderCtrl();

	int nColumnCount = pHeader->GetItemCount();

	CRect rt;

	for ( int i = 3; i < nColumnCount - 1; i ++ )
	{
		GetSubItemRect(nItem, i, LVIR_BOUNDS, rt);

		InvalidateRect(&rt);

		CRect rtCheck;

		int checkWidth = min(rt.Height(), rt.Width());

		if ( i == 3 )
		{
			rtCheck.left = rt.left + 5;
			rtCheck.right = rt.left + checkWidth + 4;
			rtCheck.top = rt.CenterPoint().y - (checkWidth)/2;
			rtCheck.bottom = rt.CenterPoint().y + (checkWidth)/2 - 1;

			SetItemText(nItem, i, strThird);
		}
		else
		{
			rtCheck.left = rt.CenterPoint().x - (checkWidth)/2;
			rtCheck.right = rt.CenterPoint().x + (checkWidth)/2 - 1;
			rtCheck.top = rt.CenterPoint().y - (checkWidth)/2;
			rtCheck.bottom = rt.CenterPoint().y + (checkWidth)/2 - 1;
		}
		
		// Create CheckBox
		mpCheckBox[nItem][i - 3] = new CCheckBoxExt;

		mpCheckBox[nItem][i - 3]->Create(_T(""), BS_CHECKBOX | WS_CHILD | WS_VISIBLE | WS_TABSTOP, rtCheck, this, ID_CHECKBOX);

        mpCheckBox[nItem][i - 3]->SetCheck(FALSE);
		
		SetDisableCheckboxState(nItem, i, FALSE);
	}
}

void CListCtrlEx::DeleteBoxItem(int nItem)
{
	CHeaderCtrl *pHeader = GetHeaderCtrl();
	int nColumnCount = pHeader->GetItemCount();
	
	int nCount = GetItemCount();
	
	dwLineCheckArray.RemoveAll();

	int i = 0;

	DWORD dwLineType;

	for ( i = 0; i < nCount; i ++ )
	{
		dwLineType = GetLineCheckBox(i);
		dwLineCheckArray.Add(dwLineType);
	}

	DeleteItem(nItem);
	dwLineCheckArray.RemoveAt(nItem);
	nCount --;
	
	for ( i = 0; i < nColumnCount - 3; i ++ )
	{
		if ( mpCheckBox[nCount][i] )
		{
			delete mpCheckBox[nCount][i];
			mpCheckBox[nCount][i] = NULL;
		}
	}

	for ( i = nItem; i < nCount; i ++ )
	{
		dwLineType = dwLineCheckArray[i];
		SetLineCheckBox(i, dwLineType);
	}
}

void CListCtrlEx::SetLineCheckBox(int nItem, DWORD dwValue)
{
	int nItemCount = GetItemCount();

	if ( nItem >= nItemCount )
		return;
	
	//DWORD d1 = dwValue & 0x10000;
	DWORD d1 = dwValue & 0x1000;
	DWORD d2 = dwValue & 0x100; 
	DWORD d3 = dwValue & 0x10; 
	DWORD d4 = dwValue & 0x1; 

	mpCheckBox[nItem][0]->SetCheck(d1);
	mpCheckBox[nItem][1]->SetCheck(d2);
	mpCheckBox[nItem][2]->SetCheck(d3);
	mpCheckBox[nItem][3]->SetCheck(d4);
	//mpCheckBox[nItem][4]->SetCheck(d5);
}

DWORD CListCtrlEx::GetLineCheckBox(int nItem)
{
	DWORD dwValue;

	//DWORD d1 = (DWORD)(mpCheckBox[nItem][0]->GetCheck() * 0x10000);
	DWORD d1 = (DWORD)(mpCheckBox[nItem][0]->GetCheck() * 0x1000);
	DWORD d2 = (DWORD)(mpCheckBox[nItem][1]->GetCheck() * 0x100);
	DWORD d3 = (DWORD)(mpCheckBox[nItem][2]->GetCheck() * 0x10);
	DWORD d4 = (DWORD)(mpCheckBox[nItem][3]->GetCheck() * 0x1);
	
	dwValue = d1 + d2 + d3 + d4;
	return dwValue;
}

void CListCtrlEx::SetDisableCheckboxState(int nRow, int nColumn, BOOL bDisable)
{
	mpCheckBox[nRow][nColumn - 3]->EnableWindow(TRUE);
}

void CListCtrlEx::EnableAllCheckBox(BOOL bEnable)
{
	for ( int i = 0; i < CHECKBOXROWCOUNT; i ++ )
	{
		for ( int j = 0; j < CHECKBOXCOLUMNCOUNT; j ++)
		{
			if ( mpCheckBox[i][j] )
				mpCheckBox[i][j]->EnableWindow(bEnable);
		}
	}	
}

void CListCtrlEx::SetDisableCheckBoxLine(int nRow, BOOL bDisable)
{
	mpCheckBox[nRow][0]->EnableWindow(bDisable);
	mpCheckBox[nRow][1]->EnableWindow(bDisable);
	mpCheckBox[nRow][2]->EnableWindow(bDisable);
	mpCheckBox[nRow][3]->EnableWindow(bDisable);
}

void CListCtrlEx::OnLvnBegindrag(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnLvnBeginrdrag(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnHdnBegindrag(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnHdnBegintrack(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnHdnDividerdblclick(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnHdnEnddrag(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnHdnEndtrack(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnHdnTrack(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMHEADER phdr = reinterpret_cast<LPNMHEADER>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

void CListCtrlEx::OnNMHover(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = m_bTrackDisable;
}

CEdit* CListCtrlEx::EditSubItem (int Item, int Column)
{
	// The returned pointer should not be saved

	// Make sure that the item is visible
	if (!EnsureVisible (Item, TRUE)) 
	{
		InsertItemEx (Item);
		if (!EnsureVisible (Item, TRUE)) 
			return NULL;
	}

	// Make sure that nCol is valid
	CHeaderCtrl* pHeader = (CHeaderCtrl*) GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();
	if (Column >= nColumnCount || GetColumnWidth (Column) < 5)
		return NULL;

	// Get the column offset
	int Offset = 0;
	for (int iColumn = 0; iColumn < Column; iColumn++)
		Offset += GetColumnWidth (iColumn);

	CRect Rect;
	GetItemRect (Item, &Rect, LVIR_BOUNDS);

	// Now scroll if we need to expose the column
	CRect ClientRect;
	GetClientRect (&ClientRect);
	if (Offset + Rect.left < 0 || Offset + Rect.left > ClientRect.right)
	{
		CSize Size;
		if (Offset + Rect.left > 0)
			Size.cx = -(Offset - Rect.left);
		else
			Size.cx = Offset - Rect.left;
		Size.cy = 0;
		Scroll (Size);
		Rect.left -= Size.cx;
	}

	// Get Column alignment
	LV_COLUMN lvCol;
	lvCol.mask = LVCF_FMT;
	GetColumn (Column, &lvCol);
	DWORD dwStyle;
	if ((lvCol.fmt & LVCFMT_JUSTIFYMASK) == LVCFMT_LEFT)
		dwStyle = ES_LEFT;
	else if ((lvCol.fmt & LVCFMT_JUSTIFYMASK) == LVCFMT_RIGHT)
		dwStyle = ES_RIGHT;
	else dwStyle = ES_CENTER;

	Rect.left += Offset;
	Rect.right = Rect.left + GetColumnWidth (Column);
	if (Rect.right > ClientRect.right)
		Rect.right = ClientRect.right;

	if ( m_nCreateCtrlStyle == CREATECHECKBOX )
	{
		CRect rt;
		GetSubItemRect(Item, Column, LVIR_BOUNDS, rt);
		int checkWidth = min(rt.Height(), rt.Width());

		Rect.left += checkWidth;
		Rect.left += 4;
	}

	dwStyle |= WS_BORDER | WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_NUMBER;
	CListctrlExEditCell *pEdit = new CListctrlExEditCell (this, Item, Column, GetItemText (Item, Column));
	pEdit->Create(dwStyle, Rect, this, IDC_EDITCELL_EX);
	pEdit->SetMakingCtrlFlag(m_bFixedColumn);

	return pEdit;
}

int CListCtrlEx::InsertItemEx(int Item)
{
	int Result = InsertItem (Item + 1, _T(""));
	CString ItemVal;
	ItemVal = _T("");

	SetItemText (Item, 1, ItemVal);

	SetColumnWidth (2, LVSCW_AUTOSIZE_USEHEADER);

	return Result;
}

int CListCtrlEx::HitTestEx (CPoint& Point, int* pColumn)
{
	int ColumnNum = 0;
	int Row = HitTest (Point, NULL);

	if (pColumn)
		*pColumn = 0;

	// Make sure that the ListView is in LVS_REPORT
	if ((GetWindowLong (m_hWnd, GWL_STYLE) & LVS_TYPEMASK) != LVS_REPORT)
		return Row;

	// Get the top and bottom row visible
	Row = GetTopIndex();
	int Bottom = Row + GetCountPerPage();
	if (Bottom > GetItemCount())
		Bottom = GetItemCount();

	// Get the number of columns
	CHeaderCtrl* pHeader = (CHeaderCtrl*) GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();

	// Loop through the visible rows
	for(; Row <= Bottom; Row++)
	{
		// Get bounding rect of item and check whether point falls in it.
		CRect Rect;
		GetItemRect (Row, &Rect, LVIR_BOUNDS);
		if (Rect.PtInRect (Point))
		{
			// Now find the column
			for (ColumnNum = 0; ColumnNum < nColumnCount; ColumnNum++)
			{
				int ColWidth = GetColumnWidth (ColumnNum);
				if (Point.x >= Rect.left && Point.x <= (Rect.left + ColWidth))
				{
					if (pColumn)
						*pColumn = ColumnNum;
					return Row;
				}
				Rect.left += ColWidth;
			}
		}
	}
	return -1;
}

void CListCtrlEx::OnEndLabelEdit (NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO *plvDispInfo = (LV_DISPINFO *)pNMHDR;
	LV_ITEM	*plvItem = &plvDispInfo->item;

	if (plvItem->pszText != NULL)
	{
		if ( m_bFixedColumn )
		{
			int nValue = _ttoi(plvItem->pszText);

			if ( m_nCreateCtrlStyle == CREATECHECKBOX )
			{
				//if ( nValue > 100 )
				//	SetItemText(plvItem->iItem, plvItem->iSubItem, GetNumberString(100));	 					 		
				//else
					SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);	            
			}
			else
			{
				//if ( nValue > 399 )
				//	SetItemText(plvItem->iItem, plvItem->iSubItem, GetNumberString(399)); 		 				
				//else
					SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);	            
			}
		}
		else
		{
			SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);
		}

		LPARAM lValue = MAKELPARAM(plvItem->iItem, plvItem->iSubItem);
		WPARAM wValue = (WPARAM)this->GetDlgCtrlID();

		GetParent()->SendNotifyMessage(WM_SETNOTIFYTEXT, wValue, lValue);
	}
	*pResult = FALSE;
}

void CListCtrlEx::SetItemText(int nItem, int nSubItem, int val)
{
	if ( val == 0 )
	{
		CListCtrl::SetItemText(nItem, nSubItem, _T(""));
		return;
	}

	memset(m_szNumBuf, 0, sizeof(m_szNumBuf));
	_stprintf_s(m_szNumBuf, 16, _T("%d"), val);

	CListCtrl::SetItemText(nItem, nSubItem, m_szNumBuf);
}

void CListCtrlEx::SetItemText(int nItem, int nSubItem, LPCTSTR str)
{
	CListCtrl::SetItemText(nItem, nSubItem, str);
}

int CListCtrlEx::GetItemInt(int nItem, int nSubItem)
{
	memset(m_szNumBuf, 0, sizeof(m_szNumBuf));
	CListCtrl::GetItemText(nItem, nSubItem, m_szNumBuf, 16);
	if ( _tcscmp(m_szNumBuf, _T("")) == 0 )
		return 0;		 

	return _tstoi(m_szNumBuf);
}
