#if !defined(AFX_LISTCTRL_H__2EB671B4_0711_11D3_90AB_00E029355177__INCLUDED_)
#define AFX_LISTCTRL_H__2EB671B4_0711_11D3_90AB_00E029355177__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// gxListCtrl window

#define WM_NOTIFY_ENTEREDMSG	WM_USER + 0x122

class gxListCtrl : public CListCtrl
{
public:
	gxListCtrl (CString Text = _T(""));
    virtual ~gxListCtrl();

    CString DefaultText;
	TCHAR	m_szNumBuf[16];
	int		m_nEditStartCol;
	int		m_nFixedCol;
	BOOL	m_bFixedColumn;
	
    CEdit*  EditSubItem (int Item, int Column);
    int	    HitTestEx (CPoint& Point, int* Column);
    int	    InsertItemEx (int Item);
    void    Resize (int cx, int cy);
	void	SetItemText(int nItem, int nSubItem, int val);
	void	SetItemText(int nItem, int nSubItem, LPCTSTR str);
	void	SetEditStartColumn(int nCol) { m_nEditStartCol = nCol; }
	void	SetFixedColumn(int nCol, BOOL bFixed) { m_nFixedCol = nCol; m_bFixedColumn = bFixed; }
    //{{AFX_VIRTUAL(gxListCtrl)
    //}}AFX_VIRTUAL

protected:
    //{{AFX_MSG(gxListCtrl)
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnEndLabelEdit(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG

    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTCTRL_H__2EB671B4_0711_11D3_90AB_00E029355177__INCLUDED_)
