#pragma once

#include "CGridListCtrlEx.h"
#include "CGridColumnTraitCombo.h"
#include "CGridColumnTraitEdit.h"

class CEasyListCtrl : public CGridListCtrlEx
{
public:
	CEasyListCtrl(void);
	~CEasyListCtrl(void);

protected:
	BOOL _IsValidIndex(int nIndex) const;
public:
	// 각이한 타입의 값설정
	BOOL SetItemText(int nItem, int nSubItem, LPCTSTR lpszText);
	BOOL SetItemText(int nItem, int nSubItem, DOUBLE val, int nPrecision = -1); // Double.
	BOOL SetItemText(int nItem, int nSubItem, FLOAT val, int nPrecision = -1); // Float.
	BOOL SetItemText(int nItem, int nSubItem, ULONG val); // Unsigned long.
	BOOL SetItemText(int nItem, int nSubItem, LONG val); // Long.
	BOOL SetItemText(int nItem, int nSubItem, UINT val); // Unsigned int.
	BOOL SetItemText(int nItem, int nSubItem, INT val); // Int.
	BOOL SetItemText(int nItem, int nSubItem, USHORT val); // Unsigned short.
	BOOL SetItemText(int nItem, int nSubItem, SHORT val); // Short.
	BOOL SetItemText(int nItem, int nSubItem, BYTE val); // Byte.
	BOOL SetItemText(int nItem, int nSubItem, TCHAR val); // TCHAR.

	// 선택 & 체크 관련
	BOOL SelectItem(int nItem, BOOL bSelectAdjacentIfNotAvailable = FALSE);
	BOOL IsItemSelected(int nItem) const;
	BOOL InvertSelect();
	BOOL SelectAllItems();
	BOOL UnSelectItem(int nItem);
	BOOL UnSelectAllItems();
	int GetSelectedItemCount() const;
	int GetFirstSelectedItem(int nStartAfter = -1) const;
	int GetFirstUnselectedItem(int nStartAfter = -1) const; // Index of the first unselected item.

	BOOL IsItemChecked(int nItem) const;
	BOOL CheckItem(int nItem);
	BOOL UnCheckItem(int nItem);
	void CheckAllItems();
	void UnCheckAllItems();
	void InvertCheck();
	int GetCheckedItemCount() const;
	int GetItemInt(int nItem, int nSubItem);
	double GetItemDouble(int nItem, int nSubItem);

	int		GetSortColumn();
	bool	GetSortAscending();
	void	SortList();

};
