// SetTh.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "SetTh.h"
#include "MainFrm.h"




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SetTh dialog


	
SetTh::SetTh(CWnd* pParent /*=NULL*/)
	: CDialog(SetTh::IDD, pParent)
{
	//{{AFX_DATA_INIT(SetTh)
	m_SetTh = 0;
	//}}AFX_DATA_INIT
	Cam =0;
}


void SetTh::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SetTh)
	DDX_Control(pDX, IDC_EDIT_GRAY, c_EditGray);
	DDX_Control(pDX, IDOK, c_ok);
	DDX_Control(pDX, IDCANCEL, c_cancel);
	DDX_Control(pDX, IDC_SLIDER, m_slider);
	DDX_Text(pDX, IDC_THRES_VALUE, m_SetTh);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SetTh, CDialog)
	//{{AFX_MSG_MAP(SetTh)
	ON_WM_MOVE()
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_EN_CHANGE(IDC_THRES_VALUE, OnChangeThresValue)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SetTh message handlers
//extern _Bconfig Bconfig;

BOOL SetTh::OnInitDialog() 
{
	CDialog::OnInitDialog();
	int x,y;
   	if(Cam == CN_FINAL)
	{
		MarktempImg =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	}
	else if(Cam == CN_PRE)
	{
		InletTempImg =new BYTE[IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE];
	}
	
	c_ok.SetTextAlignment(CBitButton::AlignCenter);//문자열의 정렬 방법 지정 
   	c_cancel.SetTextAlignment(CBitButton::AlignCenter);//문자열의 정렬 방법 지정 
    
	int sx =0, sy =0, dx =0, dy =0;
	sx =Wconfig.ThresholdRect.left;
	sy =Wconfig.ThresholdRect.top;
	dx = Wconfig.ThresholdRect.right  -Wconfig.ThresholdRect.left;
	dy = Wconfig.ThresholdRect.bottom -Wconfig.ThresholdRect.top;
	int MaxDX =0, MaxDY =0;
	if(Cam == CN_FINAL)
	{
		MaxDX =IMAGE_X_SIZE_FINAL;
		MaxDY =IMAGE_Y_SIZE_FINAL;
	}
	else if(Cam == CN_PRE) 
	{
		MaxDX =IMAGE_X_SIZE_PRE;
		MaxDY =IMAGE_Y_SIZE_PRE;
	}
	if((dx < 50) || (dx > MaxDX))    dx =100;
	if((dy < 10) || (dy > MaxDY))    dy =50;        
	SetWindowPos(NULL, sx, sy, dx, dy, SWP_SHOWWINDOW);
	
	//Slider Initial 
	m_slider.SetRange(0, 255);
    for(int i=0; i<=225; i+=25)    m_slider.SetTic(i);
	
	CRect rect;
	GetWindowRect(rect);
	GetDlgItem(IDC_STATIC_THREAD)->GetWindowRect(rect);
	ScreenToClient(rect);
	m_ThreadHold.Create(WS_VISIBLE | WS_CHILD, rect, this, 100);
	m_ThreadHold.InvalidateCtrl();
	
	//pFrame1->MarkProc.GetAutoThreshold(0,)
	 x  =pFrame1->TeachProc.MarkBox.x1;   
	 y  =pFrame1->TeachProc.MarkBox.y1;
	 dx =pFrame1->TeachProc.MarkBox.x2 -pFrame1->TeachProc.MarkBox.x1;
	 dy =pFrame1->TeachProc.MarkBox.y2 -pFrame1->TeachProc.MarkBox.y1;

     int Th = pFrame1->MarkProc.GetAutoThreshold(0,x,y,dx,dy);

    if(Cam == 0)
	{
		m_SetTh =Th;//(BYTE)theApp.MarkPkg.Threshold;
	}
	else if(Cam == 1)
	{
		m_SetTh =(BYTE)theApp.MarkPkg.InThreshold;
	}
	
	if(m_SetTh <= 0)      m_SetTh =0;
	if(m_SetTh >= 255)    m_SetTh =255;
	m_slider.SetPos(m_SetTh);
	
	//색 채우기 
	m_brush.CreateSolidBrush(RGB((int)m_SetTh, (int)m_SetTh, (int)m_SetTh));
	UpdateData(false);
	
	ScreenUpdate();
	
	/*
	if(MarktempImg != NULL)    delete[] MarktempImg;    
	MarktempImg =NULL;
	
	if(InletTempImg != NULL)    delete[] InletTempImg;
	InletTempImg =NULL;
	*/

	return TRUE;  
	// return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void SetTh::ScreenUpdate()
{
	int	i =0, k =0, j =0, x =0, y =0, dx =0, dy =0;
	int thresh =0;
	unsigned char	buffer[256];
	BYTE val =0x00;

	thresh =m_slider.GetPos();
	
	for(k=0; k<256; k++)       buffer[k] =0xff;
	for(k=0; k<thresh; k++)	   buffer[k] =0x00;

    if(Cam == 0)    //Mark 
	{
	    x  =pFrame1->TeachProc.MarkBox.x1;    y =pFrame1->TeachProc.MarkBox.y1;
		dx =pFrame1->TeachProc.MarkBox.x2 -pFrame1->TeachProc.MarkBox.x1;
		dy =pFrame1->TeachProc.MarkBox.y2 -pFrame1->TeachProc.MarkBox.y1;
	
		memcpy(MarktempImg, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL); 

		for(int i=x; i<x+dx; i++)		
		{
			for(j=y; j<y+dy; j++)			
			{
				if(pFrame1->MBoard.InspImg[IT_FINAL][i +j*IMAGE_X_SIZE_FINAL] > thresh)
				{
					val =0xff;
				}
				else
				{
					val =0x00;
				}

				pFrame1->MBoard.InspImg[IT_FINAL][i +j*IMAGE_X_SIZE_FINAL] =val;
			}
		}

		pImgScrnView_FIN->ImageUpdate();
	
		memcpy(pFrame1->MBoard.InspImg[IT_FINAL], MarktempImg, IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	}

	else if(Cam == 1)    //Inlet 
	{
	    x  =pFrame1->TeachProc.InletPixelSumRECT.left;    y =pFrame1->TeachProc.InletPixelSumRECT.top;
		dx =pFrame1->TeachProc.InletPixelSumRECT.right  -pFrame1->TeachProc.InletPixelSumRECT.left;
		dy =pFrame1->TeachProc.InletPixelSumRECT.bottom -pFrame1->TeachProc.InletPixelSumRECT.top;
		
		memcpy(InletTempImg, pFrame1->MBoard.InspImg[IT_PRE], IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE); 

		pImgScrnView_PRE->ImageUpdate();
	
		memcpy(pFrame1->MBoard.InspImg[IT_PRE], InletTempImg, IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE);       
	}	

}

 
/*void SetTh::OnDeltaposSpin1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	*pResult = 0;
	ScreenUpdate();
}*/


void SetTh::OnOK() 
{
	if(Cam == 0)
		theApp.MarkPkg.Threshold =m_slider.GetPos();
	else if(Cam == 1)
	{
		theApp.MarkPkg.InThreshold=m_slider.GetPos();
		//theApp.MarkPkg.ChamperThres =m_slider.GetPos();
	}
	
	CDialog::OnOK();
}


void SetTh::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	// TODO: Add your message handler code here
}


/////////////////////////////////////////////////////////////////////////////
// CNext message handlers
void SetTh::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	if((CSliderCtrl*)pScrollBar == &m_slider)// 3번째인자로 움직인 스크롤바 확인함
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SetTh >= 2)
				m_SetTh -= 2;
			else
				m_SetTh = 0; 
			break;
		case SB_LINERIGHT:
			if(m_SetTh <= 255) 
				m_SetTh += 5;
			else
				m_SetTh = 255;
			break;
		case SB_PAGELEFT:
			if(m_SetTh >= 5) 
				m_SetTh -= 5;
			else
				m_SetTh = 0;
			break;
		case SB_PAGERIGHT:
			if(m_SetTh <= 255) 
				m_SetTh += 5;
			else
				m_SetTh =255;
			break;
		//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SetTh = nPos;
			break;
		
		  }
		
		UpdateData(FALSE);
		UpdateData(TRUE);

		m_slider.SetPos(m_SetTh);    // 단추의 위치 변경
	    
		//////
		m_brush.DeleteObject();
	    m_brush.CreateSolidBrush(RGB((int)m_SetTh,(int)m_SetTh,(int)m_SetTh));
	    c_EditGray.Invalidate();
	}

    ScreenUpdate();
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}


void SetTh::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
    // Do not call CDialog::OnPaint() for painting messages
}


void SetTh::OnChangeThresValue() 
{
	UpdateData(true);

	m_slider.SetPos(m_SetTh);    // 단추의 위치 변경
	
	m_brush.DeleteObject();
	m_brush.CreateSolidBrush(RGB((int)m_SetTh, (int)m_SetTh, (int)m_SetTh));
	c_EditGray.Invalidate();
	
	// TODO: Add your control notification handler code here
	
}


HBRUSH SetTh::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(pWnd->GetDlgCtrlID() == IDC_EDIT_GRAY)
		return (HBRUSH)m_brush;

	// TODO: Return a different brush if the default is not desired
	
	return hbr;
}


/////////////////////////////////////////////////////////////////////////////
// CNext message handlers
void SetTh::OnDestroy() 
{
	CDialog::OnDestroy();
	// TODO: Add your message handler code here
	
	CRect rect;
	GetWindowRect(&rect);

	if(Cam == 0)
	{
		if(MarktempImg != NULL)
		{
			delete[] MarktempImg;
			MarktempImg =NULL;
		}
	}
	else if(Cam == 1)
	{
		if(InletTempImg != NULL)
		{
			delete[] InletTempImg;
			InletTempImg =NULL;
		}
	}

	//현재 Window 좌표 저장 
	Wconfig.ThresholdRect.left   =rect.left;
	Wconfig.ThresholdRect.top    =rect.top;
	Wconfig.ThresholdRect.right  =rect.right;
	Wconfig.ThresholdRect.bottom =rect.bottom;
}
