
#include "stdafx.h"
#include "EasyListCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CEasyListCtrl::CEasyListCtrl(void)
{
}

CEasyListCtrl::~CEasyListCtrl(void)
{
}

//////////////////////////////////////////////////////////////////////////
BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, LPCTSTR lpszText)
{
	if (!CListCtrl::SetItemText(nItem, nSubItem, lpszText))
		return FALSE;

	return TRUE;
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, TCHAR val)
{
	return SetItemText(nItem, nSubItem, CString(val));
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, BYTE val)
{
	return SetItemText(nItem, nSubItem, (ULONG)val);
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, SHORT val)
{
	return SetItemText(nItem, nSubItem, (LONG)val);
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, USHORT val)
{
	return SetItemText(nItem, nSubItem, (ULONG)val);
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, INT val)
{
	return SetItemText(nItem, nSubItem, (LONG)val);
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, UINT val)
{
	return SetItemText(nItem, nSubItem, (ULONG)val);
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, LONG val)
{
	CString sText;
	sText.Format(_T("%d"), val);
	return SetItemText(nItem, nSubItem, sText);
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, ULONG val)
{
	CString sText;
	sText.Format(_T("%d"), val);
	return SetItemText(nItem, nSubItem, sText);
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, FLOAT val, int nPrecision)
{
	return SetItemText(nItem, nSubItem, (DOUBLE)val, nPrecision);
}

int CEasyListCtrl::GetItemInt(int nItem, int nSubItem)
{
	return _wtoi(GetItemText(nItem, nSubItem));
}

double CEasyListCtrl::GetItemDouble(int nItem, int nSubItem)
{
	return _wtof(GetItemText(nItem, nSubItem));
}

BOOL CEasyListCtrl::SetItemText(int nItem, int nSubItem, DOUBLE val, int nPrecision)
{
	CString sText, sFmt;

	if (nPrecision >= 0)
		sFmt.Format(_T("%%.%df"), nPrecision);

	sText.Format(sFmt, val);
	return SetItemText(nItem, nSubItem, sText);
}

//////////////////////////////////////////////////////////////////////////
// 선택 & 체크 관련
BOOL CEasyListCtrl::_IsValidIndex(int nIndex) const
{
	return nIndex >= 0 && nIndex < CListCtrl::GetItemCount();
}

BOOL CEasyListCtrl::SelectItem(int nItem, BOOL bSelectAdjacentIfNotAvailable)
{
	if (!_IsValidIndex(nItem))
	{
		if (!bSelectAdjacentIfNotAvailable)
		{
			return FALSE;
		}
		else
		{
			if (nItem < 0)
				nItem = 0;

			if (nItem >= GetItemCount())
				nItem = GetItemCount() - 1;
		}
	}

	return SetItemState(nItem, LVIS_SELECTED, LVIS_SELECTED);
}

BOOL CEasyListCtrl::IsItemSelected(int nItem) const
{
	POSITION pos = GetFirstSelectedItemPosition();
	if (pos != NULL)
	{
		while (pos)
		{
			if (nItem == GetNextSelectedItem(pos))
				return TRUE;
		}
	}

	return FALSE;
}

BOOL CEasyListCtrl::CheckItem(int nItem)
{
	return CListCtrl::SetCheck(nItem, TRUE);
}

BOOL CEasyListCtrl::UnSelectItem(int nItem)
{
	if (!_IsValidIndex(nItem))
		return FALSE;

	return SetItemState(nItem, 0, LVIS_SELECTED);
}

BOOL CEasyListCtrl::SelectAllItems()
{
	BOOL bRes = TRUE;
	for (int i = 0; i < GetItemCount(); i++)
	{
		if (!IsItemSelected(i))
			bRes &= SelectItem(i);
	}

	return bRes;
}

BOOL CEasyListCtrl::UnSelectAllItems()
{
	BOOL bRes = TRUE;
	for (int i = 0; i < GetItemCount(); i++)
	{
		if (IsItemSelected(i))
			bRes &= UnSelectItem(i);
	}

	return bRes;
}

BOOL CEasyListCtrl::UnCheckItem(int nItem)
{
	return CListCtrl::SetCheck(nItem, FALSE);
}

void CEasyListCtrl::CheckAllItems()
{

	for (int i = 0; i < GetItemCount(); i++)
		CListCtrl::SetCheck(i, TRUE);
}

void CEasyListCtrl::UnCheckAllItems()
{
	for (int i = 0; i < GetItemCount(); i++)
		CListCtrl::SetCheck(i, FALSE);
}	

void CEasyListCtrl::InvertCheck()
{
	for (int i = 0; i < GetItemCount(); i++)
		CListCtrl::SetCheck(i, !CListCtrl::GetCheck(i));
}

int CEasyListCtrl::GetSelectedItemCount() const
{
	return CListCtrl::GetSelectedCount();
}

int CEasyListCtrl::GetCheckedItemCount() const
{
	UINT nCount = 0;
	for (int i = 0; i < GetItemCount(); i++)
	{
		if (CListCtrl::GetCheck(i))
			nCount++;
	}

	return nCount;
}

int CEasyListCtrl::GetFirstSelectedItem(int nStartAfter) const
{
	nStartAfter = max(nStartAfter, -1);
	for (int i = nStartAfter + 1; i < GetItemCount(); i++)
	{
		if (IsItemSelected(i))
			return i;
	}

	return -1;
}

int CEasyListCtrl::GetFirstUnselectedItem(int nStartAfter) const
{
	nStartAfter = max(nStartAfter, -1);
	for (int i = nStartAfter + 1; i < GetItemCount(); i++)
	{
		if (!IsItemSelected(i))
			return i;
	}

	return -1;
}

BOOL CEasyListCtrl::InvertSelect()
{
	BOOL bRes = TRUE;
	for (int i = 0; i < GetItemCount(); i++)
	{
		if (IsItemSelected(i))
			bRes &= UnSelectItem(i);
		else
			bRes &= SelectItem(i);
	}
	return bRes;
}

BOOL CEasyListCtrl::IsItemChecked(int nItem) const
{
	return GetCheck(nItem);
}

int		CEasyListCtrl::GetSortColumn()
{
	return m_SortCol;
}

bool	CEasyListCtrl::GetSortAscending()
{
	return m_Ascending;
}

void	CEasyListCtrl::SortList()
{
	int		w_nCol = GetSortColumn();
	bool	w_bAscending = GetSortAscending();

	if (w_nCol < 0 || w_nCol >= GetColumnCount())
	{
		return;
	}

	SortColumn(w_nCol, w_bAscending);
}
