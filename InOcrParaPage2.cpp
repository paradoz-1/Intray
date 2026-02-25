// InOcrParaPage2.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "InOcrParaPage2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInOcrParaPage2 property page

IMPLEMENT_DYNCREATE(CInOcrParaPage2, CPropertyPage)

CInOcrParaPage2::CInOcrParaPage2() : CPropertyPage(CInOcrParaPage2::IDD)
{
	//{{AFX_DATA_INIT(CInOcrParaPage2)
	m_ManualOcrChar = _T("");
	m_InspOcrNum = 0;
	m_OcrManual = 0;
	m_InspOcrGV = 0;
	m_bChkNonInspOcr1 = FALSE;
	m_bChkNonInspOcr2 = FALSE;
	m_bChkNonInspOcr3 = FALSE;
	m_bChkNonInspOcr4 = FALSE;
	m_bChkNonInspOcr5 = FALSE;
	m_bChkNonInspOcr6 = FALSE;
	m_bChkNonInspOcr7 = FALSE;
	m_bChkNonInspOcr8 = FALSE;
	m_bChkNonInspOcr9 = FALSE;
	m_bChkNonInspOcr10 = FALSE;
	m_chkRotateImage = 0;
	//}}AFX_DATA_INIT
}

CInOcrParaPage2::~CInOcrParaPage2()
{
//	AfxMessageBox("CInOcrParaPage2");
}

void CInOcrParaPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInOcrParaPage2)
	DDX_Text(pDX, IDC_MAN_OCR_CHAR, m_ManualOcrChar);
	DDX_Text(pDX, IDC_INSP_OCR_NUM, m_InspOcrNum);
	DDX_Radio(pDX, IDC_OCR_MANUAL, m_OcrManual);
	DDX_Text(pDX, IDC_INSP_OCR_GV, m_InspOcrGV);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR1, m_bChkNonInspOcr1);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR2, m_bChkNonInspOcr2);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR3, m_bChkNonInspOcr3);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR4, m_bChkNonInspOcr4);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR5, m_bChkNonInspOcr5);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR6, m_bChkNonInspOcr6);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR7, m_bChkNonInspOcr7);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR8, m_bChkNonInspOcr8);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR9, m_bChkNonInspOcr9);
	DDX_Check(pDX, IDC_CHK_NON_INSP_OCR10, m_bChkNonInspOcr10);
	DDX_Radio(pDX, IDC_RADIO_ROTATE1, m_chkRotateImage);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInOcrParaPage2, CPropertyPage)
	//{{AFX_MSG_MAP(CInOcrParaPage2)
	ON_BN_CLICKED(IDC_OCR_MANUAL, OnOcrManual)
	ON_BN_CLICKED(IDC_OCR_MANUAL1, OnOcrManual1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInOcrParaPage2 message handlers

BEGIN_EVENTSINK_MAP(CInOcrParaPage2, CPropertyPage)
    //{{AFX_EVENTSINK_MAP(CInOcrParaPage2)
	ON_EVENT(CInOcrParaPage2, IDC_SAVE, -600 /* Click */, OnClickSave, VTS_NONE)
	ON_EVENT(CInOcrParaPage2, IDC_EXIT2, -600 /* Click */, OnClickExit2, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CInOcrParaPage2::OnClickSave() 
{	
	UpdateData(true);
	int nOcrMaxNum = 0; 
	
	nOcrMaxNum = m_ManualOcrChar.GetAllocLength();
	if( m_ManualOcrChar != "" && (m_ManualOcrChar.GetLength() == nOcrMaxNum) )
	{
		for( int xx = 0 ; xx < nOcrMaxNum ; xx++ )
		{
	 		theApp.MarkPkg.ManualOcrChar[xx] = m_ManualOcrChar.GetAt(xx);
		}

	}
	else
		memset(theApp.MarkPkg.ManualOcrChar, 0x00, sizeof(theApp.MarkPkg.ManualOcrChar));
	m_OcrManual = 1;
	theApp.MarkPkg.OcrManual = m_OcrManual;
	
	memcpy(theApp.MarkPkg.ManualOcrChar, m_ManualOcrChar, m_ManualOcrChar.GetLength());
	theApp.MarkPkg.InspOcrNum		= m_ManualOcrChar.GetLength(); //m_InspOcrNum;
	m_InspOcrNum					= m_ManualOcrChar.GetLength();

	theApp.MarkPkg.InspOcrGV		= m_InspOcrGV;
		
	for( int i = 0; i < 15; i++ )
		theApp.MarkPkg.UseOCRSelectInsp[i] = FALSE;

  	theApp.MarkPkg.UseOCRSelectInsp[0] = m_bChkNonInspOcr1;
	theApp.MarkPkg.UseOCRSelectInsp[1] = m_bChkNonInspOcr2;
	theApp.MarkPkg.UseOCRSelectInsp[2] = m_bChkNonInspOcr3;
	theApp.MarkPkg.UseOCRSelectInsp[3] = m_bChkNonInspOcr4;
	theApp.MarkPkg.UseOCRSelectInsp[4] = m_bChkNonInspOcr5;
	theApp.MarkPkg.UseOCRSelectInsp[5] = m_bChkNonInspOcr6;
	theApp.MarkPkg.UseOCRSelectInsp[6] = m_bChkNonInspOcr7;
	theApp.MarkPkg.UseOCRSelectInsp[7] = m_bChkNonInspOcr8;
	theApp.MarkPkg.UseOCRSelectInsp[8] = m_bChkNonInspOcr9;
	theApp.MarkPkg.UseOCRSelectInsp[9] = m_bChkNonInspOcr10;


	theApp.MarkPkg.RotateImage		 = m_chkRotateImage * 90;

	UpdateData(FALSE);
	
}

void CInOcrParaPage2::OnClickExit2() 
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

BOOL CInOcrParaPage2::OnInitDialog()
{
	CPropertyPage::OnInitDialog();
	CString tp_Ocr; 
	if( pFrame1->LanInface.m_bReadMultiReadOCR == 1 )
	{
		theApp.MarkPkg.ManualOcrChar[0] = pFrame1->LanInface.strOcr.GetAt(0);
	}
	for( int xx = 0 ; xx < theApp.MarkPkg.InspOcrNum ; xx++ )
	{
		if( pFrame1->LanInface.m_bReadMultiReadOCR == 1 )
		{
			if( xx == theApp.MarkPkg.InspOcrNum - 1 )
				break;
			theApp.MarkPkg.ManualOcrChar[xx + 1] = pFrame1->LanInface.strMultiOcrChar.GetAt(xx);
		}
		else
		{
			theApp.MarkPkg.ManualOcrChar[xx] = pFrame1->LanInface.strOcr.GetAt(xx);
		}
	}
	tp_Ocr.Format( "%s",theApp.MarkPkg.ManualOcrChar );

	//	m_InspOcrNum	= tp_Ocr.GetLength(); 

		m_InspOcrNum =  tp_Ocr.GetLength();

	m_ManualOcrChar.Format("%s", tp_Ocr.Mid( 0, m_InspOcrNum) );
	m_InspOcrGV		= theApp.MarkPkg.InspOcrGV;
	GetDlgItem(IDC_MAN_OCR_CHAR)->EnableWindow(false);
	m_OcrManual = 1;
	//m_InspOcrMoveRect = theApp.MarkPkg.InspOcrMoveRect;   	


	m_bChkNonInspOcr1 =	theApp.MarkPkg.UseOCRSelectInsp[0];
	m_bChkNonInspOcr2 =	theApp.MarkPkg.UseOCRSelectInsp[1];
	m_bChkNonInspOcr3 =	theApp.MarkPkg.UseOCRSelectInsp[2];
	m_bChkNonInspOcr4 =	theApp.MarkPkg.UseOCRSelectInsp[3];
	m_bChkNonInspOcr5 =	theApp.MarkPkg.UseOCRSelectInsp[4];
	m_bChkNonInspOcr6 =	theApp.MarkPkg.UseOCRSelectInsp[5];
	m_bChkNonInspOcr7 =	theApp.MarkPkg.UseOCRSelectInsp[6];
	m_bChkNonInspOcr8 =	theApp.MarkPkg.UseOCRSelectInsp[7];
	m_bChkNonInspOcr9 =	theApp.MarkPkg.UseOCRSelectInsp[8];
	m_bChkNonInspOcr10=	theApp.MarkPkg.UseOCRSelectInsp[9];


	m_chkRotateImage = theApp.MarkPkg.RotateImage/90;


	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CInOcrParaPage2::OnOcrManual() 
{
	// TODO: Add your control notification handler code here
     GetDlgItem(IDC_MAN_OCR_CHAR)->EnableWindow(true);
}

void CInOcrParaPage2::OnOcrManual1() 
{
	// TODO: Add your control notification handler code here
	GetDlgItem(IDC_MAN_OCR_CHAR)->EnableWindow(false);
    

	

}
