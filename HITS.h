// HITS.h : main header file for the HITS application
//

#if !defined(AFX_HITS_H__BF4EC8C7_573A_4521_BF5B_59CBC9217D64__INCLUDED_)
#define AFX_HITS_H__BF4EC8C7_573A_4521_BF5B_59CBC9217D64__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CHITSApp:
// See HITS.cpp for the implementation of this class
//
#include "MainFrm.h"
#include "Gendif.h"
#include "HITSDoc.h"
#include "HITSView.h"
#include "ImgScrnView1.h"
#include "ImgScrnView2.h"

#include "Commondef.h"
#include "Iodef.h"
#include "config.h"


class CHITSApp : public CWinApp
{
public:
	HANDLE hTinyPort;
	
	void LoadConfig();
	void SaveConfig();
	CString ConvertRecttoString(CRect rect);
    CRect ConvertStringtoRect(CString str);

	CHITSApp();
    ~CHITSApp();

    CMultiDocTemplate *pDocTemplate2;
	CMultiDocTemplate *pDocTemplate3;
	
	_CALIDATA CaliData;
    void	SdataMalloc();
	void	CopyToSave();
	void	CopyToData();
    void   LoadCaliFile();
	void   SaveCaliFile();
	void SaveDefModelPos();
	LMARK_PKG_INFO              MarkPkg;
	stOCRMENUALNUM				stOCRMENUALNUM;
protected:
	//StApi::CStApiAutoInit	m_objStApiAutoInit;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHITSApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CHITSApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
extern CHITSApp theApp;
extern CMainFrame* pFrame1;
extern CImgScrnView1* pImgScrnView_FIN;
extern CImgScrnView2* pImgScrnView_PRE;

extern _WCONFIG Wconfig;

extern void Trace(CString str);
extern void ErrMessage(CString str,int Err);

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HITS_H__BF4EC8C7_573A_4521_BF5B_59CBC9217D64__INCLUDED_)
