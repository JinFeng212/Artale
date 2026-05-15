

class CCustomHeader : public CHeaderCtrl
{
	// Construction
public:
	CCustomHeader();

	// Attributes
public:
	COLORREF m_clrBk;
	COLORREF m_clrBorder;
	COLORREF m_clrText;

	// Operations
public:

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorHeader)
protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

	// Implementation
public:
	CFont *m_pFont;
	virtual ~CCustomHeader();

	// Generated message map functions
protected:
	//{{AFX_MSG(CColorHeader)
	//afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	//afx_msg void OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg LRESULT OnLayout( WPARAM wParam, LPARAM lParam );

	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

	DECLARE_MESSAGE_MAP()
};