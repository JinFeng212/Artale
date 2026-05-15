#pragma once

//#include "StdAfx.h"

/////////////////////////////////////////////////////////
class CBitmapButtonEx : public CBitmapButton
{
public:
	CBitmapButtonEx();
	virtual ~CBitmapButtonEx();
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);
	BOOL m_bOver;

	void Init();

protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

};
/////////////////////////////////////////////////////////////


class CEnBitmap : public CBitmap  
{
public:
	CEnBitmap();
	virtual ~CEnBitmap();

	BOOL LoadImage(LPCTSTR pszImagePath, COLORREF crBack = 0);
	BOOL LoadImage(UINT uIDRes, LPCTSTR pszResourceType, HMODULE hInst = NULL, COLORREF crBack = 0); 
	BOOL LoadImage(LPCTSTR lpszResourceName, LPCTSTR pszResourceType, HMODULE hInst = NULL, COLORREF crBack = 0); 
	BOOL LoadImage(BYTE* pBuff, int nSize, COLORREF crBack = 0);

	// helpers
	static BOOL GetResource(LPCTSTR lpName, LPCTSTR lpType, HMODULE hInst, void* pResource, int& nBufSize);
	static IPicture* LoadFromBuffer(BYTE* pBuff, int nSize);

protected:
	BOOL Attach(IPicture* pPicture, COLORREF crBack);

};


typedef struct  {
	CEnBitmap	topleft_bitmap;
	CEnBitmap	topmid_bitmap;
	CEnBitmap	topright_bitmap;

	CEnBitmap	botleft_bitmap;
	CEnBitmap	botmid_bitmap;
	CEnBitmap	botright_bitmap;

	CEnBitmap	bodyleft_bitmap;
	CEnBitmap	bodymid_bitmap;
	CEnBitmap	bodyright_bitmap;

}ENBITMAP_BACKGROUND_SKIN,*LP_ENBITMAP_BACKGROUND_SKIN;


