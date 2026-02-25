// InOcrParaPage1.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "InOcrParaPage1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CInOcrParaPage1 property page

IMPLEMENT_DYNCREATE(CInOcrParaPage1, CPropertyPage)

CInOcrParaPage1::CInOcrParaPage1() : CPropertyPage(CInOcrParaPage1::IDD)
{
	//{{AFX_DATA_INIT(CInOcrParaPage1)
	m_nMaxCharHeight = 0;
	m_nMaxCharWidth = 0;
	m_nMinCharHeight = 0;
	m_nMinCharWidth = 0;
	m_Pin1AcceptRatio = 0;
	m_OcrThres = 0;
	m_OcrSpace = 0;
	m_OcrLineNum = 0;
	m_ChkPin1Insp = FALSE;
	m_ChkOcrInsp = FALSE;
	m_OcrShiftX = 0;
	m_OcrShiftY = 0;
	m_nOcrCharRatio = 0;
	m_nOcrCharRatio2 = 0;
	m_ChkInMark = TRUE;
	m_InMarkOffset = 100;
	m_InMarkRatio = 1000;
	m_CHK_INLET_MARK = FALSE;
	//20200819 Add
	m_nPreEdgePara9 = 0;
	m_nPreEdgePara10 = 0;
	m_nPreEmpCount = 0;
	m_nPreEdgeRange = 0;
	m_bChkPreEmp = FALSE;
	m_bChkPreTrayAlign = FALSE;
	m_bChkPartialTray = FALSE;
	m_bChkPreUnitID = FALSE;
	m_nPreUnitOffset = 0;
	m_nPreUnitRatio = 0;
//	m_bChkPreAutoTeach = FALSE;
	//}}AFX_DATA_INIT
}

CInOcrParaPage1::~CInOcrParaPage1()
{
//	AfxMessageBox("CInOcrParaPage1");
}

void CInOcrParaPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInOcrParaPage1)
	DDX_Control(pDX, IDC_CHK_MARK_EXIST, m_ChkCtrl_Mark);
	DDX_Control(pDX, IDC_CHK_PIN1_INSP, m_ChkPin1InspCtl);
	DDX_Control(pDX, IDC_CHK_OCR_INSP, m_ChkOcrInspCtl);
	DDX_Text(pDX, IDC_MAX_CHAR_HEIGHT, m_nMaxCharHeight);
	DDX_Text(pDX, IDC_MAX_CHAR_WIDTH, m_nMaxCharWidth);
	DDX_Text(pDX, IDC_MIN_CHAR_HEIGHT, m_nMinCharHeight);
	DDX_Text(pDX, IDC_MIN_CHAR_WIDTH, m_nMinCharWidth);
	DDX_Text(pDX, IDC_EDIT_PIN1_ACC_RATIO, m_Pin1AcceptRatio);
	DDX_Text(pDX, IDC_EDIT_OCR_THRES, m_OcrThres);
	DDX_Text(pDX, IDC_EDIT_OCR_SPACE, m_OcrSpace);
	DDX_Text(pDX, IDC_EDIT_OCR_LINE_NUM, m_OcrLineNum);
	DDX_Check(pDX, IDC_CHK_PIN1_INSP, m_ChkPin1Insp);
	DDX_Check(pDX, IDC_CHK_OCR_INSP, m_ChkOcrInsp);
	DDX_Text(pDX, IDC_EDIT_OCR_SHIFT_X, m_OcrShiftX);
	DDX_Text(pDX, IDC_EDIT_OCR_SHIFT_Y, m_OcrShiftY);
	DDX_Text(pDX, IDC_OCR_RATIO, m_nOcrCharRatio);
	DDX_Text(pDX, IDC_OCR_RATIO2, m_nOcrCharRatio2);
	DDX_Check(pDX, IDC_CHK_MARK_EXIST, m_ChkInMark);
	DDX_Text(pDX, IDC_EDIT_IN_MARK_GRAY, m_InMarkOffset);
	DDX_Text(pDX, IDC_EDIT_IN_MARK_RATIO, m_InMarkRatio);
	DDX_Check(pDX, IDC_CHK_INLET_MARK, m_CHK_INLET_MARK);
	//20200819 Add
	DDX_Check(pDX, IDC_CHK_INLET_EDGE, m_bChkPreEdge); 
	DDX_Check(pDX, IDC_CHK_INLET_EMP, m_bChkPreEmp);
	DDX_Check(pDX, IDC_CHK_INLET_PARTIAL, m_bChkPartialTray);
	DDX_Check(pDX, IDC_CHK_INLET_UNIT_ID, m_bChkPreUnitID);
	DDX_Text(pDX, IDC_EDIT_PRE_EDGE_PARA10, m_nPreEdgePara10);	// 6.Inlet Edge Empty Threshold
	DDX_Text(pDX, IDC_EDIT_PRE_EDGE_PARA9, m_nPreEdgePara9);	// 6.Inlet Edge Edge Threshold
	DDX_Text(pDX, IDC_EDIT_PRE_EMP_COUNT, m_nPreEmpCount);
	DDX_Text(pDX, IDC_EDIT_PRE_EDGE_RANGE, m_nPreEdgeRange);
	DDX_Text(pDX, IDC_EDIT_IN_UNIT_OFFSET, m_nPreUnitOffset);
	DDX_Text(pDX, IDC_EDIT_IN_UNIT_RATIO, m_nPreUnitRatio);
//	DDX_Check(pDX, IDC_CHK_INLET_AUTO_TEACH, m_bChkPreAutoTeach);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInOcrParaPage1, CPropertyPage)
	//{{AFX_MSG_MAP(CInOcrParaPage1)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_OCRRATIO,	OnDeltaposSpinOcrCharRatio)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_HEIGHT, OnDeltaposSpinMinCharHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_WIDTH,  OnDeltaposSpinMaxCharWidth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT, OnDeltaposSpinMaxCharHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_WIDTH, OnDeltaposSpinMinCharWidth)
	ON_WM_SYSCOMMAND()
	ON_BN_CLICKED(IDC_CHK_OCR_INSP, OnChkOcrInsp)
	ON_BN_CLICKED(IDC_CHK_PIN1_INSP, OnChkPin1Insp)
	ON_EN_CHANGE(IDC_MIN_CHAR_WIDTH, OnChangeMinCharWidth)
	ON_EN_CHANGE(IDC_MIN_CHAR_HEIGHT, OnChangeMinCharHeight)
	ON_EN_CHANGE(IDC_MAX_CHAR_WIDTH, OnChangeMaxCharWidth)
	ON_EN_CHANGE(IDC_MAX_CHAR_HEIGHT, OnChangeMaxCharHeight)
	ON_EN_CHANGE(IDC_EDIT_OCR_SPACE, OnChangeEditOcrSpace)
	ON_EN_CHANGE(IDC_EDIT_OCR_SHIFT_X, OnChangeEditOcrShiftX)
	ON_EN_CHANGE(IDC_EDIT_OCR_SHIFT_Y, OnChangeEditOcrShiftY)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_OCRRATIO2, OnDeltaposSpinOcrCharRatio2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT2, OnDeltaposSpinMaxCharHeight2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT3, OnDeltaposSpinMaxCharHeight3)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT4, OnDeltaposSpinMaxCharHeight4)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT5, OnDeltaposSpinMaxCharHeight5)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT6, OnDeltaposSpinMaxCharHeight6)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT7, OnDeltaposSpinMaxCharHeight7)
	ON_BN_CLICKED(IDC_CHK_MARK_EXIST, OnChkMarkExist)
	ON_NOTIFY(NM_OUTOFMEMORY, IDC_SPIN_OCRRATIO,  OnDeltaposSpinOcrCharRatio)
	ON_NOTIFY(NM_OUTOFMEMORY, IDC_SPIN_OCRRATIO2, OnDeltaposSpinOcrCharRatio2)
	ON_BN_CLICKED(IDC_CHK_INLET_MARK, OnChkInletMark)
	ON_NOTIFY(UDN_DELTAPOS, IDC_PRE_EDGE_SPIN9, OnOutofmemoryPreEdgeSpin9)
	ON_NOTIFY(UDN_DELTAPOS, IDC_PRE_EDGE_SPIN10, OnOutofmemoryPreEdgeSpin10)
	ON_NOTIFY(UDN_DELTAPOS, IDC_PRE_EMP_COUNT_SPIN, OnOutofmemoryPreEmpCountSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_PRE_EDGE_RANGE_SPIN, OnOutofmemoryPreEdgeRangeSpin)
	ON_NOTIFY(NM_OUTOFMEMORY, IDC_SPIN_OCRRATIO,  OnDeltaposSpinOcrCharRatio)
	ON_NOTIFY(NM_OUTOFMEMORY, IDC_SPIN_OCRRATIO2, OnDeltaposSpinOcrCharRatio2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInOcrParaPage1 message handlers
void CInOcrParaPage1::OnClickSave() 
{
	UpdateData(true);

	theApp.MarkPkg.nOcrCharRatio		= m_nOcrCharRatio;
	theApp.MarkPkg.nOcrCharRatio2		= m_nOcrCharRatio2;
	theApp.MarkPkg.nMinOCRCharWidth		= m_nMinCharWidth;
	theApp.MarkPkg.nMinOCRCharHeight	= m_nMinCharHeight;
	theApp.MarkPkg.nMaxOCRCharWidth		= m_nMaxCharWidth;
	theApp.MarkPkg.nMaxOCRCharHeight	= m_nMaxCharHeight;

	
    theApp.MarkPkg.Pin1AcceptRaio		= m_Pin1AcceptRatio;
	theApp.MarkPkg.OcrThres				= m_OcrThres ;
	theApp.MarkPkg.OcrSpace				= m_OcrSpace;
	theApp.MarkPkg.OcrShiftX			= m_OcrShiftX;
	theApp.MarkPkg.OcrShiftY			= m_OcrShiftY;
	theApp.MarkPkg.OcrLineNum			= m_OcrLineNum;

	theApp.MarkPkg.ChkPin1Insp			= (((int)m_ChkPin1Insp)!=0);

//	theApp.MarkPkg.bChkInMark           = m_ChkInMark;
	theApp.MarkPkg.nInMarkOffset        = (int)m_InMarkOffset;
	theApp.MarkPkg.nInMarkRatio         = (int)m_InMarkRatio;
	theApp.MarkPkg.bChkInMark			= (m_CHK_INLET_MARK == TRUE); 

//--------------------------------------------------------------20200823 Modify
	theApp.MarkPkg.bChkPreEdge			= m_bChkPreEdge; //Edge

	theApp.MarkPkg.nPreEdgePara9		= m_nPreEdgePara9;
	theApp.MarkPkg.nPreEdgePara10		= m_nPreEdgePara10;

	theApp.MarkPkg.nPreEmptyCount		= m_nPreEmpCount; //Empty
	theApp.MarkPkg.nPreEdgeRange		= m_nPreEdgeRange; 

	theApp.MarkPkg.bChkPreEmp			= m_bChkPreEmp;

	theApp.MarkPkg.bChkPartialTray		= m_bChkPartialTray;

	theApp.MarkPkg.bChkPreUnitID		= m_bChkPreUnitID; //Unit ID
	theApp.MarkPkg.nInUnitOffset		= m_nPreUnitOffset;
	theApp.MarkPkg.nInUnitRatio			= m_nPreUnitRatio;

//	theApp.MarkPkg.bChkPreAutoTeach		= m_bChkPreAutoTeach;


}


void CInOcrParaPage1::OnDeltaposSpinOcrCharRatio(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if( pNMUpDown->iDelta < 0 )
	    m_nOcrCharRatio += 1;
	else 
	{
		m_nOcrCharRatio -= 1;
		if(m_nOcrCharRatio <= 2) 
			m_nOcrCharRatio = 2;	
	}
	UpdateData(false);
	
	theApp.MarkPkg.nOcrCharRatio = m_nOcrCharRatio;
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_OCR_RATIO, this);
	///////////////////////////////////////////////////////////////////////////////////////////////
	
	*pResult = 0;
}


void CInOcrParaPage1::OnDeltaposSpinOcrCharRatio2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if( pNMUpDown->iDelta < 0 )
	    m_nOcrCharRatio2 += 1;
	else 
	{
		m_nOcrCharRatio2 -= 1;
		if(m_nOcrCharRatio2 <= 2) 
			m_nOcrCharRatio2 = 2;	
	}
	UpdateData(false);
	
	theApp.MarkPkg.nOcrCharRatio = m_nOcrCharRatio2;
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_OCR_RATIO2, this);
	///////////////////////////////////////////////////////////////////////////////////////////////
	
	*pResult = 0;
}


void CInOcrParaPage1::OnDeltaposSpinMinCharHeight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if( pNMUpDown->iDelta < 0 )
	    m_nMinCharHeight += 1;
	else 
	{
		m_nMinCharHeight -= 1;
		if(m_nMinCharHeight <= 2) 
			m_nMinCharHeight = 2;	
	}
	UpdateData(false);
	
	theApp.MarkPkg.nMinOCRCharHeight = m_nMinCharHeight;
	pImgScrnView_PRE->GraphicReset();	
	pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos,	
										pImgScrnView_PRE->ScrScale);

	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MIN_CHAR_HEIGHT, this);
	///////////////////////////////////////////////////////////////////////////////////////////////
	
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMaxCharWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if( pNMUpDown->iDelta < 0 )
	    m_nMaxCharWidth += 1;
	else 
	{
		m_nMaxCharWidth -= 1;
		if(m_nMaxCharWidth <= 2) 
			m_nMaxCharWidth = 2;	
	}
	UpdateData(false);
	
	theApp.MarkPkg.nMaxOCRCharWidth = m_nMaxCharWidth;
	pImgScrnView_PRE->GraphicReset();	
	pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos,	
										pImgScrnView_PRE->ScrScale);

	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MAX_CHAR_WIDTH, this);
	///////////////////////////////////////////////////////////////////////////////////////////////
	
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMaxCharHeight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if( pNMUpDown->iDelta < 0 )
	    m_nMaxCharHeight += 1;
	else 
	{
		m_nMaxCharHeight -= 1;
		if(m_nMaxCharHeight <= 2) 
			m_nMaxCharHeight = 2;	
	}
	UpdateData(false);
	
	theApp.MarkPkg.nMaxOCRCharHeight = m_nMaxCharHeight;
	pImgScrnView_PRE->GraphicReset();	
	pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos,	
										pImgScrnView_PRE->ScrScale);

	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MAX_CHAR_HEIGHT, this);
	///////////////////////////////////////////////////////////////////////////////////////////////
	
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMinCharWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	
	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add your control notification handler code here
	UpdateData(true);

	if( pNMUpDown->iDelta < 0 )
	    m_nMinCharWidth += 1;
	else 
	{
		m_nMinCharWidth -= 1;
		if(m_nMinCharWidth <= 2) 
			m_nMinCharWidth = 2;	
	}
	UpdateData(false);
	
	theApp.MarkPkg.nMinOCRCharWidth = m_nMinCharWidth;
	pImgScrnView_PRE->GraphicReset();	
	pFrame1->TeachProc.Cam1SetTeachData(pImgScrnView_PRE->m_nHscrollPos, pImgScrnView_PRE->m_nVscrollPos,	
										pImgScrnView_PRE->ScrScale);

	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MIN_CHAR_WIDTH, this);
	///////////////////////////////////////////////////////////////////////////////////////////////
	
	*pResult = 0;
}

BOOL CInOcrParaPage1::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_nOcrCharRatio		= theApp.MarkPkg.nOcrCharRatio;
	m_nOcrCharRatio2	= theApp.MarkPkg.nOcrCharRatio2;
	m_nMinCharWidth		= theApp.MarkPkg.nMinOCRCharWidth;
	m_nMinCharHeight	= theApp.MarkPkg.nMinOCRCharHeight;
	m_nMaxCharWidth		= theApp.MarkPkg.nMaxOCRCharWidth;
	m_nMaxCharHeight	= theApp.MarkPkg.nMaxOCRCharHeight;

    m_Pin1AcceptRatio	= theApp.MarkPkg.Pin1AcceptRaio;
	m_OcrThres			= theApp.MarkPkg.OcrThres;
	m_OcrSpace			= theApp.MarkPkg.OcrSpace;
	m_OcrShiftX			= theApp.MarkPkg.OcrShiftX;
	m_OcrShiftY			= theApp.MarkPkg.OcrShiftY;
	m_OcrLineNum		= theApp.MarkPkg.OcrLineNum;

	m_ChkPin1Insp		= theApp.MarkPkg.ChkPin1Insp;
	m_CHK_INLET_MARK    = theApp.MarkPkg.bChkInMark; 

	if( m_ChkPin1Insp )
	{
		m_ChkPin1Insp = TRUE;
		m_ChkOcrInsp  = FALSE;
		m_ChkOcrInspCtl.SetCheck(FALSE);
		m_ChkPin1InspCtl.SetCheck(TRUE);
	}
	else
	{
		m_ChkPin1Insp = FALSE;
		m_ChkOcrInsp  = TRUE;
		m_ChkOcrInspCtl.SetCheck(TRUE);
		m_ChkPin1InspCtl.SetCheck(FALSE);
	}



	m_InMarkOffset = theApp.MarkPkg.nInMarkOffset;
	m_InMarkRatio  = theApp.MarkPkg.nInMarkRatio;

	m_bChkPreEdge		= theApp.MarkPkg.bChkPreEdge;

	m_nPreEdgePara9		= theApp.MarkPkg.nPreEdgePara9;
	m_nPreEdgePara10	= theApp.MarkPkg.nPreEdgePara10;
	m_nPreEmpCount		= theApp.MarkPkg.nPreEmptyCount;
	m_nPreEdgeRange		= theApp.MarkPkg.nPreEdgeRange;
	m_bChkPreEmp		= theApp.MarkPkg.bChkPreEmp;

	m_bChkPartialTray	= theApp.MarkPkg.bChkPartialTray;

	m_bChkPreUnitID = theApp.MarkPkg.bChkPreUnitID;
	m_nPreUnitOffset = theApp.MarkPkg.nInUnitOffset;
	m_nPreUnitRatio = theApp.MarkPkg.nInUnitRatio;

//	m_bChkPreAutoTeach = theApp.MarkPkg.bChkPreAutoTeach;
//	m_ChkInMark = theApp.MarkPkg.bChkInMark;

/* 	if(!theApp.MarkPkg.bLAYOUT)
 	{
		Sleep(50);
		pImgScrnView_PRE->pChildFrame->SendMessage(WM_MSG_MENU_ONE,FALSE,0l);
 	}
 	else
 	{
		Sleep(50);
		pImgScrnView_PRE->pChildFrame->SendMessage(WM_MSG_MENU_ONE,TRUE,0l);
 	}
*/
	
	UpdateData(false);


	OnChangeMinCharWidth();
	OnChangeMinCharHeight();
	OnChangeMaxCharWidth();
	OnChangeMaxCharHeight();

	OnChangeEditOcrSpace();
	OnChangeEditOcrShiftX();
	OnChangeEditOcrShiftY();

// 	if(pFrame1->nOperationLevel== OPERATOR)
// 	{
// 		m_ChkCtrl_Mark.ShowWindow(FALSE);
// 	}
// 	else
// 	{
// 		m_ChkCtrl_Mark.ShowWindow(TRUE);
// 	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CInOcrParaPage1::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	if(nID == SC_CLOSE)
	{
		//AfxMessageBox("Parameter Setting을 종료합니다..\n파일 저장을 원하시면 File Manager에서 저장 하여주십시요");
		DestroyWindow();

		if(pFrame1->pParaSheet != NULL)
		{
			pFrame1->pParaSheet->DestroyWindow();
			delete pFrame1->pParaSheet;
			pFrame1->pParaSheet =NULL;
		}
			return;
	}

	CPropertyPage::OnSysCommand(nID, lParam);
}



void CInOcrParaPage1::OnChkOcrInsp() 
{	
	m_ChkPin1Insp = false;
	m_ChkPin1InspCtl.SetCheck(FALSE);

	m_ChkOcrInsp  = true;
	m_ChkOcrInspCtl.SetCheck(TRUE);
}

void CInOcrParaPage1::OnChkPin1Insp() 
{	
	m_ChkOcrInsp  = false;
	m_ChkOcrInspCtl.SetCheck(FALSE);

	m_ChkPin1Insp = true;
	m_ChkPin1InspCtl.SetCheck(TRUE);
}

BEGIN_EVENTSINK_MAP(CInOcrParaPage1, CPropertyPage)
    //{{AFX_EVENTSINK_MAP(CInOcrParaPage1)
	ON_EVENT(CInOcrParaPage1, IDC_EXIT, -600 /* Click */, OnClickExit, VTS_NONE)
	ON_EVENT(CInOcrParaPage1, IDC_SAVE, -600 /* Click */, OnClickSave, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CInOcrParaPage1::OnClickExit() 
{
	// TODO: Add your control notification handler code here
	DestroyWindow();

	if(pFrame1->pParaSheet != NULL)
	{
		pFrame1->pParaSheet->DestroyWindow();
	    delete pFrame1->pParaSheet;
	    pFrame1->pParaSheet =NULL;
    }
}

void CInOcrParaPage1::OnChangeMinCharWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_nMinCharWidth  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_MIN_CHAR_WIDTH_MM,str);
}

void CInOcrParaPage1::OnChangeMinCharHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_nMinCharHeight  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_MIN_CHAR_HEIGHT_MM,str);	
}

void CInOcrParaPage1::OnChangeMaxCharWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_nMaxCharWidth  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_MAX_CHAR_WIDTH_MM,str);	
}

void CInOcrParaPage1::OnChangeMaxCharHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_nMaxCharHeight  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_MAX_CHAR_HEIGHT_MM,str);	
}

void CInOcrParaPage1::OnChangeEditOcrSpace() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_OcrSpace  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_EDIT_OCR_SPACE_MM,str);	
}

void CInOcrParaPage1::OnChangeEditOcrShiftX() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_OcrShiftX  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_EDIT_OCR_SHIFT_X_MM,str);	
}

void CInOcrParaPage1::OnChangeEditOcrShiftY() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	float mm=(float)m_OcrShiftY  * theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f",mm);
	SetDlgItemText(IDC_EDIT_OCR_SHIFT_Y_MM,str);	
}



void CInOcrParaPage1::OnDeltaposSpinMaxCharHeight2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_THRES, this);
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMaxCharHeight3(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_SPACE, this);
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMaxCharHeight4(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_LINE_NUM, this);
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMaxCharHeight5(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_SHIFT_X, this);
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMaxCharHeight6(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_SHIFT_Y, this);
	*pResult = 0;
}

void CInOcrParaPage1::OnDeltaposSpinMaxCharHeight7(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_PIN1_ACC_RATIO, this);
	*pResult = 0;
}

void CInOcrParaPage1::OnChkMarkExist() 
{
	// TODO: Add your control notification handler code here
	//m_ChkCtrl_Mark.SetState( !(m_ChkCtrl_Mark.GetState() & 0x0004) );
// 	if(m_ChkCtrl_Mark.GetState())
// 	{
// 		theApp.MarkPkg.bChkInMark = FALSE;
// 		m_ChkCtrl_Mark.SetState(FALSE);
// 	}
// 	else 
// 	{
// 		theApp.MarkPkg.bChkInMark = TRUE;
// 		m_ChkCtrl_Mark.SetState(TRUE);
// 	}

}

/*void CInOcrParaPage1::OnCheckLayout() 
{
}*/

void CInOcrParaPage1::OnChkInletMark() 
{
	// TODO: Add your control notification handler code here
	
}

void CInOcrParaPage1::OnOutofmemoryPreEdgeSpin9(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;

	if(pNMUpDown->iDelta < 0)
	{
		m_nPreEdgePara9 +=1;
		if(	m_nPreEdgePara9 >= 1000)  
			m_nPreEdgePara9 =1000;
	}
	else 
	{
		m_nPreEdgePara9 -=1;
		if(	m_nPreEdgePara9 <= 0) 
			m_nPreEdgePara9 =0;
	}
	UpdateData(FALSE);

	*pResult = 0;
}

void CInOcrParaPage1::OnOutofmemoryPreEdgeSpin10(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;

	if(pNMUpDown->iDelta < 0)
	{
		m_nPreEdgePara10 +=1;
		if(	m_nPreEdgePara10 >= 255)  
			m_nPreEdgePara10 =255;
	}
	else 
	{
		m_nPreEdgePara10 -=1;
		if(	m_nPreEdgePara10 <= 0) 
			m_nPreEdgePara10 =0;
	}
	UpdateData(FALSE);

	*pResult = 0;
}

void CInOcrParaPage1::OnOutofmemoryPreEmpCountSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;

	if(pNMUpDown->iDelta < 0)
	{
		m_nPreEmpCount +=1;
		if(	m_nPreEmpCount >= 10)
			m_nPreEmpCount = 10;
	}
	else 
	{
		m_nPreEmpCount -=1;
		if(	m_nPreEmpCount <= 0) 
			m_nPreEmpCount =0;
	}
	UpdateData(FALSE);

	*pResult = 0;
}

void CInOcrParaPage1::OnOutofmemoryPreEdgeRangeSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	NM_UPDOWN* pNMUpDown =(NM_UPDOWN*)pNMHDR;

	if(pNMUpDown->iDelta < 0)
	{
		m_nPreEdgeRange +=1;
		if(	m_nPreEdgeRange >= 1000)  
			m_nPreEdgeRange =1000;
	}
	else 
	{
		m_nPreEdgeRange -=1;
		if(	m_nPreEdgeRange <= 0) 
			m_nPreEdgeRange =0;
	}
	UpdateData(FALSE);

	*pResult = 0;
}