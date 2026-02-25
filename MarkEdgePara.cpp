// MarkEdgePara.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MarkEdgePara.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMarkEdgePara dialog


CMarkEdgePara::CMarkEdgePara(CWnd* pParent /*=NULL*/)  //20180108 다이얼로그, 클래스 추가
	: CDialog(CMarkEdgePara::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMarkEdgePara)
		// NOTE: the ClassWizard will add member initialization here
	m_bChkFinEdge = false;
	m_bChkFinEmp = false;
	m_bChkFinChipOut = false;
	m_bChkFinCrack = false;
	m_bChkMarkOCR = false;
	m_bChkChipPass = FALSE;
	m_nFinEmpThres = 0;
	m_nFinEdgeVal = 0;
	m_nFinEmpCount = 0;
	m_nFinEdgeRange = 0;
	m_nFinChipThres = 0;
	m_nFinChipRatio = 0;
	m_nFinChipWidth = 0;
	m_nFinChipHeight = 0;
	m_nFinChipMargin = 0;
	m_nFinChipPass = 0;
	m_nFinCrackThres = 0;
	m_nFinCrackMinWidth = 0;
	m_nFinCrackMinHeight = 0;
	m_nMarkOCRMinWidth = 0;
	m_nMarkOCRMinHeight = 0;
	m_nMarkOCRMaxWidth = 0;
	m_nMarkOCRMaxHeight = 0;
	m_nMarkOCRCharSpacing = 0;
	m_nMarkOCRCharShiftX = 0;
	m_nMarkOCRCharShiftY = 0;
	m_nMarkLineOCRNum = 0;
	m_nMarkOCRPassNum = 0;
	m_bChkMarkOCRDownChar = FALSE;
	m_dFinEdgeAngle = 0.0f;
	m_bUseEndLineDiff = 0;
	m_nEndLineDiff = 0;
	m_nTeachLineNum = 0;
	m_ChkMarkRotate = 0;
//	m_bChkMarkAutoTeach = FALSE;

	//}}AFX_DATA_INIT
}


void CMarkEdgePara::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMarkEdgePara)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	DDX_Text(pDX, IDC_EDIT_FIN_EMP_THRES, m_nFinEmpThres);
	DDX_Text(pDX, IDC_EDIT_FIN_EDGE_VAL, m_nFinEdgeVal);
	DDX_Text(pDX, IDC_EDIT_FIN_EMP_COUNT, m_nFinEmpCount);
	DDX_Text(pDX, IDC_EDIT_FIN_EDGE_RANGE, m_nFinEdgeRange);
	DDX_Text(pDX, IDC_EDIT_FIN_EDGE_ANGLE, m_dFinEdgeAngle);
	DDX_Text(pDX, IDC_EDIT_FIN_CHIP_THRES, m_nFinChipThres);
	DDX_Text(pDX, IDC_EDIT_FIN_CHIP_RATIO, m_nFinChipRatio);
	DDX_Text(pDX, IDC_EDIT_FIN_CHIP_WIDTH, m_nFinChipWidth);
	DDX_Text(pDX, IDC_EDIT_FIN_CHIP_HEIGHT, m_nFinChipHeight);
	DDX_Text(pDX, IDC_EDIT_FIN_CHIP_MARGIN, m_nFinChipMargin);
	DDX_Text(pDX, IDC_EDIT_FIN_CHIP_PASS, m_nFinChipPass);
	DDX_Text(pDX, IDC_EDIT_FIN_CRACK_THRES, m_nFinCrackThres);
	DDX_Text(pDX, IDC_EDIT_FIN_CRACK_MIN_WIDTH, m_nFinCrackMinWidth);
	DDX_Text(pDX, IDC_EDIT_FIN_CRACK_MIN_HEIGHT, m_nFinCrackMinHeight);
	DDX_Text(pDX, IDC_MIN_CHAR_WIDTH_MARK, m_nMarkOCRMinWidth);
	DDX_Text(pDX, IDC_MIN_CHAR_HEIGHT_MARK, m_nMarkOCRMinHeight);
	DDX_Text(pDX, IDC_MAX_CHAR_WIDTH_MARK, m_nMarkOCRMaxWidth);
	DDX_Text(pDX, IDC_MAX_CHAR_HEIGHT_MARK, m_nMarkOCRMaxHeight);
	DDX_Text(pDX, IDC_EDIT_MARK_OCR_SPACE, m_nMarkOCRCharSpacing);
	DDX_Text(pDX, IDC_EDIT_MARK_OCR_SHIFT_X, m_nMarkOCRCharShiftX);
	DDX_Text(pDX, IDC_EDIT_MARK_OCR_SHIFT_Y, m_nMarkOCRCharShiftY);
	DDX_Text(pDX, IDC_EDIT_LINE_OCR_NUM, m_nMarkLineOCRNum);
	DDX_Text(pDX, IDC_EDIT_OCR_PASS_NUM, m_nMarkOCRPassNum);
	DDX_Check(pDX, IDC_CHK_OUTLET_EDGE, m_bChkFinEdge);
	DDX_Check(pDX, IDC_CHK_OUTLET_EMP, m_bChkFinEmp);
	DDX_Check(pDX, IDC_CHK_OUTLET_CHIPOUT, m_bChkFinChipOut);
	DDX_Check(pDX, IDC_CHK_OUTLET_CRACK, m_bChkFinCrack);
	DDX_Check(pDX, IDC_CHK_OUTLET_OCR, m_bChkMarkOCR);
	DDX_Check(pDX, IDC_CHK_OUTLET_CHIP_PASS, m_bChkChipPass);
	DDX_Check(pDX, IDC_CHK_OUTLET_OCR_DOWN_CHAR, m_bChkMarkOCRDownChar);
	DDX_Radio(pDX, IDC_RADIO_MARK_ROTATE1, m_ChkMarkRotate);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMarkEdgePara, CDialog)
	//{{AFX_MSG_MAP(CMarkEdgePara)
// 	ON_BN_CLICKED(IDC_SAVE, OnClickSave)
// 	ON_BN_CLICKED(IDC_CLOSE, OnClickClose)
	ON_BN_CLICKED(IDC_CHK_OUTLET_EDGE, OnChkOutletEdge)
	ON_BN_CLICKED(IDC_CHK_OUTLET_EMP, OnChkOutletEmp)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_EMP_THRES_SPIN, OnOutofmemoryFinEmpThresSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_EDGE_VAL_SPIN, OnOutofmemoryFinEdgeValspin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_EMP_COUNT_SPIN, OnOutofmemoryFinEmpCountSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_EDGE_RANGE_SPIN, OnOutofmemoryFinEdgeRangeSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_EDGE_ANGLE_SPIN, OnOutofmemoryFinEdgeAngleSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CHIP_THRES_SPIN, OnOutofmemoryFinChipThresSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CHIP_RATIO_SPIN, OnOutofmemoryFinChipRatioSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CHIP_WIDTH_SPIN, OnOutofmemoryFinChipWidthSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CHIP_HEIGHT_SPIN, OnOutofmemoryFinChipHeightSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CHIP_MARGIN_SPIN, OnOutofmemoryFinChipMarginSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CHIP_PASS_SPIN, OnOutofmemoryFinChipPassSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CRACK_THRES_SPIN, OnOutofmemoryFinCrackThresSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CRACK_MIN_WIDTH_SPIN, OnOutofmemoryFinCrackMinWidthSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_FIN_CRACK_MIN_HEIGHT_SPIN, OnOutofmemoryFinCrackMinHeightSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_WIDTH_MARK, OnOutofmemoryMarkOCRMinWidthSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_HEIGHT_MARK, OnOutofmemoryMarkOCRMinHeightSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_WIDTH_MARK, OnOutofmemoryMarkOCRMaxWidthSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT_MARK, OnOutofmemoryMarkOCRMaxHeightSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CHAR_SPACING, OnOutofmemoryMarkOCRCharSpacingSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CHAR_SHIFTX, OnOutofmemoryMarkOCRCharShiftXSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CHAR_SHIFTY, OnOutofmemoryMarkOCRCharShiftYSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LINE_OCR_NUM, OnOutofmemoryMarkLineOCRNumSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_OCR_PASS_NUM, OnOutofmemoryMarkOCRPassNumSpin)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_CHAR_UNION, &CMarkEdgePara::OnBnClickedBtnCharUnion)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CMarkEdgePara, CDialog)
//{{AFX_EVENTSINK_MAP(CMarkPara1)
ON_EVENT(CMarkEdgePara, IDC_SAVE, -600 /* Click */, OnClickSave, VTS_NONE)
ON_EVENT(CMarkEdgePara, IDC_CLOSE, -600 /* Click */, OnClickClose, VTS_NONE)
//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMarkEdgePara message handlers

BOOL CMarkEdgePara::OnInitDialog()
{
	CDialog::OnInitDialog();

	
		m_bChkFinEdge		= theApp.MarkPkg.bChkFinEdge;
		m_bChkFinEmp		= theApp.MarkPkg.bChkFinEmp;

		m_bChkFinChipOut	= theApp.MarkPkg.bChkFinChipOut; //20180226 JW ChipOut, Crack검사검사 파라미터 추가
		m_bChkFinCrack		= theApp.MarkPkg.bChkFinCrack;

		m_bChkMarkOCR		= theApp.MarkPkg.bChkMarkOCR; //20180430 JW Mark OCR검사 파라미터 추가

		m_bChkChipPass		= theApp.MarkPkg.bChkChipPass; //20200421 검게 나오는 자재 Pass
		
	 	m_nFinEmpThres		= theApp.MarkPkg.OutEmptyPocketValue;
	 	m_nFinEdgeVal		= theApp.MarkPkg.OutEdgeValue;
		m_nFinEmpCount		= theApp.MarkPkg.nFinEmptyCount;
	 	m_nFinEdgeRange		= theApp.MarkPkg.nFinEdgeRange;
		m_dFinEdgeAngle     = theApp.MarkPkg.dFinEdgeAngle;

		m_nFinChipThres		= theApp.MarkPkg.OutChipThres; //20180226 JW ChipOut, Crack검사 파라미터 추가
	 	m_nFinChipRatio		= theApp.MarkPkg.OutChipRatio;
		m_nFinChipWidth		= theApp.MarkPkg.OutChipWidth;
		m_nFinChipHeight	= theApp.MarkPkg.OutChipHeight;
		m_nFinChipMargin	= theApp.MarkPkg.OutChipMargin;
		m_nFinChipPass		= theApp.MarkPkg.OutChipPass;
		m_nFinCrackThres	= theApp.MarkPkg.OutCrackThres;
		m_nFinCrackMinWidth	= theApp.MarkPkg.OutCrackMinWidth;
		m_nFinCrackMinHeight= theApp.MarkPkg.OutCrackMinHeight;

		m_nMarkOCRMinWidth	= theApp.MarkPkg.nMarkOCRMinCharWidth; //20180430 JW Mark OCR검사 파라미터 추가
		m_nMarkOCRMinHeight	= theApp.MarkPkg.nMarkOCRMinCharHeight;
		m_nMarkOCRMaxWidth	= theApp.MarkPkg.nMarkOCRMaxCharWidth;
		m_nMarkOCRMaxHeight	= theApp.MarkPkg.nMarkOCRMaxCharHeight;
		m_nMarkOCRCharSpacing= theApp.MarkPkg.nMarkOCRCharSpacing;
		m_nMarkOCRCharShiftX = theApp.MarkPkg.nMarkOCRCharShiftX;
		m_nMarkOCRCharShiftY = theApp.MarkPkg.nMarkOCRCharShiftY;

		m_nMarkLineOCRNum = theApp.MarkPkg.nMarkLineOCRNum;
		m_nMarkOCRPassNum = theApp.MarkPkg.nMarkOCRPassNum; //20180928 Mark OCR Pass Para추가

		m_bChkMarkOCRDownChar = theApp.MarkPkg.bChkMarkOCRDownChar; // 7.5 x 11.00 Unit ID 자재의 경우 첫째줄 끝의 R자가 밑으로 내려옴
		m_ChkMarkRotate		= theApp.MarkPkg.nMarkRotate/90; // Vertical Mark -> Mark Rotate (0,90,180,270) :: 251027 kms
//		m_bChkMarkAutoTeach = theApp.MarkPkg.bChkFinAutoTeach;
	
	UpdateData(FALSE);

	RECT Rect;
	GetWindowRect(&Rect);
	MoveWindow(400, 36, Rect.right-Rect.left, Rect.bottom-Rect.top);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMarkEdgePara::OnClickSave()
{
	UpdateData(true);

	theApp.MarkPkg.bChkFinEdge		= m_bChkFinEdge;
	theApp.MarkPkg.bChkFinEmp		= m_bChkFinEmp;

	theApp.MarkPkg.bChkFinChipOut	= m_bChkFinChipOut;
	theApp.MarkPkg.bChkFinCrack		= m_bChkFinCrack;
	
	theApp.MarkPkg.bChkMarkOCR		= m_bChkMarkOCR; //20180430 JW Mark OCR 파라미터 추가
	theApp.MarkPkg.bChkChipPass		= m_bChkChipPass; //20200421 JW Chip Pass 추가

	theApp.MarkPkg.OutEmptyPocketValue  = m_nFinEmpThres;
	theApp.MarkPkg.OutEdgeValue			= m_nFinEdgeVal;
	theApp.MarkPkg.nFinEmptyCount		= m_nFinEmpCount;
	theApp.MarkPkg.nFinEdgeRange		= m_nFinEdgeRange;
	theApp.MarkPkg.dFinEdgeAngle		= m_dFinEdgeAngle;

	theApp.MarkPkg.OutChipThres		= m_nFinChipThres;
	theApp.MarkPkg.OutChipRatio		= m_nFinChipRatio;
	theApp.MarkPkg.OutChipWidth		= m_nFinChipWidth;
	theApp.MarkPkg.OutChipHeight	= m_nFinChipHeight;
	theApp.MarkPkg.OutChipMargin	= m_nFinChipMargin;
	theApp.MarkPkg.OutChipPass	= m_nFinChipPass;
	theApp.MarkPkg.OutCrackThres	= m_nFinCrackThres;
	theApp.MarkPkg.OutCrackMinWidth	= m_nFinCrackMinWidth;
	theApp.MarkPkg.OutCrackMinHeight= m_nFinCrackMinHeight;

	theApp.MarkPkg.nMarkOCRMinCharWidth	=	m_nMarkOCRMinWidth;
	theApp.MarkPkg.nMarkOCRMinCharHeight=	m_nMarkOCRMinHeight;
	theApp.MarkPkg.nMarkOCRMaxCharWidth	=	m_nMarkOCRMaxWidth;
	theApp.MarkPkg.nMarkOCRMaxCharHeight=	m_nMarkOCRMaxHeight;
	theApp.MarkPkg.nMarkOCRCharSpacing	=	m_nMarkOCRCharSpacing;
	theApp.MarkPkg.nMarkOCRCharShiftX	=	m_nMarkOCRCharShiftX;
	theApp.MarkPkg.nMarkOCRCharShiftY	=	m_nMarkOCRCharShiftY;

	theApp.MarkPkg.nMarkLineOCRNum = m_nMarkLineOCRNum;
	theApp.MarkPkg.nMarkOCRPassNum = m_nMarkOCRPassNum; //20180928 Mark OCR Pass Para추가

	theApp.MarkPkg.bChkMarkOCRDownChar = m_bChkMarkOCRDownChar;
	theApp.MarkPkg.nMarkRotate			= m_ChkMarkRotate * 90;
//	theApp.MarkPkg.bChkFinAutoTeach = m_bChkMarkAutoTeach;
}

void CMarkEdgePara::OnChkOutletEdge() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	theApp.MarkPkg.bChkFinEdge = m_bChkFinEdge;
}

void CMarkEdgePara::OnChkOutletEmp() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	theApp.MarkPkg.bChkFinEmp = m_bChkFinEmp;
}


void CMarkEdgePara::OnOutofmemoryFinEmpThresSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinEmpThres +=1;
		if(	m_nFinEmpThres >= 255)  
			m_nFinEmpThres =255;
	}
	else 
	{
		m_nFinEmpThres -=1;
		if(	m_nFinEmpThres <= -255) 
			m_nFinEmpThres =-255;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinEdgeValspin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinEdgeVal +=1;
		if(	m_nFinEdgeVal >= 255)  
			m_nFinEdgeVal =255;
	}
	else 
	{
		m_nFinEdgeVal -=1;
		if(	m_nFinEdgeVal <= -255) 
			m_nFinEdgeVal =-255;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinEmpCountSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinEmpCount +=1;
		if(	m_nFinEmpCount >= 10)  
			m_nFinEmpCount =10;
	}
	else 
	{
		m_nFinEmpCount -=1;
		if(	m_nFinEmpCount <= 0) 
			m_nFinEmpCount = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinEdgeRangeSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinEdgeRange +=1;
		if(	m_nFinEdgeRange >= 255)  
			m_nFinEdgeRange =255;
	}
	else 
	{
		m_nFinEdgeRange -=1;
		if(	m_nFinEdgeRange <= -255) 
			m_nFinEdgeRange =-255;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinEdgeAngleSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_dFinEdgeAngle +=0.5;
		if(	m_dFinEdgeAngle >= 10.0)  
			m_dFinEdgeAngle =10.0;
	}
	else 
	{
		m_dFinEdgeAngle -=0.5;
		if(	m_dFinEdgeAngle <= -10.0) 
			m_dFinEdgeAngle =-10.0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinChipThresSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinChipThres +=1;
		if(	m_nFinChipThres >= 255)  
			m_nFinChipThres =255;
	}
	else 
	{
		m_nFinChipThres -=1;
		if(	m_nFinChipThres <= 0) 
			m_nFinChipThres = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinChipRatioSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinChipRatio +=1;
		if(	m_nFinChipRatio >= 100)  
			m_nFinChipRatio =100;
	}
	else 
	{
		m_nFinChipRatio -=1;
		if(	m_nFinChipRatio <= 0) 
			m_nFinChipRatio = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinChipWidthSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinChipWidth +=1;
		if(	m_nFinChipWidth >= 100)  
			m_nFinChipWidth =100;
	}
	else 
	{
		m_nFinChipWidth -=1;
		if(	m_nFinChipWidth <= 0) 
			m_nFinChipWidth = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinChipHeightSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinChipHeight +=1;
		if(	m_nFinChipHeight >= 100)  
			m_nFinChipHeight =100;
	}
	else 
	{
		m_nFinChipHeight -=1;
		if(	m_nFinChipHeight <= 0) 
			m_nFinChipHeight = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinChipMarginSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinChipMargin +=1;
		if(	m_nFinChipMargin >= 100)  
			m_nFinChipMargin =100;
	}
	else 
	{
		m_nFinChipMargin -=1;
		if(	m_nFinChipMargin <= 0) 
			m_nFinChipMargin = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinChipPassSpin(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinChipPass +=1;
		if(	m_nFinChipPass >= 255)
			m_nFinChipPass = 255;
	}
	else 
	{
		m_nFinChipPass -=1;
		if(	m_nFinChipPass <= 0) 
			m_nFinChipPass = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinCrackThresSpin(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinCrackThres +=1;
		if(	m_nFinCrackThres >= 255)  
			m_nFinCrackThres =255;
	}
	else 
	{
		m_nFinCrackThres -=1;
		if(	m_nFinCrackThres <= 0) 
			m_nFinCrackThres = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinCrackMinWidthSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinCrackMinWidth +=1;
		if(	m_nFinCrackMinWidth >= 100)  
			m_nFinCrackMinWidth =100;
	}
	else 
	{
		m_nFinCrackMinWidth -=1;
		if(	m_nFinCrackMinWidth <= 0) 
			m_nFinCrackMinWidth = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryFinCrackMinHeightSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nFinCrackMinHeight +=1;
		if(	m_nFinCrackMinHeight >= 100)  
			m_nFinCrackMinHeight =100;
	}
	else 
	{
		m_nFinCrackMinHeight -=1;
		if(	m_nFinCrackMinHeight <= 0) 
			m_nFinCrackMinHeight = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRMinWidthSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRMinWidth +=1;
		if(	m_nMarkOCRMinWidth >= 100)  
			m_nMarkOCRMinWidth =100;
	}
	else 
	{
		m_nMarkOCRMinWidth -=1;
		if(	m_nMarkOCRMinWidth <= 0) 
			m_nMarkOCRMinWidth = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRMinHeightSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRMinHeight +=1;
		if(	m_nMarkOCRMinHeight >= 100)  
			m_nMarkOCRMinHeight =100;
	}
	else 
	{
		m_nMarkOCRMinHeight -=1;
		if(	m_nMarkOCRMinHeight <= 0) 
			m_nMarkOCRMinHeight = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRMaxWidthSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRMaxWidth +=1;
		if(	m_nMarkOCRMaxWidth >= 100)  
			m_nMarkOCRMaxWidth =100;
	}
	else 
	{
		m_nMarkOCRMaxWidth -=1;
		if(	m_nMarkOCRMaxWidth <= 0) 
			m_nMarkOCRMaxWidth = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRMaxHeightSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRMaxHeight +=1;
		if(	m_nMarkOCRMaxHeight >= 100)  
			m_nMarkOCRMaxHeight =100;
	}
	else 
	{
		m_nMarkOCRMaxHeight -=1;
		if(	m_nMarkOCRMaxHeight <= 0) 
			m_nMarkOCRMaxHeight = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRCharSpacingSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRCharSpacing +=1;
		if(	m_nMarkOCRCharSpacing >= 100)  
			m_nMarkOCRCharSpacing =100;
	}
	else 
	{
		m_nMarkOCRCharSpacing -=1;
		if(	m_nMarkOCRCharSpacing <= 0) 
			m_nMarkOCRCharSpacing = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRCharShiftXSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRCharShiftX +=1;
		if(	m_nMarkOCRCharShiftX >= 100)  
			m_nMarkOCRCharShiftX =100;
	}
	else 
	{
		m_nMarkOCRCharShiftX -=1;
		if(	m_nMarkOCRCharShiftX <= 0) 
			m_nMarkOCRCharShiftX = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRCharShiftYSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRCharShiftY +=1;
		if(	m_nMarkOCRCharShiftY >= 100)  
			m_nMarkOCRCharShiftY =100;
	}
	else 
	{
		m_nMarkOCRCharShiftY -=1;
		if(	m_nMarkOCRCharShiftY <= 0) 
			m_nMarkOCRCharShiftY = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkLineOCRNumSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkLineOCRNum +=1;
		if(	m_nMarkLineOCRNum >= 20)  
			m_nMarkLineOCRNum =20;
	}
	else 
	{
		m_nMarkLineOCRNum -=1;
		if(	m_nMarkLineOCRNum <= 0) 
			m_nMarkLineOCRNum = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnOutofmemoryMarkOCRPassNumSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;
	
	if(pNMUpDown->iDelta < 0)
	{
		m_nMarkOCRPassNum +=1;
		if(	m_nMarkOCRPassNum >= 3)  
			m_nMarkOCRPassNum = 3;
	}
	else 
	{
		m_nMarkOCRPassNum -=1;
		if(	m_nMarkOCRPassNum <= 0) 
			m_nMarkOCRPassNum = 0;
	}
	UpdateData(FALSE);
	
	*pResult = 0;
}

void CMarkEdgePara::OnClickClose() 
{
	// TODO: Add your control notification handler code here
	DestroyWindow();   
	
	if(pFrame1->ParaWindow.pMarkEdgeParaDlg != NULL)
	{
		delete pFrame1->ParaWindow.pMarkEdgeParaDlg;
		pFrame1->ParaWindow.pMarkEdgeParaDlg =NULL;
    }
}


void CMarkEdgePara::OnBnClickedBtnCharUnion()
{
	m_OcrUnionDlg = new CMarkOcrCharUnion;
	m_OcrUnionDlg->Create(IDD_MARK_OCR_CHAR_UNION,this);
	m_OcrUnionDlg->ShowWindow(SW_SHOW);
}
