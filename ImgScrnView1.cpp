// HITSView.cpp : implementation of the CImgScrnView1 class
//

#include "stdafx.h"
#include "HITS.h"
#include "ChildFrm.h"
#include "HITSDoc.h"
#include "HITSView.h"
#include "ImgScrnView1.h"
#include "math.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView1
extern CMainFrame* pFrame1;
extern short ZoomScreen;
IMPLEMENT_DYNCREATE(CImgScrnView1, CHITSView)

BEGIN_MESSAGE_MAP(CImgScrnView1, CHITSView)
	//{{AFX_MSG_MAP(CImgScrnView1)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_SETCURSOR()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView1 construction/destruction

CImgScrnView1::CImgScrnView1()
{
	//{{AFX_DATA_INIT(CImgScrnView1)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// TODO: add construction code here
    ImgSizeX = IMAGE_X_SIZE_FINAL;
	ImgSizeY = IMAGE_Y_SIZE_FINAL;
	m_ZoomInMode=true;
	m_ZoomOutMode=false;
	Exlib.WIDTH = IMAGE_X_SIZE_FINAL;
	Exlib.HEIGHT = IMAGE_Y_SIZE_FINAL;
	SrtScale =0.15f; //0.48f //171128
    ScrScale =0.15f; //0.48f

	pChildFrame=NULL;
	NoNeedDisplay=true;
	ToolResultDisplay=true;
    BoxCnt=0;
    LineCnt=0;
	StrCnt=0;
	StrCnt2=0;
	PixCnt=0;
	bInspResult=-1;
	ZoomScale[0]=SrtScale;
	ZoomScale[1]=0.3f;//0.8f;
	ZoomScale[2]=0.45f;//1.0;
	ZoomScale[3]=0.6f;//1.3f;
	ZoomScale[4]=0.8f;
	ZoomScale[5]=1.0f;
	ZoomScale[6]=2.0f;
	ZoomScale[7]=4.0f;
	ZoomScale[8]=6.0f;
	ZoomScale[9]=10.0f;
	OldscaleIndex=0;
	TeachMode=false;
	bScreenMaximizeStatus=false;
    //TrackerPosConfirm(&theApp.BallInfo.FrontSmallBallQCTrack);
	 NetSet();
}

CImgScrnView1::~CImgScrnView1()
{
//	AfxMessageBox("CImgScrnView1");
}

void CImgScrnView1::DoDataExchange(CDataExchange* pDX)
{
	CHITSView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CImgScrnView1)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BOOL CImgScrnView1::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CHITSView::PreCreateWindow(cs);
}
CImgScrnView1* pImgScrnView_FIN=NULL;
void CImgScrnView1::OnInitialUpdate()
{
	CHITSView::OnInitialUpdate();
	int sx = ScrnWidth;
	int sy = ScrnHeight;
	pImgScrnView_FIN=this;



    //SetWindowPos(NULL,1,1,1024,768,SWP_SHOWWINDOW);
}

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView1 diagnostics

#ifdef _DEBUG
void CImgScrnView1::AssertValid() const
{
	CHITSView::AssertValid();
}

void CImgScrnView1::Dump(CDumpContext& dc) const
{
	CHITSView::Dump(dc);
}

CHITSDoc* CImgScrnView1::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CHITSDoc)));
	return (CHITSDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CImgScrnView1 message handlers


/////////////////////////////////////////////////////////////////////////////
// CImgScrnView1 message handlers

void CImgScrnView1::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
    if(bPixelLengthView)
	{
	  
		m_bDown = true;
       //realpoint=Exlib.GetRealPosition(point,pDoc1->scale,m_nHscrollPos,m_nVscrollPos);
	   m_StartPoint.x =point.x;//+m_edit_horz; 
	   m_StartPoint.y =point.y;//+m_edit_ondo0;
	  
	   m_OldPoint.x = point.x;//+m_edit_horz;
	   m_OldPoint.y = point.y;//+m_edit_ondo0;
      // m_OldPixelPoint=p;
       //ImageUpdate(); 
	   Invalidate(false);
	}
    CMyTracker* pTrack;
	if(pFrame1->TeachProc.GetCam0TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam0CurTeachTrack();
		RectTrackCheck(pTrack,point);
	}

	CPoint p =Exlib.GetRealPosition(point, ScrScale, m_nHscrollPos, m_nVscrollPos);
	
	if(pFrame1->TestBar.m_ChkBlack)    //Make Black
	{
		for(int i=p.x -pFrame1->TestBar.m_ValueOfBlack; i<p.x +pFrame1->TestBar.m_ValueOfBlack; i++)
		{
			for(int j=p.y -pFrame1->TestBar.m_ValueOfBlack; j<p.y +pFrame1->TestBar.m_ValueOfBlack; j++)
			{
				if( (i <=1) || (i >=(IMAGE_X_SIZE_FINAL -1)) 
					|| (j <=1) || (j >=(IMAGE_Y_SIZE_FINAL-1)) )    continue; 
				{
					pFrame1->MBoard.InspImg[IT_FINAL][i +j*IMAGE_X_SIZE_FINAL] =pFrame1->TestBar.m_GValueOfBlack; 		
				}
			}
		}
		
		ImageUpdate();
	}
     
	else if(pFrame1->TestBar.m_ChkWhite)    //Make White
	{
	    for(int i=p.x -pFrame1->TestBar.m_ValueOfWhite; i<p.x +pFrame1->TestBar.m_ValueOfWhite; i++)
		{
			for(int j=p.y -pFrame1->TestBar.m_ValueOfWhite; j<p.y +pFrame1->TestBar.m_ValueOfWhite; j++)
			{
				if( (i <=1) || (i >=(IMAGE_X_SIZE_FINAL -1)) 
					|| (j <=1) || (j >=(IMAGE_Y_SIZE_FINAL -1)) )    continue; 
				{
					pFrame1->MBoard.InspImg[IT_FINAL][i +j*IMAGE_X_SIZE_FINAL] =pFrame1->TestBar.m_GValueOfWhite; 	
				}
			}
		}
	    ImageUpdate();
	}

	CHITSView::OnLButtonDown(nFlags, point);
}

void CImgScrnView1::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
    ImageUpdate(NULL);
	//BgaGraphicDraw();
	DrawGraphic();
	//BgaGraphicDraw();
	if(bInspResult==1)    ResultDraw(true);
	else  if(bInspResult==0) ResultDraw(false);
	
	// Do not call CHITSView::OnPaint() for painting messages
}

void CImgScrnView1::ImageUpdate(BYTE *pImg)
{
    CClientDC dc(this);
    CPalette   *pOldPal;
	dc.SetMapMode(MM_TEXT);
	dc.SetWindowOrg(0, 0);
	dc.SetViewportOrg(srtposImgx, srtposImgy);
	int width  =int(IMAGE_X_SIZE_FINAL *ScrScale +0.5f);
	int Height =int(IMAGE_Y_SIZE_FINAL *ScrScale +0.5f);
	
	/*
	if(pFrame1->bABoard)
	{
		pOldPal = dc.SelectPalette(pFrame1->Board.GetPalette(), FALSE);	
	}
	else
	{
		pOldPal = dc.SelectPalette(pFrame1->MBoard.GetPalette(), FALSE);
	}
	*/

	pOldPal = dc.SelectPalette(pFrame1->MBoard.GetPalette(), FALSE);


	dc.RealizePalette();
	dc.SetStretchBltMode(COLORONCOLOR);

	BYTE* pSrc = NULL;
	
	//170216 , add if , 리절트차트 클릭시 오토인지 아닌지,에지검사인지 아닌지 판단.
	if(true == pFrame1->AutoProc.GetFinAutoMode())
	{
		if(pFrame1->MBoard.Insp1.RestoreTest == false)
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				pSrc = pFrame1->MBoard.InspImg[IT_FINAL];
			else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				pSrc = pFrame1->MBoard.InspImg[IT_FINAL_EDGE];
			else if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
				pSrc = pFrame1->MBoard.InspImg[IT_FINAL_CRACK];
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				pSrc = pFrame1->MBoard.InspImg[IT_FINAL];
			else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				pSrc = pFrame1->MBoard.InspImg[IT_FINAL_EDGE];
			else if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
				pSrc = pFrame1->MBoard.InspImg[IT_FINAL_CRACK];
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pSrc = pFrame1->MBoard.InspImg[IT_FINAL];
		else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			pSrc = pFrame1->MBoard.InspImg[IT_FINAL_EDGE];
		else if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
			pSrc = pFrame1->MBoard.InspImg[IT_FINAL_CRACK];
		
	}

	StretchDIBits(dc.GetSafeHdc(), 0, 0, width, Height, 0, 0, IMAGE_X_SIZE_FINAL
		, IMAGE_Y_SIZE_FINAL, pSrc, (LPBITMAPINFO)pFrame1->MBoard.lpbi1, DIB_RGB_COLORS/*DIB_PAL_COLORS*/, SRCCOPY);

	dc.SelectPalette(pOldPal, FALSE);
	
	
	if(pFrame1->TeachProc.GetCam0TeachMode())
	{
		pFrame1->TeachProc.ShowTracker(&dc, m_nHscrollPos, m_nVscrollPos, ScrScale, 0); 
	}
    
	if(pFrame1->MBoard.Insp1.GetOperationMode() == LIVEMODE)
		DrawScreenCross(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
}

void CImgScrnView1::SetDispImg(BYTE *pImg)
{
    int nWidth;
	int nHeight;
	register int j;
	//CPaintDC dc(this);
	if(!m_Dib.m_Bitmap)
	{
		//DispImg = NULL;
		TRACE("\nERROR: Current Dib is not Valid\n");
		return;
	}

	nWidth = ImgSizeX;
	nHeight =ImgSizeY;

	//DispImg = pDispImg;
	for(j=0 ; j<nHeight ; j++)
	{
		for(int i=nWidth-1 ; i>=0 ; i--)
		{
			//m_Dib.m_Bits[i+(nHeight-1-j)*nWidth] =RGB(pDispImg[i+j*nWidth], pDispImg[i+j*nWidth], pDispImg[i+j*nWidth]);//bRgbColor[pDispImg[i+j*nWidth]];// RGB(pDispImg[i+j*nWidth], pDispImg[i+j*nWidth], pDispImg[i+j*nWidth]);
			m_Dib.m_Bits[i+(nHeight-1-j)*nWidth] =bRgbColor[pImg[i+j*nWidth]];// RGB(pDispImg[i+j*nWidth], pDispImg[i+j*nWidth], pDispImg[i+j*nWidth]);

		}
	}
//	if(!pFrame1->AutoProc.GetAutoMode())   ImageUpdate(NULL);
}

void CImgScrnView1::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(Exlib.GetOverPosition(point,ScrScale,m_nHscrollPos,m_nVscrollPos)) 
		return ;
       	GrayValueDisplay(point);
	CHITSView::OnMouseMove(nFlags, point);
}
void CImgScrnView1::GrayValueDisplay(CPoint p)
{
    CPoint realpoint;
    CString str,msg;
    int xpos,ypos;
	realpoint=Exlib.GetRealPosition(p,ScrScale,m_nHscrollPos,m_nVscrollPos);
	xpos = (int)realpoint.x;
	ypos =(int)realpoint.y;
    BYTE val;
	if(xpos>=IMAGE_X_SIZE_FINAL || ypos>=IMAGE_Y_SIZE_FINAL) return;

	if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
		val= pFrame1->MBoard.InspImg[IT_FINAL][xpos+ypos*IMAGE_X_SIZE_FINAL];
	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		val= pFrame1->MBoard.InspImg[IT_FINAL_EDGE][xpos+ypos*IMAGE_X_SIZE_FINAL];
	else if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
		val= pFrame1->MBoard.InspImg[IT_FINAL_CRACK][xpos+ypos*IMAGE_X_SIZE_FINAL];

	str.Format("(%d,%d)=%d",xpos,ypos,val);
    if(pChildFrame !=NULL)
       pChildFrame->m_InfoBar.UpdateInfoMessage(str);
    //pChildFrame = CChildFrame*)
}


void CImgScrnView1::InspTimeDisplay(int inspTime)
{
	CString str;
	str.Format("Insp Time: %dms", inspTime);
    if(pChildFrame != NULL)    pChildFrame->m_InfoBar.UpdateInfoMessage(str);
}


void CImgScrnView1::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CString str;
	CPoint realStartpoint,realEndpoint;
	
   if(bPixelLengthView && m_bDown) // && !pDoc1->m_MarkLearn && !pDoc1->m_FindPkgOutline)
   {
		m_bDown = false;	
		CDC* pDC = GetDC();
		CPen pen, *oldpen;
		pen.CreatePen(PS_SOLID,1,F_LIGHTGREEN);
		oldpen = pDC->SelectObject(&pen);
   		pDC->MoveTo(m_StartPoint);//p는 마우스를 누른 지점이고 
		pDC->LineTo(point);//point는 마우스를 땐 지점이다. 
		m_EndPoint.x =point.x; //+m_edit_horz;
		m_EndPoint.y =point.y;// +m_edit_ondo0;
		pDC->SelectObject(oldpen);

		pen.DeleteObject();
		ReleaseDC(pDC);
		//ImageUpdate();
		
	    realStartpoint=Exlib.GetRealPosition(m_StartPoint,ScrScale,m_nHscrollPos,m_nVscrollPos);
	    realEndpoint=Exlib.GetRealPosition(m_EndPoint,ScrScale,m_nHscrollPos,m_nVscrollPos);
		 strPixelLength=_T("");
		strPixelLength.Format("dx=%.2f dy=%.2f",abs(realEndpoint.x-realStartpoint.x)*12,abs(realEndpoint.y-realStartpoint.y)*12);  
//		Cam0Caption.c_pixellength.SetText(str);
		//rPixelMsg= CRect(120,4,200,20); 
		//MessageDisplay(rPixelMsg,strPixelLength,RGB(248,245,211));
		pChildFrame->m_InfoBar.UpdateInfoMessage(strPixelLength);
	    PixelCrossDraw((short)m_StartPoint.x,(short)m_StartPoint.y,F_LIGHTGREEN);
		PixelCrossDraw((short)m_EndPoint.x,(short)m_EndPoint.y,F_LIGHTGREEN);
	}
	CHITSView::OnLButtonUp(nFlags, point);
}

void CImgScrnView1::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if(pFrame1->MBoard.Insp1.GetOperationMode()==LIVEMODE)
	{
		pFrame1->MBoard.Insp1.SetOperationMode(-1);
		pFrame1->IoInface.HitIOLightOnOff(0, false);
		pFrame1->FinLiveIs =FALSE;
	}
	else if(pFrame1->MBoard.Insp1.GetOperationMode()==CONTINUTESTMODE)
	{
		pFrame1->MBoard.Insp1.SetOperationMode(-1);
		pFrame1->IoInface.HitIOLightOnOff(0, false);
	}		
/*	
	else if(pFrame1->MBoard.Insp1.GetOperationMode()==(-1))
	{
	pFrame1->MBoard.Insp1.SetOperationMode(-1);
	}
*/

    if(pFrame1->TeachProc.GetCam0TeachMode())
	{
        pFrame1->TeachProc.Cam0SetTeachData(m_nHscrollPos,m_nVscrollPos,ScrScale);
	}

	CHITSView::OnRButtonDown(nFlags, point);
}


BOOL CImgScrnView1::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	CMyTracker* pTrack;
	if(pFrame1->TeachProc.GetCam0TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam0CurTeachTrack();
        if(pTrack !=NULL)
		{
		  if(pWnd == this && pTrack->SetCursor(this, nHitTest))
		  	 return TRUE;
		}
	}

	return CHITSView::OnSetCursor(pWnd, nHitTest, message);
}

void CImgScrnView1::GraphicReset()
{
    BoxCnt=0;
    LineCnt=0;
	memset(GStr,0,sizeof(_GSTR)*MAXGRAPHIC);
	StrCnt=0;
	StrCnt2=0;
	PixCnt=0;
	bInspResult=-1;
}


void CImgScrnView1::BgaGraphicDraw()
{
//    CPaintDC dc(this);
}

void CImgScrnView1::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos) 
{
	CHITSView::OnWindowPosChanging(lpwndpos);
	
	//if(lpwndpos->y<20) lpwndpos->y=20;
	// TODO: Add your message handler code here
}

void CImgScrnView1::Calibration()
{
}

bool CImgScrnView1::SetZoomTeachMode(int ZoomMode, int ScaleIndex)
{
	TeachMode=true;
	bZoomIn=true;
	bZoomIn=false;

	scaleIndex=ScaleIndex;
	ScrScale =ZoomScale[ScaleIndex];

	SetupScrollbars();
	m_nHscrollPos=0;
	m_nVscrollPos=0;
	m_nOldHScrlPos=0;
	m_nOldVScrlPos=0;
	SetViewPort();
	ImageUpdate();
	ScrollTrackMove();
	OnNcPaint();
	Invalidate(true);
	SendMessage(WM_VSCROLL,0,0);
	SendMessage(WM_HSCROLL,0,0);
	OnNcPaint();

//	TeachMode = false;

	return true;
}

void CImgScrnView1::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	ZoomScreen=0;
	CHITSView::OnLButtonDblClk(nFlags, point);
}

void CImgScrnView1::OnSize(UINT nType, int cx, int cy) 
{
	CHITSView::OnSize(nType, cx, cy);
	//CRect rt;
	//GetWindowRect( rt );
	////SrtScale = ScrScale = ZoomScale[0] = ((float)(rt.Width() - 30)/(float)IMAGE_X_SIZE_FINAL);
	//SrtScale = ZoomScale[0] = ((float)(rt.Height())/(float)IMAGE_Y_SIZE_FINAL);
	//
	//for( int i = 1; i < 10; i++ )
	//{
	//	ZoomScale[i] = ZoomScale[0]*( i + 1 );
	//}
		
	// TODO: Add your message handler code here
}

BOOL CImgScrnView1::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	ZoomScreen=0;

	ScreenToClient(&pt);
	
	return CHITSView::OnMouseWheel(nFlags, zDelta, pt);
}
