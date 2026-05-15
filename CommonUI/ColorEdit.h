#pragma once


// CColorEdit

class CColorEdit : public CEdit
{
	DECLARE_DYNAMIC(CColorEdit)

public:
	CColorEdit();
	virtual ~CColorEdit();
	
	HBRUSH m_hBrush;

	COLORREF m_colBack;

protected:
	DECLARE_MESSAGE_MAP()
public:
	void SetBackColor(COLORREF p_col);
public:
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};


