// InOcrPara.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "InOcrPara.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInOcrPara dialog



extern CParaWindow* pParaWinDlg;

CInOcrPara::CInOcrPara(CWnd* pParent /*=NULL*/)
	: CDialog(CInOcrPara::IDD, pParent)
{
	//{{AFX_DATA_INIT(CInOcrPara)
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
	//}}AFX_DATA_INIT



}


void CInOcrPara::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInOcrPara)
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
	DDX_Check(pDX, IDC_CHK_INLET_MARK, m_CHK_INLET_MARK);
	//}}AFX_DATA_MAP
	
//	UINT ID1 =IDC_CHK_OCRNUM0;     주의 할 점은 Resource 의 값들이 똑같아야 한다. 1씩 증가하도록...
//	for(int i=0; i<15; i++)    DDX_Check(pDX, ID1+i, m_chkOCRSelectIndex[i]);
}


BEGIN_MESSAGE_MAP(CInOcrPara, CDialog)
	//{{AFX_MSG_MAP(CInOcrPara)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_HEIGHT,	OnDeltaposSpinMinCharHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_WIDTH,	OnDeltaposSpinMaxCharWidth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT,	OnDeltaposSpinMaxCharHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN_CHAR_WIDTH,	OnDeltaposSpinMinCharWidth)
	ON_WM_SYSCOMMAND()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_CHK_OCR_INSP, OnChkOcrInsp)
	ON_BN_CLICKED(IDC_CHK_PIN1_INSP, OnChkPin1Insp)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT2, OnDeltaposSpinMaxCharHeight2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT3, OnDeltaposSpinMaxCharHeight3)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT4, OnDeltaposSpinMaxCharHeight4)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT5, OnDeltaposSpinMaxCharHeight5)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT6, OnDeltaposSpinMaxCharHeight6)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MAX_CHAR_HEIGHT7, OnDeltaposSpinMaxCharHeight7)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInOcrPara message handlers

BEGIN_EVENTSINK_MAP(CInOcrPara, CDialog)
    //{{AFX_EVENTSINK_MAP(CInOcrPara)
	ON_EVENT(CInOcrPara, IDC_SAVE, -600 /* Click */, OnClickSave, VTS_NONE)
	ON_EVENT(CInOcrPara, IDC_EXIT2, -600 /* Click */, OnClickExit2, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()



void CInOcrPara::OnClickSave() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);

	theApp.MarkPkg.nMinOCRCharWidth		= m_nMinCharWidth;
	theApp.MarkPkg.nMinOCRCharHeight	= m_nMinCharHeight;
	theApp.MarkPkg.nMaxOCRCharWidth		= m_nMaxCharWidth;
	theApp.MarkPkg.nMaxOCRCharHeight	= m_nMaxCharHeight;

    theApp.MarkPkg.Pin1AcceptRaio=m_Pin1AcceptRatio;
	theApp.MarkPkg.OcrThres=m_OcrThres ;
	theApp.MarkPkg.OcrSpace=m_OcrSpace;
	theApp.MarkPkg.OcrShiftX=m_OcrShiftX;
	theApp.MarkPkg.OcrShiftY=m_OcrShiftY;
	theApp.MarkPkg.OcrLineNum=m_OcrLineNum;

	theApp.MarkPkg.ChkPin1Insp			=  (((int)m_ChkPin1Insp)!=0);
//	theApp.MarkPkg.bChkInMark         = (bool)m_CHK_INLET_MARK; 


	
	//theApp.MarkPkg.nGain =m_nGain;

//	for(int k=0; k<15; k++)
//	{
//		if(k < 0 || k > 14)    continue;

//		theApp.MarkPkg.UseOCRSelectInsp[k] =m_chkOCRSelectIndex[k];
//	}	

	

}

void CInOcrPara::OnClickExit2() 
{
    DestroyWindow();   

/*	if(pFrame1->ParaWindow.pInOCrParaDlg != NULL)
	{
		//pFrame1->pParaSheet->DestroyWindow();
	    delete pFrame1->ParaWindow.pInOCrParaDlg;
	    pFrame1->ParaWindow.pInOCrParaDlg =NULL;
    }*/
}


void CInOcrPara::OnDeltaposSpinMinCharHeight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MIN_CHAR_HEIGHT, this);
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMaxCharWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MAX_CHAR_WIDTH, this);
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMaxCharHeight(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MAX_CHAR_HEIGHT, this);
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMinCharWidth(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_MIN_CHAR_WIDTH, this);
	*pResult = 0;
}

BOOL CInOcrPara::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_nMinCharWidth		= theApp.MarkPkg.nMinOCRCharWidth;
	m_nMinCharHeight	= theApp.MarkPkg.nMinOCRCharHeight;
	m_nMaxCharWidth		= theApp.MarkPkg.nMaxOCRCharWidth;
	m_nMaxCharHeight	= theApp.MarkPkg.nMaxOCRCharHeight;

    m_Pin1AcceptRatio = theApp.MarkPkg.Pin1AcceptRaio;
	m_OcrThres = theApp.MarkPkg.OcrThres;
	m_OcrSpace = theApp.MarkPkg.OcrSpace;
	m_OcrShiftX = theApp.MarkPkg.OcrShiftX;
	m_OcrShiftY = theApp.MarkPkg.OcrShiftY;
	m_OcrLineNum = theApp.MarkPkg.OcrLineNum;

	m_ChkPin1Insp		= theApp.MarkPkg.ChkPin1Insp;




//	for(int k=0; k<15; k++)
//	{
//		if(k < 0 || k > 14)    continue;

//		m_chkOCRSelectIndex[k] =theApp.MarkPkg.UseOCRSelectInsp[k];
//	}	


	UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CInOcrPara::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
/*	if(nID == SC_CLOSE)
	{
		//AfxMessageBox("Parameter Setting을 종료합니다..\n파일 저장을 원하시면 File Manager에서 저장 하여주십시요");
		DestroyWindow();
		if(pFrame1->ParaWindow.pInOCrParaDlg != NULL) 
		{
				delete pFrame1->ParaWindow.pInOCrParaDlg;
				pFrame1->ParaWindow.pInOCrParaDlg =NULL;
		}
		return;
	}
*/
	CDialog::OnSysCommand(nID, lParam);
}



// Offset 값 적용
void CInOcrPara::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default

	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CInOcrPara::OnChkOcrInsp() 
{
	// TODO: Add your control notification handler code here
	m_ChkPin1Insp = false;
	m_ChkOcrInsp  = true;

	UpdateData(FALSE);
}

void CInOcrPara::OnChkPin1Insp() 
{
	// TODO: Add your control notification handler code here
	m_ChkPin1Insp = true;
	m_ChkOcrInsp  = false;

	UpdateData(FALSE);
}

void CInOcrPara::OnDeltaposSpinMaxCharHeight2(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_THRES, this);
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMaxCharHeight3(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_SPACE, this);
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMaxCharHeight4(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_LINE_NUM, this);
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMaxCharHeight5(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_EDIT_OCR_SHIFT_X, this);
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMaxCharHeight6(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_SPIN_MAX_CHAR_HEIGHT6, this);	
	*pResult = 0;
}

void CInOcrPara::OnDeltaposSpinMaxCharHeight7(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown, IDC_SPIN_MAX_CHAR_HEIGHT7, this);	
	*pResult = 0;
}