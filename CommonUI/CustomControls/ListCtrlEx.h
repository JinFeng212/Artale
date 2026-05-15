/*  *************************************************************************** */
#ifndef _LISTCTRLEX_H_
#define _LISTCTRLEX_H_

//#include "stdafx.h"
#include <afxtempl.h>

#define WM_SETCOMBOTEXT		WM_APP + 0x1000
#define WM_SETNOTIFYTEXT	WM_APP + 0x1001
#define WM_REDRAWLIST		WM_APP + 0x1002
#define WM_NOTIFY_HWND		WM_APP + 0x1003

#define SEPERATOR_STRING	_T("$")

#define ID_COMBO            110
#define ID_CHECKBOX         111
#define COMBO_HEIGHT        100
#define CREATECOMBOBOX		1
#define CREATECHECKBOX		2
#define CHECKBOXCOLUMNCOUNT	5
#define CHECKBOXROWCOUNT	8
#define BM_NOTIFY_CHECKBOX	WM_USER + 0x3311

struct SComboCell
{
    int nRow;
    int nCol;
    CString csItem;
    bool operator ==(SComboCell& stCombo)
    {
        bool bRet = false;
        if ((stCombo.nRow == nRow || stCombo.nRow == -1) &&
           ( stCombo.nCol == nCol || stCombo.nCol == -1))
        {
            bRet = true;
        }
        return bRet;
    }
};

class CComboBoxExt : public CComboBox
{
public:
    // Constructor
    CComboBoxExt();
    // Destructor
    ~CComboBoxExt();

	void HideComboBox()	{ ShowWindow(SW_HIDE); UpdateWindow(); }

protected:
    void OnKillFocusCombo();
    void OnSelChangeCombo();

    DECLARE_MESSAGE_MAP()
};

class CCheckBoxExt : public CButton
{
public:
	// Constructor
	CCheckBoxExt();
	// Destructor
	~CCheckBoxExt();

protected:
	afx_msg void OnBnClicked();

	DECLARE_MESSAGE_MAP()
};

#define WM_NOTIFY_ENTEREDMSG_EX	WM_USER + 0x123


class CListCtrlEx : public CListCtrl
{
private: 
	int	m_nListCtrlIndex;
     // To keep track the value of the selected row for editing
    int mnCurrentRowNo;
    // To keep track the value of the selected column for editing
    int  mnCurrentColumnNo;

	CRect	m_rtCombo;
	BOOL 	m_bTrackDisable;
	BOOL	m_bListEdit;
	BOOL	m_bFixedColumn;
	int		m_nEditStartCol;
	int		m_nFixedCol;
	int		m_nEndCol;
	TCHAR	m_szNumBuf[16];


    // The combo box to de displayed
    CComboBoxExt* mpcomboListCombo;
	CCheckBoxExt* mpCheckBox[CHECKBOXROWCOUNT][CHECKBOXCOLUMNCOUNT];

    CArray<SComboCell, SComboCell> mastComboItems;
	CArray<DWORD, DWORD> dwLineCheckArray;


    void AddComboStrings(CString& csValues_o,
                         CStringArray& csarValues_i);
    // Hides edit box or combo box while scrolling
    void OnVScroll(UINT nSBCode_i,
                   UINT nPos_i,
                   CScrollBar* pScrollBar_i);
    // Hides edit box or combo box while scrolling
    void OnHScroll(UINT nSBCode_i,
                   UINT nPos_i,
                   CScrollBar* pScrollBar_i);
    // Show edit box / combo box while double clicking on a cell
    void OnLButtonDown(UINT nFlags_i, CPoint Point_i);

	void DisplayCheckBox(int nRow, int nCol, CRect& crRect_i);
    void DisplayComboBox(CRect& crRect_i, CString csValues_i);

    bool IsComboSet(int nRow_i, int nCol_i, CString& csValue_o);

    void Tokenize(const CString& csToken_i,
                  TCHAR* pwcDelimit_i,
                  CStringArray& csarData_o);

public:
	int	 	m_nCreateCtrlStyle;

public:    
    // Constructor
    CListCtrlEx();
    //Destructor
    ~CListCtrlEx();

	afx_msg LRESULT OnNotifyRefreshSetText(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnNotifySubItemCheckBox(WPARAM wParam, LPARAM lParam);
	afx_msg void	OnLButtonUp(UINT nFlags, CPoint point);

    // This function will set combo box in a particular row with values
    void SetComboBox(int nRow_i,
                     int nCol_i,
                     CStringArray& csarValues_i,
					 BOOL bReset = FALSE);
    void Clear(int nCoulmn_i);

    void GetCellInfo(int& nRow_o, int& nCol_o);

	BOOL SortTextItems( int nCol, BOOL bAscending, int low /*= 0*/, int high /*= -1*/);

	void SetListctrlIndex(int nIndex = 0) { m_nListCtrlIndex = nIndex; };

	void SetText(int nRow, int nCol, CString sr);

	void SetText2(int nRow, int nCol, CString sr);

	void RedrawListCtrl()	{ RedrawWindow(&m_rtCombo); }

	void SetCreateControl(int nCheckBox = CREATECOMBOBOX) { m_nCreateCtrlStyle = nCheckBox; };

	void InsertBoxItem(int nItem, LPCTSTR strItem, LPCTSTR strThird = NULL);
	
	void DeleteBoxItem(int nItem);

	void SetLineCheckBox(int nItem, DWORD dwValue);

	DWORD GetLineCheckBox(int nItem);

	void SetDisableCheckboxState(int nRow, int nColumn, BOOL bDisable);

	void EnableAllCheckBox(BOOL bEnable);

	void SetDisableCheckBoxLine(int nRow, BOOL bDisable);

	void SetDisableTrack(BOOL bDisable) { m_bTrackDisable = bDisable; }

	CEdit*  EditSubItem (int Item, int Column);

	int  InsertItemEx (int Item);

	void SetEditStartColumn(int nCol) { m_nEditStartCol = nCol; }
	
	void SetFixedColumn(int nStartCol, int nEndCol, BOOL bFixed) 
			{	m_nFixedCol = nStartCol;
				m_nEndCol	= nEndCol;
				m_bFixedColumn = bFixed; 
			}
	
	int  HitTestEx (CPoint& Point, int* pColumn);

	void SetEditableListCtrlState(BOOL bEditable) { m_bListEdit = bEditable; }

	void SetItemText(int nItem, int nSubItem, int val);

	void SetItemText(int nItem, int nSubItem, LPCTSTR str);

	int CListCtrlEx::GetItemInt(int nItem, int nSubItem);

    DECLARE_MESSAGE_MAP()

	afx_msg void OnLvnBegindrag(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnBeginrdrag(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnHdnBegindrag(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnHdnBegintrack(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnHdnDividerdblclick(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnHdnEnddrag(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnHdnEndtrack(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnHdnTrack(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMHover(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEndLabelEdit(NMHDR* pNMHDR, LRESULT* pResult);
};

#endif // #ifndef _LISTCTRLEX_H_
