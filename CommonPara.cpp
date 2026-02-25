// CommonPara.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "CommonPara.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCommonPara dialog


CCommonPara::CCommonPara(CWnd* pParent /*=NULL*/)
	: CDialog(CCommonPara::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCommonPara)
	m_InPkgPitchX = 0;
	m_InPkgPitchY = 0;
	m_InPkgRangeX = 0;
	m_InPkgRangeY = 0;
	m_OutPkgPitchX = 0;
	m_OutPkgPitchY = 0;
	m_OutPkgRangeX = 0;
	m_OutPkgRangeY = 0;
	m_ShutTray = 0;
	m_TrayColNum = 0;
	m_TrayRowNum = 0;
	m_PkgCol = 0;
	m_PkgRow = 0;
	m_DataAutomatic = FALSE;
	m_boundary = 0;

	for(int i = 0 ; i < 3 ; i++ )
	{
		m_SldFinalGainVal[i] = 0.0f;
		m_SldFinalOffsetVal[i] = 0;
		m_SldPreGainVal[i] = 0.0f;
		m_SldPreOffsetVal[i] = 0;
	}

	//}}AFX_DATA_INIT
}


void CCommonPara::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCommonPara)
	DDX_Text(pDX, IDC_IN_PKG_PITCH_X, m_InPkgPitchX);
	DDX_Text(pDX, IDC_IN_PKG_PITCH_Y, m_InPkgPitchY);
	DDX_Text(pDX, IDC_IN_PKG_RANGE_X, m_InPkgRangeX);
	DDX_Text(pDX, IDC_IN_PKG_RANGE_Y, m_InPkgRangeY);
	DDX_Text(pDX, IDC_OUT_PKG_PITCH_X, m_OutPkgPitchX);
	DDX_Text(pDX, IDC_OUT_PKG_PITCH_Y, m_OutPkgPitchY);
	DDX_Text(pDX, IDC_OUT_PKG_RANGE_X, m_OutPkgRangeX);
	DDX_Text(pDX, IDC_OUT_PKG_RANGE_Y, m_OutPkgRangeY);
	DDX_Text(pDX, IDC_SHUT_TRAY, m_ShutTray);
	DDX_Text(pDX, IDC_TRAY_COL_NUM, m_TrayColNum);
	DDX_Text(pDX, IDC_TRAY_ROW_NUM, m_TrayRowNum);
	DDX_Text(pDX, IDC_TRAYPKG_COL, m_PkgCol);
	DDX_Text(pDX, IDC_TRAYPKG_ROW, m_PkgRow);

	DDX_Control(pDX, IDC_SLD_PRE_OFFSET, m_SldPreOffset[0]);
	DDX_Control(pDX, IDC_SLD_PRE_GAIN, m_SldPreGain[0]);
	DDX_Control(pDX, IDC_SLD_PRE_OFFSET_EDGE, m_SldPreOffset[1]);
	DDX_Control(pDX, IDC_SLD_PRE_GAIN_EDGE, m_SldPreGain[1]);

	DDX_Text(pDX, IDC_EDIT_PRE_GAIN, m_SldPreGainVal[0]);
	DDX_Text(pDX, IDC_EDIT_PRE_OFFSET, m_SldPreOffsetVal[0]);
	DDX_Text(pDX, IDC_EDIT_PRE_GAIN_EDGE, m_SldPreGainVal[1]);
	DDX_Text(pDX, IDC_EDIT_PRE_OFFSET_EDGE, m_SldPreOffsetVal[1]);

	DDX_Control(pDX, IDC_SLD_FINAL_OFFSET, m_SldFinalOffset[0]);
	DDX_Control(pDX, IDC_SLD_FINAL_GAIN, m_SldFinalGain[0]);
	DDX_Control(pDX, IDC_SLD_FINAL_OFFSET_EDGE, m_SldFinalOffset[1]);
	DDX_Control(pDX, IDC_SLD_FINAL_GAIN_EDGE, m_SldFinalGain[1]);
	DDX_Control(pDX, IDC_SLD_FINAL_OFFSET_CRACK, m_SldFinalOffset[2]);
	DDX_Control(pDX, IDC_SLD_FINAL_GAIN_CRACK, m_SldFinalGain[2]);

	DDX_Text(pDX, IDC_EDIT_FINAL_GAIN, m_SldFinalGainVal[0]);
	DDX_Text(pDX, IDC_EDIT_FINAL_OFFSET, m_SldFinalOffsetVal[0]);
	DDX_Text(pDX, IDC_EDIT_FINAL_GAIN_EDGE, m_SldFinalGainVal[1]);
	DDX_Text(pDX, IDC_EDIT_FINAL_OFFSET_EDGE, m_SldFinalOffsetVal[1]);
	DDX_Text(pDX, IDC_EDIT_FINAL_GAIN_CRACK, m_SldFinalGainVal[2]);
	DDX_Text(pDX, IDC_EDIT_FINAL_OFFSET_CRACK, m_SldFinalOffsetVal[2]);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCommonPara, CDialog)
	//{{AFX_MSG_MAP(CCommonPara)
	ON_WM_SYSCOMMAND()
	ON_EN_CHANGE(IDC_SHUT_TRAY, OnChangeShutTray)
	ON_EN_CHANGE(IDC_TRAYPKG_COL, OnChangeTraypkgCol)
	ON_EN_CHANGE(IDC_TRAYPKG_ROW, OnChangeTraypkgRow)
	ON_EN_CHANGE(IDC_TRAY_COL_NUM, OnChangeTrayColNum)
	ON_EN_CHANGE(IDC_TRAY_ROW_NUM, OnChangeTrayRowNum)
	ON_EN_CHANGE(IDC_IN_PKG_PITCH_X, OnChangeInPkgPitchX)
	ON_EN_CHANGE(IDC_IN_PKG_PITCH_Y, OnChangeInPkgPitchY)
	ON_EN_CHANGE(IDC_OUT_PKG_PITCH_X, OnChangeOutPkgPitchX)
	ON_EN_CHANGE(IDC_IN_PKG_RANGE_X, OnChangeInPkgRangeX)
	ON_EN_CHANGE(IDC_IN_PKG_RANGE_Y, OnChangeInPkgRangeY)
	ON_EN_CHANGE(IDC_OUT_PKG_RANGE_X, OnChangeOutPkgRangeX)
	ON_EN_CHANGE(IDC_OUT_PKG_RANGE_Y, OnChangeOutPkgRangeY)
	ON_EN_CHANGE(IDC_OUT_PKG_PITCH_Y, OnChangeOutPkgPitchY)
	ON_WM_HSCROLL()
	ON_NOTIFY(UDN_DELTAPOS, IDC_TRAYPKG_ROW_SPIN, OnDeltaposTraypkgRowSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_TRAYPKG_COL_SPIN, OnDeltaposTraypkgColSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_TRAY_COL_NUM_SPIN, OnDeltaposTrayColNumSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_TRAY_ROW_NUM_SPIN, OnDeltaposTrayRowNumSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_COL_PITCH_SPIN, OnDeltaposMarkPkgColPitchSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_ROW_PITCH_SPIN, OnDeltaposMarkPkgRowPitchSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_COL_PITCH_SPIN2, OnDeltaposMarkPkgColPitchSpin2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_ROW_PITCH_SPIN2, OnDeltaposMarkPkgRowPitchSpin2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_COL_PITCH_SPIN3, OnDeltaposMarkPkgColPitchSpin3)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_ROW_PITCH_SPIN3, OnDeltaposMarkPkgRowPitchSpin3)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_COL_PITCH_SPIN4, OnDeltaposMarkPkgColPitchSpin4)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_PKG_ROW_PITCH_SPIN4, OnDeltaposMarkPkgRowPitchSpin4)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_LIGHT_VAL, &CCommonPara::OnBnClickedLightVal)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCommonPara message handlers

BOOL CCommonPara::OnInitDialog() 
{
	CDialog::OnInitDialog();

	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add extra initialization here	
	m_InPkgRangeX   = theApp.MarkPkg.InPkgRangeX;
	m_InPkgRangeY   = theApp.MarkPkg.InPkgRangeY;
	
	m_InPkgPitchX	= theApp.MarkPkg.InPkgPitchX;
	m_InPkgPitchY   = theApp.MarkPkg.InPkgPitchY;
	m_OutPkgPitchX	= theApp.MarkPkg.OutPkgPitchX;
	m_OutPkgPitchY	= theApp.MarkPkg.OutPkgPitchY;

	m_OutPkgRangeX  = theApp.MarkPkg.OutPkgRangeX;
	m_OutPkgRangeY  = theApp.MarkPkg.OutPkgRangeY;
	m_ShutTray      = theApp.MarkPkg.ShutTray;
	m_TrayColNum    = theApp.MarkPkg.TrayColNum;
	m_TrayRowNum    = theApp.MarkPkg.TrayRowNum;
	m_PkgCol        = theApp.MarkPkg.PkgCol;
	m_PkgRow        = theApp.MarkPkg.PkgRow;
	m_boundary		= theApp.MarkPkg.ElimateDay;
  
	UpdateData(false);
	OnChangeInPkgPitchX();
    OnChangeInPkgPitchY();
	OnChangeOutPkgPitchX();
	OnChangeInPkgRangeX();
	OnChangeInPkgRangeY();
	OnChangeOutPkgRangeX();
	OnChangeOutPkgRangeY();
	OnChangeOutPkgPitchY();
	
	//for(int n = 0 ; n < 3 ; n++)
	//{
	//	//  final gain
	//	m_SldFinalGain[n].SetRange(0, 30, TRUE);
	//	for( int i = 0; i <= 30; i++)
	//		m_SldFinalGain[n].SetTic(i);
	//
	//	if(theApp.MarkPkg.SldFinalGainVal[n] <= 0.0f)    
	//		theApp.MarkPkg.SldFinalGainVal[n] =0.0f;
	//	if(theApp.MarkPkg.SldFinalGainVal[n] > 3.0f)    
	//		theApp.MarkPkg.SldFinalGainVal[n] =3.0f;

	//	m_SldFinalGainVal[n] = theApp.MarkPkg.SldFinalGainVal[n];
	//	m_SldFinalGain[n].SetPos((int)theApp.MarkPkg.SldFinalGainVal[n]*10);    //슬라이더 정수 표현 

	//	//  final offset
	//	m_SldFinalOffset[n].SetRange(-250, 250, TRUE);
	//	for(int i =- 250; i <= 250; i++)
	//		m_SldFinalOffset[n].SetTic(i);

	//	if(theApp.MarkPkg.SldFinalOffsetVal[n] <= -250)    
	//		theApp.MarkPkg.SldFinalOffsetVal[n] =-250;
	//	if(theApp.MarkPkg.SldFinalOffsetVal[n] >= 250)    
	//		theApp.MarkPkg.SldFinalOffsetVal[n] =250;

	//	m_SldFinalOffsetVal[n] = theApp.MarkPkg.SldFinalOffsetVal[n];
	//	m_SldFinalOffset[n].SetPos(theApp.MarkPkg.SldFinalOffsetVal[n]);    //슬라이더 정수 표현 

	//	if( n < 2 )
	//	{
	//		//  pre gain
	//		m_SldPreGain[n].SetRange(0, 30, TRUE);
	//		for(int i = 0; i <= 30; i++)
	//			m_SldPreGain[n].SetTic(i);
	//
	//		if(theApp.MarkPkg.SldPreGainVal[n] <= 0.0f)    
	//			theApp.MarkPkg.SldPreGainVal[n] = 0.0f;
	//		if(theApp.MarkPkg.SldPreGainVal[n] > 3.0f)    
	//			theApp.MarkPkg.SldPreGainVal[n] =3.0f;

	//		m_SldPreGainVal[n] = theApp.MarkPkg.SldPreGainVal[n];
	//		m_SldPreGain[n].SetPos((int)theApp.MarkPkg.SldPreGainVal[n]*10);    //슬라이더 정수 표현 

	//		//  pre offset
	//		m_SldPreOffset[n].SetRange(-250, 250, TRUE);
	//		for(int i =- 250; i <= 250; i++)
	//			m_SldPreOffset[n].SetTic(i);

	//		if(theApp.MarkPkg.SldPreOffsetVal[n] <= -250)    
	//			theApp.MarkPkg.SldPreOffsetVal[n] =-250;
	//		if(theApp.MarkPkg.SldPreOffsetVal[n] >= 250)    
	//			theApp.MarkPkg.SldPreOffsetVal[n] =250;

	//		m_SldPreOffsetVal[n] = theApp.MarkPkg.SldPreOffsetVal[n];
	//		m_SldPreOffset[n].SetPos(theApp.MarkPkg.SldPreOffsetVal[n]);    //슬라이더 정수 표현 
	//	}
	//}

	//  pre gain
	m_SldPreGain[0].SetRange(0, 30, TRUE);
	for(int i = 0; i <= 30; i++)
		m_SldPreGain[0].SetTic(i);

	if(theApp.MarkPkg.SldPreGainVal <= 0.0f)    
		theApp.MarkPkg.SldPreGainVal = 0.0f;
	if(theApp.MarkPkg.SldPreGainVal > 3.0f)    
		theApp.MarkPkg.SldPreGainVal =3.0f;

	m_SldPreGainVal[0] = theApp.MarkPkg.SldPreGainVal;
	m_SldPreGain[0].SetPos((int)(theApp.MarkPkg.SldPreGainVal*10));    //슬라이더 정수 표현 

	//  pre offset
	m_SldPreOffset[0].SetRange(-250, 250, TRUE);
	for(int i =- 250; i <= 250; i++)
		m_SldPreOffset[0].SetTic(i);

	if(theApp.MarkPkg.SldPreOffsetVal <= -250)    
		theApp.MarkPkg.SldPreOffsetVal =-250;
	if(theApp.MarkPkg.SldPreOffsetVal >= 250)    
		theApp.MarkPkg.SldPreOffsetVal =250;

	m_SldPreOffsetVal[0] = theApp.MarkPkg.SldPreOffsetVal;
	m_SldPreOffset[0].SetPos(theApp.MarkPkg.SldPreOffsetVal);    //슬라이더 정수 표현 
	//  pre gain_Edge
	m_SldPreGain[1].SetRange(0, 30, TRUE);
	for(int i = 0; i <= 30; i++)
		m_SldPreGain[1].SetTic(i);

	if(theApp.MarkPkg.SldPreGainVal_Edge <= 0.0f)    
		theApp.MarkPkg.SldPreGainVal_Edge = 0.0f;
	if(theApp.MarkPkg.SldPreGainVal_Edge > 3.0f)    
		theApp.MarkPkg.SldPreGainVal_Edge =3.0f;

	m_SldPreGainVal[1] = theApp.MarkPkg.SldPreGainVal_Edge;
	m_SldPreGain[1].SetPos((int)(theApp.MarkPkg.SldPreGainVal_Edge*10));    //슬라이더 정수 표현 

	//  pre offset_Edge
	m_SldPreOffset[1].SetRange(-250, 250, TRUE);
	for(int i =- 250; i <= 250; i++)
		m_SldPreOffset[1].SetTic(i);

	if(theApp.MarkPkg.SldPreOffsetVal_Edge <= -250)    
		theApp.MarkPkg.SldPreOffsetVal_Edge =-250;
	if(theApp.MarkPkg.SldPreOffsetVal_Edge >= 250)    
		theApp.MarkPkg.SldPreOffsetVal_Edge =250;

	m_SldPreOffsetVal[1] = theApp.MarkPkg.SldPreOffsetVal_Edge;
	m_SldPreOffset[1].SetPos(theApp.MarkPkg.SldPreOffsetVal_Edge);    //슬라이더 정수 표현 

	//  final gain
	m_SldFinalGain[0].SetRange(0, 30, TRUE);
	for(int i = 0; i <= 30; i++)
		m_SldFinalGain[0].SetTic(i);

	if(theApp.MarkPkg.SldFinalGainVal <= 0.0f)    
		theApp.MarkPkg.SldFinalGainVal =0.0f;
	if(theApp.MarkPkg.SldFinalGainVal > 3.0f)    
		theApp.MarkPkg.SldFinalGainVal =3.0f;

	m_SldFinalGainVal[0] = theApp.MarkPkg.SldFinalGainVal;
	m_SldFinalGain[0].SetPos((int)(theApp.MarkPkg.SldFinalGainVal*10));    //슬라이더 정수 표현 

	//  final offset
	m_SldFinalOffset[0].SetRange(-250, 250, TRUE);
	for(int i =- 250; i <= 250; i++)
		m_SldFinalOffset[0].SetTic(i);

	if(theApp.MarkPkg.SldFinalOffsetVal <= -250)    
		theApp.MarkPkg.SldFinalOffsetVal =-250;
	if(theApp.MarkPkg.SldFinalOffsetVal >= 250)    
		theApp.MarkPkg.SldFinalOffsetVal =250;

	m_SldFinalOffsetVal[0] = theApp.MarkPkg.SldFinalOffsetVal;
	m_SldFinalOffset[0].SetPos(theApp.MarkPkg.SldFinalOffsetVal);    //슬라이더 정수 표현 

	//  final gain_edge 20171224 JW
	m_SldFinalGain[1].SetRange(0, 30, TRUE);
	for(int i = 0; i <= 30; i++)
		m_SldFinalGain[1].SetTic(i);

	if(theApp.MarkPkg.SldFinalGainVal_Edge <= 0.0f)    
		theApp.MarkPkg.SldFinalGainVal_Edge =0.0f;
	if(theApp.MarkPkg.SldFinalGainVal_Edge > 3.0f)    
		theApp.MarkPkg.SldFinalGainVal_Edge =3.0f;

	m_SldFinalGainVal[1] = theApp.MarkPkg.SldFinalGainVal_Edge;
	m_SldFinalGain[1].SetPos((int)(theApp.MarkPkg.SldFinalGainVal_Edge*10));    //슬라이더 정수 표현 

	//  final offset_edge 20171224 JW
	m_SldFinalOffset[1].SetRange(-250, 250, TRUE);
	for(int i =- 250; i <= 250; i++)
		m_SldFinalOffset[1].SetTic(i);

	if(theApp.MarkPkg.SldFinalOffsetVal_Edge <= -250)    
		theApp.MarkPkg.SldFinalOffsetVal_Edge =-250;
	if(theApp.MarkPkg.SldFinalOffsetVal_Edge >= 250)    
		theApp.MarkPkg.SldFinalOffsetVal_Edge =250;

	m_SldFinalOffsetVal[1] = theApp.MarkPkg.SldFinalOffsetVal_Edge;
	m_SldFinalOffset[1].SetPos(theApp.MarkPkg.SldFinalOffsetVal_Edge);    //슬라이더 정수 표현

	//  final gain_crack 20200421 JW
	m_SldFinalGain[2].SetRange(0, 30, TRUE);
	for(int i = 0; i <= 30; i++)
		m_SldFinalGain[2].SetTic(i);

	if(theApp.MarkPkg.fSldFinalGainVal_Crack <= 0.0f)    
		theApp.MarkPkg.fSldFinalGainVal_Crack =0.0f;
	if(theApp.MarkPkg.fSldFinalGainVal_Crack > 3.0f)    
		theApp.MarkPkg.fSldFinalGainVal_Crack =3.0f;

	m_SldFinalGainVal[2] = theApp.MarkPkg.fSldFinalGainVal_Crack;
	m_SldFinalGain[2].SetPos((int)(theApp.MarkPkg.fSldFinalGainVal_Crack*10));    //슬라이더 정수 표현 

	//  final offset_crack 20200421 JW
	m_SldFinalOffset[2].SetRange(-250, 250, TRUE);
	for(int i =- 250; i <= 250; i++)
		m_SldFinalOffset[2].SetTic(i);

	if(theApp.MarkPkg.nSldFinalOffsetVal_Crack <= -250)    
		theApp.MarkPkg.nSldFinalOffsetVal_Crack =-250;
	if(theApp.MarkPkg.nSldFinalOffsetVal_Crack >= 250)    
		theApp.MarkPkg.nSldFinalOffsetVal_Crack =250;

	m_SldFinalOffsetVal[2] = theApp.MarkPkg.nSldFinalOffsetVal_Crack;
	m_SldFinalOffset[2].SetPos(theApp.MarkPkg.nSldFinalOffsetVal_Crack);    //슬라이더 정수 표현

	RECT Rect;
	GetWindowRect(&Rect);
	MoveWindow(400, 36, Rect.right-Rect.left, Rect.bottom-Rect.top);	

	///////////////////////////////////////////////////////////////////////////////////////////////
	//Data Automatic Elimination
	
	///////////////////////////////////////////////////////////////////////////////////////////////

	UpdateData(false);

    
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CCommonPara::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID == SC_CLOSE)
	{
		//AfxMessageBox("Parameter Setting을 종료합니다..\n파일 저장을 원하시면 File Manager에서 저장 하여주십시요");
		DestroyWindow();
		if(pFrame1->ParaWindow.pCommonParaDlg != NULL)
		{
				delete pFrame1->ParaWindow.pCommonParaDlg;
				pFrame1->ParaWindow.pCommonParaDlg =NULL;
		}
		return;
	}

	CDialog::OnSysCommand(nID, lParam);
}

BEGIN_EVENTSINK_MAP(CCommonPara, CDialog)
    //{{AFX_EVENTSINK_MAP(CCommonPara)
	ON_EVENT(CCommonPara, IDC_SAVE, -600 /* Click */, OnClickSave, VTS_NONE)
	ON_EVENT(CCommonPara, IDC_CLOSE, -600 /* Click */, OnClickClose, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CCommonPara::OnClickSave() 
{
	// TODO: Add your control notification handler code here
	
	UpdateData(true);
	theApp.MarkPkg.InPkgRangeX  = m_InPkgRangeX;
	theApp.MarkPkg.InPkgRangeY  = m_InPkgRangeY;
	
	theApp.MarkPkg.InPkgPitchX  = m_InPkgPitchX;
	theApp.MarkPkg.InPkgPitchY  = m_InPkgPitchY;
	
	theApp.MarkPkg.OutPkgRangeX = m_OutPkgRangeX;
	theApp.MarkPkg.OutPkgRangeY = m_OutPkgRangeY;
	
	theApp.MarkPkg.OutPkgPitchX = m_OutPkgPitchX;
	theApp.MarkPkg.OutPkgPitchY = m_OutPkgPitchY;

	
	theApp.MarkPkg.ShutTray     = m_ShutTray;
	theApp.MarkPkg.TrayColNum   = m_TrayColNum;
	theApp.MarkPkg.TrayRowNum   = m_TrayRowNum;
	theApp.MarkPkg.PkgCol       = m_PkgCol;
	theApp.MarkPkg.PkgRow       = m_PkgRow;

	theApp.MarkPkg.ElimateDay	= m_boundary;

// 	for(int i = 0 ; i < 3 ; i++)
// 	{
// 		if( i < 2 )
// 		{
// 		/// khh   gain& offset save		// DK Varialble changed array, controlls added
// 			if(m_SldPreGainVal[i] <= 0.0f)    m_SldPreGainVal[i] =0.0f;
// 			if(m_SldPreGainVal[i] >= 3.0f)    m_SldPreGainVal[i] =3.0f;
// 			theApp.MarkPkg.SldPreGainVal[i] =m_SldPreGainVal[i];       //Inlet Camera Offset Value 
// 			m_SldPreGain[i].SetPos((int)theApp.MarkPkg.SldPreGainVal[i]*10);    //슬라이더 정수 표현 
// 
// 			if(m_SldPreOffsetVal[i] <= -250)    m_SldPreOffsetVal[i] =-250;
// 			if(m_SldPreOffsetVal[i] >= 250)    m_SldPreOffsetVal[i] =250;
// 			theApp.MarkPkg.SldPreOffsetVal[i] =m_SldPreOffsetVal[i];       //Inlet Camera Offset Value 
// 			m_SldPreOffset[i].SetPos(theApp.MarkPkg.SldPreOffsetVal[i]);    //슬라이더 정수 표현 
// 		}
// 	
// 		if(m_SldFinalGainVal[i] <= 0.0f)    m_SldFinalGainVal[i] =0.0f;
// 		if(m_SldFinalGainVal[i] >= 3.0f)    m_SldFinalGainVal[i] =3.0f;
// 		theApp.MarkPkg.SldFinalGainVal[i] =m_SldFinalGainVal[i];       //Inlet Camera Offset Value 
// 		m_SldFinalGain[i].SetPos((int)theApp.MarkPkg.SldFinalGainVal[i]*10);    //슬라이더 정수 표현 
// 
// 		if(m_SldFinalOffsetVal[i] <= -250)    m_SldFinalOffsetVal[i] =-250;
// 		if(m_SldFinalOffsetVal[i] >= 250)    m_SldFinalOffsetVal[i] =250;
// 		theApp.MarkPkg.SldFinalOffsetVal[i] =m_SldFinalOffsetVal[i];       //Inlet Camera Offset Value 
// 		m_SldFinalOffset[i].SetPos(theApp.MarkPkg.SldFinalOffsetVal[i]);    //슬라이더 정수 표현 
// 	}

	/// khh   gain& offset save
	if(m_SldPreGainVal[0] <= 0.0f)    m_SldPreGainVal[0] =0.0f;
	if(m_SldPreGainVal[0] >= 3.0f)    m_SldPreGainVal[0] =3.0f;
	theApp.MarkPkg.SldPreGainVal =m_SldPreGainVal[0];       //Inlet Camera Offset Value 
	m_SldPreGain[0].SetPos((int)(theApp.MarkPkg.SldPreGainVal*10));    //슬라이더 정수 표현 

	if(m_SldPreOffsetVal[0] <= -250)    m_SldPreOffsetVal[0] =-250;
	if(m_SldPreOffsetVal[0] >= 250)    m_SldPreOffsetVal[0] =250;
	theApp.MarkPkg.SldPreOffsetVal =m_SldPreOffsetVal[0];       //Inlet Camera Offset Value 
	m_SldPreOffset[0].SetPos(theApp.MarkPkg.SldPreOffsetVal);    //슬라이더 정수 표현 

	if(m_SldFinalGainVal[0] <= 0.0f)    m_SldFinalGainVal[0] =0.0f;
	if(m_SldFinalGainVal[0] >= 3.0f)    m_SldFinalGainVal[0] =3.0f;
	theApp.MarkPkg.SldFinalGainVal =m_SldFinalGainVal[0];       //Outlet Camera Offset Value 
	m_SldFinalGain[0].SetPos((int)(theApp.MarkPkg.SldFinalGainVal*10));    //슬라이더 정수 표현 

	if(m_SldFinalOffsetVal[0] <= -250)    m_SldFinalOffsetVal[0] =-250;
	if(m_SldFinalOffsetVal[0] >= 250)    m_SldFinalOffsetVal[0] =250;
	theApp.MarkPkg.SldFinalOffsetVal =m_SldFinalOffsetVal[0];       //Outlet Camera Offset Value 
	m_SldFinalOffset[0].SetPos(theApp.MarkPkg.SldFinalOffsetVal);    //슬라이더 정수 표현 

	/// JW   Edge gain& offset save
	if(m_SldPreGainVal[1] <= 0.0f)    m_SldPreGainVal[1] =0.0f;
	if(m_SldPreGainVal[1] >= 3.0f)    m_SldPreGainVal[1] =3.0f;
	theApp.MarkPkg.SldPreGainVal_Edge = m_SldPreGainVal[1];       //Inlet Camera Edge Gain Value 
	m_SldPreGain[1].SetPos((int)(theApp.MarkPkg.SldPreGainVal_Edge*10));    //슬라이더 정수 표현 

	if(m_SldPreOffsetVal[1] <= -250)    m_SldPreOffsetVal[1] =-250;
	if(m_SldPreOffsetVal[1] >= 250)    m_SldPreOffsetVal[1] =250;
	theApp.MarkPkg.SldPreOffsetVal_Edge =m_SldPreOffsetVal[1];       //Inlet Camera Edge Offset Value 
	m_SldPreOffset[1].SetPos(theApp.MarkPkg.SldPreOffsetVal_Edge);    //슬라이더 정수 표현 

	if(m_SldFinalGainVal[1] <= 0.0f)    m_SldFinalGainVal[1] =0.0f;
	if(m_SldFinalGainVal[1] >= 3.0f)    m_SldFinalGainVal[1] =3.0f;
	theApp.MarkPkg.SldFinalGainVal_Edge =m_SldFinalGainVal[1];       //Outlet Camera Edge Gain Value 
	m_SldFinalGain[1].SetPos((int)(theApp.MarkPkg.SldFinalGainVal_Edge*10));    //슬라이더 정수 표현 

	if(m_SldFinalOffsetVal[1] <= -250)    m_SldFinalOffsetVal[1] =-250;
	if(m_SldFinalOffsetVal[1] >= 250)    m_SldFinalOffsetVal[1] =250;
	theApp.MarkPkg.SldFinalOffsetVal_Edge =m_SldFinalOffsetVal[1];       //Outlet Camera Edge Offset Value 
	m_SldFinalOffset[1].SetPos(theApp.MarkPkg.SldFinalOffsetVal_Edge);    //슬라이더 정수 표현

	if(m_SldFinalGainVal[2] <= 0.0f)    m_SldFinalGainVal[2] =0.0f;
	if(m_SldFinalGainVal[2] >= 3.0f)    m_SldFinalGainVal[2] =3.0f;
	theApp.MarkPkg.fSldFinalGainVal_Crack =m_SldFinalGainVal[2];       //Outlet Camera Crack Gain Value 
	m_SldFinalGain[2].SetPos((int)(theApp.MarkPkg.fSldFinalGainVal_Crack*10));    //슬라이더 정수 표현 

	if(m_SldFinalOffsetVal[2] <= -250)    m_SldFinalOffsetVal[2] =-250;
	if(m_SldFinalOffsetVal[2] >= 250)    m_SldFinalOffsetVal[2] =250;
	theApp.MarkPkg.nSldFinalOffsetVal_Crack =m_SldFinalOffsetVal[2];       //Outlet Camera Crack Offset Value 
	m_SldFinalOffset[2].SetPos(theApp.MarkPkg.nSldFinalOffsetVal_Crack);    //슬라이더 정수 표현

}

void CCommonPara::AutoCalculateInspNum()
{
	int RealVerNum;

	if(m_PkgRow<=0) m_PkgRow=1;
    RealVerNum = m_PkgRow*(m_TrayRowNum / m_PkgRow)+(m_TrayRowNum % m_PkgRow);
	if(m_TrayRowNum % m_PkgRow)
	   RealVerNum+=(m_PkgRow -(RealVerNum%m_PkgRow));
    

	int RealHorNum;
	if(m_PkgCol<=0) m_PkgCol=1;
    RealHorNum = m_PkgCol*(m_TrayColNum / m_PkgCol);//+(m_TrayHorNum % m_InPkgCol);
	
	if(m_TrayColNum % m_PkgCol)
	   RealHorNum+=(m_PkgCol -(RealHorNum%m_PkgCol));
    	
	m_ShutTray=(RealVerNum*RealHorNum)/(m_PkgRow*m_PkgCol);

    UpdateData(false);
}

void CCommonPara::OnChangeShutTray() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	UpdateData(true);
//	AutoCalculateInspNum();
	// TODO: Add your control notification handler code here
	
}

void CCommonPara::OnChangeTraypkgCol() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	AutoCalculateInspNum();
}

void CCommonPara::OnChangeTraypkgRow() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	AutoCalculateInspNum();
}

void CCommonPara::OnChangeTrayColNum() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO: Add your control notification handler code here

	UpdateData(true);
	AutoCalculateInspNum();
}

void CCommonPara::OnChangeTrayRowNum() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	// TODO: Add your control notification handler code here
	UpdateData(true);
	AutoCalculateInspNum();
}

void CCommonPara::OnClickClose() 
{
	// TODO: Add your control notification handler code here
	DestroyWindow();
	if(pFrame1->ParaWindow.pCommonParaDlg != NULL)    
	{
		delete pFrame1->ParaWindow.pCommonParaDlg;
		pFrame1->ParaWindow.pCommonParaDlg =NULL;
	}
}

void CCommonPara::OnChangeInPkgPitchX() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_InPkgPitchX  * theApp.CaliData.Cali_X[1]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_IN_PKG_PITCH_X_MM,str);
}

void CCommonPara::OnChangeInPkgPitchY() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
		UpdateData(true);
	float mm=(float)m_InPkgPitchY  * theApp.CaliData.Cali_X[1]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_IN_PKG_PITCH_Y_MM,str);
}

void CCommonPara::OnChangeOutPkgPitchX() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
		UpdateData(true);
	float mm=(float)m_OutPkgPitchX  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_OUT_PKG_PITCH_X_MM,str);
}

void CCommonPara::OnChangeInPkgRangeX() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
		UpdateData(true);
	float mm=(float)m_InPkgRangeX  * theApp.CaliData.Cali_X[1]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_IN_PKG_RANGE_X_MM,str);
}

void CCommonPara::OnChangeInPkgRangeY() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
		UpdateData(true);
	float mm=(float)m_InPkgRangeY  * theApp.CaliData.Cali_X[1]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_IN_PKG_RANGE_Y_MM,str);
}

void CCommonPara::OnChangeOutPkgRangeX() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
		UpdateData(true);
	float mm=(float)m_OutPkgRangeX  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_OUT_PKG_RANGE_X_MM,str);
}

void CCommonPara::OnChangeOutPkgRangeY() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_OutPkgRangeY  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_OUT_PKG_RANGE_Y_MM,str);
}

void CCommonPara::OnChangeOutPkgPitchY() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_OutPkgPitchY  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_OUT_PKG_PITCH_Y_MM,str);

}


// DK 20200902 - nPart 0:Final, 1:Pre - nIdx 0:Marking, 1:Edge, 2:Crack
// void CCommonPara::SetSBValueCamGainOffset(int nPart, BOOL bOffset, int nIdx, UINT nSBCode, UINT nPos)
// {
// 	if(bOffset)		// Offset Control
// 	{
// 		if( nPart == 0 )	// Final Vision
// 		{
// 			switch(nSBCode)
// 			{
// 			case SB_LINELEFT:
// 				if		(m_SldFinalOffsetVal[nIdx] >= -250)				m_SldFinalOffsetVal[nIdx] -= 1;
// 				else	m_SldFinalOffsetVal[nIdx] = -250; 
// 				break;
// 			case SB_LINERIGHT:
// 				if		(m_SldFinalOffsetVal[nIdx] <= 250)				m_SldFinalOffsetVal[nIdx] += 1;
// 				else	m_SldFinalOffsetVal[nIdx] = 250;
// 				break;
// 			case SB_PAGELEFT:
// 				if		(m_SldFinalOffsetVal[nIdx]>= -250) 				m_SldFinalOffsetVal[nIdx] -= 10;
// 				else	m_SldFinalOffsetVal[nIdx]= -250;
// 				break;
// 			case SB_PAGERIGHT:
// 				if		(m_SldFinalOffsetVal[nIdx] <= 250) 				m_SldFinalOffsetVal[nIdx] += 10;
// 				else	m_SldFinalOffsetVal[nIdx]=250;
// 				break;
// 				//case SB_THUMBPOSITION:
// 			case SB_THUMBTRACK:
// 				m_SldFinalOffsetVal[nIdx]= nPos;
// 				break;
// 			}
// 
// 			UpdateData(FALSE);
// 			m_SldFinalOffset[nIdx].SetPos(m_SldFinalOffsetVal[nIdx]);		// Change Scroll Bar Position
// 			theApp.MarkPkg.SldFinalOffsetVal[nIdx] = m_SldFinalOffsetVal[nIdx];
// 		}
// 		else	// Pre Vision
// 		{
// 			switch(nSBCode)
// 			{
// 			case SB_LINELEFT:
// 				if		(m_SldPreOffsetVal[nIdx] >= -250)		m_SldPreOffsetVal[nIdx] -= 1;
// 				else	m_SldPreOffsetVal[nIdx] = -250; 
// 				break;
// 			case SB_LINERIGHT:
// 				if		(m_SldPreOffsetVal[nIdx] <= 250) 		m_SldPreOffsetVal[nIdx] += 1;
// 				else	m_SldPreOffsetVal[nIdx] = 250;
// 				break;
// 			case SB_PAGELEFT:
// 				if		(m_SldPreOffsetVal[nIdx] >= -250) 	m_SldPreOffsetVal[nIdx] -= 10;
// 				else	m_SldPreOffsetVal[nIdx] = -250;
// 				break;
// 			case SB_PAGERIGHT:
// 				if		(m_SldPreOffsetVal[nIdx] <= 250) 		m_SldPreOffsetVal[nIdx] += 10;
// 				else	m_SldPreOffsetVal[nIdx] =250;
// 				break;
// 				//case SB_THUMBPOSITION:
// 			case SB_THUMBTRACK:
// 				m_SldPreOffsetVal[nIdx] = nPos;
// 				break;
// 			}
// 			UpdateData(FALSE);
// 			m_SldPreOffset[nIdx].SetPos(m_SldPreOffsetVal[nIdx]);		// Change Scroll Bar Position
// 			theApp.MarkPkg.SldPreOffsetVal[nIdx] = m_SldPreOffsetVal[nIdx];
// 		}
// 
// 	}
// 	else		// Gain Control
// 	{
// 		if( nPart == 0 )	// Final Vision
// 		{
// 			m_SldFinalGainVal[nIdx] = m_SldFinalGainVal[nIdx]*10;	// 10 multi for Gain Scroll Bar Position
// 
// 			switch(nSBCode)
// 			{
// 			case SB_LINELEFT:
// 				if		(m_SldFinalGainVal[nIdx] > 0)			m_SldFinalGainVal[nIdx] -= 1;
// 				else	m_SldFinalGainVal[nIdx] = 0; 
// 				break;
// 			case SB_LINERIGHT:
// 				if		(m_SldFinalGainVal[nIdx] < 30) 		m_SldFinalGainVal[nIdx] += 1;
// 				else	m_SldFinalGainVal[nIdx] = 30;
// 				break;
// 			case SB_PAGELEFT:
// 				if		(m_SldFinalGainVal[nIdx] > 0) 		m_SldFinalGainVal[nIdx] -= 3;
// 				else	m_SldFinalGainVal[nIdx] = 0;
// 				break;
// 			case SB_PAGERIGHT:
// 				if		(m_SldFinalGainVal[nIdx] < 30) 		m_SldFinalGainVal[nIdx] += 3;
// 				else	m_SldFinalGainVal[nIdx] =30;
// 				break;
// 				//case SB_THUMBPOSITION:
// 			case SB_THUMBTRACK:
// 				m_SldFinalGainVal[nIdx] = (float)nPos;
// 				break;
// 			}
// 
// 			m_SldFinalGain[nIdx].SetPos((int)m_SldFinalGainVal[nIdx]);		// Change Scroll Bar Position
// 			m_SldFinalGainVal[nIdx] = float(m_SldFinalGainVal[nIdx]/10.f);	// division by 10 for make Gain Value
// 			UpdateData(FALSE);
// 			theApp.MarkPkg.SldFinalGainVal[nIdx] = m_SldFinalGainVal[nIdx];
// 		}
// 		else		// Pre Vision
// 		{
// 			m_SldPreGainVal[nIdx] = m_SldPreGainVal[nIdx]*10;	// 10 multi for Gain Scroll Bar Position
// 
// 			switch(nSBCode)
// 			{
// 			case SB_LINELEFT:
// 				if		(m_SldPreGainVal[nIdx] > 0)			m_SldPreGainVal[nIdx] -= 1;
// 				else	m_SldPreGainVal[nIdx] = 0; 
// 				break;
// 			case SB_LINERIGHT:
// 				if		(m_SldPreGainVal[nIdx] < 30) 			m_SldPreGainVal[nIdx] += 1;
// 				else	m_SldPreGainVal[nIdx] = 30;
// 				break;
// 			case SB_PAGELEFT:
// 				if		(m_SldPreGainVal[nIdx] > 0) 			m_SldPreGainVal[nIdx] -= 3;
// 				else	m_SldPreGainVal[nIdx] = 0;
// 				break;
// 			case SB_PAGERIGHT:
// 				if		(m_SldPreGainVal[nIdx] < 30) 			m_SldPreGainVal[nIdx] += 3;
// 				else	m_SldPreGainVal[nIdx] = 30;
// 				break;
// 				//case SB_THUMBPOSITION:
// 			case SB_THUMBTRACK:
// 				m_SldPreGainVal[nIdx] = (float)nPos;
// 				break;
// 			}
// 
// 			m_SldPreGain[nIdx].SetPos((int)m_SldPreGainVal[nIdx]);		// Change Scroll Bar Position
// 			m_SldPreGainVal[nIdx] = float(m_SldPreGainVal[nIdx]/10.f);	// division by 10 for make Gain Value
// 			UpdateData(FALSE);
// 			theApp.MarkPkg.SldPreGainVal[nIdx] = m_SldPreGainVal[nIdx];
// 
// 		}
// 	}
// 
// }


void CCommonPara::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// 3rd parameter is Changed Scroll Bar pointer(Handle)
// 	if((CSliderCtrl*)pScrollBar == &m_SldPreOffset[0])		
// 	{
// 		SetSBValueCamGainOffset(1, TRUE, 0, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldPreOffset[1])
// 	{
// 		SetSBValueCamGainOffset(1, TRUE, 1, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldPreOffset[2])		// Not Use
// 	{
// 		SetSBValueCamGainOffset(1, TRUE, 2, nSBCode, nPos);
// 	}
// 
// 	if((CSliderCtrl*)pScrollBar == &m_SldFinalOffset[0])
// 	{
// 		SetSBValueCamGainOffset(0, TRUE, 0, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldFinalOffset[1])
// 	{
// 		SetSBValueCamGainOffset(0, TRUE, 1, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldFinalOffset[2])
// 	{
// 		SetSBValueCamGainOffset(0, TRUE, 2, nSBCode, nPos);
// 	}
// 
// 	if((CSliderCtrl*)pScrollBar == &m_SldPreGain[0])
// 	{
// 		SetSBValueCamGainOffset(1, FALSE, 0, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldPreGain[1])
// 	{
// 		SetSBValueCamGainOffset(1, FALSE, 1, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldPreGain[2])		// Not Use
// 	{
// 		SetSBValueCamGainOffset(1, FALSE, 2, nSBCode, nPos);
// 	}
// 
// 	if((CSliderCtrl*)pScrollBar == &m_SldFinalGain[0])
// 	{
// 		SetSBValueCamGainOffset(0, FALSE, 0, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldFinalGain[1])
// 	{
// 		SetSBValueCamGainOffset(0, FALSE, 1, nSBCode, nPos);
// 	}
// 	if((CSliderCtrl*)pScrollBar == &m_SldFinalGain[2])
// 	{
// 		SetSBValueCamGainOffset(0, FALSE, 2, nSBCode, nPos);
// 	}

	if((CSliderCtrl*)pScrollBar == &m_SldPreOffset[0])// 3번째인자로 움직인 스크롤바 확인함
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldPreOffsetVal[0] >= -250)
				m_SldPreOffsetVal[0] -= 1;
			else
				m_SldPreOffsetVal[0] = -250; 
			break;
		case SB_LINERIGHT:
			if(m_SldPreOffsetVal[0] <= 250) 
				m_SldPreOffsetVal[0] += 1;
			else
				m_SldPreOffsetVal[0] = 250;
			break;
		case SB_PAGELEFT:
			if(m_SldPreOffsetVal[0] >= -250) 
				m_SldPreOffsetVal[0] -= 10;
			else
				m_SldPreOffsetVal[0] = -250;
			break;
		case SB_PAGERIGHT:
			if(m_SldPreOffsetVal[0] <= 250) 
				m_SldPreOffsetVal[0] += 10;
			else
				m_SldPreOffsetVal[0] =250;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldPreOffsetVal[0] = nPos;
			break;

		}
		UpdateData(FALSE);
		m_SldPreOffset[0].SetPos(m_SldPreOffsetVal[0]);// 단추의 위치 변경
		theApp.MarkPkg.SldPreOffsetVal = m_SldPreOffsetVal[0];

	}
	else if((CSliderCtrl*)pScrollBar == &m_SldPreGain[0])// 3번째인자로 움직인 스크롤바 확인함
	{
		m_SldPreGainVal[0] = m_SldPreGainVal[0]*10;	// nPos 를 위해서 10을 곱한다

		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldPreGainVal > 0)
				m_SldPreGainVal[0] -= 1;
			else
				m_SldPreGainVal[0] = 0; 
			break;
		case SB_LINERIGHT:
			if(m_SldPreGainVal[0] < 30) 
				m_SldPreGainVal[0] += 1;
			else
				m_SldPreGainVal[0] = 30;
			break;
		case SB_PAGELEFT:
			if(m_SldPreGainVal > 0) 
				m_SldPreGainVal[0] -= 3;
			else
				m_SldPreGainVal[0] = 0;
			break;
		case SB_PAGERIGHT:
			if(m_SldPreGainVal[0] < 30) 
				m_SldPreGainVal[0] += 3;
			else
				m_SldPreGainVal[0] =30;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldPreGainVal[0] = (float)nPos;
			break;
		}

		m_SldPreGain[0].SetPos((int)m_SldPreGainVal[0]);// 단추의 위치 변경
		m_SldPreGainVal[0] = m_SldPreGainVal[0]/10;	// 곱했던 것을 다시 나누어준다
		UpdateData(FALSE);
		//UpdateData(TRUE);
		theApp.MarkPkg.SldPreGainVal=m_SldPreGainVal[0];
	}

	else if((CSliderCtrl*)pScrollBar == &m_SldPreOffset[1])// Pre Edge Offset
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldPreOffsetVal[1] >= -250)
				m_SldPreOffsetVal[1] -= 1;
			else
				m_SldPreOffsetVal[1] = -250; 
			break;
		case SB_LINERIGHT:
			if(m_SldPreOffsetVal[1] <= 250) 
				m_SldPreOffsetVal[1] += 1;
			else
				m_SldPreOffsetVal[1] = 250;
			break;
		case SB_PAGELEFT:
			if(m_SldPreOffsetVal[1] >= -250) 
				m_SldPreOffsetVal[1] -= 10;
			else
				m_SldPreOffsetVal[1] = -250;
			break;
		case SB_PAGERIGHT:
			if(m_SldPreOffsetVal[1] <= 250) 
				m_SldPreOffsetVal[1] += 10;
			else
				m_SldPreOffsetVal[1] =250;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldPreOffsetVal[1] = nPos;
			break;

		}
		UpdateData(FALSE);
		m_SldPreOffset[1].SetPos(m_SldPreOffsetVal[1]);// 단추의 위치 변경
		theApp.MarkPkg.SldPreOffsetVal_Edge = m_SldPreOffsetVal[1];

	}
	else if((CSliderCtrl*)pScrollBar == &m_SldPreGain[1])// Pre Edge Gain
	{
		m_SldPreGainVal[1] = m_SldPreGainVal[1]*10;	// nPos 를 위해서 10을 곱한다

		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldPreGainVal[1] > 0)
				m_SldPreGainVal[1] -= 1;
			else
				m_SldPreGainVal[1] = 0; 
			break;
		case SB_LINERIGHT:
			if(m_SldPreGainVal[1] < 30) 
				m_SldPreGainVal[1] += 1;
			else
				m_SldPreGainVal[1] = 30;
			break;
		case SB_PAGELEFT:
			if(m_SldPreGainVal[1] > 0) 
				m_SldPreGainVal[1] -= 3;
			else
				m_SldPreGainVal[1] = 0;
			break;
		case SB_PAGERIGHT:
			if(m_SldPreGainVal[1] < 30) 
				m_SldPreGainVal[1] += 3;
			else
				m_SldPreGainVal[1] =30;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldPreGainVal[1] = (float)nPos;
			break;
		}

		m_SldPreGain[1].SetPos((int)m_SldPreGainVal[1]);// 단추의 위치 변경
		m_SldPreGainVal[1] = m_SldPreGainVal[1]/10;	// 곱했던 것을 다시 나누어준다
		UpdateData(FALSE);
		//UpdateData(TRUE);
		theApp.MarkPkg.SldPreGainVal_Edge = m_SldPreGainVal[1];
	}

	else if((CSliderCtrl*)pScrollBar == &m_SldFinalOffset[0])//  final offset
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldFinalOffsetVal[0] >= -250)
				m_SldFinalOffsetVal[0] -= 1;
			else
				m_SldFinalOffsetVal[0] = -250; 
			break;
		case SB_LINERIGHT:
			if(m_SldFinalOffsetVal[0] <= 250) 
				m_SldFinalOffsetVal[0] += 1;
			else
				m_SldFinalOffsetVal[0] = 250;
			break;
		case SB_PAGELEFT:
			if(m_SldFinalOffsetVal[0] >= -250) 
				m_SldFinalOffsetVal[0] -= 10;
			else
				m_SldFinalOffsetVal[0] = -250;
			break;
		case SB_PAGERIGHT:
			if(m_SldFinalOffsetVal[0] <= 250) 
				m_SldFinalOffsetVal[0] += 10;
			else
				m_SldFinalOffsetVal[0] =250;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldFinalOffsetVal[0] = nPos;
			break;

		}
		UpdateData(FALSE);
		m_SldFinalOffset[0].SetPos(m_SldFinalOffsetVal[0]);// 단추의 위치 변경
		theApp.MarkPkg.SldFinalOffsetVal = m_SldFinalOffsetVal[0];

	}
	else if((CSliderCtrl*)pScrollBar == &m_SldFinalGain[0])// 3번째인자로 움직인 스크롤바 확인함
	{
		m_SldFinalGainVal[0] = m_SldFinalGainVal[0]*10;	// nPos 를 위해서 10을 곱한다

		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldFinalGainVal > 0)
				m_SldFinalGainVal[0] -= 1;
			else
				m_SldFinalGainVal[0] = 0; 
			break;
		case SB_LINERIGHT:
			if(m_SldFinalGainVal[0] < 30) 
				m_SldFinalGainVal[0] += 1;
			else
				m_SldFinalGainVal[0] = 30;
			break;
		case SB_PAGELEFT:
			if(m_SldFinalGainVal[0] > 0) 
				m_SldFinalGainVal[0] -= 3;
			else
				m_SldFinalGainVal[0] = 0;
			break;
		case SB_PAGERIGHT:
			if(m_SldFinalGainVal[0] < 30) 
				m_SldFinalGainVal[0] += 3;
			else
				m_SldFinalGainVal[0] =30;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldFinalGainVal[0] = (float)nPos;
			break;
		}

		m_SldFinalGain[0].SetPos((int)m_SldFinalGainVal[0]);// 단추의 위치 변경
		m_SldFinalGainVal[0] = m_SldFinalGainVal[0]/10;	// 곱했던 것을 다시 나누어준다
		UpdateData(FALSE);
		//UpdateData(TRUE);
		theApp.MarkPkg.SldFinalGainVal=m_SldFinalGainVal[0];
	}

	else if((CSliderCtrl*)pScrollBar == &m_SldFinalOffset[1])//  final Edge offset
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldFinalOffsetVal[1] >= -250)
				m_SldFinalOffsetVal[1] -= 1;
			else
				m_SldFinalOffsetVal[1] = -250; 
			break;
		case SB_LINERIGHT:
			if(m_SldFinalOffsetVal[1] <= 250) 
				m_SldFinalOffsetVal[1] += 1;
			else
				m_SldFinalOffsetVal[1] = 250;
			break;
		case SB_PAGELEFT:
			if(m_SldFinalOffsetVal[1] >= -250) 
				m_SldFinalOffsetVal[1] -= 10;
			else
				m_SldFinalOffsetVal[1] = -250;
			break;
		case SB_PAGERIGHT:
			if(m_SldFinalOffsetVal[1] <= 250) 
				m_SldFinalOffsetVal[1] += 10;
			else
				m_SldFinalOffsetVal[1] =250;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldFinalOffsetVal[1] = nPos;
			break;

		}
		UpdateData(FALSE);
		m_SldFinalOffset[1].SetPos(m_SldFinalOffsetVal[1]);// 단추의 위치 변경
		theApp.MarkPkg.SldFinalOffsetVal_Edge = m_SldFinalOffsetVal[1];

	}
	else if((CSliderCtrl*)pScrollBar == &m_SldFinalGain[1])// Final Edge Gain
	{
		m_SldFinalGainVal[1] = m_SldFinalGainVal[1]*10;	// nPos 를 위해서 10을 곱한다

		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldFinalGainVal[1] > 0)
				m_SldFinalGainVal[1] -= 1;
			else
				m_SldFinalGainVal[1] = 0; 
			break;
		case SB_LINERIGHT:
			if(m_SldFinalGainVal[1] < 30) 
				m_SldFinalGainVal[1] += 1;
			else
				m_SldFinalGainVal[1] = 30;
			break;
		case SB_PAGELEFT:
			if(m_SldFinalGainVal[1] > 0) 
				m_SldFinalGainVal[1] -= 3;
			else
				m_SldFinalGainVal[1] = 0;
			break;
		case SB_PAGERIGHT:
			if(m_SldFinalGainVal[1] < 30) 
				m_SldFinalGainVal[1] += 3;
			else
				m_SldFinalGainVal[1] =30;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldFinalGainVal[1] = (float)nPos;
			break;
		}

		m_SldFinalGain[1].SetPos((int)m_SldFinalGainVal[1]);// 단추의 위치 변경
		m_SldFinalGainVal[1] = m_SldFinalGainVal[1]/10;	// 곱했던 것을 다시 나누어준다
		UpdateData(FALSE);
		//UpdateData(TRUE);
		theApp.MarkPkg.SldFinalGainVal_Edge=m_SldFinalGainVal[1];
	}

	else if((CSliderCtrl*)pScrollBar == &m_SldFinalOffset[2])//  final Crack offset
	{
		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldFinalOffsetVal[2] >= -250)
				m_SldFinalOffsetVal[2] -= 1;
			else
				m_SldFinalOffsetVal[2] = -250; 
			break;
		case SB_LINERIGHT:
			if(m_SldFinalOffsetVal[2] <= 250) 
				m_SldFinalOffsetVal[2] += 1;
			else
				m_SldFinalOffsetVal[2] = 250;
			break;
		case SB_PAGELEFT:
			if(m_SldFinalOffsetVal[2] >= -250) 
				m_SldFinalOffsetVal[2] -= 10;
			else
				m_SldFinalOffsetVal[2] = -250;
			break;
		case SB_PAGERIGHT:
			if(m_SldFinalOffsetVal[2] <= 250) 
				m_SldFinalOffsetVal[2] += 10;
			else
				m_SldFinalOffsetVal[2] =250;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldFinalOffsetVal[2] = nPos;
			break;

		}
		UpdateData(FALSE);
		m_SldFinalOffset[2].SetPos(m_SldFinalOffsetVal[2]);// 단추의 위치 변경
		theApp.MarkPkg.nSldFinalOffsetVal_Crack = m_SldFinalOffsetVal[2];

	}
	else if((CSliderCtrl*)pScrollBar == &m_SldFinalGain[2])// Final Edge Gain
	{
		m_SldFinalGainVal[2] = m_SldFinalGainVal[2]*10;	// nPos 를 위해서 10을 곱한다

		switch(nSBCode)
		{
		case SB_LINELEFT:
			if(m_SldFinalGainVal[2] > 0)
				m_SldFinalGainVal[2] -= 1;
			else
				m_SldFinalGainVal[2] = 0; 
			break;
		case SB_LINERIGHT:
			if(m_SldFinalGainVal[2] < 30) 
				m_SldFinalGainVal[2] += 1;
			else
				m_SldFinalGainVal[2] = 30;
			break;
		case SB_PAGELEFT:
			if(m_SldFinalGainVal[2] > 0) 
				m_SldFinalGainVal[2] -= 3;
			else
				m_SldFinalGainVal[2] = 0;
			break;
		case SB_PAGERIGHT:
			if(m_SldFinalGainVal[2] < 30) 
				m_SldFinalGainVal[2] += 3;
			else
				m_SldFinalGainVal[2] =30;
			break;
			//case SB_THUMBPOSITION:
		case SB_THUMBTRACK:
			m_SldFinalGainVal[2] = (float)nPos;
			break;
		}

		m_SldFinalGain[2].SetPos((int)m_SldFinalGainVal[2]);// 단추의 위치 변경
		m_SldFinalGainVal[2] = m_SldFinalGainVal[2]/10;	// 곱했던 것을 다시 나누어준다
		UpdateData(FALSE);
		//UpdateData(TRUE);
		theApp.MarkPkg.fSldFinalGainVal_Crack = m_SldFinalGainVal[2];
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);	
}

void CCommonPara::OnDeltaposTraypkgRowSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_TRAYPKG_ROW,this);
	*pResult = 0;
}

void CCommonPara::OnDeltaposTraypkgColSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_TRAYPKG_COL,this);
	
	*pResult = 0;
}

void CCommonPara::OnDeltaposTrayColNumSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_TRAY_COL_NUM,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposTrayRowNumSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_TRAY_ROW_NUM,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgColPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_IN_PKG_PITCH_X,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgRowPitchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_IN_PKG_PITCH_Y,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgColPitchSpin2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_OUT_PKG_PITCH_X,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgRowPitchSpin2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_OUT_PKG_PITCH_Y,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgColPitchSpin3(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_IN_PKG_RANGE_X,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgRowPitchSpin3(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_IN_PKG_RANGE_Y,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgColPitchSpin4(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_OUT_PKG_RANGE_X,this);	
	*pResult = 0;
}

void CCommonPara::OnDeltaposMarkPkgRowPitchSpin4(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_OUT_PKG_RANGE_Y,this);	
	*pResult = 0;
}



void CCommonPara::OnBnClickedLightVal()
{
	m_LightDlg = new CLightControlDlg;
	m_LightDlg->Create(IDD_LIGHT_CONTROL,this);
	m_LightDlg->ShowWindow(SW_SHOW);
}
