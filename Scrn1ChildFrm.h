// Scrn1ChildFrm.h : interface of the CChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_SCRN1CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
#define AFX_SCRN1CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CScrn1ChildFrame : public CChildFrame
{
	DECLARE_DYNCREATE(CScrn1ChildFrame)
public:
	CScrn1ChildFrame();
    void StatusBarCreate(CString strfirstname,CString strsecname);
// Attributes
public:
    LOGFONT lf;
	CFont m_font;
	CRect WRect;
	CRect OldWRect1;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CScrn1ChildFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL
// Implementation
public:
	int FindMenuItem(CMenu *Menu, LPCTSTR MenuString);
	CRect OldWRect;
	CRect OldReferRect;
	
	void SetChangeScreen(int Mode);
	void NormarizeScreen();
	void MaximizeScreen();
	void SetCurrentImg(BYTE* dstImg,BYTE* srcImg);
	void ZoomState(int state);
	void ContextMenu();
	void TitleDisplay(CString str);
	bool FileSave(char *fname);
    bool FileOpen(char *fname);

	virtual ~CScrn1ChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CScrn1ChildFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnImgOpen();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnImgSave();
	afx_msg void OnLive();
	afx_msg void OnTeach();
	afx_msg void OnTeachNograb();
	afx_msg void OnMarkOCRTeach();
	afx_msg void OnMarkOCRTeachNograb();
	afx_msg void OnTest();
	afx_msg void OnTestCont();
	afx_msg void OnTestNograb();
	afx_msg void OnCalibration();
	afx_msg void OnDestroy();
	afx_msg void OnOutunitTeach();
	afx_msg void OnOutunitTeachNograb();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SCRN1CHILDFRM_H__D4DB36D3_011C_4A45_B3A4_B8B855AB9AEA__INCLUDED_)
