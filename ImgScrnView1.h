// HITSView.h : interface of the CHITSView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_IMGSCRNVIEW1_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_)
#define AFX_IMGSCRNVIEW1_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "ChildFrm.h"
#include "Scrn1ChildFrm.h"
#include "MyTracker2.h"
class CImgScrnView1 : public CHITSView
{
protected: // create from serialization only
	CImgScrnView1();
	DECLARE_DYNCREATE(CImgScrnView1)
public:
	//{{AFX_DATA(CHITSView)
	enum{ IDD = IDD_HITS_SCRN1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:
	CHITSDoc* GetDocument();
    CScrn1ChildFrame* pChildFrame;
// Operations
public:
  
	virtual void ImageUpdate(BYTE* pImg=NULL);
	void GrayValueDisplay(CPoint p);
	void InspTimeDisplay(int inspTime);
  
    void SetDispImg(BYTE *pImg);
    bool SetZoomTeachMode(int ZoomMode, int ScaleIndex);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CImgScrnView1)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL m_bFinalAutoResult;
	void Calibration();
	void BgaGraphicDraw();
	void GraphicReset();
	

	virtual ~CImgScrnView1();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CImgScrnView1)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
};

#ifndef _DEBUG  // debug version in CImgScrnView1.cpp
inline CHITSDoc* CImgScrnView1::GetDocument()
   { return (CHITSDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IMGSCRNVIEW1_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_)
