// HITSView.cpp : implementation of the CHITSView class
//

#include "stdafx.h"
#include "HITS.h"

#include "HITSDoc.h"
#include "HITSView.h"
#include "DemoPopupDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#define HORZ_PTS 4
#define VERT_PTS 4
/////////////////////////////////////////////////////////////////////////////
// CHITSView
short ZoomScreen=0;
extern int m_nFocus;
extern int m_File_Remove;
extern int m_nFocusold;
extern CString str_BackUp;


IMPLEMENT_DYNCREATE(CHITSView, CFormView)

BEGIN_MESSAGE_MAP(CHITSView, CFormView)
	//{{AFX_MSG_MAP(CHITSView)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOUSEMOVE()
	ON_WM_VSCROLL()
	ON_WM_HSCROLL()
	ON_WM_SETCURSOR()
	ON_WM_PAINT()
	ON_WM_WINDOWPOSCHANGED()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_WM_CREATE()
	ON_WM_DESTROY()
    ON_MESSAGE(NET_MSG_ACCEPT,  OnMsgAccept)            // 소켓 연결
	ON_MESSAGE(NET_MSG_CLOSE,   OnMsgClose)             // 소켓 해제
	ON_MESSAGE(NET_MSG_RECEIVE, OnMsgReceive)           // 소켓으로 부터 수신되는 데이터
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_MSG_POPUP,  OnSendPOPUP)		// Client 소켓 연결
	ON_WM_MOUSEHWHEEL()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHITSView construction/destruction
LRESULT CHITSView::OnSendPOPUP(WPARAM wParam, LPARAM lClient)
{
	CHITSApp * pApp = (CHITSApp *)AfxGetApp();
	CreatePopup(AS_CENTER);
	return 0;
}

CHITSView::CHITSView()
	: CFormView(CHITSView::IDD)
{
	//{{AFX_DATA_INIT(CHITSView)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// TODO: add construction code here
    ImgSizeX =1024;//IMAGE_X_SIZE_FINAL;
	ImgSizeY =768;//IMAGE_Y_SIZE_FINAL;
	ScrScale =1.0;
	m_nHscrollPos=0;
	m_nVscrollPos=0;
	m_nOldHScrlPos=m_nOldVScrlPos=0;
	m_nVscrollMax=m_nHscrollMax=0;
    srtposImgx=srtposImgy=0;
	m_bDown=false;
	scaleIndex=0;
	ScaleArray=0.0;
	SrtScale=0.6f;
	pBaseImage=NULL;
	InspImg=NULL;
	pDib=NULL;
	m_pBitmapInfo=NULL;
	 for(int i=0; i<256; i++)
		bRgbColor[i] =i*65793;
	bPixelLengthView=0;

	m_bHeightChanged=false;
	m_bWidthChanged=false;

	m_BluePen.CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
	m_GreenPen.CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
    m_RedPen.CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	NoNeedDisplay=true;
	ToolResultDisplay=false;
	bInspResult=-1;
	bUseGridBallMap=false;
	//memset(G_Phic,0,sizeof(G_Phic));
    BoxCnt=0;
    LineCnt=0;
	StrCnt=0;
	PixCnt=0;
	m_hBrush = ::CreateSolidBrush(RGB(54,54,54));

    
}



CHITSView::~CHITSView()
{	
//	AfxMessageBox("CHITSView");

	delete[] m_pBitmapInfo;
	m_pBitmapInfo=NULL;

	delete pDib;
	pDib=NULL;

	delete pBaseImage;
	m_BluePen.DeleteObject();
	m_RedPen.DeleteObject();
	m_GreenPen.DeleteObject();
//	CloseHandle(m_hThread);		

}
void CHITSView::NetSet()
{
//	CSH1Doc* pDoc = CSH1Doc::GetPtr();
    static BOOL IsSet = FALSE;									// 설정이 되었는지 검사하는 변수 
    CString IPStr;
    CString Temp;
	Temp.Format(_T("9001"));
    if(FALSE == IsSet)							// 설정이 되어 있지 않을 경우 
    {
	//	if(m_pNetWallTalk == NULL)
		{
        
			m_pNetWallTalk = new CNetWallTalk(TRUE, 9001);
			
			m_pNetWallTalk->Create(this);
			IsSet = TRUE;                
		}// 설정이 되어진것으로 셋팅을 한다.

    }
    else										// 설정이 되어있는 경우 
    {
        delete m_pNetWallTalk;

//		(CIPAddressCtrl*)(GetDlgItem(IDC_IPAddress))->EnableWindow(FALSE);  // IP주소 받는 부분을 디세이블
        IsSet = FALSE;                                                          // 설정이 되어진것으로 셋팅을 한다.
    }
    
}
void CHITSView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHITSView)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BOOL CHITSView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}

void CHITSView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	ResizeParentToFit();
    scrollbar.InitializeFlatSB(this);
	scrollbar.EnableScrollBar(SB_BOTH,ESB_ENABLE_BOTH);
    SetupScrollbars();
	//SetIcon(m_hIcon, TRUE);			// Set big icon
	//SetIcon(m_hIcon, FALSE);		// Set small icon
    StructInitialize();


	m_DrawDib.Open();
 //  	SetTimer(1,1000,NULL);



	//ColorCode
	ScrnWidth  =GetSystemMetrics(SM_CXFULLSCREEN);
	ScrnHeight =GetSystemMetrics(SM_CYFULLSCREEN);

}

/////////////////////////////////////////////////////////////////////////////
// CHITSView diagnostics

#ifdef _DEBUG
void CHITSView::AssertValid() const
{
	CFormView::AssertValid();
}

void CHITSView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CHITSDoc* CHITSView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CHITSDoc)));
	return (CHITSDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CHITSView message handlers
void CHITSView::SetupScrollbars()
{
    int width  =int(ImgSizeX *ScrScale);
	int height =int(ImgSizeY *ScrScale);
   
	CRect tempRect;
    GetClientRect(tempRect);

    HScrollInfo.cbSize =sizeof(HScrollInfo);     //  size of this structure
    HScrollInfo.fMask  =SIF_ALL;            //  parameters to set
    HScrollInfo.nMin   =0;                        //  minimum scrolling position
    HScrollInfo.nMax   =width -tempRect.Width() -5; //  maximum scrolling position
//    HScrollInfo.nMax = width-(tempRect.right-tempRect.left)-5; //tempRect.Width()-5; //  maximum scrolling position
    HScrollInfo.nPage = 1;                     //  the page size of the scroll box
    HScrollInfo.nPos = m_nHscrollPos;                        //  initial position of the scroll box
    HScrollInfo.nTrackPos = m_nHscrollPos;                   //  immediate position of a scroll box that the user is dragging
    
	scrollbar.SetScrollInfo(SB_HORZ,&HScrollInfo,true);

    VScrollInfo.cbSize = sizeof(VScrollInfo);      //size of this structure
    VScrollInfo.fMask = SIF_ALL;                   //parameters to set
    VScrollInfo.nMin = 0;                          //minimum scrolling position
    VScrollInfo.nMax = height-tempRect.Height()-5; //maximum scrolling position
//    VScrollInfo.nMax = height-(tempRect.bottom-tempRect.top)-5; //tempRect.Height()-5; //maximum scrolling position
    VScrollInfo.nPage = 1;                       //the page size of the scroll box
    VScrollInfo.nPos = m_nVscrollPos;              //  initial position of the scroll box
    VScrollInfo.nTrackPos = m_nVscrollPos;         //  immediate position of a scroll box that the user is dragging
    
	scrollbar.SetScrollInfo(SB_VERT,&VScrollInfo,true);

	Exlib.SetCurrentRangeVal(width-tempRect.Width()-5,height-tempRect.Height()-5);
	//Exlib.SetCurrentRangeVal(width-tempRect.Width()-5,height-tempRect.Height()-5);
}

void CHITSView::SetViewPort()
{
	//Exlib.HScrollRangeChk(&m_nHscrollPos);
	srtposImgx =-m_nHscrollPos; 
	//Exlib.VScrollRangeChk(&m_nHscrollPos);
	srtposImgy =-m_nVscrollPos; 
}

void CHITSView::SetRealPointandLogicPoint(CPoint p)
{
    CPoint realp;
	Exlib.LogicPoint.x =p.x; 
	Exlib.LogicPoint.y =p.y;

    realp=Exlib.GetRealPosition(p,ScrScale,m_nHscrollPos,m_nVscrollPos);
	Exlib.RealPoint.x =realp.x; 	
	Exlib.RealPoint.y =realp.y;
}


void CHITSView::ScrollTrackMove()
{
	scrollbar.SetScrollPos(SB_HORZ, m_nHscrollPos, TRUE);
	scrollbar.SetScrollPos(SB_VERT, m_nVscrollPos, TRUE);
	m_nOldHScrlPos =m_nHscrollPos;
	m_nOldVScrlPos =m_nVscrollPos;

}


short CHITSView::GetWidth()
{
  CRect r;
  GetClientRect(r);
  return r.Width();
}

short CHITSView::GetHeight()
{
  CRect r;
  GetClientRect(r);
  return r.Height();
}

void CHITSView::SetPixel(CDC* pDC,float x,float y,COLORREF color)
{
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;

	if(PixCnt<(IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL)/4-1)
	{
	 GPix[PixCnt].Pt.x=(LONG)x;
	 GPix[PixCnt].Pt.y=(LONG)y;
	 GPix[PixCnt].color=color;
	 PixCnt++;
	}

	x=short((float)x*ScrScale-hs);
	y=short((float)y*ScrScale-vs);
	pDC->SetPixelV((int)x,(int)y,color);
}

void CHITSView::SetPixel(short x,short y,COLORREF color)
{
	CClientDC dc(this);
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;

	if(PixCnt<(IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL)/4-1)
	{
	 GPix[PixCnt].Pt.x=x;
	 GPix[PixCnt].Pt.y=y;
	 GPix[PixCnt].color=color;
	 
	 PixCnt++;
	}

	x=short((float)x*ScrScale-hs);
	y=short((float)y*ScrScale-vs);
	dc.SetPixelV(x,y,color);
}

void CHITSView::BorderRect(CDC* pDC,short x1,short y1,short x2,short y2,COLORREF color)
{
	
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale= ScrScale;
	Pen.CreatePen(PS_SOLID,1,color);
	OldPen =dc.SelectObject(&Pen);
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;

	dc.MoveTo(int((float)x1*zscale-hs),int((float)y1*zscale-vs));
	dc.LineTo(int((float)x2*zscale-hs),int((float)y1*zscale-vs));
	dc.LineTo(int((float)x2*zscale-hs),int((float)y2*zscale-vs));
	dc.LineTo(int((float)x1*zscale-hs),int((float)y2*zscale-vs));
	dc.LineTo(int((float)x1*zscale-hs),int((float)y1*zscale-vs));
	dc.SelectObject(OldPen);
	Pen.DeleteObject();

}

void CHITSView::BorderRect(short x1,short y1,short x2,short y2,COLORREF color)
{
	
	if(BoxCnt<MAXGRAPHIC-1)
	{
		Gbox[BoxCnt].color=color;
		Gbox[BoxCnt].RectBox.x1 =x1;
		Gbox[BoxCnt].RectBox.y1 =y1;
		Gbox[BoxCnt].RectBox.x2 =x2;
		Gbox[BoxCnt].RectBox.y2 =y2;
		BoxCnt++;
	}
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale= ScrScale;
	//pDoc1->SetColor(color);
	Pen.CreatePen(PS_SOLID,1,color);
	OldPen =dc.SelectObject(&Pen);
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;

	dc.MoveTo(int(x1*zscale-hs),int(y1*zscale-vs));
	dc.LineTo(int(x2*zscale-hs),int(y1*zscale-vs));
	dc.LineTo(int(x2*zscale-hs),int(y2*zscale-vs));
	dc.LineTo(int(x1*zscale-hs),int(y2*zscale-vs));
	dc.LineTo(int(x1*zscale-hs),int(y1*zscale-vs));
	dc.SelectObject(OldPen);
	Pen.DeleteObject();
}

void CHITSView::LineDraw(short x1,short y1,short x2,short y2,COLORREF color)
{

    CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale= ScrScale;
    short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;
	if(LineCnt>MAXGRAPHIC-1) return;

	Pen.CreatePen(PS_SOLID,1,color);
	OldPen =dc.SelectObject(&Pen);
	dc.MoveTo(int(x1*zscale-hs),int((y1)*zscale-vs));	
	dc.LineTo(int(x2*zscale-hs),int((y2)*zscale-vs));
    
	GLine[LineCnt].p1.x =  x1;
	GLine[LineCnt].p1.y =  y1;
	GLine[LineCnt].p2.x =  x2;
	GLine[LineCnt].p2.y =  y2;
	GLine[LineCnt].color = color;
	LineCnt++;
	dc.SelectObject(OldPen);
	Pen.DeleteObject();
}

void CHITSView::BorderRect(box b, COLORREF color)
{
	if(BoxCnt<MAXGRAPHIC-1)
	{
		Gbox[BoxCnt].color=color;
		Gbox[BoxCnt].RectBox=b;
		BoxCnt++;
	}
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale= ScrScale;
	//pDoc1->SetColor(color);
	Pen.CreatePen(PS_SOLID,1,color);
	OldPen =dc.SelectObject(&Pen);
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;

	dc.MoveTo(int(b.x1*zscale-hs),int(b.y1*zscale-vs));
	dc.LineTo(int(b.x2*zscale-hs),int(b.y1*zscale-vs));
	dc.LineTo(int(b.x2*zscale-hs),int(b.y2*zscale-vs));
	dc.LineTo(int(b.x1*zscale-hs),int(b.y2*zscale-vs));
	dc.LineTo(int(b.x1*zscale-hs),int(b.y1*zscale-vs));
	dc.SelectObject(OldPen);
	Pen.DeleteObject();
}

void CHITSView::BorderRect(CRect r, COLORREF color)
{
	
	if(BoxCnt < (MAXGRAPHIC -1))
	{
		Gbox[BoxCnt].color      =color;
		Gbox[BoxCnt].RectBox.x1 =r.left;
		Gbox[BoxCnt].RectBox.y1 =r.top;
		Gbox[BoxCnt].RectBox.x2 =r.right;
		Gbox[BoxCnt].RectBox.y2 =r.bottom;

		BoxCnt++;
	}

	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale =ScrScale;
	//pDoc1->SetColor(color);
	Pen.CreatePen(PS_SOLID,1,color);
	OldPen =dc.SelectObject(&Pen);
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;

	dc.MoveTo(int(r.left*zscale-hs),int(r.top*zscale-vs));
	dc.LineTo(int(r.right*zscale-hs),int(r.top*zscale-vs));
	dc.LineTo(int(r.right*zscale-hs),int(r.bottom*zscale-vs));
	dc.LineTo(int(r.left*zscale-hs),int(r.bottom*zscale-vs));
	dc.LineTo(int(r.left*zscale-hs),int(r.top*zscale-vs));
	dc.SelectObject(OldPen);
	Pen.DeleteObject();
}
void CHITSView::DrawLine()
{
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale= ScrScale;
    short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;
	int x1,y1,x2,y2; COLORREF color;
	
	if(LineCnt>MAXGRAPHIC-1) return;
	for(int i=0; i<LineCnt; i++)
	{
		x1 = GLine[i].p1.x;
		y1 = GLine[i].p1.y;
		x2 = GLine[i].p2.x;
		y2 = GLine[i].p2.y;
        color =GLine[i].color; 
		Pen.CreatePen(PS_SOLID,1,color);
		OldPen =dc.SelectObject(&Pen);
		dc.MoveTo(int(x1*zscale-hs),int((y1)*zscale-vs));	
		dc.LineTo(int(x2*zscale-hs),int((y2)*zscale-vs));
		dc.SelectObject(OldPen);
		Pen.DeleteObject();
	}

}

void CHITSView::DrawPixel()
{

	CClientDC dc(this);
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;
    
	if(PixCnt>(IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL)/4-1) return;
	int x,y; COLORREF color;
	for(int i=0; i<PixCnt; i++)
	{
		x=GPix[i].Pt.x;
	    y=GPix[i].Pt.y;
	    x=short((float)x*ScrScale-hs);
	    y=short((float)y*ScrScale-vs);
		color=GPix[i].color;
	dc.SetPixelV(x,y,color);
	}

	
}

void CHITSView::DrawString2()
{

	
}

void CHITSView::DrawString()
{
	CBrush Brush;
	COLORREF pOldTextColor;
	CClientDC dc(this);
	CFont Font,*oldFont; 
	dc.SetBkMode(TRANSPARENT);
	float zscale= ScrScale;
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;
    COLORREF  tcolor,bcolor;
	int Fontsize,x,y;
	CString str;
	if(StrCnt>MAXGRAPHIC-1) return;

	for(int i=0; i<StrCnt; i++)
	{
	    //if(i>=MAXGRAPHIC) continue;
		tcolor=GStr[i].tcolor;
		bcolor=GStr[i].bcolor;
		Fontsize=GStr[i].FSize;
		x     =GStr[i].Fpt.x;
		y  	  =GStr[i].Fpt.y;
		str   =GStr[i].strf;
    	x= (int)(x*zscale-hs);
		y= (int)(y*zscale-vs);
		//FSize=Fontsize;
		Fontsize= (int)(Fontsize*zscale);
		Font.CreateFont(Fontsize,Fontsize,0,0,FW_DONTCARE,FALSE,FALSE,FALSE,
		DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,
		DEFAULT_PITCH,NULL);
		oldFont = dc.SelectObject(&Font);
		pOldTextColor=dc.SetTextColor(tcolor);
		dc.SetBkColor(bcolor);
		dc.TextOut(x,y,str,strlen(str));
		dc.SelectObject(oldFont);
		dc.SetTextColor(pOldTextColor);
		Font.DeleteObject();
	}
}

void CHITSView::DrawBox()
{
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale= ScrScale;
	//pDoc1->SetColor(color);
   COLORREF color; box b;
   if(BoxCnt>MAXGRAPHIC-1) return;
   for(int i=0; i<BoxCnt; i++)
   {
   
	    color=Gbox[i].color;
		b.x1 = Gbox[i].RectBox.x1;
		b.y1 = Gbox[i].RectBox.y1;
		b.x2 = Gbox[i].RectBox.x2;
		b.y2 = Gbox[i].RectBox.y2;

		Pen.CreatePen(PS_SOLID,1,color);
		OldPen =dc.SelectObject(&Pen);
		short hs=m_nHscrollPos;
		short vs=m_nVscrollPos;

		
		dc.MoveTo(int(b.x1*zscale-hs),int(b.y1*zscale-vs));
		dc.LineTo(int(b.x2*zscale-hs),int(b.y1*zscale-vs));
		dc.LineTo(int(b.x2*zscale-hs),int(b.y2*zscale-vs));
		dc.LineTo(int(b.x1*zscale-hs),int(b.y2*zscale-vs));
		dc.LineTo(int(b.x1*zscale-hs),int(b.y1*zscale-vs));
		dc.SelectObject(OldPen);
		Pen.DeleteObject();
	}
	
}

void CHITSView::PixelLineDraw(CPoint point)
{
	
	CDC* pDC = GetDC();
	float zscale= ScrScale;
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;
    pDC->SetROP2(R2_XORPEN);
    CPen pen, *oldpen;
	CPoint temppoint;
    pen.CreatePen(PS_SOLID,2,F_LIGHTGREEN);
    oldpen = pDC->SelectObject(&pen);
	
	pDC->SetROP2(R2_NOTXORPEN);//
	//pDC->MoveTo(int(m_StartPoint.x*zscale-hs),int(m_StartPoint.y *zscale-vs));//p는 처음에 찍은 지점 
	pDC->MoveTo(m_StartPoint.x,m_StartPoint.y);//p는 처음에 찍은 지점 
//	pDC->SetPixel(m_StartPoint,F_LIGHTGREEN);
//	Sleep(1000);
	pDC->LineTo(m_OldPoint.x ,m_OldPoint.y);//start는 원래 마우스를 찍는 점이었으나 마우스가 이동한 점으로 바뀐다.
    //pDC->LineTo(int(m_OldPoint.x*zscale-hs) ,int(m_OldPoint.y *zscale-vs));//start는 원래 마우스를 찍는 점이었으나 마우스가 이동한 점으로 바뀐다.
	pDC->MoveTo(m_StartPoint.x , m_StartPoint.y );//p는 처음에 찍은 지점 
	//pDC->MoveTo(int(m_StartPoint.x*zscale-hs) , int(m_StartPoint.y *zscale-vs) );//p는 처음에 찍은 지점 

	pDC->LineTo(point.x,point.y );//start는 원래 마우스를 찍는 점이었으나 마우스가 이동한 점으로 바뀐다.
    //pDC->LineTo(int(point.x*zscale-hs),int(point.y *zscale-vs) );//start는 원래 마우스를 찍는 점이었으나 마우스가 이동한 점으로 바뀐다.
	
	//m_OldPoint=point;//
	//m_OldPoint.x =point.x+m_edit_horz;//
	//m_OldPoint.y =point.y+m_edit_ondo0;//
    temppoint.x = point.x;
	temppoint.y =point.y;
    m_OldPoint.x = temppoint.x;
    m_OldPoint.y = temppoint.y;
	pDC->SetROP2(R2_COPYPEN);//
	pDC->SelectObject(oldpen);
    pen.DeleteObject();
    ReleaseDC(pDC);

	
	//m_OldPixelPoint .x =point.x +m_edit_horz;
    //m_OldPixelPoint .y =point.y +m_edit_ondo0;

}
void CHITSView::PixelCrossDraw(short x,short y,COLORREF color)
{
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	short Size=5;
	//x-=m_edit_horz; 
	//y-=m_edit_ondo0 ;
	//pDoc1->SetColor(color);
	Pen.CreatePen(PS_SOLID,1,color);
	OldPen =dc.SelectObject(&Pen);
	dc.MoveTo(x,(y-Size));	dc.LineTo(x,(y+Size));
	dc.MoveTo((x-Size),y);	dc.LineTo((x+Size),y);
	dc.SelectObject(OldPen);
	Pen.DeleteObject();
}

void CHITSView::CrossDraw(short x,short y,short Size,COLORREF color)
{
	
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
	float zscale= ScrScale;
//	if(pDoc1->m_CalMode) Size=short(6*zscale);
//	else Size = short(20*zscale); 
    short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;
	
	
	Pen.CreatePen(PS_SOLID,1,color);
	OldPen =dc.SelectObject(&Pen);
	dc.MoveTo(int(x*zscale-hs),int((y-Size)*zscale-vs));	
	dc.LineTo(int(x*zscale-hs),int((y+Size)*zscale-vs));
    if(LineCnt<MAXGRAPHIC-1)
	{
	 GLine[LineCnt].p1.x =x;
	 GLine[LineCnt].p1.y =y-Size;
	 GLine[LineCnt].p2.x =x;
	 GLine[LineCnt].p2.y =y+Size;
	 GLine[LineCnt].color = color;
	 LineCnt++;
	}


	dc.MoveTo(int((x-Size)*zscale-hs),int(y*zscale-vs));	
	dc.LineTo(int((x+Size)*zscale-hs),int(y*zscale-vs));

	if(LineCnt<MAXGRAPHIC-1)
	{
		GLine[LineCnt].p1.x =x-Size;
		GLine[LineCnt].p1.y =y;
		GLine[LineCnt].p2.x =x+Size;
		GLine[LineCnt].p2.y =y;
		GLine[LineCnt].color = color;
		LineCnt++;
	}

	dc.SelectObject(OldPen);
	Pen.DeleteObject();
}

void CHITSView::DrawScreenCross(int ImgSizeX,int ImgSizeY)
{
	CClientDC dc(this);
	CPen Pen;
	CPen *OldPen;
    CRect rect;
	float zscale= ScrScale;
	short hs=m_nHscrollPos;
	short vs=m_nVscrollPos;
   ///dc.MoveTo(int(x1*zscale-hs),int(y1*zscale-vs));
	//dc.LineTo(int(x2*zscale-hs),int(y1*zscale-vs));
	int Width=ImgSizeX;
	int Height=ImgSizeY;
	//GetClientRect(&rect);
	//pDoc1->SetColor(F_LIGHTGREEN);
	dc.SetBkMode(TRANSPARENT);
	Pen.CreatePen(PS_DOT,1,F_LIGHTGREEN);
	OldPen =dc.SelectObject(&Pen);
	dc.MoveTo((int)((Width*zscale)/2)-hs,-vs);
	dc.LineTo((int)((Width*zscale)/2)-hs,(int)(Height*zscale)-vs);
    
	dc.MoveTo(-hs,(int)((Height*zscale)/2)-vs);
	dc.LineTo((int)(Width*zscale)-hs,(int)((Height*zscale)/2)-vs);
	dc.SelectObject(OldPen);
	Pen.DeleteObject();
}

void CHITSView::OnUpdate(CMyTracker* pTrack,CDialog* /*pSender*/, LPARAM lHint, CObject* /*pHint*/)
{	
	CRect rectTrue;
	pTrack->GetTrueRect(&rectTrue);
	if (lHint == 0)
	{
		//InvalidateRect(rectTrue);
		RedrawWindow(&pTrack->m_rect, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	}
	else
	{	
		//Exlib.GetOverPosition(&pDoc1->m_Outtracker.m_rect,pDoc1->scale,m_nHscrollPos,m_nVscrollPos);
		//InvalidateRect(rectTrue);
		RedrawWindow(&pTrack->m_rect, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	}
}

void CHITSView::OnUpdate(CMyTracker2* pTrack,CDialog* /*pSender*/, LPARAM lHint, CObject* /*pHint*/)
{	
	CRect rectTrue;
	pTrack->GetTrueRect(&rectTrue);
	if (lHint == 0)
	{
		//InvalidateRect(rectTrue);
		RedrawWindow(&pTrack->m_rect, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	}
	else
	{	
		//Exlib.GetOverPosition(&pDoc1->m_Outtracker.m_rect,pDoc1->scale,m_nHscrollPos,m_nVscrollPos);
		//InvalidateRect(rectTrue);
		RedrawWindow(&pTrack->m_rect, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	}
}

void CHITSView::RectTrackCheck(CMyTracker* pTrack,CPoint point)
{
	//CTrackerDoc* pDoc = GetDocument();
    CRect rectSave;
    pTrack->GetTrueRect(rectSave);
	if (pTrack->HitTest(point) < 0)
	{
		// just to demonstrate CRectTracker::TrackRubberBand
		CRectTracker tracker;
		if (tracker.TrackRubberBand(this, point, false))
		{
			MessageBeep(0); // beep indicates TRUE

			// see if rubber band intersects with the doc's tracker
			CRect rectT;
			tracker.m_rect.NormalizeRect(); // so intersect rect works
			if (rectT.IntersectRect(tracker.m_rect, pTrack->m_rect))
			{
				// if so, put resize handles on it (ie. select it)
				if (pTrack->m_nStyle & CRectTracker::resizeInside)
				{
					// swap from resize inside to resize outside for effect
				    pTrack->m_nStyle &= ~CRectTracker::resizeInside;
					pTrack->m_nStyle |= CRectTracker::resizeOutside;
				}
				else
				{
					// just use inside resize handles on first time
					pTrack->m_nStyle &= ~CRectTracker::resizeOutside;
					pTrack->m_nStyle |= CRectTracker::resizeInside;
				}
			}
		}
	}
	else if (pTrack->Track(this, point,false))
	{
		// normal tracking action, when tracker is "hit"
	//	pDoc->SetModifiedFlag();
//		UpdateAllViews(NULL, (LPARAM)(LPCRECT)rectSave);
//		UpdateAllViews(NULL);
		//Exlib.GetOverPosition(&pDoc1->m_Outtracker.m_rect,pDoc1->scale,m_nHscrollPos,m_nVscrollPos);
        OnUpdate(pTrack,NULL,(LPARAM)(LPCRECT)rectSave,NULL);
	}
}

void CHITSView::RectTrackCheck(CMyTracker2* pTrack,CPoint point)
{
	//CTrackerDoc* pDoc = GetDocument();
    CRect rectSave;
    pTrack->GetTrueRect(rectSave);
	if (pTrack->HitTest(point) < 0)
	{
		// just to demonstrate CRectTracker::TrackRubberBand
		CRectTracker tracker;
		if (tracker.TrackRubberBand(this, point, false))
		{
			MessageBeep(0); // beep indicates TRUE

			// see if rubber band intersects with the doc's tracker
			CRect rectT;
			tracker.m_rect.NormalizeRect(); // so intersect rect works
			if (rectT.IntersectRect(tracker.m_rect, pTrack->m_rect))
			{
				// if so, put resize handles on it (ie. select it)
				if (pTrack->m_nStyle & CRectTracker::resizeInside)
				{
					// swap from resize inside to resize outside for effect
				    pTrack->m_nStyle &= ~CRectTracker::resizeInside;
					pTrack->m_nStyle |= CRectTracker::resizeOutside;
				}
				else
				{
					// just use inside resize handles on first time
					pTrack->m_nStyle &= ~CRectTracker::resizeOutside;
					pTrack->m_nStyle |= CRectTracker::resizeInside;
				}
			}
		}
	}
	else if (pTrack->Track(this, point,false))
	{
		// normal tracking action, when tracker is "hit"
	//	pDoc->SetModifiedFlag();
//		UpdateAllViews(NULL, (LPARAM)(LPCRECT)rectSave);
//		UpdateAllViews(NULL);
		//Exlib.GetOverPosition(&pDoc1->m_Outtracker.m_rect,pDoc1->scale,m_nHscrollPos,m_nVscrollPos);
        OnUpdate(pTrack,NULL,(LPARAM)(LPCRECT)rectSave,NULL);
	}
}

void  CHITSView::ImageUpdate(BYTE *pImg)
{
	
}


bool CHITSView::ZoomIn()
{
     if(scaleIndex>=0)    scaleIndex++;
	 if(++scaleIndex>9)
	 {
			//MessageBox("No more zoom In");
			scaleIndex=9;
			//m_ZoomInMode =true;
			m_ZoomInMode =false;    
			m_ZoomOutMode =true;

			//return false;
			//m_ZoomOutMode =true;
			
	 }
    ScrScale =ZoomScale[scaleIndex];
    
    if(!TeachMode)
	{
		if(ZoomScreen==0 && !pImgScrnView_FIN->bScreenMaximizeStatus)
		{
				pImgScrnView_FIN->pChildFrame->SetChangeScreen(MAGNIFICATION);
				pImgScrnView_FIN->bScreenMaximizeStatus=true;
		} 
		
		if(ZoomScreen==1 && !pImgScrnView_PRE->bScreenMaximizeStatus)
		{
				pImgScrnView_PRE->pChildFrame->SetChangeScreen(MAGNIFICATION);
				pImgScrnView_PRE->bScreenMaximizeStatus=true;
		}

		
	}
    SetupScrollbars();
    OldscaleIndex=scaleIndex;
	return true;
}


bool CHITSView::ZoomOut()
{
   
	if(--scaleIndex<0)
	{
			scaleIndex =0;
			m_ZoomInMode =true;    
			m_ZoomOutMode =false;
	}
	
	ScrScale = ZoomScale[scaleIndex];
    if(!TeachMode)
	{
	  if(ZoomScreen==0)		  pImgScrnView_FIN->pChildFrame->SetChangeScreen(MAGNIFICATION);
	  else if(ZoomScreen==1)  pImgScrnView_PRE->pChildFrame->SetChangeScreen(MAGNIFICATION);

	  OldscaleIndex=scaleIndex;
	  
    }
	SetupScrollbars();
	return true;
	
}


void CHITSView::BitmapInitial()
{
	if(pBaseImage !=NULL)
		delete pBaseImage;
	pBaseImage = new CBaseImage(ImgSizeX, ImgSizeY, COLOR(0, 0, 0));

	if(pDib !=NULL)
		delete pDib;
	pDib = new CDib(CSize(ImgSizeX, ImgSizeY));

  // ------------------------------------------------------------------------
  // Domino: Initialize Bitmap Info Header
 // ------------------------------------------------------------------------
 
	DWORD         dwBitmapInfoSize;
	DWORD         dwLoopI;
	unsigned short        *pun16PalColorIndex;
    int m_nImgSizeX=ImgSizeX;
	int m_nImgSizeY=ImgSizeY;
	// Create bitmap info structure for a full frame image
	dwBitmapInfoSize = sizeof(BITMAPINFO) + 255 * sizeof(unsigned short);
	if(m_pBitmapInfo)
		delete[] m_pBitmapInfo;
	m_pBitmapInfo      = (BITMAPINFO *)new BYTE[dwBitmapInfoSize];

	m_pBitmapInfo->bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
	m_pBitmapInfo->bmiHeader.biPlanes        = 1;
	m_pBitmapInfo->bmiHeader.biBitCount      = 8;
	m_pBitmapInfo->bmiHeader.biCompression   = BI_RGB;
	m_pBitmapInfo->bmiHeader.biXPelsPerMeter = 0;
	m_pBitmapInfo->bmiHeader.biYPelsPerMeter = 0;
	m_pBitmapInfo->bmiHeader.biClrUsed       = 0;
	m_pBitmapInfo->bmiHeader.biClrImportant  = 0;

	pun16PalColorIndex = (unsigned short*)&m_pBitmapInfo->bmiColors[0];

	for (dwLoopI = 0 ; dwLoopI < 256 ; dwLoopI++)
    {
		pun16PalColorIndex[dwLoopI] = (unsigned short)dwLoopI;
    }
	m_pBitmapInfo->bmiHeader.biWidth     = ImgSizeX;
	m_pBitmapInfo->bmiHeader.biHeight    = -ImgSizeY;
	m_pBitmapInfo->bmiHeader.biSizeImage = ImgSizeX * (ImgSizeY);  

}


void CHITSView::StructInitialize()
{
	BitmapInitial();
	m_Dib.Create (ImgSizeX,ImgSizeY);
	ImageUpdate();
	SetupScrollbars();
	Invalidate();
}


void CHITSView::ZoomInOutandFit(int s)
{
    CPoint p;
    p.x =0;//GetWidth()/2;
	p.y =0;//GetHeight()/2;
	SetRealPointandLogicPoint(p);

	if(s==0){    // in
	    m_ZoomInMode  =true;
		m_ZoomOutMode =false;

		if(!ZoomIn()) return;

		m_nHscrollPos =Exlib.GetHScrlPos((short)p.x, ScrScale, GetWidth());
 	    m_nVscrollPos =Exlib.GetVScrlPos((short)p.y, ScrScale, GetHeight());
	   
		if(HScrollInfo.nMax <= 0)
		{
		   Invalidate(false);
		   m_nHscrollPos =0;
	   }
	   if(VScrollInfo.nMax <= 0)  m_nVscrollPos=0;
	   SetViewPort();
	   ImageUpdate();
	   ScrollTrackMove();
	  
	   Invalidate(true);
	   SendMessage(WM_VSCROLL,0,0);
	   SendMessage(WM_HSCROLL,0,0);
	   OnNcPaint();
	}
	
	else if(s==1){   //out
		m_ZoomInMode=false;
		m_ZoomOutMode=true;
		if(!ZoomOut()) return;
		m_nHscrollPos=Exlib.GetHScrlPos((short)p.x,ScrScale,GetWidth());
 	    m_nVscrollPos=Exlib.GetVScrlPos((short)p.y,ScrScale,GetHeight());
	    if(HScrollInfo.nMax<=0){
		   Invalidate(false);
		   m_nHscrollPos=0;
	   }
	   if(VScrollInfo.nMax<=0)  m_nVscrollPos=0;
	   SetViewPort();
	   ImageUpdate();
	   ScrollTrackMove();
	  
	   Invalidate(true);
	   SendMessage(WM_VSCROLL,0,0);
		SendMessage(WM_HSCROLL,0,0);
		 OnNcPaint();
	}
	else if(s == 2)    //Zoom All
	{ 
		m_ZoomInMode  =true;
		m_ZoomOutMode =false;
        ScrScale      =SrtScale;
		scaleIndex    =0;
		
		m_nHscrollPos  = 0;//(HScrollInfo.nMax - HScrollInfo.nMin)/2;
		m_nVscrollPos  = 0;//(VScrollInfo.nMax - VScrollInfo.nMin)/2;
		m_nOldHScrlPos = 0;
		m_nOldVScrlPos = 0;

		SetupScrollbars();
		SetViewPort();
	    ScrollTrackMove();
		//m_nHscrollPos  = (HScrollInfo.nMax - HScrollInfo.nMin)/2;
		//m_nVscrollPos  = (VScrollInfo.nMax - VScrollInfo.nMin)/2;
		ImageUpdate();
	   

		SendMessage(WM_VSCROLL, 0, 0);
		SendMessage(WM_HSCROLL, 0, 0);

		OnNcPaint();

		Invalidate(true);
	}
}


void CHITSView::OnLButtonDown(UINT nFlags, CPoint point) 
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

/*	if(pFrame1->TeachProc.GetCam1TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam1CurTeachTrack();
		RectTrackCheck(pTrack,point);
	}

	if(pFrame1->TeachProc.GetCam2TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam2CurTeachTrack();
		RectTrackCheck(pTrack,point);
	}

	if(pFrame1->TeachProc.GetCam3TeachMode())
	{   
		pTrack = pFrame1->TeachProc.GetCam3CurTeachTrack();
		RectTrackCheck(pTrack,point);
	}*/


	CFormView::OnLButtonDown(nFlags, point);
}

void CHITSView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
  
	CFormView::OnLButtonDown(nFlags, point);
}

void CHITSView::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(m_ZoomInMode)
	{
		 

		SetRealPointandLogicPoint(point);
		if(Exlib.GetOverPosition(point,ScrScale,m_nHscrollPos,m_nVscrollPos)) return ;
			ZoomIn();
			
		m_nHscrollPos=Exlib.GetHScrlPos((short)point.x,ScrScale,GetWidth());
 	    m_nVscrollPos=Exlib.GetVScrlPos((short)point.y,ScrScale,GetHeight());
	    if(HScrollInfo.nMax<=0){
		   Invalidate(false);
		   m_nHscrollPos=0;
	   }
	   if(VScrollInfo.nMax<=0)  m_nVscrollPos=0;
	   SetViewPort();
	   ImageUpdate();
	   ScrollTrackMove();
	  
	   Invalidate(true);
	   SendMessage(WM_VSCROLL,0,0);
	   SendMessage(WM_HSCROLL,0,0);
	   OnNcPaint();
	}

	else if(m_ZoomOutMode)
	 {

		SetRealPointandLogicPoint(point);
		if(Exlib.GetOverPosition(point,ScrScale,m_nHscrollPos,m_nVscrollPos)) return ;
		 ZoomOut();
		 m_nHscrollPos=Exlib.GetHScrlPos((short)point.x,ScrScale,GetWidth());
 		 m_nVscrollPos=Exlib.GetVScrlPos((short)point.y, ScrScale,GetHeight());
		 if(HScrollInfo.nMax<=0){
				   Invalidate(false);
				   m_nHscrollPos=0;
		 }
		 if(VScrollInfo.nMax<=0)  m_nVscrollPos=0;
		  SetViewPort();
		  ImageUpdate();
		  ScrollTrackMove();
		  Invalidate(true);
		  SendMessage(WM_VSCROLL,0,0);
		  SendMessage(WM_HSCROLL,0,0);
		  OnNcPaint();
		
	}
	CFormView::OnLButtonDblClk(nFlags, point);
}

void CHITSView::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(bPixelLengthView) // && !pDoc1->m_MarkLearn && !pDoc1->m_FindPkgOutline)
	{
        if(m_bDown){
		//realpoint=Exlib.GetRealPosition(point,pDoc1->scale,m_nHscrollPos,m_nVscrollPos);
		   PixelLineDraw(point);
		}
	}	
	CFormView::OnMouseMove(nFlags, point);
}

void CHITSView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	int xr,yr;
	Exlib.GetCurrentRangeVal(&xr,&yr);
    if(yr<0) return ;
	int nInc;
    scrollbar.SetScrollInfo(SB_VERT,&VScrollInfo,true);
	scrollbar.GetScrollInfo(SB_VERT,&VScrollInfo);
	if(nSBCode==SB_THUMBTRACK)
		nPos=VScrollInfo.nTrackPos;
	else
        nPos=VScrollInfo.nPos;
	switch (nSBCode)
    {
        case SB_TOP:        nInc = -m_nVscrollPos;       
		 if(m_nVscrollPos<=30)  nInc=-m_nVscrollPos;
		break;
        
		case SB_BOTTOM:     nInc = VScrollInfo.nMax-m_nVscrollPos;    
		 if(m_nVscrollPos>=VScrollInfo.nMax)   nInc=m_nVscrollPos; 
		 break;
		
		case SB_LINEUP:     nInc =-30;
		 if(m_nVscrollPos<=30)   nInc=-m_nVscrollPos; 
		 break;
        
		case SB_LINEDOWN:   nInc = 30;                             
		 if(m_nVscrollPos>=VScrollInfo.nMax)   nInc=m_nVscrollPos; 
		 break;
        
		case SB_PAGEUP:     nInc = -HORZ_PTS*4;                    
		if(m_nVscrollPos<=30)   nInc=-m_nVscrollPos; 
		break;
        
		case SB_PAGEDOWN:   nInc = HORZ_PTS*4;
		if(m_nVscrollPos>=VScrollInfo.nMax)   nInc=VScrollInfo.nMax-m_nVscrollPos; 
		break;
        case SB_THUMBTRACK: nInc = nPos - m_nVscrollPos;
		//if(m_nVscrollPos<=nPos - m_nVscrollPos)   nInc=-m_nVscrollPos; 
		break;
        default:            nInc = 0;
    }

	if(m_nVscrollPos<0) 
	{
			m_nVscrollPos=0;
			nInc=0;
		    //return;
	}
	
    //  nInc = max(-m_nVscrollPos, min(nInc, m_nVscrollMax - m_nVscrollPos));
    if (nInc)
    {
   	    
       /*m_nVscrollPos += nInc;
        Exlib.VScrollRangeChk(&m_nVscrollPos);
		int iMove = -VERT_PTS * nInc;
		//srtposImgy=iMove;
		srtposImgy=-m_nVscrollPos; 
		//m_nOldVScrlPos = m_nVscrollPos;
        //ScrollWindow(0, iMove, NULL, NULL);
		scrollbar.SetScrollPos(SB_VERT, m_nVscrollPos, TRUE);
		ScrollWindow(0,m_nOldVScrlPos-m_nVscrollPos,NULL, NULL);

        //scrollbar.SetScrollPos(SB_VERT, m_nVscrollPos, TRUE);
	//	ImageUpdate();
//		CtrlReposition();
		m_nOldVScrlPos=m_nVscrollPos;
	    VScrollInfo.nTrackPos=m_nVscrollPos;
		VScrollInfo.nPos=m_nVscrollPos;
		scrollbar.SetScrollInfo(SB_VERT,&VScrollInfo,true);*/
		m_nVscrollPos += nInc;
        Exlib.VScrollRangeChk(&m_nVscrollPos);
	    if(m_nVscrollPos>yr) m_nVscrollPos=yr-1;
    	srtposImgy=-m_nVscrollPos; 
		//if(srtposImgy<=0) 
		//{
	    //	srtposImgy=0;
		//	m_nVscrollPos=0;
		//}
		ScrollWindow(0,m_nOldVScrlPos-m_nVscrollPos,NULL, NULL);
		scrollbar.SetScrollPos(SB_VERT, m_nVscrollPos, TRUE);
 		m_nOldVScrlPos=m_nVscrollPos;
	    VScrollInfo.nTrackPos=m_nVscrollPos;
		VScrollInfo.nPos=m_nVscrollPos;
		scrollbar.SetScrollInfo(SB_VERT,&VScrollInfo,true);
    }
	//OnDraw();
	//Invalidate(false);
    //SendMessage(WM_PAINT,0,0);
	//CPaintDC dc(this);
	
	//BgaGraphicDraw();
    //ImageUpdate();
//	CFormView::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CHITSView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	int xr,yr;
	Exlib.GetCurrentRangeVal(&xr,&yr);
    if(xr<0) return ;

	
	int nInc;
    scrollbar.SetScrollInfo(SB_HORZ, &HScrollInfo, true);
	scrollbar.GetScrollInfo(SB_HORZ, &HScrollInfo);

	/*if(nSBCode==SB_THUMBTRACK)
		nPos=HScrollInfo.nTrackPos;
	else
		nPos=HScrollInfo.nPos;*/
	 
	switch (nSBCode)
    {
	    case SB_TOP:        nInc = -m_nHscrollPos;       
		 if(m_nHscrollPos<=30)  nInc=-m_nHscrollPos;
		break;
        
		case SB_BOTTOM:     nInc = HScrollInfo.nMax-m_nHscrollPos;    
		 if(m_nHscrollPos>=HScrollInfo.nMax)   nInc=m_nHscrollPos; 
		 break;
		
		case SB_LINEUP:     nInc =-30;
		 if(m_nHscrollPos<=30)   nInc=-m_nHscrollPos; 
		 break;
        
		case SB_LINEDOWN:   nInc = 30;                             
		 if(m_nHscrollPos>=HScrollInfo.nMax)   nInc=m_nHscrollPos; 
		 break;
        
		case SB_PAGEUP:     nInc = -HORZ_PTS*4;                    
		if(m_nHscrollPos<=30)   nInc=-m_nHscrollPos; 
		break;
        
		case SB_PAGEDOWN:   nInc = HORZ_PTS*4;
		if(m_nHscrollPos>=HScrollInfo.nMax)   nInc=HScrollInfo.nMax-m_nHscrollPos; 
		break;
        case SB_THUMBTRACK: nInc = nPos - m_nHscrollPos;
		
		break;
        default:            nInc = 0;
    }
    if(m_nHscrollPos<0)
	{
			m_nHscrollPos=0;
			nInc=0;
	}
	
  //  nInc = max(-m_nHscrollPos, min(nInc, m_nHscrollMax - m_nHscrollPos));
    if (nInc)
    {
        /*m_nHscrollPos += nInc;
        Exlib.HScrollRangeChk(&m_nHscrollPos);
        int iMove = -HORZ_PTS * nInc;
		//srtposImgx=iMove;
		srtposImgx=-m_nHscrollPos; 
        //ScrollWindow(iMove, 0, NULL, NULL);
        //scrollbar.SetScrollPos(SB_HORZ, m_nHscrollPos, TRUE);
		
//		CtrlReposition();
		//SendMessage(WM_HSCROLL,0,0);
		scrollbar.SetScrollPos(SB_HORZ, m_nHscrollPos, TRUE);
		ScrollWindow(m_nOldHScrlPos-m_nHscrollPos,0,NULL, NULL);
		
        //scrollbar.SetScrollPos(SB_VERT, m_nVscrollPos, TRUE);
		//ImageUpdate();
		//ImageUpdate();
        m_nOldHScrlPos=m_nHscrollPos;
		HScrollInfo.nTrackPos=m_nHscrollPos;
		HScrollInfo.nPos=m_nHscrollPos;
		scrollbar.SetScrollInfo(SB_HORZ,&HScrollInfo,true);*/
		m_nHscrollPos += nInc;
        Exlib.HScrollRangeChk(&m_nHscrollPos);
		if(m_nHscrollPos>xr) return;
        int iMove = -HORZ_PTS * nInc;
		
		srtposImgx=-m_nHscrollPos; 
        
		scrollbar.SetScrollPos(SB_HORZ, m_nHscrollPos, TRUE);
		ScrollWindow(m_nOldHScrlPos-m_nHscrollPos,0,NULL, NULL);
        m_nOldHScrlPos=m_nHscrollPos;
		HScrollInfo.nTrackPos=m_nHscrollPos;
		HScrollInfo.nPos =m_nHscrollPos;
		scrollbar.SetScrollInfo(SB_HORZ,&HScrollInfo,true);
		//Invalidate(false);
		//OnPaint();
	 }

	//Invalidate(NULL);
	//ImageUpdate();
//	CFormView::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CHITSView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	
	if (nHitTest != HTCLIENT)
	{
		return CFormView::OnSetCursor(pWnd, nHitTest, message);
   	}

    



	

	
	

	return CFormView::OnSetCursor(pWnd, nHitTest, message);
}

void CHITSView::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	Invalidate();
	// Do not call CFormView::OnPaint() for painting messages
}

void CHITSView::ResultDraw(bool Good)
{
	
	CClientDC dc(this);
	CRect rect;
	CPen Pen;
	CPen *pOldPen;
	COLORREF color;

	rect.left = 10;					rect.top  = 10;
	rect.right = rect.left + 20;	rect.bottom = rect.top+20;
	if(Good != true)color = F_LIGHTRED;
	else color = F_LIGHTGREEN;
	Pen.CreatePen(PS_SOLID,10,color);
	pOldPen = (CPen *)dc.SelectObject(&Pen);

	if(Good !=true) {   //Fail
		dc.MoveTo(rect.left,rect.top);	dc.LineTo(rect.right,rect.bottom);
		dc.MoveTo(rect.right,rect.top);	dc.LineTo(rect.left,rect.bottom);
		bInspResult=0;
		
	}
	else{
		dc.Ellipse(&rect);
		bInspResult=1;
	}
	dc.SelectObject(pOldPen);
	Pen.DeleteObject();
	
}

void CHITSView::TextOut(short x,short y,CString str,COLORREF bcolor,COLORREF tcolor,short Fontsize,int bFontBold)
{
	//return;
	if(str=="") return;
	CBrush Brush;
	COLORREF pOldTextColor;
	CClientDC dc(this);
	CFont Font,*oldFont; 
	short hs=m_nHscrollPos;
	dc.SetBkMode(TRANSPARENT);
	float zscale= ScrScale;
	short vs=m_nVscrollPos;
    Fontsize+=4;
	if(StrCnt<MAXGRAPHIC-1)
	{
	  GStr[StrCnt].tcolor =tcolor;
	  GStr[StrCnt].bcolor =bcolor;

      GStr[StrCnt].FSize = Fontsize;
      GStr[StrCnt].Fpt.x = x;
	  GStr[StrCnt].Fpt.y = y;
	  if(str.GetLength()<100)
         strcpy_s(GStr[StrCnt].strf,str.operator LPCTSTR());  
	  //GStr[StrCnt].strf = "777";
	  GStr[StrCnt].FontBold=bFontBold;
      StrCnt++; 
	}
	x= short(x*zscale-hs);
	y= short(y*zscale-vs);
	
	//FSize=Fontsize;
	Fontsize = short(Fontsize * zscale);
	Font.CreateFont(Fontsize,Fontsize,0,0,bFontBold,FALSE,FALSE,FALSE,
	DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,
	DEFAULT_PITCH,NULL);
	oldFont = dc.SelectObject(&Font);
	pOldTextColor=dc.SetTextColor(tcolor);
	dc.SetBkColor(bcolor);
	dc.TextOut(x,y,str,strlen(str));
	dc.SelectObject(oldFont);
	dc.SetTextColor(pOldTextColor);
}

void CHITSView::DrawGraphic()
{   
	DrawString();
	//DrawString2();
    DrawBox();
	DrawLine();
	DrawPixel();
}

void CHITSView::BgaGraphicDraw()
{

}

void CHITSView::OnWindowPosChanged(WINDOWPOS FAR* lpwndpos) 
{
	CFormView::OnWindowPosChanged(lpwndpos);
	
	// TODO: Add your message handler code here

}

void CHITSView::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos) 
{
	CFormView::OnWindowPosChanging(lpwndpos);
	
	// TODO: Add your message handler code here
	
}

void CHITSView::Calibration()
{

}



HBRUSH CHITSView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a different brush if the default is not desired
	return m_hBrush;
}
void CHITSView::NextTeachPosScroll(CRect rcTeach)
{
	CPoint cp;
	CRect rc;
	GetClientRect(&rc);
	
	int w =rc.Width();
	int h =rc.Height();
	
	cp.x = (rcTeach.left +rcTeach.right)  /2; 
	cp.y = (rcTeach.top  +rcTeach.bottom) /2;
	
	int xr, yr;
    Exlib.GetCurrentRangeVal(&xr, &yr);
    m_nHscrollPos =GetScrlHPos(cp, ScrScale);
    m_nVscrollPos =GetScrlVPos(cp, ScrScale);
    if(m_nVscrollPos < 10)         m_nVscrollPos =10;
    if(m_nVscrollPos > (yr -1))    m_nVscrollPos =yr -10; 
	if(m_nVscrollPos <=0)         m_nVscrollPos =0;

    if(m_nHscrollPos < 10)         m_nHscrollPos =10;
    if(m_nHscrollPos > (yr -1))    m_nHscrollPos =yr -10; 
	if(m_nHscrollPos <=0)         m_nHscrollPos =0;

    
    SetViewPort();
    ImageUpdate();
    ScrollTrackMove();
	
    Invalidate(true);
    SendMessage(WM_VSCROLL, 0, 0);
    SendMessage(WM_HSCROLL, 0, 0);
	
    OnNcPaint();
}

int CHITSView::GetScrlVPos(CPoint p, float scale)
{
	int pos=0;
	CPoint nowrealp;
    CRect rc;
	
	GetClientRect(&rc);
	int w,h;
	w=rc.Width(); h =rc.Height();
    CPoint dp; 
	dp.x = (LONG)(w/2.0); dp.y = (LONG)(h/2.0);
	
	for(int i=0; i<1000000; i++)
	{		
		nowrealp=Exlib.GetRealPosition(dp,scale,0,pos);
		if(nowrealp.y < p.y)         pos+=1;
		else if(nowrealp.y > p.y)    pos-=1; 
		else if(nowrealp.y==p.y)     break;
	}
	if(pos<0)  return 0;
	return pos;
	
}


int CHITSView::GetScrlHPos(CPoint p, float scale)
{	
	int pos=0;
	CPoint nowrealp;
    CRect rc;
	
	GetClientRect(&rc);
	int w,h;
	w=rc.Width(); h =rc.Height();
    CPoint dp; 
	dp.x = (LONG)(w/2.0); dp.y = (LONG)(h/2.0);
	
	for(int i=0; i<1000000; i++)
	{	
		nowrealp=Exlib.GetRealPosition(dp,scale,pos,0);
		if(nowrealp.x < p.x)         pos+=1;
		else if(nowrealp.x > p.x)    pos-=1; 
		else if(nowrealp.x==p.y)     break;
	}
	
	if(pos<0)  return 0;
	return pos;
}

BOOL m_POPUP;
void CHITSView::CreatePopup(WORD wStyle)
{
	UpdateData(TRUE);
	CPoint ptCursorPos;
	ptCursorPos.x= 669;
	ptCursorPos.y = 232;
	wStyle = AS_CENTER;
	int m_nDispStyle = 0;
	CDemoPopupDlg dlg(ptCursorPos);
	dlg.SetAniStyles(wStyle, AS_CENTER);
	dlg.SetDispStyle((WORD)m_nDispStyle);
	dlg.DoModal();
	return;
}

void CHITSView::OnTimer(UINT nIDEvent) 
{

	CFormView::OnTimer(nIDEvent);
}



int CHITSView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;
	// TODO: Add your specialized creation code here
  	SetTimer(1,1000,NULL);	
	return 0;
}

void CHITSView::OnDestroy() 
{
	CFormView::OnDestroy();


}

LRESULT CHITSView::OnMsgAccept(WPARAM wParam, LPARAM lParam)
{
    //AfxMessageBox("Accpet");
    CString Temp;
//	CMainFrame* pFrame = GetMainWnd();
    Temp.Format("[PGM] CONNECTED Server(%s) Client(%s).",m_pNetWallTalk->GetServerIPAddress(),
                                                          m_pNetWallTalk->GetClientIPAddress());

//	OutputDebugString(Temp);
    return 0;
}
LRESULT CHITSView::OnMsgClose(WPARAM wParam, LPARAM lParam)
{
    //AfxMessageBox("Close");
    CString Temp;
//	CMainFrame* pFrame = GetMainWnd();
    Temp.Format("[PGM] DISCONNECTED!");
 //	pFrame->m_wndInspectionBar.AddLogInlet(TRUE,Temp);

//	OutputDebugString(Temp);
    return 0;
}
int ex_temp_device = 0;
LRESULT CHITSView::OnMsgReceive(WPARAM wParam, LPARAM lParam)
{
    CString Temp,strTemp = _T("");
    BYTE* pByte;
    UINT Size = m_pNetWallTalk->GetReceiveDataSize();       
    pByte = new BYTE[Size + 1];
    m_pNetWallTalk->GetReceiveData(pByte, Size);            
    pByte[Size] = 0x00;
    Temp.Format("[RECEIVE]%s",pByte);
	strTemp.Format("%s",pByte);
	
	CString strMsg;
	strMsg.Format("Receive %d: %s",strTemp.GetLength(),strTemp);
	pFrame1->WriteLog(strMsg);

	if(strTemp.GetLength() <= 8)
	{
		CString m_szSendStr;
		m_szSendStr.Format("!ATH%%005%%MFAIL");
		m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));
		return 0;
	}

	int iLength = atoi(strTemp.Mid(5,3));
	iLength = 9 + iLength;
	strTemp = strTemp.Mid(9,iLength);
	if(strTemp == _T("AUTOMARK"))
	{
//		OutputDebugString("[PGM] AUTOMARK");
		pFrame1->AutoTeachDlg.m_ChkAutoTeach =true;
		//pFrame1->AutoTeachDlg.SetCheck(true);
		pFrame1->AutoTeachDlg.SetCheckFinalAuto(true);

		pFrame1->MBoard.Insp1.m_AutoPopup = TRUE;
		//pFrame1->MBoard.Grab(0,TEACHMODE);				
	}
	else if( strTemp == _T("AUTOPREV") )	//dihans_130610 , Lan 에서 받는 것 추가.
	{
		//dihans_140924 , 추가 , Lot Start시의 시간 업데이트와 수율관련 카운트 초기화
		pFrame1->LanInface.AllAutoModeCheck();
		pFrame1->Desc.DlgDesc1.ResetYield();
		pFrame1->LanInface.AutoYieldReset();
		ErrMessage("Data reset...",1);
//		OutputDebugString("[PGM] AUTOPREV");
		pFrame1->AutoTeachDlg.m_ChkAutoTeach =true;
		pFrame1->AutoTeachDlg.SetCheckPreAuto(true);
		
		/*
		if(pFrame1->bABoard)
		{
			//pFrame1->Board.Insp2.m_AutoPopup = TRUE;
			pFrame1->Board.Grab(1, TEACHMODE);			
		}
		else
		{
			//pFrame1->MBoard.Insp2.m_AutoPopup = TRUE;
			pFrame1->MBoard.Grab(1, TEACHMODE);			
		}
		*/
	}

    delete [] pByte;

    return 0;
}

BOOL CHITSView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if( zDelta > 0 )
	{
		SetRealPointandLogicPoint(pt);
		if(Exlib.GetOverPosition(pt,ScrScale,m_nHscrollPos,m_nVscrollPos)) return FALSE;
		ZoomIn();
		m_nHscrollPos=Exlib.GetHScrlPos((short)pt.x,ScrScale,GetWidth());
		m_nVscrollPos=Exlib.GetVScrlPos((short)pt.y,ScrScale,GetHeight());
		if(HScrollInfo.nMax<=0){
			Invalidate(false);
			m_nHscrollPos=0;
		}
		if(VScrollInfo.nMax<=0)  m_nVscrollPos=0;
		SetViewPort();
		ImageUpdate();
		ScrollTrackMove();

		Invalidate(true);
		SendMessage(WM_VSCROLL,0,0);
		SendMessage(WM_HSCROLL,0,0);
		OnNcPaint();
	}
	else if(zDelta < 0)
	{
		SetRealPointandLogicPoint(pt);
		if(Exlib.GetOverPosition(pt,ScrScale,m_nHscrollPos,m_nVscrollPos)) return FALSE;
		ZoomOut();
		m_nHscrollPos=Exlib.GetHScrlPos((short)pt.x,ScrScale,GetWidth());
		m_nVscrollPos=Exlib.GetVScrlPos((short)pt.y, ScrScale,GetHeight());
		if(HScrollInfo.nMax<=0){
			Invalidate(false);
			m_nHscrollPos=0;
		}
		if(VScrollInfo.nMax<=0)  m_nVscrollPos=0;
		SetViewPort();
		ImageUpdate();
		ScrollTrackMove();
		Invalidate(true);
		SendMessage(WM_VSCROLL,0,0);
		SendMessage(WM_HSCROLL,0,0);
		OnNcPaint();
	}

	CFormView::OnMouseHWheel(nFlags, zDelta, pt);
	return FALSE;
}
