// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "HITS.h"

#include "MainFrm.h"
#include "Splash.h"
#include "LevelChange.h"
#include "HitsLightCtrl.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame
ULONG WINAPI WatchProc(LPVOID lpData);
IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
	ON_COMMAND_EX(CG_ID_VIEW_MENUBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(CG_ID_VIEW_MENUBAR, OnUpdateControlBarMenu)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_WM_NCPAINT()
	ON_COMMAND(IDM_PARA, OnPara)
	ON_COMMAND(IDM_DIO, OnDio)
	ON_COMMAND(IDM_EXIT, OnExit)
	ON_COMMAND(IDM_ACCOUNT, OnAccount)
	ON_WM_TIMER()
	ON_COMMAND(IDM_AUTO, OnAuto)
	ON_COMMAND(IDM_AUTO_STOP, OnAutoStop)
	ON_COMMAND(IDM_OPTION, OnOption)
	ON_COMMAND(IDM_DRYRUN, OnDryrun)
	ON_WM_DESTROY()
	ON_COMMAND(IDM_FILE_MANAGER, OnFileManager)
	ON_COMMAND(IDM_PREAUTO, OnPreauto)
	ON_COMMAND(IDM_FINAUTO, OnFinauto)
	ON_MESSAGE( USER_MESSAGE, onMyMessage )
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction
CMainFrame* CMainFrame::m_pThis = NULL;
CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
	Init();

	pParaSheet=NULL;
    //pOptionSheet=NULL;
	//pErrSheet=NULL;
	OutPitchAdjDlg=NULL;
	InPitchAdjDlg=NULL;
	EdgeBoxSizeDlg=NULL;
	OutEdgeBoxSizeDlg=NULL;
	m_LotEnable = FALSE; 
	m_pThis = this;
//	m_rejFlag = TRUE;	
	m_bPreEdgeGrab = FALSE;
//	m_bFinEdgeGrab = FALSE;
	m_bLevelTimer = FALSE; // 권한유지 타이머 사용중 여부
	m_bFinTrayEndSig = FALSE; // Log Test
	m_bPreTrayEndSig = FALSE;
	m_bProgramStart = TRUE;
	m_bPreInspecting = FALSE;
	m_bFinInspecting = FALSE;
	Pre_Light_M = 0;
	Fin_Light_M = 0;
	Pre_Gain_M = 0;
	Fin_Gain_M = 0;
	Pre_Offset_M = 0;
	Fin_Offset_M = 0;
	Edge_Pre_Light_M = 0;
	Edge_Fin_Light_M = 0;
	Edge_Pre_Gain_M = 0;
	Edge_Fin_Gain_M = 0;
	Edge_Pre_Offset_M = 0;
	Edge_Fin_Offset_M = 0;
	m_nFinGrabType = 0;
	PreLiveIs = FALSE;
	FinLiveIs = FALSE;
	nFontType = 0;
	nFontOld = 0;
	Live_Step = 0;
}

CMainFrame::~CMainFrame()
{
	// Ahn - FTP Disconnection.
//	m_pFtpCon->Close();

//	AfxMessageBox("CMainFrame");
   theApp.SaveCaliFile();
   theApp.SaveConfig();
   //Board.FreeBoardMemory();

   WriteLog("Program End.....");
   
   if( m_pLogger != NULL )
   {
	   m_pLogger->Stop();
	   delete m_pLogger;
   }
   


}


CMainFrame* pFrame1;
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
     
	SetWindowLong(this->m_hWnd , GWL_STYLE, WS_OVERLAPPED);
    pFrame1=this;
	// TODO: Add a menu item that will toggle the visibility of the
	// dialog bar named "MenuBar":
	//   1. In ResourceView, open the menu resource that is used by
	//      the CMainFrame class
	//   2. Select the View submenu
	//   3. Double-click on the blank item at the bottom of the submenu
	//   4. Assign the new item an ID: CG_ID_VIEW_MENUBAR
	//   5. Assign the item a Caption: MenuBar

	// TODO: Change the value of CG_ID_VIEW_MENUBAR to an appropriate value:
	//   1. Open the file resource.h
	// CG: The following block was inserted by the 'Dialog Bar' component
	{
		// Initialize dialog bar m_wndMenuBar
		if (!m_wndMenuBar.Create(this, CG_IDD_MENUBAR,
			CBRS_BOTTOM | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_HIDE_INPLACE,
			CG_ID_VIEW_MENUBAR))
		{
			TRACE0("Failed to create dialog bar m_wndMenuBar\n");
			return -1;		// fail to create
		}
	}

	m_pLogger = new CPSLogger("c:\\hitvwork\\log");
	m_pLogger->Start();
	WriteLog("Program Start.....");

    SystemInitialize();
	
    return 0;
}


void Trace(CString str)
{
   pFrame1->DebugDlg.Trace(str);
}

void ErrMessage(CString str,int Err)
{
	pFrame1->pErrShoot.AddMessage(str, Err);
}


void CMainFrame::SystemInitialize()
{
    CSplashWnd::ShowSplashScreen(this, MAIN_SPLASH);
	CSplashWnd::SetCheckOK();

	CString filepath_M;
	filepath_M = "C:\\Hitvwork\\MData\\";
	FileManager.UserReadProfileString_M(filepath_M);
	
	CSplashWnd::ShowMessage("System Initialize...");
  	MBoard.Init();
	CSplashWnd::SetCheckOK();

    CSplashWnd::ShowMessage("I/O Card  Initialize...");
	IoInface.Init();
	//pio.Init();
	CSplashWnd::SetCheckOK();
	pio.Init();

	CSplashWnd::ShowMessage("Program   Initialize...");

	SysDialogBar.Create(CG_IDD_SYSDIALOGBAR, this);
	SysDialogBar.ShowWindow(SW_SHOW);
	//PrsProc.Init();
	//ToolProc.Init();
	TeachProc.Init();
	MarkProc.Init();
	//CommProc.Init();
	//ReceiveProc.Init();

	EFind.Init();
	DioDlg.ScreenCreate();
	Chart.ScreenCreate();
	Desc.ScreenCreate();
	
	//DlgScreen.ScreenCreate();
    ParaWindow.Create(IDD_PARA_WINDOW, this);
	ParaWindow.ShowWindow(SW_HIDE);

    TimeDlg.Create(IDD_TIMER_DLG, this);
	TimeDlg.ShowWindow(SW_HIDE);

	TestBar.Create(IDD_TEST_BAR, this);
    TestBar.ShowWindow(SW_HIDE);

	//SpankToolDlg.Create(IDD_SPANK_TOOL_IMG,this);
    //SpankToolDlg.ShowWindow(SW_HIDE);

	FileManager.Create(IDD_FILE_MANAGER_PAGE, this);
	FileManager.ShowWindow(SW_HIDE);
	
	FrameDlg.Create(IDD_DLG_FRAME_MONITOR, this);
    FrameDlg.ShowWindow(SW_HIDE);
    
	DebugDlg.Create(IDD_DEBUG, this);
	DebugDlg.ShowWindow(SW_HIDE);

	//ErrShootDlg.Create(IDD_DLG_ERR_SHOOT, this);
	//ErrShootDlg.ShowWindow(SW_HIDE);

	MarkRefer.Create(IDD_REFER_IMAGE, this);
	MarkRefer.ShowWindow(SW_SHOW);

	OcrRefer.Create(IDD_REFER_OCR_IMAGE, this);
	OcrRefer.ShowWindow(SW_SHOW);
	
	pErrShoot.Create(IDD_ERR_MSG, this);
	pErrShoot.ShowWindow(SW_SHOW);

	AutoTeachDlg.Create(IDD_MARK_AUTO_TEACH, this);
	AutoTeachDlg.ShowWindow(SW_SHOW);

	m_DlgOcrDataInfo.Create( IDD_OCR_DATA_INFO );
	m_DlgOcrDataInfo.ShowWindow( SW_SHOW );

	m_DlgMarkOcrDataInfo.Create( IDD_MARK_OCR_DATA_INFO );
	m_DlgMarkOcrDataInfo.ShowWindow( SW_SHOW );
//	BufClearDlg.Create(IDD_DLG_BUFCLR,this);
//	BufClearDlg.ShowWindow(SW_HIDE);

	//pErrSheet= new CDlgErrInfoSheet("Error Info Sheet",this);
	//pErrSheet->Create(this);
	//pErrSheet->ShowWindow(SW_HIDE);

    CSplashWnd::SetCheckOK();
	//::Sleep(100);
	
	MenuDlg.Create(IDD_MENU_DLG,this);
	MenuDlg.ShowWindow(SW_SHOW);

	SetTimer(0, 2000, NULL);

	// .mrk 파일을 읽는다. 
	SetTimer(2, 2500, NULL);

	// Job 파일을 읽는다. 

	SetTimer(3, 3000, NULL);

	MBoard.Insp1.SetOperationMode(-1);
	MBoard.Insp2.SetOperationMode(-1);
	Live_Step = 10;
	SetTimer(1002, 30, NULL);
   
//	SetTimer(1,10,NULL);//Data Check
	
	CSplashWnd::ShowMessage("Socket Initialize...");
	pFrame1->TimeDlg.SetTimerEnable(202,500);
	
	if(pFrame1->MBoard.bNoBoard)
		pFrame1->nOperationLevel = PROGRAMMER;		

	//pio.bPrsReady=Wconfig.bPrsAutoMode; 
	

	CSplashWnd::ShowMessage("Initial Complete.");
	CSplashWnd::HideSplashScreen();
	Resval.init();

	CHitsLightCtrl::GetInstance();//CHitsLightCtrl 인스턴스 호출
	pFrame1->IoInface.HitIOLightOnOff(0,true);
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
     // if(cs.hMenu!=NULL)
     //    {
     //       ::DestroyMenu(cs.hMenu);      // delete menu if loaded
      //       cs.hMenu = NULL;              // no menu for this window
      //   }

	  //cs.style &= ~(WS_BORDER |WS_DLGFRAME |WS_CAPTION); 
      cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
      //cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
	  cs.style &= ~FWS_ADDTOTITLE ;
	  //cs.style &= ~FWS_ADDTOTITLE ;

	  if(cs.hMenu!=NULL)
	  {
          ::DestroyMenu(cs.hMenu); // 메뉴를 삭제한다.
          cs.hMenu=NULL; // 메뉴를 사용하지 않음을 명시
     }
	 //SetWindowLong(m_hWnd,0,cs.)
     return CMDIFrameWnd::PreCreateWindow(cs);

  } 



/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers


BOOL CMainFrame::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CFrameWnd::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext);
}

BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
     return CreateClient (lpcs, NULL);

}


void CMainFrame::OnNcPaint() 
{
	// TODO: Add your message handler code here
	
	// Do not call CMDIFrameWnd::OnNcPaint() for painting messages
}


CRect CMainFrame::GetWindowSize()
{
    int Width=GetSystemMetrics(SM_CXSCREEN);
	int Height=GetSystemMetrics(SM_CYSCREEN);
	CRect r = CRect(0,0,Width,Height);
	//GetWindowRect(r);
	return r;
}

void CMainFrame::OnPara() 
{
	// TODO: Add your command handler code here
//    CErrorDlg dlgError;
	if(pFrame1->nOperationLevel == PROGRAMMER )
	{
		pFrame1->TestBar.ShowWindow(SW_SHOW);
		pFrame1->TestBar.SetFocus();
	}

	if(GetAccessAllMode())
	{	
		if(!Wconfig.ChkParameter[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
//		   dlgError.strMessage ="The access authority is not enough ";
// 		   dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
//		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		   return;
		}
	}
	ParaWindow.ShowWindow(SW_SHOW);
	ParaWindow.SetActiveWindow();

	//Jun's	// 메뉴버튼들 사용 금지.
//	MenuDlg.MenuEnable(4);

    /*if(pFrame1->pParaSheet==NULL)
	{
		  pFrame1->pParaSheet= new CParaSheet("Parameter Sheet",this,0,0);
		  pFrame1->pParaSheet->Create(this);//WS_SYSMENU | WS_POPUP | WS_CAPTION | DS_MODALFRAME  | WS_VISIBLE |WS_EX_CONTEXTHELP  );
	}
	else  
	{
		   pFrame1->pParaSheet->SetActiveWindow();	
		   pFrame1->pParaSheet->ShowWindow(SW_SHOW);
   	}*/
}

void CMainFrame::Init()
{
	//pParaSheet=NULL;

	nOperationLevel = OPERATOR ;
	theApp.LoadConfig();
}

void CMainFrame::OnDio() 
{
	// TODO: Add your command handler code here
//	CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
	
		if(!Wconfig.ChkDio[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 			dlgError.strMessage ="The access authority is not enough ";
// 		    dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
//		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		 return;
		}
	}
	DioDlg.ShowWindow(SW_SHOW);
	ParaWindow.SetActiveWindow();
}

void CMainFrame::OnExit() 
{
	// TODO: Add your command handler code here
	CString msg;
	
	//msg.Format("정말로 시스템을 종료하시겠읍니까?");
//	CErrorDlg dlgError;
	/*if(AutoProc.GetAutoMode())
	{
     dlgError.strTitle ="시스템 종료 문제";
	 //dlgError.strMessage ="현재 !!";
	 dlgError.strMessage1 ="Auto Mode에서는 종료를 할수가없읍니다.";
	 dlgError.IconNum =2;
	 dlgError.DoModal();
	 return;

	}*/

	if(GetAccessAllMode())
	{
		if(!Wconfig.ChkExit[nOperationLevel] )
		{
			//dlgError.strMessage ="접근권한 부족으로 ";
			//dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 			dlgError.strMessage ="The access authority is not enough ";
// 			dlgError.strMessage1 ="";
// 			dlgError.IconNum =1;
//			dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
			return;
		}
	}
	
	//dlgError.strTitle ="시스템 종료 ";
	//dlgError.strMessage ="정말로 !!";
	//dlgError.strMessage1 ="시스템을 종료하시겠읍니까?";
//     dlgError.strTitle ="Exit program";
// 	dlgError.strMessage ="Are you sure!";
// 	dlgError.strMessage1 ="You want to exit the program?";
//	dlgError.IconNum =2;

	if(AfxMessageBox( "Are you sure!\nYou want to exit the program?", MB_OKCANCEL )==IDOK)

//     if(dlgError.DoModal()==IDOK)	
	{
		MBoard.Insp1.SetOperationMode(-1);
		MBoard.Insp2.SetOperationMode(-1);

		//PrsVision의 마지막상태를 기억.
		//Wconfig.bPrsAutoMode = pio.bPrsReady;
		//Sleep(200);
			
		MBoard.FreeBoardMemory();

		DestroyWindow();
	}
}

void CMainFrame::OnAccount() 
{
	// TODO: Add your command handler code here
//	CErrorDlg dlgError;
	/*if(!Wconfig.ChkAccount[nOperationLevel] || GetAccessAllMode())
	{
       dlgError.strMessage ="접근권한 부족으로 ";
	   dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
	   dlgError.IconNum =1;
	   dlgError.DoModal();
	   return;
	}*/
	CLevelChange  dlg;
	dlg.DoModal();
}

#include "MMTimers.h"
CMMTimers timers(1);

void CMainFrame::OnTimer(UINT nIDEvent) 
{	
	DWORD dwThreadId;
	if( nIDEvent == 0 )
	{
		KillTimer(0);
		m_LotEnable = TRUE; 
		m_hCampain = CreateEvent(NULL,TRUE, FALSE,NULL); 
		m_hThread = CreateThread( 0, 0, WatchProc, this, 0, &dwThreadId );
	}

	if( nIDEvent == 2 )
	{
		KillTimer(2);

		timers.startTimer(1, false);
		if(FileManager.FileOpen(Wconfig.RecentFile))
		{
			if( pFrame1->FileManager.m_bNoMatchFile )    
				return;    // Match 파일이 없는 경우 AutoRun Mode 로 설정하지 않는다. 
			else
			{
				AutoProc.PreAutoRunStart();
				AutoProc.FinAutoRunStart();
				SysDialogBar.SetCurrentFileNum(Wconfig.DeviceNum);
			}
		}
		else
		{			
			AfxMessageBox("Data File Open Fail");
			return;
		}
	}
	///////////////////////////////////////////////////////////////////////////////////////////////
	// 프로그램 시작시 2초 간격으로 호출하여 레이저가 전송하여 주는 Job File을 읽는다.
	//  ==> 사용 정보 : Job Number, Lot Number, OCR Character
	///////////////////////////////////////////////////////////////////////////////////////////////
	if( nIDEvent == 3 ) 
	{
		LanInface.ReadJobFile();
		LanInface.M_ReadConfig();
	}
	if( nIDEvent == 1001 )
	{

	}
	if( nIDEvent == 5)
	{
		KillTimer(5);
		pFrame1->nOperationLevel = OPERATOR;
	}
	if( nIDEvent == 1002 )
	{
		switch(Live_Step)
		{
		case 10 :
				if ( MBoard.Insp1.GetOperationMode() == LIVEMODE && MBoard.Insp2.GetOperationMode() == LIVEMODE  )
					Live_Step = 20;
				else if(MBoard.Insp1.GetOperationMode() == LIVEMODE)
					Live_Step = 20;
				else if(MBoard.Insp2.GetOperationMode() == LIVEMODE)
					Live_Step = 40;
				
				break;

		case 20: 
				FinLiveIs = TRUE;
				pFrame1->MBoard.InternalImageRead(CN_FINAL);
				Live_Step = 30;
				break;
		case 30: 
			{
				if( FinLiveIs == FALSE )
				{
					if(MBoard.Insp2.GetOperationMode() == LIVEMODE)
						Live_Step = 40;
					else
						Live_Step = 60;
				}
				break;
			}

		case 40 :
				PreLiveIs = TRUE;
				pFrame1->MBoard.InternalImageRead(CN_PRE);
				Live_Step = 50;
				break;
		case 50:
			{
				if(  (PreLiveIs == FALSE) )
					Live_Step = 60;

				break;
			}

		case 60:
				Live_Step = 10;
				break;
		}
	}

	CMDIFrameWnd::OnTimer(nIDEvent);
}

void CMainFrame::OnAuto() 
{
	// TODO: Add your command handler code here
//	CErrorDlg dlgError;
    if(GetAccessAllMode())
	{
	 
		if(!Wconfig.ChkAutoRun[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
AfxMessageBox( "The access authority is not enough.", MB_OK );
			return;
		}
	}
	//AutoProc.AutoRunStart();
}

void CMainFrame::OnAutoStop() 
{
	// TODO: Add your command handler code here
//	CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
	
		if(!Wconfig.ChkAutoStop[nOperationLevel])
		{
           //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		 return;
		}
	}
	//AutoProc.AutoRunStop();
}
#include "MenuEdigDlg.h"
void CMainFrame::OnOption() 
{
	// TODO: Add your command handler code here
	/*if(pFrame1->pOptionSheet==NULL)
	{
		  //pFrame1->pOptionSheet= new COptionSheet("Option",this,0);
		  //pFrame1->pOptionSheet->Create(this);//WS_SYSMENU | WS_POPUP | WS_CAPTION | DS_MODALFRAME  | WS_VISIBLE |WS_EX_CONTEXTHELP  );
		  
	}
	
	else  
	{
		   //pFrame1->pOptionSheet->SetActiveWindow();	

	}*/
//	CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
	
	 if(!Wconfig.ChkOption[nOperationLevel])
	 {
       //dlgError.strMessage ="접근권한 부족으로 ";
	   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 	   dlgError.strMessage ="The access authority is not enough.";
// 	   dlgError.strMessage1 ="";
// 	   dlgError.IconNum =1;
// 	   dlgError.DoModal();
		 AfxMessageBox( "The access authority is not enough.", MB_OK );
	   return;
	 }
	}
    CMenuEdigDlg Dlg;
	Dlg.DoModal();
 
}

void CMainFrame::OnDryrun() 
{
	// TODO: Add your command handler code here
//	CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
		if(!Wconfig.ChkDryRun[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		 return;
		}
	}
}

void CMainFrame::OnDestroy() 
{
	CMDIFrameWnd::OnDestroy();
	
	// TODO: Add your message handler code here
	timers.stopTimer();
	TerminateThread( m_hThread, 0 );
}

void CMainFrame::OnFileManager() 
{
	// TODO: Add your command handler code here
//	CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
	
		if(!Wconfig.ChkFileManager[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		 return;
		}
	}
    
	
    FileManager.ShowWindow(SW_SHOW);
	FileManager.SetActiveWindow();
	
	// Jun's
	// 파일 매니져를 열고 난 다음에 오토런 스타트를 사용 할수 없게끔하는 조건.
	MenuDlg.MenuEnable(4);

}

bool CMainFrame::GetAccessAllMode()
{

	if(nOperationLevel== ADMIN ||  nOperationLevel== PROGRAMMER)
	{
		return false;
	}
	else 
	{
		return true;
	}

	return true;
}


bool CMainFrame::InletTestOk()
{
//    CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
	
		if(!Wconfig.ChkInTest[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		   return false;
		}
	}

	return true;
}


bool CMainFrame::InletTeachOk()
{
//    CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
		if(!Wconfig.ChkInTeach[nOperationLevel])
		{
		   //dlgError.strMessage  ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );

		   return false;
		}
	}

	return true;

}


bool CMainFrame::OutletTestOk()
{
//    CErrorDlg dlgError;
	if(GetAccessAllMode())
	{	
		if(!Wconfig.ChkOutTest[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
// 	
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		   return false;
		}
	}

	return true;
}

bool CMainFrame::OutletTeachOk()
{
//    CErrorDlg dlgError;
	if(GetAccessAllMode())
	{
		if(!Wconfig.ChkOutTeach[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
// 		   
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		   return false;
		}
	}

	return true;
}

void CMainFrame::CallPitchAdjDlg()
{	
    if(OutPitchAdjDlg == NULL)
	{
		OutPitchAdjDlg =new COutPitchAdjDlg(this);
		OutPitchAdjDlg->Cam =0;
		OutPitchAdjDlg->Create(IDD_OUTPITCH_ADJDLG, this);
		OutPitchAdjDlg->ShowWindow(SW_SHOW);	  
	}
	else  
	{
		OutPitchAdjDlg->ShowWindow(SW_SHOW);
		OutPitchAdjDlg->SetFocus();
	}
}

void CMainFrame::CallPitchAdjDlg1()
{
    if(InPitchAdjDlg == NULL)
	{
		InPitchAdjDlg =new COutPitchAdjDlg(this);
		InPitchAdjDlg->Cam =1;
		
		InPitchAdjDlg->Create(IDD_OUTPITCH_ADJDLG, this);
		InPitchAdjDlg->ShowWindow(SW_SHOW);	 
		InPitchAdjDlg->SetFocus();
	}
	else  
	{
		InPitchAdjDlg->ShowWindow(SW_SHOW);
		InPitchAdjDlg->SetFocus();
	}
}

void CMainFrame::CallEdgeBoxSizeDlg()
{	
    if(EdgeBoxSizeDlg == NULL)
	{
		EdgeBoxSizeDlg =new EDGE_BOXSIZE(this);
		EdgeBoxSizeDlg->Cam =1;

		EdgeBoxSizeDlg->Create(IDD_EDGE_BOXSIZE, this);
		EdgeBoxSizeDlg->ShowWindow(SW_SHOW);
		EdgeBoxSizeDlg->SetFocus();
	}
	else  
	{
		EdgeBoxSizeDlg->ShowWindow(SW_SHOW);
		EdgeBoxSizeDlg->SetFocus();
	}
}

void CMainFrame::CallEdgeBoxSizeDlg_Out()
{	
    if(OutEdgeBoxSizeDlg == NULL)
	{
		OutEdgeBoxSizeDlg =new EDGE_BOXSIZE(this);
		OutEdgeBoxSizeDlg->Cam =0;

		OutEdgeBoxSizeDlg->Create(IDD_EDGE_BOXSIZE, this);
		OutEdgeBoxSizeDlg->ShowWindow(SW_SHOW);
		OutEdgeBoxSizeDlg->SetFocus();
	}
	else  
	{
		OutEdgeBoxSizeDlg->ShowWindow(SW_SHOW);
		OutEdgeBoxSizeDlg->SetFocus();
	}
}


void CMainFrame::OnPreauto() 
{
	// TODO: Add your command handler code here
	
//	CErrorDlg dlgError;
    if(GetAccessAllMode())
	{
		if(!Wconfig.ChkAutoRun[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
//		   dlgError.IconNum =1;
//		   dlgError.DoModal();
		   AfxMessageBox( "The access authority is not enough.", MB_OK );

		 return;
		}
	}

	if(AutoProc.GetPreAutoMode())
	{
		pFrame1->AutoTeachDlg.UpdateData(FALSE);
	   AutoProc.PreAutoRunStop();
	}
	else 
	{
		if(AutoProc.GetFinAutoMode())
		{
//			pFrame1->AutoTeachDlg.m_ChkChrtLock = TRUE;
			pFrame1->AutoTeachDlg.UpdateData(FALSE);
		}

//		// Camera Idle	// DK
//		pFrame1->GigeCam.Idle(1);
//		pFrame1->MBoard.Insp2.SetOperationMode(-1);

		if( pFrame1->MBoard.Insp1.GetOperationMode()==LIVEMODE ||
			pFrame1->MBoard.Insp1.GetOperationMode()==CONTINUTESTMODE )
		{
			pFrame1->MBoard.Insp1.SetOperationMode(-1);
			pFrame1->IoInface.HitIOLightOnOff(0, false);
		}
		
		if( pFrame1->MBoard.Insp2.GetOperationMode()==LIVEMODE ||
			pFrame1->MBoard.Insp2.GetOperationMode()==CONTINUTESTMODE )
		{
			pFrame1->MBoard.Insp2.SetOperationMode(-1);
			pFrame1->IoInface.HitIOLightOnOff(1, false);
		}

		AutoProc.PreAutoRunStart();
		m_bLevelTimer = FALSE;	
	}

// 	if(pFrame1->MBoard.Insp2.nPreTrayInspNum == 1)
// 	{
// 		pFrame1->MBoard.Insp2.bEmpChk = TRUE;
// 		pFrame1->MBoard.Insp2.bPreEmpInsp = TRUE;
// 	}

	MBoard.Insp2.bPreEmpInsp = TRUE;

	if(MBoard.Insp2.bEmpChk == TRUE)
		MBoard.Insp2.nEmpCount = 0;
}

void CMainFrame::OnFinauto() 
{
	// TODO: Add your command handler code here
//	CErrorDlg dlgError;
    if(GetAccessAllMode())
	{
	 
		if(!Wconfig.ChkAutoRun[nOperationLevel])
		{
		   //dlgError.strMessage ="접근권한 부족으로 ";
		   //dlgError.strMessage1 ="기능을 수행 할 수가 없읍니다.";
// 		   dlgError.strMessage ="The access authority is not enough.";
// 	       dlgError.strMessage1 ="";
// 		   dlgError.IconNum =1;
// 		   dlgError.DoModal();
			AfxMessageBox( "The access authority is not enough.", MB_OK );
		 return;
		}
	}
	if(AutoProc.GetFinAutoMode())
	{
//		pFrame1->AutoTeachDlg.m_ChkChrtLock = FALSE;
		pFrame1->AutoTeachDlg.UpdateData(FALSE);
 		AutoProc.FinAutoRunStop();
	}
	else 
	{
		if(AutoProc.GetPreAutoMode())
		{
//			pFrame1->AutoTeachDlg.m_ChkChrtLock = TRUE;
			pFrame1->AutoTeachDlg.UpdateData(FALSE);
		}

//		// Camera Idle	// DK
//		pFrame1->GigeCam.Idle(0);
//		pFrame1->MBoard.Insp1.SetOperationMode(-1);	

		AutoProc.FinAutoRunStart();
		m_bLevelTimer = FALSE;
	}

	//pFrame1->MarkProc.bFinEmpInsp = TRUE;
	
}

ULONG WINAPI WatchProc(LPVOID lpData)
{
	CLanInterface * pLan = (CLanInterface *)lpData;
	CHITSView * pView = (CHITSView *)lpData;
	while(true)
	{
		WaitForSingleObject(pFrame1->m_hCampain,200);
	
		pLan->ReadJANGBIFile();
		pLan->ReadErrorFile(lpData);
	}
	return 0;
}

void CMainFrame::SetFinalAutoResult(BOOL bResult)
{
	m_bFinalAutoResult = bResult;
	SetTimer(1000,3000,NULL);

}

void CMainFrame::WriteLog(CString strMsg)
{
	m_pLogger->Info(strMsg);
	
	CString strDbg;
	strDbg.Format("[PGM] %s\n",strMsg);
	OutputDebugString(strDbg);
}

LRESULT CMainFrame::onMyMessage( WPARAM wParam, LPARAM lParam )
{
	if( (int)wParam == 0 )
	{
		MBoard.InternalImageRead(CN_FINAL);
	}
	else if ( (int)wParam == 1 )
	{
		MBoard.InternalImageRead(CN_PRE);
	}

	return 0;
}

BOOL CMainFrame::OpenFtpServer()
{
	CString sRemoteDir;

	BOOL bConnection = TRUE;

	CString strIP, strUser, strPass, strPath;
	strIP = theApp.MarkPkg.strIP;
	strUser = theApp.MarkPkg.strUser;
	strPass = theApp.MarkPkg.strPass;
	strPath = theApp.MarkPkg.strPath;

	if(m_pConnection != NULL)
	{
		m_pConnection->Close();
		delete m_pConnection;
		m_pConnection = NULL;
	}

	try
	{
		m_pConnection = m_Session.GetFtpConnection(strIP, strUser,strPass);
	}
	catch (CInternetException* e)
	{
		AfxMessageBox("FTP 접속 실패");
		m_pConnection = NULL;
		bConnection = FALSE;
	}

	if(m_pConnection != NULL)
	{
		//	AfxMessageBox("성공");
		m_pConnection->SetCurrentDirectory(strPath);
		m_pConnection->GetCurrentDirectory(sRemoteDir);
		bConnection = TRUE;
	}

	return bConnection;
}

BOOL CMainFrame::CloseFtpServer()
{
	if(m_pConnection != NULL)
	{
		m_pConnection->Close();
		delete m_pConnection;
		m_pConnection = NULL;
	}

	return TRUE;
} 