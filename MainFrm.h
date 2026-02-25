// MainFrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINFRM_H__965C846E_9E80_493B_9959_5D82887F8A0C__INCLUDED_)
#define AFX_MAINFRM_H__965C846E_9E80_493B_9959_5D82887F8A0C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "HitsDoc.h"
#include "Matrox.h"
#include "Piofunc.h"
#include "IoInterface.h"
#include "ParaSheet.h"
#include "EasyFind.h"
#include "TeachProc.h"
#include "MenuDlg.h"
#include "ChrtCreate.h"
#include "DescCreate.h"
#include "Dio.h"
//#include "DlgScreen.h"
#include "AutoProc.h"
#include "ParaWindow.h"
#include "TestBar.h"
#include "TimerDlg.h"

//#include "OptionSheet.h"
#include "FileManagePage.h"
#include "FrameMonitorDlg.h"
#include "DebugDlg.h"
#include "SysDialogBar.h"
//#include "ErrorShoot.h"
//#include "DlgErrInfoSheet.h"
#include "EzInterface.h"
#include "Markproc.h"
#include "MarkReferImg.h"
#include "OutPitchAdjDlg.h"
#include "ErrLogDb.h"
#include "ErrMsg.h"
#include "MarkAutoTeachDlg.h"
#include "LanInterface.h"
//#include "BufferClear.h"
#include "OcrReferImg.h"
#include "ResultValue.h"
#include "OcrDataInfo.h"
#include "MarkOcrDataInfo.h"
#include "EDGE_BOXSIZE.h"

#include "Logger.h"

class CMainFrame : public CMDIFrameWnd
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame();

// Attributes
public:
	CPSLogger* m_pLogger;
	void WriteLog(CString strMsg);

	CEasyFind EFind;
	Piofunc pio;
	Matrox	 MBoard;
	CEzInterface IoInface;
			
	CTeachProc TeachProc;
	CAutoProc AutoProc;
	CMarkproc MarkProc;
	CMenuDlg   MenuDlg;
	CChrtCreate Chart;
	CDescCreate Desc;
	CTimerDlg TimeDlg;
    void SystemInitialize();
    //CTimeDefProc TDefProc;
	CParaWindow ParaWindow;
    CParaSheet* pParaSheet;
	CDio      DioDlg;
	
	CTestBar TestBar;
	CFileManagePage FileManager;
	CFrameMonitorDlg FrameDlg;
	CDebugDlg DebugDlg;
	CSysDialogBar SysDialogBar;
	//CErrorShoot ErrShootDlg;
	//CDlgErrInfoSheet* pErrSheet;

	CMarkReferImg MarkRefer;
	COcrReferImg  OcrRefer;

	COutPitchAdjDlg* OutPitchAdjDlg;
	COutPitchAdjDlg* InPitchAdjDlg;
	EDGE_BOXSIZE* EdgeBoxSizeDlg;
	EDGE_BOXSIZE* OutEdgeBoxSizeDlg;
    CErrLogDb pErrLogDb;
	CErrMsg  pErrShoot;
	CMarkAutoTeachDlg AutoTeachDlg;
	CLanInterface  LanInface;
	HANDLE	m_hThread;
	HANDLE  m_hCampain; 
	CResultValue Resval;
	COcrDataInfo m_DlgOcrDataInfo;
	CMarkOcrDataInfo m_DlgMarkOcrDataInfo;
	//CBufferClear BufClearDlg;
//	BOOL m_rejFlag;

	CString m_strOcr;
	CString m_strMarkOCR;

	BOOL m_bPreEdgeGrab;	//dihans_170216 , 1st-기존 , 2nd-edge
	BOOL m_bFinEdgeGrab;    //JW_171123 , 1st-기존 , 2nd-edge
	int  m_nFinGrabType;

	BOOL m_bLevelTimer;
	
	BOOL m_bFinTrayEndSig; //Log Test
	BOOL m_bPreTrayEndSig; //Log Test

	BOOL m_bProgramStart;

	BOOL m_bPreInspecting;
	BOOL m_bFinInspecting;
	//Unique Machin Data
	int Pre_Light_M;
	int Fin_Light_M;
	float Pre_Gain_M;
	float Fin_Gain_M;
	int Pre_Offset_M;
	int Fin_Offset_M;
	int Edge_Pre_Light_M;
	int Edge_Fin_Light_M;
	float Edge_Pre_Gain_M;
	float Edge_Fin_Gain_M;
	int Edge_Pre_Offset_M;
	int Edge_Fin_Offset_M;

	CString m_strToVILogging;

	CInternetSession m_Session;	//FTP Session선언
	CFtpConnection *m_pConnection;//FTP Check 변수 선언
	//-------------newFont 관련 변수--------------------------
	int nFontType;
	int nFontOld;
	CString m_strCharUnion[9][5];
	BOOL m_bUnionCheck[9];
	//--------------------------------------------------------
	int nFinTrayNum; //몇번째 Tray인지 Check

// Operations
public:
   int nOperationLevel;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL);
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL m_bFinalAutoResult;
	void SetFinalAutoResult(BOOL bResult);
	BOOL m_LotEnable;
	CString FrmStr;
	void CallPitchAdjDlg();
	void CallPitchAdjDlg1();
	void CallEdgeBoxSizeDlg();
	void CallEdgeBoxSizeDlg_Out();

	bool InletTeachOk();
	bool InletTestOk();
	bool OutletTeachOk();
	bool OutletTestOk();
	bool GetAccessAllMode();
	void Init();
	CRect GetWindowSize();
	BOOL PreLiveIs;
	BOOL FinLiveIs;
	int Live_Step;

//	void MessageSend();

	//bool bFinalAut

	BOOL OpenFtpServer();	//ftp Server연결 20191219
	BOOL CloseFtpServer();	//ftp Server연결 해제

	
	static CMainFrame* GetPtr() { return m_pThis; }


	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CStatusBar  m_wndStatusBar;
	static CMainFrame* m_pThis;

// Generated message map functions
protected:
	CDialogBar m_wndMenuBar;
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnNcPaint();
	afx_msg void OnPara();
	afx_msg void OnDio();
	afx_msg void OnExit();
	afx_msg void OnAccount();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnAuto();
	afx_msg void OnAutoStop();
	afx_msg void OnOption();
	afx_msg void OnDryrun();
	afx_msg void OnDestroy();
	afx_msg void OnFileManager();
	afx_msg void OnPreauto();
	afx_msg void OnFinauto();
	afx_msg LRESULT onMyMessage( WPARAM wParam, LPARAM lParam ); 
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINFRM_H__965C846E_9E80_493B_9959_5D82887F8A0C__INCLUDED_)
