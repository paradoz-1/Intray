// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "HITS.h"

#include "ChildFrm.h"
#include "Scrn2ChildFrm.h"
#include "CaliDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
BOOL m_bEnableMenu = FALSE;
/////////////////////////////////////////////////////////////////////////////
// CScrn2ChildFrm
extern short ZoomScreen ;
IMPLEMENT_DYNCREATE(CScrn2ChildFrame, CChildFrame)

BEGIN_MESSAGE_MAP(CScrn2ChildFrame, CChildFrame)
	//{{AFX_MSG_MAP(CScrn2ChildFrame)
	ON_WM_CREATE()
	ON_COMMAND(IDM_IMG_OPEN, OnImgOpen)
	ON_COMMAND(IDM_IMG_SAVE, OnImgSave)
	ON_WM_TIMER()
	ON_COMMAND(IDM_LIVE, OnLive)
	ON_COMMAND(IDM_TEACH, OnTeach)
	ON_COMMAND(IDM_TEACH_NOGRAB, OnTeachNograb)
	ON_COMMAND(IDM_TEST, OnTest)
	ON_COMMAND(IDM_TEST_CONT, OnTestCont)
	ON_COMMAND(IDM_TEST_NOGRAB, OnTestNograb)
	ON_COMMAND(IDM_CALIBRATION, OnCalibration)
	ON_COMMAND(IDM_RESIZECHARACTER, OnResizeCharacter)	
	ON_WM_DESTROY()
	ON_COMMAND(IDM_INUNIT_TEACH, OnInunitTeach)
	ON_COMMAND(IDM_INUNIT_TEACH_NOGRAB, OnInunitTeachNograb)
	ON_COMMAND(IDM_MARK_TEACH, OnMarkTeach)
	ON_WM_KEYDOWN()
	ON_COMMAND(IDM_MARK_TEACH_REAL, OnMarkTeachReal)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_MSG_MENU_ONE,  OnMSGMenu)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction
LRESULT CScrn2ChildFrame::OnMSGMenu(WPARAM wParam, LPARAM lClient)
{

	/*
	
	CMenu menu;
	VERIFY(menu.LoadMenu(IDR_MENU2));
	CMenu* pPopup = menu.GetSubMenu(0);
	
	ASSERT(pPopup != NULL);
	pPopup->EnableMenuItem(IDM_INUNIT_TEACH, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
	*/
	if(wParam)
	{
		m_bEnableMenu = TRUE;
	}
	else
	{
		m_bEnableMenu = FALSE;
	}
	


 
	return 0;
}
CScrn2ChildFrame::CScrn2ChildFrame()
{
	// TODO: add member initialization code here
	strTitle = "Pre Vision";
	strInfo = "";

}

CScrn2ChildFrame::~CScrn2ChildFrame()
{
   //m_font.DeleteObject();
//	AfxMessageBox("CScrn2ChildFrame");
}

BOOL CScrn2ChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
    cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
      //cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
	  cs.style &= ~FWS_ADDTOTITLE ;
     return CChildFrame::PreCreateWindow(cs);

}

void CScrn2ChildFrame::SetCurrentImg(BYTE* dstImg,BYTE* srcImg)
{
    //  memcpy(dstImg,srcImg,IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);
	//  pImgScrnView_PRE->SetDispImg(dstImg);
	  
}


/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CScrn2ChildFrame::AssertValid() const
{
	CChildFrame::AssertValid();
}

void CScrn2ChildFrame::Dump(CDumpContext& dc) const
{
	CChildFrame::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers
int CScrn2ChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CChildFrame::OnCreate(lpCreateStruct) == -1)
		return -1;
	 CRect r=pFrame1->GetWindowSize();
 	 SetTimer(0,50,NULL);
     return 0;
}

void CScrn2ChildFrame::TitleDisplay(CString str)
{
     SetWindowText(str);
}

void CScrn2ChildFrame::ContextMenu()
{
	CRect r;
	GetWindowRect(r); 
	CPoint point(r.right,r.top+25);
	CMenu menu;
	VERIFY(menu.LoadMenu(IDR_MENU2));
	
	CMenu* pPopup = menu.GetSubMenu(0);
	ASSERT(pPopup != NULL);
	CWnd* pWndPopupOwner = this;
	
	while (pWndPopupOwner->GetStyle() & WS_CHILD)
		pWndPopupOwner = pWndPopupOwner->GetParent();
	//        pView1->CheckMenuItem(1,MF_CHECKED | MF_BYPOSITION);
	//pView1->CheckPopupMenuStatuc(pPopup,0);
	//pDoc1->DlgVisNum=0;
	//if(!pDoc1->bTeachMode1)
	if( m_bEnableMenu )
	{			
		
		//CMenu
		ASSERT(pPopup != NULL);//Layout Teach
		int pos = FindMenuItem(pPopup, "Layout Teach");
		if (pos == -1)
			return;
			/*CMenu* submenu = pPopup->GetSubMenu(pos);
			pos = FindMenuItem(submenu, "Layout teach with Image Grab");
			UINT id = submenu->GetMenuItemID(pos);
		submenu->RemoveMenu( pos, MF_BYPOSITION );*/
	//	pPopup->InsertMenu(pos, MF_BYPOSITION, NULL,"&Close");
		//	pPopup->RemoveMenu( pos, MF_BYPOSITION );
		
		
	}
	else
	{
		ASSERT(pPopup != NULL);//Layout Teach
		int pos = FindMenuItem(pPopup, "Layout Teach");
		if (pos == -1)
			return;
			/*CMenu* submenu = pPopup->GetSubMenu(pos);
			pos = FindMenuItem(submenu, "Layout teach with Image Grab");
			UINT id = submenu->GetMenuItemID(pos);
		submenu->RemoveMenu( pos, MF_BYPOSITION );*/
		pPopup->RemoveMenu( pos, MF_BYPOSITION );
		
		
		
		
		//UINT nID = pPopup->GetMenuItemID(0);
		//UINT nPrev = submenu->EnableMenuItem(id, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
	}
	
	pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, pWndPopupOwner);
	DrawMenuBar();
}


void CScrn2ChildFrame::ZoomState(int state)
{
   ZoomScreen =1;
   if(state==2) 
   {
	   pImgScrnView_PRE->ZoomInOutandFit(2);
	   pFrame1->AutoProc.SetInitWindowPos();
   }
   if(state==0) pImgScrnView_PRE->ZoomInOutandFit(0);
   if(state==1) pImgScrnView_PRE->ZoomInOutandFit(1);   
}


void CScrn2ChildFrame::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	KillTimer(0);
	if(pImgScrnView_PRE != NULL)
	{
		 pImgScrnView_PRE->pChildFrame = this;
		 CRect r=pFrame1->GetWindowSize();
   	     //SetWindowPos(NULL,1,36,350,673,SWP_SHOWWINDOW);
		 int sx,sy,dx,dy;
		 sx=Wconfig.Cam1PosRect.left;
	     sy=Wconfig.Cam1PosRect.top;

	     dx = Wconfig.Cam1PosRect.right-Wconfig.Cam1PosRect.left;
	     dy = Wconfig.Cam1PosRect.bottom-Wconfig.Cam1PosRect.top;

		if((dx)<30 || sx+dx<0 || sy+dy<0) 
		{
			sx=550;sy=550; dx=200; dy=200; 
		}
		SetWindowPos(NULL,sx,sy,dx,dy,SWP_SHOWWINDOW);

		pImgScrnView_PRE->SetupScrollbars();
		//ZoomState(2);    //All
	}

	else TRACE("pImgScrnView_FIN =NULL-CScrn1ChildFrame1-OnTimer");
			


	CChildFrame::OnTimer(nIDEvent);

}


void CScrn2ChildFrame::StatusBarCreate(CString strfirstname, CString strsecname)
{
   
}

void CScrn2ChildFrame::OnImgOpen() 
{
	// TODO: Add your command handler code here
	char fname[255];
	char  szFilter[] = "Files (*.bmp)|*.bmp |Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	//CSingulationApp *App=(CSingulationApp*)AfxGetApp();
	CFileDialog dlg(TRUE,"","*.bmp",OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);

	CString str;
	if(dlg.DoModal()==IDOK){
//		strcpy_s(fname,dlg.GetFileName());
		strcpy_s(fname,dlg.GetPathName());
//		str.Format(
//		dlg.GetPathName;
		short ftype = FindFileType(fname);
		if(!ftype)return;
		if(ftype==12)
		{
           LoadImage(fname,1);
		   pImgScrnView_PRE->GraphicReset();
		   pImgScrnView_PRE->Invalidate();
		}
	}
}

void CScrn2ChildFrame::OnImgSave()
{
	// TODO: Add your command handler code here
	char fname[255];
	char  szFilter[] = "Files (*.bmp)|*.bmp |Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	//CSingulationApp *App=(CSingulationApp*)AfxGetApp();
	CFileDialog dlg(false,"","*.bmp",OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);

	if(dlg.DoModal() == IDOK)
	{
		//strcpy(fname, dlg.GetFileName());
		strcpy_s(fname, dlg.GetPathName());
		
		short ftype = FindFileType(fname);
		
		if(!ftype)    return;
		
		if(ftype == 12)
		{
           SaveImge(fname, CN_PRE);
		}
	}
}


BOOL CScrn2ChildFrame::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(GetKeyState(VK_MENU) <0 || GetKeyState(VK_CONTROL)<0)
	{
		if(pMsg->wParam == VK_F4) return TRUE;
	}
	
	if(pMsg->wParam ==VK_ESCAPE || pMsg->wParam ==VK_RETURN)
		return true;

	return CChildFrame::PreTranslateMessage(pMsg);
}

void CScrn2ChildFrame::OnLive() 
{
	// TODO: Add your command handler code here
// 	if( pFrame1->MBoard.Insp2.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp2.GetOperationMode() == CONTINUTESTMODE ||
// 		pFrame1->MBoard.Insp2.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp2.GetOperationMode() == TEACHMODE )
// 		return;

	pImgScrnView_PRE->GraphicReset();
	pFrame1->MBoard.Grab(1,LIVEMODE);	
}


void CScrn2ChildFrame::OnTeach() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->InletTeachOk())    return;

	if( pFrame1->MBoard.Insp2.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp2.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp2.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp2.GetOperationMode() == TEACHMODE )
		return;

	pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);
	
	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();    //Inlet Tracker Setting

	pImgScrnView_PRE->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);
 	pFrame1->TeachProc.bCam1TeachMode =true;
	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
	{
		pFrame1->TeachProc.bInUnitAreaTeach = false;

		if( theApp.MarkPkg.ChkPin1Insp )
		{
			pFrame1->TeachProc.bOcrAreaTeach	= false;
	    	pFrame1->TeachProc.bIdAreaTeach = true;

		}
		else
		{
			pFrame1->TeachProc.bOcrAreaTeach	= true;
	    	pFrame1->TeachProc.bIdAreaTeach = false;

		}

		pFrame1->TeachProc.bInMarkAreaTeach = false;
		pFrame1->TeachProc.bInTHRES = false;
	}
	else
	{
		pFrame1->TeachProc.bInUnitEdgeTeach = true;
	}

	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(CN_PRE, TEACHMODE);
}


void CScrn2ChildFrame::OnTeachNograb() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->InletTeachOk())    return;
	
	pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);
	
	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();    //Inlet Tracker Setting
    
	pImgScrnView_PRE->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);
	pFrame1->TeachProc.bCam1TeachMode =true;

	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
	{

		pFrame1->TeachProc.bInUnitAreaTeach = false;

		if( theApp.MarkPkg.ChkPin1Insp )
		{
			pFrame1->TeachProc.bOcrAreaTeach	= false;
			pFrame1->TeachProc.bIdAreaTeach = true;

		}
		else
		{
			pFrame1->TeachProc.bOcrAreaTeach	= true;
			pFrame1->TeachProc.bIdAreaTeach = false;

		}

		pFrame1->TeachProc.bInMarkAreaTeach = false;
		pFrame1->TeachProc.bInTHRES = false;
	}
	else
	{
		pFrame1->TeachProc.bInUnitEdgeTeach = true;
	}

	pFrame1->MBoard.Insp2.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp2._InletManualInsp();
	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
}


void CScrn2ChildFrame::OnTest() 
{
	
	// TODO: Add your command handler code here
	if(!pFrame1->InletTestOk()) return;
	//pFrame1->pio.SignalOutput(_OIN_BOT_LIGHT);
	//Sleep(50);

	if( pFrame1->MBoard.Insp2.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp2.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp2.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp2.GetOperationMode() == TEACHMODE )
		return;
	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
	pFrame1->MBoard.Insp2.SetOperationMode(TESTMODE);
	pFrame1->MBoard.Grab(1,TESTMODE);
}

void CScrn2ChildFrame::OnTestCont() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->InletTestOk()) return;

	if( pFrame1->MBoard.Insp2.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp2.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp2.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp2.GetOperationMode() == TEACHMODE )
		return;

	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(1,CONTINUTESTMODE);		
}


void CScrn2ChildFrame::OnTestNograb() 
{	
	if( !pFrame1->InletTestOk() )
		return;

	pFrame1->MBoard.Insp2.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp2.SetOperationMode(TESTMODE);
	pFrame1->MBoard.Insp2._InletManualInsp();		
	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
}


void CScrn2ChildFrame::OnCalibration() 
{
	// TODO: Add your command handler code here
	CCaliDlg CalDlg;
	CalDlg.Cam=1;
	CalDlg.DoModal();
}



void CScrn2ChildFrame::OnResizeCharacter() 
{
	pFrame1->MBoard.Insp2.SetOperationMode(OCRCHARSIZEMODE);		

	pFrame1->TeachProc.Cam1FlagInitial();
	pFrame1->TeachProc.TrackerPositionAdjust1();    
	pImgScrnView_PRE->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);

	pFrame1->TeachProc.bCam1TeachMode = true;
	
	pFrame1->MBoard.Insp2._InletManualInsp();
}

/*void CScrn2ChildFrame::SetChangeScreen(bool bShow)
{
    if(bShow)
	{
		pFrame1->Desc.DlgDesc1.ShowWindow(SW_HIDE);
	    pFrame1->Chart.DlgChart1.ShowWindow(SW_HIDE);
	    pFrame1->Chart.DlgChart2.ShowWindow(SW_HIDE);
	    pImgScrnView_FIN->pChildFrame->ShowWindow(SW_HIDE);
		pFrame1->MarkRefer.ShowWindow(SW_HIDE);
		pFrame1->AutoTeachDlg.ShowWindow(SW_HIDE);
		GetWindowRect(&OldWRect);
		SetWindowPos(NULL,1,36,700,660,SWP_SHOWWINDOW);
		
		//pFrame1->MarkRefer.SetWindowPos(NULL,700,36,OldReferRect.Width(),OldReferRect.Height(),SWP_SHOWWINDOW);
		pImgScrnView_PRE->SetZoomTeachMode();
	}
	else
	{   
		SetWindowPos(NULL,OldWRect.left,OldWRect.top,OldWRect.Width(),OldWRect.Height(),SWP_SHOWWINDOW);
      	pFrame1->Desc.DlgDesc1.ShowWindow(SW_SHOW);
	    pFrame1->Chart.DlgChart1.ShowWindow(SW_SHOW);
	    pFrame1->Chart.DlgChart2.ShowWindow(SW_SHOW);
	    pImgScrnView_FIN->pChildFrame->ShowWindow(SW_SHOW);
		pFrame1->MarkRefer.ShowWindow(SW_SHOW);
		pFrame1->AutoTeachDlg.ShowWindow(SW_SHOW);
		pImgScrnView_PRE->ZoomInOutandFit(2);
       
	}

}*/


void CScrn2ChildFrame::OnDestroy() 
{
	CChildFrame::OnDestroy();
	
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);
	Wconfig.Cam1PosRect.left = rect.left;
	Wconfig.Cam1PosRect.top = rect.top;
	Wconfig.Cam1PosRect.right = rect.right;
	Wconfig.Cam1PosRect.bottom = rect.bottom;	
}


void CScrn2ChildFrame::SetChangeScreen(int Mode)
{
	switch(Mode)
	{
	case REDUCTION:

		break;

	case NORMAL:
		//pFrame1->pErrShoot.ShowWindow(SW_SHOW);
		pImgScrnView_FIN->pChildFrame->ShowWindow(SW_SHOW);
		pFrame1->Desc.DlgDesc1.ShowWindow(SW_SHOW);
	    pFrame1->Chart.DlgChart1.ShowWindow(SW_SHOW);
	    pFrame1->Chart.DlgChart2.ShowWindow(SW_SHOW);
		pFrame1->MarkRefer.ShowWindow(SW_SHOW);
		pFrame1->OcrRefer.ShowWindow(SW_SHOW);
		pFrame1->AutoTeachDlg.ShowWindow(SW_SHOW);
		pFrame1->pErrShoot.ShowWindow(SW_SHOW);
		pFrame1->m_DlgOcrDataInfo.ShowWindow(SW_SHOW);
		pFrame1->m_DlgMarkOcrDataInfo.ShowWindow(SW_SHOW);
		pImgScrnView_PRE->ZoomInOutandFit(2);
		break;

	case MAGNIFICATION:
		pFrame1->pErrShoot.ShowWindow(SW_HIDE);
		pFrame1->Desc.DlgDesc1.ShowWindow(SW_HIDE);
	    pFrame1->Chart.DlgChart1.ShowWindow(SW_HIDE);
		pFrame1->Chart.DlgChart2.ShowWindow(SW_HIDE);
		pFrame1->pErrShoot.ShowWindow(SW_HIDE);
	    //pFrame1->Chart.DlgChart2.ShowWindow(SW_HIDE);
	    //pImgScrnView_FIN->pChildFrame->ShowWindow(SW_HIDE);
		pFrame1->MarkRefer.ShowWindow(SW_HIDE);
		pFrame1->OcrRefer.ShowWindow(SW_HIDE);
		pFrame1->AutoTeachDlg.ShowWindow(SW_HIDE);
		pFrame1->m_DlgOcrDataInfo.ShowWindow(SW_HIDE);
		pFrame1->m_DlgMarkOcrDataInfo.ShowWindow(SW_HIDE);
		pImgScrnView_FIN->pChildFrame->ShowWindow(SW_SHOW);
		//pImgScrnView3->pChildFrame->ShowWindow(SW_SHOW);
		SetWindowPos(NULL, 2, 36, 1278, 929, SWP_SHOWWINDOW);
		pImgScrnView_PRE->SetZoomTeachMode(0,1);
		break;
		
	default:
		break;
	}
}

void CScrn2ChildFrame::OnInunitTeach() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->InletTeachOk())    return;

	if( pFrame1->MBoard.Insp2.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp2.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp2.GetOperationMode() == TESTMODE )
		return;
	pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);

	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();    //Inlet Tracker Setting

	pImgScrnView_PRE->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);
    
	
	pFrame1->TeachProc.bCam1TeachMode =true;
	

	pFrame1->TeachProc.bInUnitAreaTeach = true;
	pFrame1->TeachProc.bIdAreaTeach =false;
	pFrame1->TeachProc.bInMarkAreaTeach = false;
	pFrame1->TeachProc.bInTHRES = false;

	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(CN_PRE, TEACHMODE);
}


void CScrn2ChildFrame::OnInunitTeachNograb() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->InletTeachOk())    return;
	
	pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);	

	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();    //Inlet Tracker Setting
    
	pImgScrnView_PRE->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);

	pFrame1->TeachProc.bCam1TeachMode =true;

	pFrame1->TeachProc.bInUnitAreaTeach = true;
	pFrame1->TeachProc.bIdAreaTeach =false;
	pFrame1->TeachProc.bInMarkAreaTeach = false;
	pFrame1->TeachProc.bInTHRES = false;
	//////////////////////////////////////////////////////////////////////////////

	pFrame1->MBoard.Insp2.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp2._InletManualInsp();	
	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
}

void CScrn2ChildFrame::OnMarkTeach() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->InletTeachOk())    return;
	
	pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);

	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();    //Inlet Tracker Setting
    
	pImgScrnView_PRE->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);
	pFrame1->TeachProc.bCam1TeachMode =true;


	pFrame1->TeachProc.bInUnitAreaTeach = false;
	pFrame1->TeachProc.bIdAreaTeach =false;
	pFrame1->TeachProc.bInMarkAreaTeach = true;
	pFrame1->TeachProc.bInTHRES = false;
	//////////////////////////////////////////////////////////////////////////////

	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(CN_PRE, TEACHMODE);
}

void CScrn2ChildFrame::OnMarkTeachReal() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->InletTeachOk())    return;
	
	pFrame1->MBoard.Insp2.SetOperationMode(TEACHMODE);	

	pFrame1->TeachProc.Cam1FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust1();    //Inlet Tracker Setting
    
	pImgScrnView_PRE->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);
	pFrame1->TeachProc.bCam1TeachMode =true;


	pFrame1->TeachProc.bInUnitAreaTeach = false;
	pFrame1->TeachProc.bIdAreaTeach =false;
	pFrame1->TeachProc.bInMarkAreaTeach = true;
	pFrame1->TeachProc.bInTHRES = false;
	//////////////////////////////////////////////////////////////////////////////

	pFrame1->MBoard.Insp2.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp2._InletManualInsp();	
	pFrame1->MBoard.Insp2.bWithOutGrab = FALSE;
}

int CScrn2ChildFrame::FindMenuItem(CMenu *Menu, LPCTSTR MenuString)
{
   ASSERT(Menu);
   ASSERT(::IsMenu(Menu->GetSafeHmenu()));

   int count = Menu->GetMenuItemCount();
   for (int i = 0; i < count; i++)
   {
      CString str;
      if (Menu->GetMenuString(i, str, MF_BYPOSITION) &&
         (strcmp(str, MenuString) == 0))
         return i;
   }

   return -1;
}
