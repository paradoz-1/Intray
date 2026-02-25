#if !defined(AFX_SETTH_H__796EDB02_89C0_11D2_B906_444553540000__INCLUDED_)
#define AFX_SETTH_H__796EDB02_89C0_11D2_B906_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SetTh.h : header file
//
#include "EditEx.h"
/////////////////////////////////////////////////////////////////////////////
// SetTh dialog
#include "BitButton.h"
#include "ThreadCtrl.h"
class SetTh : public CDialog
{
// Construction
public:
	SetTh(CWnd* pParent = NULL);   // standard constructor
	void ScreenUpdate();
//    CHitVisionDoc* pDoc;
// Dialog Data
	//{{AFX_DATA(SetTh)
	enum { IDD = IDD_SET_THVAL };
	CEditEx	c_EditGray;
	CBitButton	c_ok;
	CBitButton	c_cancel;
	CSliderCtrl m_slider;
	BYTE	m_SetTh;
	//}}AFX_DATA
  CBrush m_brush;
  CThreadCtrl m_ThreadHold; 
   BYTE* MarktempImg;
   BYTE* InletTempImg;
   int Cam;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SetTh)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SetTh)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnPaint();
	afx_msg void OnChangeThresValue();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
// CMessageDisp dialog
/////////////////////////////////////////////////////////////////////////////
// CMessageDisp dialog





#endif // !defined(AFX_SETTH_H__796EDB02_89C0_11D2_B906_444553540000__INCLUDED_)
