// ChildFrm.h : interface of the CChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_SCRN2CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
#define AFX_SCRN2CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#define WM_MSG_MENU_ONE WM_USER + 4001
class CScrn2ChildFrame : public CChildFrame
{
	DECLARE_DYNCREATE(CScrn2ChildFrame)
public:
	CScrn2ChildFrame();

// Attributes
public:
	void StatusBarCreate(CString strfirstname, CString strsecname);
// Operations
public:
    LOGFONT lf;
	CFont m_font;
	CRect OldWRect1;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CScrn2ChildFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
	//}}AFX_VIRTUAL

// Implementation
public:
	int FindMenuItem(CMenu* Menu, LPCTSTR MenuString);
	CRect OldWRect;
	void SetChangeScreen(int Mode);
	bool GetGridDiplay();
	void SetCurrentImg(BYTE* dstImg,BYTE* srcImg);
	void ZoomState(int state);
	void ContextMenu();
	void TitleDisplay(CString str);
	virtual ~CScrn2ChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CScrn2ChildFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnImgOpen();
	afx_msg void OnImgSave();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnLive();
	afx_msg void OnTeach();
	afx_msg void OnTeachNograb();
	afx_msg void OnTest();
	afx_msg void OnTestCont();
	afx_msg void OnTestNograb();
	afx_msg void OnCalibration();	
	afx_msg void OnResizeCharacter();	
	afx_msg void OnDestroy();
	afx_msg void OnDelRejImg();
	afx_msg void OnInunitTeach();
	afx_msg void OnInunitTeachNograb();
	afx_msg void OnMarkTeach();
	afx_msg void OnMarkTeachReal();
	//}}AFX_MSG
	afx_msg LRESULT OnMSGMenu(WPARAM wParam, LPARAM lClient);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SCRN2CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
