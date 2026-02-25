// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "HITS.h"

#include "ChildFrm.h"
#include "Scrn1ChildFrm.h"
#include "CaliDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL m_bEnableMenu;
/////////////////////////////////////////////////////////////////////////////
// CScrn1ChildFrm
extern short ZoomScreen ;
IMPLEMENT_DYNCREATE(CScrn1ChildFrame, CChildFrame)

BEGIN_MESSAGE_MAP(CScrn1ChildFrame, CChildFrame)
	//{{AFX_MSG_MAP(CScrn1ChildFrame)
	ON_WM_CREATE()
	ON_COMMAND(IDM_IMG_OPEN, OnImgOpen)
	ON_WM_TIMER()
	ON_COMMAND(IDM_IMG_SAVE, OnImgSave)
	ON_COMMAND(IDM_LIVE, OnLive)
	ON_COMMAND(IDM_TEACH, OnTeach)
	ON_COMMAND(IDM_TEACH_NOGRAB, OnTeachNograb)
	ON_COMMAND(IDM_OUT_OCR_TEACH, OnMarkOCRTeach)
	ON_COMMAND(IDM_OUT_OCR_TEACH_NOGRAB, OnMarkOCRTeachNograb)
	ON_COMMAND(IDM_TEST, OnTest)
	ON_COMMAND(IDM_TEST_CONT, OnTestCont)
	ON_COMMAND(IDM_TEST_NOGRAB, OnTestNograb)
	ON_COMMAND(IDM_CALIBRATION, OnCalibration)
	ON_WM_DESTROY()
	ON_COMMAND(IDM_OUTUNIT_TEACH, OnOutunitTeach)
	ON_COMMAND(IDM_OUTUNIT_TEACH_NOGRAB, OnOutunitTeachNograb)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction



CScrn1ChildFrame::CScrn1ChildFrame()
{
	// TODO: add member initialization code here
	strTitle = "Final Vision";
	strInfo = "";
	
	ImgIndex=0;
	ImgSelecting=0;
	
	//DataDlg=NULL;
}

CScrn1ChildFrame::~CScrn1ChildFrame()
{
//	AfxMessageBox("CScrn1ChildFrame");
  // m_font.DeleteObject();
}

BOOL CScrn1ChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
     cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
      //cs.style &= ~(WS_MAXIMIZEBOX |WS_MINIMIZEBOX |WS_SYSMENU); 
	  cs.style &= ~FWS_ADDTOTITLE ;

     return CChildFrame::PreCreateWindow(cs);

}
void CScrn1ChildFrame::StatusBarCreate(CString strfirstname, CString strsecname)
{

}



/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CScrn1ChildFrame::AssertValid() const
{
	CChildFrame::AssertValid();
}

void CScrn1ChildFrame::Dump(CDumpContext& dc) const
{
	CChildFrame::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers
int CScrn1ChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CChildFrame::OnCreate(lpCreateStruct) == -1)
		return -1;
	//pChildFrame =this; 
	// TODO: Add your specialized creation code here
	//SetWindowText("Screen1");
	//CRect rc;
	//SetWindowPos(NULL,100,112,590,512,SWP_SHOWWINDOW);	//Setting Position
	
	 CRect r=pFrame1->GetWindowSize();
	 WRect.left =1;
	 WRect.top =1;
	 WRect.right=1+r.Width()-r.Width()/3;
	 WRect.bottom=1+r.Height()-r.Height()/3;
	 
     //StatusBarCreate("Big Ball","Small Ball");
	 //pStatic->SetWindowText("0");
	 SetTimer(0,50,NULL);
	 return 0;
}

void CScrn1ChildFrame::TitleDisplay(CString str)
{
     SetWindowText(str);
}
BOOL CScrn1ChildFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	return CChildFrame::OnCreateClient(lpcs, pContext);
}

void CScrn1ChildFrame::ContextMenu()
{
	    
	    CRect r;
        GetWindowRect(r); 
		CPoint point(r.right,r.top+25);
        CMenu menu;
		VERIFY(menu.LoadMenu(IDR_MENU1));
        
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
		
		
		
	}
	else
	{
		ASSERT(pPopup != NULL);//Layout Teach
		int pos = FindMenuItem(pPopup, "Layout Teach");
		if (pos == -1)
			return;
		
		pPopup->RemoveMenu( pos, MF_BYPOSITION );
		
		
		
		
		//UINT nID = pPopup->GetMenuItemID(0);
		//UINT nPrev = submenu->EnableMenuItem(id, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
	}
	
	pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, pWndPopupOwner);
	DrawMenuBar();
}


void CScrn1ChildFrame::ZoomState(int state)
{
   ZoomScreen =0;
   if(state==2) 
   {
	   pImgScrnView_FIN->ZoomInOutandFit(2);
	   pFrame1->AutoProc.SetInitWindowPos();
   }
   if(state==0) pImgScrnView_FIN->ZoomInOutandFit(0);
   if(state==1) pImgScrnView_FIN->ZoomInOutandFit(1);   
   
}


void CScrn1ChildFrame::OnImgOpen() 
{
	// TODO: Add your command handler code here
	char fname[255];
	char  szFilter[] = "Files (*.bmp)|*.bmp |Bmp Files (*.bmp)|*.bmp|All Files (*.*)|*.*||";
	//CSingulationApp *App=(CSingulationApp*)AfxGetApp();
	CFileDialog dlg(TRUE,"","*.bmp",OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	if(dlg.DoModal()==IDOK){
//		strcpy_s(fname,dlg.GetFileName());
		strcpy_s(fname,dlg.GetPathName());
		short ftype = FindFileType(fname);
		if(!ftype)return;
		if(ftype==12)
		{
           LoadImage(fname,0);
		   pImgScrnView_FIN->GraphicReset();
		   pImgScrnView_FIN->Invalidate();

		}
	}
}

void CScrn1ChildFrame::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	KillTimer(0);
	if(pImgScrnView_FIN != NULL)
	{
		 pImgScrnView_FIN->pChildFrame = this;
		 CRect r=pFrame1->GetWindowSize();
   	     //SetWindowPos(NULL,1,36,350,673,SWP_SHOWWINDOW);
		 int sx,sy,dx,dy;
		 sx=Wconfig.Cam0PosRect.left;
	     sy=Wconfig.Cam0PosRect.top;

	     dx = Wconfig.Cam0PosRect.right-Wconfig.Cam0PosRect.left;
	     dy = Wconfig.Cam0PosRect.bottom-Wconfig.Cam0PosRect.top;

		if((dx)<30 || sx+dx<0 || sy+dy<0) 
		{
			sx=550;sy=550; dx=200; dy=200; 
		}
		SetWindowPos(NULL,sx,sy,dx,dy,SWP_SHOWWINDOW);

		pImgScrnView_FIN->ZoomInOutandFit(2);
		//ZoomState(2);    //All
	}

	else TRACE("pImgScrnView_FIN =NULL-CScrn1ChildFrame1-OnTimer");

	CChildFrame::OnTimer(nIDEvent);


}


void CScrn1ChildFrame::OnImgSave() 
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
		
		short ftype =FindFileType(fname);
		if(!ftype)    return;

		if(ftype == 12)
		{
           SaveImge(fname, 0);
		}
	}
}

BOOL CScrn1ChildFrame::PreTranslateMessage(MSG* pMsg) 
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



void CScrn1ChildFrame::OnLive() 
{
	// TODO: Add your command handler code here
	
//	if( pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp1.GetOperationMode() == CONTINUTESTMODE ||
//		pFrame1->MBoard.Insp1.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp1.GetOperationMode() == TEACHMODE )
//		return;

	pImgScrnView_FIN->GraphicReset();
	pFrame1->MBoard.Grab(0,LIVEMODE);
}


//Mark With Teach
void CScrn1ChildFrame::OnTeach() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->OutletTeachOk())    return;
	
	if( pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp1.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp1.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp1.GetOperationMode() == TEACHMODE )
		return;

	pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);	

	pFrame1->TeachProc.Cam0FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust0();

	pImgScrnView_FIN->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);

	pFrame1->TeachProc.bCam0TeachMode =true;
	// Juns	레이아웃 티칭을 하지 않는 조건.
	pFrame1->TeachProc.bUnitAreaTeach = false;
	pFrame1->TeachProc.bMarkOCRTeach = false;
	if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
	{
		pFrame1->TeachProc.bOutUnitEdgeTeach = true;
		pFrame1->m_nFinGrabType = Grab_Edge;
	}
	else
		pFrame1->m_nFinGrabType = Grab_Default;
	//////////////////////////////////////////////////////////////////////////////

	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(0, TEACHMODE);
}


//Mark Without Teach
void CScrn1ChildFrame::OnTeachNograb()
{
	// TODO: Add your command handler code here
	if(!pFrame1->OutletTeachOk())    return;
	
	pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);	

	pFrame1->TeachProc.Cam0FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust0();

	pImgScrnView_FIN->SetZoomTeachMode(USER_ZOOM_IN, 0);
	SetChangeScreen(MAGNIFICATION);

	pFrame1->TeachProc.bCam0TeachMode =true;
	
	// Juns	레이아웃 티칭을 하지 않는 조건.
	pFrame1->TeachProc.bUnitAreaTeach = false;
	pFrame1->TeachProc.bMarkOCRTeach = false;
	if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		pFrame1->TeachProc.bOutUnitEdgeTeach = true;
	//////////////////////////////////////////////////////////////////////////////

	pFrame1->MBoard.Insp1.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp1._OutletManualInsp();
	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
}

void CScrn1ChildFrame::OnMarkOCRTeach() 
{
	// TODO: Add your command handler code here
	
	pFrame1->m_nFinGrabType = Grab_Default;

	if(!pFrame1->OutletTeachOk())    return;
	
	if( pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp1.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp1.GetOperationMode() == TESTMODE )
		return;
	pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);	
	
	pFrame1->TeachProc.Cam0FlagInitial();
	
	pFrame1->TeachProc.TrackerPositionAdjust0();
	
	pImgScrnView_FIN->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);
	
	pFrame1->TeachProc.bCam0TeachMode =true;
	// Juns	레이아웃 티칭을 하지 않는 조건.
	pFrame1->TeachProc.bUnitAreaTeach = false;
	
	if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		pFrame1->TeachProc.bOutUnitEdgeTeach = false;
	
	pFrame1->TeachProc.bMarkOCRTeach = true;
	//////////////////////////////////////////////////////////////////////////////

	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(0, TEACHMODE);
}

void CScrn1ChildFrame::OnMarkOCRTeachNograb() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->OutletTeachOk())    return;
	
	pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);	
	
	pFrame1->TeachProc.Cam0FlagInitial();
	
	pFrame1->TeachProc.TrackerPositionAdjust0();
	
	pImgScrnView_FIN->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);
	
	pFrame1->TeachProc.bCam0TeachMode =true;
	
	// Juns	레이아웃 티칭을 하지 않는 조건.
	pFrame1->TeachProc.bUnitAreaTeach = false;
	
	if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		pFrame1->TeachProc.bOutUnitEdgeTeach = false;

	pFrame1->TeachProc.bMarkOCRTeach = true;
	//////////////////////////////////////////////////////////////////////////////

	pFrame1->MBoard.Insp1.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp1._OutletManualInsp();
	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
}


void CScrn1ChildFrame::OnTest() 
{
	// TODO: Add your command handler code here
	pFrame1->m_nFinGrabType = Grab_Edge;
	if(theApp.MarkPkg.bChkFinEdge == FALSE)
		pFrame1->m_nFinGrabType = Grab_Default;
	if(!pFrame1->OutletTestOk()) return;

	if( pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp1.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp1.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp1.GetOperationMode() == TEACHMODE )
		return;
	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(0,TESTMODE);
}

void CScrn1ChildFrame::OnTestCont() 
{
	if(!pFrame1->OutletTestOk()) return;

	if( pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp1.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp1.GetOperationMode() == TESTMODE || pFrame1->MBoard.Insp1.GetOperationMode() == TEACHMODE )
		return;

	pFrame1->m_nFinGrabType = Grab_Edge;
	if(theApp.MarkPkg.bChkFinEdge == FALSE)
		pFrame1->m_nFinGrabType = Grab_Default;

	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(0,CONTINUTESTMODE);
}

void CScrn1ChildFrame::OnTestNograb() 
{
	if( !pFrame1->OutletTestOk() )
		return;

	pFrame1->MBoard.Insp1.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp1.SetOperationMode(TESTMODE);
	pFrame1->MBoard.Insp1._OutletManualInsp();
	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
}

void CScrn1ChildFrame::OnCalibration() 
{
	// TODO: Add your command handler code here
	CCaliDlg CalDlg;
	CalDlg.Cam =0;
	CalDlg.DoModal();
}

void CScrn1ChildFrame::SetChangeScreen(int Mode)
{
	switch(Mode)
	{
	case REDUCTION:
		break;

	case NORMAL:
		//pImgScrnView_PRE->pChildFrame->ShowWindow(SW_SHOW);
		//pFrame1->pErrShoot.ShowWindow(SW_SHOW);
		pFrame1->Desc.DlgDesc1.ShowWindow(SW_SHOW);
	    pFrame1->Chart.DlgChart1.ShowWindow(SW_SHOW);
		pFrame1->Chart.DlgChart2.ShowWindow(SW_SHOW);
	    //pFrame1->Chart.DlgChart2.ShowWindow(SW_SHOW);
		pFrame1->MarkRefer.ShowWindow(SW_SHOW);
		pFrame1->OcrRefer.ShowWindow(SW_SHOW);
		pFrame1->AutoTeachDlg.ShowWindow(SW_SHOW);
		pFrame1->pErrShoot.ShowWindow(SW_SHOW);
		pFrame1->m_DlgOcrDataInfo.ShowWindow(SW_SHOW);
		pFrame1->m_DlgMarkOcrDataInfo.ShowWindow(SW_SHOW);
		//pImgScrnView_FIN->pChildFrame->GetWindowRect(&OldWRect1);
	   	pImgScrnView_FIN->ZoomInOutandFit(2);
		break;

	case MAGNIFICATION:
		pFrame1->pErrShoot.ShowWindow(SW_HIDE);
		//pImgScrnView_PRE->pChildFrame->ShowWindow(SW_HIDE);
		pFrame1->Desc.DlgDesc1.ShowWindow(SW_HIDE);
	    pFrame1->Chart.DlgChart1.ShowWindow(SW_HIDE);
		pFrame1->Chart.DlgChart2.ShowWindow(SW_HIDE);
		pFrame1->pErrShoot.ShowWindow(SW_HIDE);
	    //pFrame1->Chart.DlgChart2.ShowWindow(SW_HIDE);
	    pImgScrnView_PRE->pChildFrame->ShowWindow(SW_HIDE);
		pFrame1->MarkRefer.ShowWindow(SW_HIDE);
		pFrame1->OcrRefer.ShowWindow(SW_HIDE);
		pFrame1->AutoTeachDlg.ShowWindow(SW_HIDE);
		pFrame1->m_DlgOcrDataInfo.ShowWindow(SW_HIDE);
		pFrame1->m_DlgMarkOcrDataInfo.ShowWindow(SW_HIDE);
		pImgScrnView_PRE->pChildFrame->ShowWindow(SW_SHOW);
		//pImgScrnView3->pChildFrame->ShowWindow(SW_SHOW);
		SetWindowPos(NULL, 2, 36, 1278, 929, SWP_SHOWWINDOW);
		
		pImgScrnView_FIN->SetZoomTeachMode(0,1);
		break;
		
	default:
		break;
	}
}

void CScrn1ChildFrame::OnDestroy() 
{
	CChildFrame::OnDestroy();
	
	// TODO: Add your message handler code here
	CRect rect;
	GetWindowRect(rect);
	Wconfig.Cam0PosRect.left = rect.left;
	Wconfig.Cam0PosRect.top = rect.top;
	Wconfig.Cam0PosRect.right = rect.right;
	Wconfig.Cam0PosRect.bottom = rect.bottom;	
}

void CScrn1ChildFrame::OnOutunitTeach() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->OutletTeachOk())    return;

	if( pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE || pFrame1->MBoard.Insp1.GetOperationMode() == CONTINUTESTMODE ||
		pFrame1->MBoard.Insp1.GetOperationMode() == TESTMODE )
		return;
	pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);

	pFrame1->TeachProc.Cam0FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust0();

	pImgScrnView_FIN->SetZoomTeachMode(USER_ZOOM_IN, 1);
	SetChangeScreen(MAGNIFICATION);

	pFrame1->TeachProc.bCam0TeachMode =true;
	
	
	pFrame1->TeachProc.bUnitAreaTeach = true;
	//////////////////////////////////////////////////////////////////////////////
	
	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
	pFrame1->MBoard.Grab(0, TEACHMODE);	
}

void CScrn1ChildFrame::OnOutunitTeachNograb() 
{
	// TODO: Add your command handler code here
	if(!pFrame1->OutletTeachOk())    return;

	pFrame1->MBoard.Insp1.SetOperationMode(TEACHMODE);

	pFrame1->TeachProc.Cam0FlagInitial();

	pFrame1->TeachProc.TrackerPositionAdjust0();
	SetChangeScreen(MAGNIFICATION);

	pImgScrnView_FIN->SetZoomTeachMode(USER_ZOOM_IN, 1);

	pFrame1->TeachProc.bCam0TeachMode =true;
	
	pFrame1->TeachProc.bUnitAreaTeach = true;
	//////////////////////////////////////////////////////////////////////////////
	
	pFrame1->MBoard.Insp1.bWithOutGrab = TRUE;
	pFrame1->MBoard.Insp1._OutletManualInsp();
	pFrame1->MBoard.Insp1.bWithOutGrab = FALSE;
}

int CScrn1ChildFrame::FindMenuItem(CMenu *Menu, LPCTSTR MenuString)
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
