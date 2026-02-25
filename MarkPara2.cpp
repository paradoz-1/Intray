// MarkPara2.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MarkPara2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#pragma warning (disable : 4800)
/////////////////////////////////////////////////////////////////////////////
// CMarkPara2 property page

IMPLEMENT_DYNCREATE(CMarkPara2, CPropertyPage)

CMarkPara2::CMarkPara2() : CPropertyPage(CMarkPara2::IDD)
{
	//{{AFX_DATA_INIT(CMarkPara2)
	m_MaxCharWidth = 0;
	m_MaxCharHeight = 0;
	m_MinCharHeight = 0;
	m_MinCharWidth = 0;
	m_ChBroSizeTol = 0;
	m_ChContGvTol = 0;
	m_ScrOffsetTol = 0;
	m_ScrSizeTol = 0;
	m_bIsChBroken = FALSE;
	m_bIsChContrast = FALSE;
	m_bIsScratch = FALSE;
	m_bIsOverPrint = FALSE;
	m_OverPrintTol = 0;
	m_nBrokenOffsetGV = 0;
	m_nOverprintOffsetGV = 0;
	m_bIsMarkAngle = FALSE;
	m_bIsRunMarkAngle = FALSE;
	m_MarkAngleTol = 0.0f;
	m_RunMarkAngleTol = 0.0f;
	m_TeachModelAngleTol = 0.0f;
	m_bISMarkPosition2 = FALSE;
	m_DefThreshold = 0;
	m_DefWidth = 0;
	m_DefHeight = 0;
	m_MarkPosBtmEx = 0;
	m_MarkPosLeftEx = 0;
	m_MarkPosRightEx = 0;
	m_MarkPosTopEx = 0;
	m_nAngBlobWidth = 0;
	m_nAngBlobHeight = 0;
	m_BlobNumber = 0;
	m_nMarkAngleBlobPlusGV = 0;
	m_nMarkAngleBlobMinusGV = 0;
	m_bUseMask = FALSE;
	m_Chk_Char_Move = FALSE;
	m_nChar_Move = 0;
	m_nChar_Move_Rej = 0;
	m_CHMOVE_DISTANCE = 0;
	m_nBroken_Width = 0;
	m_nBroken_Height = 0;
	m_Character_Counte_Min = 0;
	m_Character_Counte_Max = 0;
	m_bIsChCounte = FALSE;
	m_bIsDotMark = FALSE;
	m_bIsMarkCenterInsp = FALSE;
	m_nAutoTeach_Offset_Height = 0;
	m_nAutoTeach_Offset_Width = 0;
	//}}AFX_DATA_INIT

}

CMarkPara2::~CMarkPara2()
{
//	AfxMessageBox("CMarkPara2");

}

void CMarkPara2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMarkPara2)
	DDX_Text(pDX, IDC_MAX_CHAR_WIDTH, m_MaxCharWidth);
	DDV_MinMaxInt(pDX, m_MaxCharWidth, 0, 500);
	DDX_Text(pDX, IDC_MAX_CHAR_HEIGHT, m_MaxCharHeight);
	DDV_MinMaxInt(pDX, m_MaxCharHeight, 0, 500);
	DDX_Text(pDX, IDC_MIN_CHAR_WIDTH, m_MinCharWidth);
	DDV_MinMaxInt(pDX, m_MinCharWidth, 0, 500);
	DDX_Text(pDX, IDC_MIN_CHAR_HEIGHT, m_MinCharHeight);
	DDV_MinMaxInt(pDX, m_MinCharHeight, 0, 500);

	DDX_Text(pDX, IDC_BROKEN_TOL, m_ChBroSizeTol);
	DDV_MinMaxInt(pDX, m_ChBroSizeTol, 0, 100);
	DDX_Text(pDX, IDC_CONTRAST_TOL, m_ChContGvTol);
	DDV_MinMaxInt(pDX, m_ChContGvTol, 0, 255);
	DDX_Text(pDX, IDC_SCR_OFFSET, m_ScrOffsetTol);
	DDV_MinMaxInt(pDX, m_ScrOffsetTol, 0, 255);
	DDX_Text(pDX, IDC_SCRATCH_TOL, m_ScrSizeTol);

	DDX_Check(pDX, IDC_CHK_BROKEN, m_bIsChBroken);
	DDX_Check(pDX, IDC_CHK_CH_CONTRAST, m_bIsChContrast);
	DDX_Check(pDX, IDC_CHK_SCRATCH, m_bIsScratch);
	DDX_Check(pDX, IDC_CHK_OVER_PRINT, m_bIsOverPrint);

	DDX_Text(pDX, IDC_OVERPRINT_TOL, m_OverPrintTol);
	DDV_MinMaxInt(pDX, m_OverPrintTol, 0, 100);

	DDX_Text(pDX, IDC_BROKEN_OFFSET_GV, m_nBrokenOffsetGV);
	DDX_Text(pDX, IDC_OVERPRINT_OFFSET_GV, m_nOverprintOffsetGV);

	DDX_Check(pDX, IDC_CHK_MARK_ANGLE, m_bIsMarkAngle);
	DDX_Check(pDX, IDC_CHK_RUN_MARK_ANGLE, m_bIsRunMarkAngle);
	DDX_Text(pDX, IDC_MARK_ANGLE_TOL, m_MarkAngleTol);
	DDX_Text(pDX, IDC_RUN_MARK_ANGLE_TOL, m_RunMarkAngleTol);
	DDX_Text(pDX, IDC_TEACH_MODEL_ANGLE_TOL, m_TeachModelAngleTol);

	DDX_Check(pDX, IDC_CHK_MARK_POS2, m_bISMarkPosition2);

	DDX_Text(pDX, IDC_DEF_THRESHOLD, m_DefThreshold);
	DDX_Text(pDX, IDC_DEF_WIDTH, m_DefWidth);
	DDX_Text(pDX, IDC_DEF_HEIGHT, m_DefHeight);

	DDX_Text(pDX, IDC_MARK_POS_BTM_EX, m_MarkPosBtmEx);
	DDX_Text(pDX, IDC_MARK_POS_LEFT_EX, m_MarkPosLeftEx);
	DDX_Text(pDX, IDC_MARK_POS_RIGHT_EX, m_MarkPosRightEx);
	DDX_Text(pDX, IDC_MARK_POS_TOP_EX, m_MarkPosTopEx);

	DDX_Text(pDX, IDC_ANGBLOBHIGHT, m_nAngBlobWidth);
	DDV_MinMaxInt(pDX, m_nAngBlobWidth, 0, 1000);
	DDX_Text(pDX, IDC_ANGBLOBWIDHT, m_nAngBlobHeight);
	DDV_MinMaxInt(pDX, m_nAngBlobHeight, 0, 1000);
	DDX_Text(pDX, IDC_NBLOB, m_BlobNumber);
	DDX_Text(pDX, IDC_MARK_ANGLE_BLOB_PLUS_GV, m_nMarkAngleBlobPlusGV);
	DDX_Text(pDX, IDC_MARK_ANGLE_BLOB_MINUS_GV, m_nMarkAngleBlobMinusGV);

	DDX_Check(pDX, IDC_CHK_USE_MASK, m_bUseMask);
	DDX_Check(pDX, IDC_CHK_USE_CHAR_MOVE, m_Chk_Char_Move);
	DDX_Text(pDX, IDC_OVERPRINT_TOL2, m_nChar_Move);
	DDV_MinMaxInt(pDX, m_nChar_Move, 0, 50);
	DDX_Text(pDX, IDC_OVERPRINT_TOL3, m_nChar_Move_Rej);
	DDV_MinMaxInt(pDX, m_nChar_Move_Rej, 0, 100);
	DDX_Text(pDX, IDC_MOVE_DISTANCE, m_CHMOVE_DISTANCE);

	DDX_Text(pDX, IDC_AUTO_TEACH_OFFSET_HEIGHT, m_nAutoTeach_Offset_Height);
	DDX_Text(pDX, IDC_AUTO_TEACH_OFFSET_WIDTH, m_nAutoTeach_Offset_Width);

	DDX_Check(pDX, IDC_CHK_CH_COUNTE, m_bIsChCounte);
	DDX_Text(pDX, IDC_TEACH_COUNTE_MIN, m_Character_Counte_Min);
	DDX_Text(pDX, IDC_TEACH_COUNTE_MAX, m_Character_Counte_Max);

	DDX_Check(pDX, IDC_CHK_DOT_MARK, m_bIsDotMark);
	DDX_Check(pDX, IDC_CHK_MARK_CENTER_INSP, m_bIsMarkCenterInsp);

	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_CHK_DOT_MARK, m_bIsDotMarkCtl);
	DDX_Control(pDX, IDC_CHK_MARK_CENTER_INSP, m_bIsMarkCenterInspCtl);
}


BEGIN_MESSAGE_MAP(CMarkPara2, CPropertyPage)
	//{{AFX_MSG_MAP(CMarkPara2)
	ON_EN_CHANGE(IDC_BROKEN_TOL, OnChangeBrokenTol)
	ON_EN_CHANGE(IDC_OVERPRINT_TOL, OnChangeOverprintTol)
	ON_EN_CHANGE(IDC_SCRATCH_TOL, OnChangeScratchTol)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MIN_CHAR_WIDTH_SPIN, OnDeltaposMinCharWidthSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MIN_CHAR_HEIGHT_SPIN, OnDeltaposMinCharHeightSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MAX_CHAR_WIDTH_SPIN, OnDeltaposMaxCharWidthSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MAX_CHAR_HEIGHT_SPIN, OnDeltaposMaxCharHeightSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_BROKEN_TOL_SPIN, OnDeltaposBrokenTolSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_OVERPRINT_TOL_SPIN, OnDeltaposOverprintTolSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_CONTRAST_TOL_SPIN, OnDeltaposContrastTolSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SCRATCH_TOL_SPIN, OnDeltaposScratchTolSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SCR_OFFSET_SPIN, OnDeltaposScrOffsetSpin)
	ON_EN_CHANGE(IDC_MIN_CHAR_WIDTH, OnChangeMinCharWidth)
	ON_EN_CHANGE(IDC_MIN_CHAR_HEIGHT, OnChangeMinCharHeight)
	ON_EN_CHANGE(IDC_MAX_CHAR_WIDTH, OnChangeMaxCharWidth)
	ON_EN_CHANGE(IDC_MAX_CHAR_HEIGHT, OnChangeMaxCharHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_MARK_ATEACH_NUM_SPIN, OnDeltaposMarkAteachNumSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_ANGLE_SPIN, OnDeltaposAngleSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_RUN_ANGLE_SPIN, OnDeltaposRunAngleSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_TEACH_MODEL_ANGLE_SPIN, OnDeltaposTeachModelAngleSpin)
	ON_EN_CHANGE(IDC_MARK_ANGLE_TOL, OnChangeMarkAngleTol)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_BROKEN_OFFSET_GV, OnDeltaposSpinBrokenOffsetGv)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_OVERPRINT_OFFSET_GV, OnDeltaposSpinOverprintOffsetGv)
	ON_NOTIFY(UDN_DELTAPOS, IDC_ANGLE_MATCH_SPIN, OnDeltaposAngleMatchSpin)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CHK_MARK_CENTER_INSP, &CMarkPara2::OnBnClickedChkMarkCenterInsp)
	ON_BN_CLICKED(IDC_CHK_DOT_MARK, &CMarkPara2::OnBnClickedChkDotMark)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMarkPara2 message handlers

BEGIN_EVENTSINK_MAP(CMarkPara2, CPropertyPage)
    //{{AFX_EVENTSINK_MAP(CMarkPara2)
	ON_EVENT(CMarkPara2, IDC_SAVE, -600 /* Click */, OnClickSave, VTS_NONE)
	ON_EVENT(CMarkPara2, IDC_LABEL_CHAR_BROKEN, -600 /* Click */, OnClickLabelCharBroken, VTS_NONE)
	ON_EVENT(CMarkPara2, IDC_LABEL_CHAR_OVER_PRINT, -600 /* Click */, OnClickLabelCharOverPrint, VTS_NONE)
	ON_EVENT(CMarkPara2, IDC_LABEL_CHAR_CONT, -600 /* Click */, OnClickLabelCharCont, VTS_NONE)
	ON_EVENT(CMarkPara2, IDC_LABEL_CHAR_SCRATCH, -600 /* Click */, OnClickLabelCharScratch, VTS_NONE)
	ON_EVENT(CMarkPara2, IDC_CLOSE, -600 /* Click */, OnClickClose, VTS_NONE)
	ON_EVENT(CMarkPara2, IDC_LABEL_REVERSE_IMAGE, -600 /* Click */, OnClickLabelReverseImage, VTS_NONE)
	ON_EVENT(CMarkPara2, IDC_DISP_MARK_POS, DISPID_CLICK, CMarkPara2::OnClickDispMarkPos, VTS_NONE)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CMarkPara2::OnClickSave() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	theApp.MarkPkg.nMaxCharWidth			= m_MaxCharWidth;
	theApp.MarkPkg.nMaxCharHeight			= m_MaxCharHeight;
	theApp.MarkPkg.nMinCharHeight			= m_MinCharHeight;
	theApp.MarkPkg.nMinCharWidth			= m_MinCharWidth;
    
	theApp.MarkPkg.ChBroSizeTol				= m_ChBroSizeTol;
	theApp.MarkPkg.ChContGvTol				= m_ChContGvTol;
	theApp.MarkPkg.ScrOffsetTol				= m_ScrOffsetTol;
	theApp.MarkPkg.ScrSizeTol				= m_ScrSizeTol;
	theApp.MarkPkg.bIsChBroken				= m_bIsChBroken;
	theApp.MarkPkg.bIsChContrast			= m_bIsChContrast;
	theApp.MarkPkg.bIsScratch				= m_bIsScratch;
	theApp.MarkPkg.bIsOverPrint				= m_bIsOverPrint;
	theApp.MarkPkg.OverPrintTol				= m_OverPrintTol;
	theApp.MarkPkg.BrokenOffsetGV			= m_nBrokenOffsetGV;
	theApp.MarkPkg.OverprintOffsetGV		= m_nOverprintOffsetGV;    
	theApp.MarkPkg.bIsMarkAngle				= m_bIsMarkAngle;
	theApp.MarkPkg.bIsRunMarkAngle			= m_bIsRunMarkAngle;
	theApp.MarkPkg.MarkAngleTol				= m_MarkAngleTol;
	theApp.MarkPkg.RunMarkAngleTol			= m_RunMarkAngleTol;
	theApp.MarkPkg.dFinTeachModelAngle		= m_TeachModelAngleTol;
		
	theApp.MarkPkg.bIsMarkPosition2			= m_bISMarkPosition2;
	theApp.MarkPkg.nMarkPosLeftEx			= m_MarkPosLeftEx;
	theApp.MarkPkg.nMarkPosTopEx			= m_MarkPosTopEx;
	theApp.MarkPkg.nMarkPosRightEx			= m_MarkPosRightEx;
	theApp.MarkPkg.nMarkPosBtmEx			= m_MarkPosBtmEx;
	theApp.MarkPkg.MarkPosDefThres			= m_DefThreshold;
	theApp.MarkPkg.MarkPosDefWidth			= m_DefWidth;
	theApp.MarkPkg.MarkPosDefHeight			= m_DefHeight;
	theApp.MarkPkg.nAngleSizeWidth			= m_nAngBlobWidth;
	theApp.MarkPkg.nAngleSizeHeight			= m_nAngBlobHeight;
	theApp.MarkPkg.nBlobCount				= m_BlobNumber;
	theApp.MarkPkg.nMarkAngleBlobPlusGV		= m_nMarkAngleBlobPlusGV;
	theApp.MarkPkg.nMarkAngleBlobMinusGV	= m_nMarkAngleBlobMinusGV;
	theApp.MarkPkg.bChkMask					= m_bUseMask;

	theApp.MarkPkg.ex_Chk_Char_Move			= m_Chk_Char_Move;
	theApp.MarkPkg.ex_nChar_Move			= m_nChar_Move;
	theApp.MarkPkg.ex_nChar_Move_Rej		= m_nChar_Move_Rej;
	theApp.MarkPkg.ex_nCHMOVE_DISTANCE		= m_CHMOVE_DISTANCE;		

	theApp.MarkPkg.nAutoTeach_Offset_Height = m_nAutoTeach_Offset_Height;
	theApp.MarkPkg.nAutoTeach_Offset_Width	= m_nAutoTeach_Offset_Width;

	theApp.MarkPkg.bIsChCounte				= m_bIsChCounte;
	theApp.MarkPkg.nCharacter_Counte_Min	= m_Character_Counte_Min;
	theApp.MarkPkg.nCharacter_Counte_Max	= m_Character_Counte_Max;
	//Dot & MarkCenter Save Parameter Add :: 250714
	theApp.MarkPkg.bChkDotMark				= m_bIsDotMark;
	theApp.MarkPkg.bChkMarkCenterInsp		= m_bIsMarkCenterInsp;
}

BOOL CMarkPara2::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	

	///////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: Add extra initialization here
	m_MaxCharWidth       = theApp.MarkPkg.nMaxCharWidth;
	m_MaxCharHeight      = theApp.MarkPkg.nMaxCharHeight;
	m_MinCharHeight      = theApp.MarkPkg.nMinCharHeight;
	m_MinCharWidth       = theApp.MarkPkg.nMinCharWidth;

	m_ChBroSizeTol       = theApp.MarkPkg.ChBroSizeTol;
	m_ChContGvTol        = theApp.MarkPkg.ChContGvTol;

	m_ScrOffsetTol       = theApp.MarkPkg.ScrOffsetTol;
	m_ScrSizeTol         = theApp.MarkPkg.ScrSizeTol;
	m_bIsChBroken        = theApp.MarkPkg.bIsChBroken;
	m_bIsChContrast      = theApp.MarkPkg.bIsChContrast;
	m_bIsScratch         = theApp.MarkPkg.bIsScratch;
	m_bIsOverPrint       = theApp.MarkPkg.bIsOverPrint;
	m_OverPrintTol       = theApp.MarkPkg.OverPrintTol;
	m_nBrokenOffsetGV    = theApp.MarkPkg.BrokenOffsetGV;
	m_nOverprintOffsetGV = theApp.MarkPkg.OverprintOffsetGV;
	m_MarkAngleTol       = theApp.MarkPkg.MarkAngleTol;
	m_RunMarkAngleTol    = theApp.MarkPkg.RunMarkAngleTol;
	m_TeachModelAngleTol = theApp.MarkPkg.dFinTeachModelAngle;
	m_bIsMarkAngle       = theApp.MarkPkg.bIsMarkAngle;
	m_bIsRunMarkAngle    = theApp.MarkPkg.bIsRunMarkAngle;
	
	m_bISMarkPosition2	= theApp.MarkPkg.bIsMarkPosition2;
	m_MarkPosLeftEx		= theApp.MarkPkg.nMarkPosLeftEx;
	m_MarkPosTopEx		= theApp.MarkPkg.nMarkPosTopEx;
	m_MarkPosRightEx	= theApp.MarkPkg.nMarkPosRightEx;
	m_MarkPosBtmEx		= theApp.MarkPkg.nMarkPosBtmEx;
	m_DefThreshold		= theApp.MarkPkg.MarkPosDefThres;
	m_DefWidth			= theApp.MarkPkg.MarkPosDefWidth;
	m_DefHeight			= theApp.MarkPkg.MarkPosDefHeight;
	m_nAngBlobWidth		= theApp.MarkPkg.nAngleSizeWidth;
	m_nAngBlobHeight	= theApp.MarkPkg.nAngleSizeHeight;
	m_BlobNumber		= theApp.MarkPkg.nBlobCount;

	m_nMarkAngleBlobPlusGV	= theApp.MarkPkg.nMarkAngleBlobPlusGV;
	m_nMarkAngleBlobMinusGV = theApp.MarkPkg.nMarkAngleBlobMinusGV;
	m_bUseMask			= theApp.MarkPkg.bChkMask;
	m_Chk_Char_Move		= theApp.MarkPkg.ex_Chk_Char_Move;
	m_nChar_Move		= theApp.MarkPkg.ex_nChar_Move;
	m_nChar_Move_Rej	= theApp.MarkPkg.ex_nChar_Move_Rej;
	m_CHMOVE_DISTANCE	= theApp.MarkPkg.ex_nCHMOVE_DISTANCE;
	m_nBroken_Width		=	theApp.MarkPkg.nBroken_Width;
	m_nBroken_Height	=	theApp.MarkPkg.nBroken_Height;

	m_nAutoTeach_Offset_Height	=	theApp.MarkPkg.nAutoTeach_Offset_Height;
	m_nAutoTeach_Offset_Width	=	theApp.MarkPkg.nAutoTeach_Offset_Width;
	
	m_bIsChCounte =	theApp.MarkPkg.bIsChCounte;
	m_Character_Counte_Min = theApp.MarkPkg.nCharacter_Counte_Min;
	m_Character_Counte_Max = theApp.MarkPkg.nCharacter_Counte_Max;

	m_bIsDotMark = theApp.MarkPkg.bChkDotMark;
	m_bIsMarkCenterInsp = theApp.MarkPkg.bChkMarkCenterInsp;

	if( m_bIsDotMark )
	{
		m_bIsDotMark = TRUE;
		m_bIsMarkCenterInsp  = FALSE;
		m_bIsMarkCenterInspCtl.SetCheck(FALSE);
		m_bIsDotMarkCtl.SetCheck(TRUE);
	}
	else
	{
		m_bIsDotMark = FALSE;
		m_bIsMarkCenterInsp  = TRUE;
		m_bIsMarkCenterInspCtl.SetCheck(TRUE);
		m_bIsDotMarkCtl.SetCheck(FALSE);
	}

	UpdateData(FALSE);



	OnChangeBrokenTol();
	OnChangeOverprintTol();
	OnChangeScratchTol();
	OnChangeXmarkSizeTol();

	OnChangeMinCharWidth();
	OnChangeMinCharHeight();
	OnChangeMaxCharWidth();
	OnChangeMaxCharHeight();
	OnChangeXmarkChkArea();
	
	RECT Rect;
	GetWindowRect(&Rect);
	MoveWindow(400, 36, Rect.right-Rect.left, Rect.bottom-Rect.top);	
	///////////////////////////////////////////////////////////////////////////////////////////////


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CMarkPara2::OnClickLabelCharBroken() 
{
	// TODO: Add your control notification handler code here
	if(!m_bIsChBroken) m_bIsChBroken=true;
	else m_bIsChBroken=false;
	UpdateData(false);
}


void CMarkPara2::OnClickLabelCharOverPrint() 
{
	// TODO: Add your control notification handler code here
	if(!m_bIsOverPrint) m_bIsOverPrint=true;
	else m_bIsOverPrint=false;
	UpdateData(false);
}

void CMarkPara2::OnClickLabelCharCont() 
{
	// TODO: Add your control notification handler code here
	if(!m_bIsChContrast) m_bIsChContrast=true;
	else m_bIsChContrast=false;
	UpdateData(false);
}

void CMarkPara2::OnClickLabelCharScratch() 
{
	// TODO: Add your control notification handler code here
	if(!m_bIsScratch) m_bIsScratch=true;
	else m_bIsScratch=false;
	UpdateData(false);
}

void CMarkPara2::OnClickLabelCharSample() 
{
	// TODO: Add your control notification handler code here
	UpdateData(false);
}

void CMarkPara2::OnClickLabelXmarkPass() 
{
	// TODO: Add your control notification handler code here
	UpdateData(false);
}

void CMarkPara2::OnClickDefOpen() 
{

}

void CMarkPara2::OnClickDefSave() 
{
	// TODO: Add your control notification handler code here
}


BOOL CMarkPara2::OnSetActive() 
{
	// TODO: Add your specialized code here and/or call the base class
	CRect r =pFrame1->pParaSheet->SheetRect;
    int sx  =r.left;
	int sy  =r.top;


	pFrame1->pParaSheet->SetWindowPos(NULL, sx, sy, 405, 520, SWP_SHOWWINDOW);
	
	return CPropertyPage::OnSetActive();
}


void CMarkPara2::OnChangeBrokenTol() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	// TODO: Add your control notification handler code here
	UpdateData(true);
	

}

void CMarkPara2::OnChangeOverprintTol() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
}

void CMarkPara2::OnChangeScratchTol() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
}

void CMarkPara2::OnChangeXmarkSizeTol() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here

}

void CMarkPara2::OnDeltaposMinCharWidthSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_MIN_CHAR_WIDTH,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposMinCharHeightSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_MIN_CHAR_HEIGHT,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposMaxCharWidthSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_MAX_CHAR_WIDTH,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposMaxCharHeightSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_MAX_CHAR_HEIGHT,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposBrokenTolSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_BROKEN_TOL,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposOverprintTolSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_OVERPRINT_TOL,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposContrastTolSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_CONTRAST_TOL,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposScratchTolSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_SCRATCH_TOL,this);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposScrOffsetSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc2(pNMUpDown,IDC_SCR_OFFSET,this,-255,255);
	*pResult = 0;
}

void CMarkPara2::OnDeltaposXmarkChkAreaSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CMarkPara2::OnDeltaposXmarkOffsetgvSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CMarkPara2::OnDeltaposXmarkSizeTolSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CMarkPara2::OnClickClose() 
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

void CMarkPara2::OnChangeMinCharWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	
}

void CMarkPara2::OnChangeMinCharHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	
    float mm =(float)m_MinCharHeight *theApp.CaliData.Cali_X[0]; 
	CString str;
	str.Format("%.3f", mm);

}

void CMarkPara2::OnChangeMaxCharWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	
}

void CMarkPara2::OnChangeMaxCharHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	
}

void CMarkPara2::OnChangeXmarkChkArea() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	
   // float mm =(float)m_OutXMarkCheckArea *theApp.CaliData.Cali_X[0]; 
//	CString str;
//	str.Format("%.3f", mm);

//	SetDlgItemText(IDC_STATIC_XMARK_CHECK_AREA_MM, str);		
}

void CMarkPara2::OnClickLabelReverseImage() 
{
	// TODO: Add your control notification handler code here
//	if(!m_ChkReverseImg) m_ChkReverseImg=true;
//	else m_ChkReverseImg=false;
	UpdateData(false);	
}

void CMarkPara2::OnDeltaposMarkAteachNumSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here

	*pResult = 0;
}

void CMarkPara2::OnClickLabelXmarkPass2() 
{
	// TODO: Add your control notification handler code here
//	if(!m_bChkNonMark) m_bChkNonMark=true;
//	else m_bChkNonMark=false;
	UpdateData(false);		
}

void CMarkPara2::OnDeltaposAngleSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	//상명 추가 061116
	pFrame1->pParaSheet->ValueChangeFunc3(pNMUpDown,IDC_MARK_ANGLE_TOL,this);
	
	*pResult = 0;
}

void CMarkPara2::OnChangeMarkAngleTol() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	//상명 수정 중
}

void CMarkPara2::OnDeltaposSpinBrokenOffsetGv(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_BROKEN_OFFSET_GV,this);	
	*pResult = 0;
}

void CMarkPara2::OnDeltaposSpinOverprintOffsetGv(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	pFrame1->pParaSheet->ValueChangeFunc(pNMUpDown,IDC_OVERPRINT_OFFSET_GV,this);	
	*pResult = 0;
}

void CMarkPara2::OnDeltaposAngleMatchSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CMarkPara2::OnDeltaposRunAngleSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	//상명 추가 061116
	pFrame1->pParaSheet->ValueChangeFunc3(pNMUpDown,IDC_RUN_MARK_ANGLE_TOL,this);

	*pResult = 0;
}

void CMarkPara2::OnDeltaposTeachModelAngleSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here
	//상명 추가 061116
	pFrame1->pParaSheet->ValueChangeFunc3(pNMUpDown,IDC_TEACH_MODEL_ANGLE_TOL,this);

	*pResult = 0;
}

void CMarkPara2::OnClickDispMarkPos()
{
	pImgScrnView_FIN->GraphicReset();
	pImgScrnView_FIN->ImageUpdate();
	UpdateData(TRUE);
	CRect MarkPosDisp;
	// 	if( !theApp.MarkPkg.bChkFinEdge || pFrame1->bABoard)
	// 	{
	pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitAreaBox[0], F_YELLOW); //LayOut Box Disp
	MarkPosDisp.left = theApp.MarkPkg.OutUnitAreaBox[0].x1 + m_MarkPosLeftEx;
	MarkPosDisp.top = theApp.MarkPkg.OutUnitAreaBox[0].y1 + m_MarkPosTopEx;
	MarkPosDisp.right = theApp.MarkPkg.OutUnitAreaBox[0].x2 - m_MarkPosRightEx;
	MarkPosDisp.bottom = theApp.MarkPkg.OutUnitAreaBox[0].y2 - m_MarkPosBtmEx;

	//------------------Display전 예외처리-----------------//

	if(MarkPosDisp.left <0 || MarkPosDisp.left >IMAGE_X_SIZE_FINAL || MarkPosDisp.right <0 || MarkPosDisp.right >IMAGE_X_SIZE_FINAL
		||MarkPosDisp.top <0 || MarkPosDisp.top >IMAGE_Y_SIZE_FINAL || MarkPosDisp.bottom <0 || MarkPosDisp.bottom >IMAGE_Y_SIZE_FINAL)
	{
		pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[0].x1, theApp.MarkPkg.OutUnitAreaBox[0].y1, "Mark Position Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
	//----------------------------------------------------//
	pImgScrnView_FIN->BorderRect(MarkPosDisp, F_MAGENTA);
	pImgScrnView_FIN->TextOut((short)MarkPosDisp.left, (short)MarkPosDisp.top-15, "Mark Pos Box", F_LIGHTCYAN, F_LIGHTCYAN, 11);
}

void CMarkPara2::OnBnClickedChkDotMark()
{
	m_bIsMarkCenterInsp = false;
	m_bIsMarkCenterInspCtl.SetCheck(FALSE);

	m_bIsDotMark  = true;
	m_bIsDotMarkCtl.SetCheck(TRUE);
}


void CMarkPara2::OnBnClickedChkMarkCenterInsp()
{
	m_bIsDotMark = false;
	m_bIsDotMarkCtl.SetCheck(FALSE);

	m_bIsMarkCenterInsp  = true;
	m_bIsMarkCenterInspCtl.SetCheck(TRUE);
}
