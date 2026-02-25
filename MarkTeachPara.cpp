// MarkTeachPara.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "MarkTeachPara.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMarkTeachPara dialog


CMarkTeachPara::CMarkTeachPara(CWnd* pParent /*=NULL*/)
	: CDialog(CMarkTeachPara::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMarkTeachPara)
		// NOTE: the ClassWizard will add member initialization here
// 	m_nMarkTeachDistLeft = 0;
// 	m_nMarkTeachDistTop = 0;
// 	m_nMarkTeachDistRight = 0;
// 	m_nMarkTeachDistBottom = 0;
	m_nRunMarkDistLeft = 0;
	m_nRunMarkDistTop = 0;
	m_nRunMarkDistRight = 0;
	m_nRunMarkDistBottom = 0;
	m_nMarkTeachDistLeft = 0;
	m_nMarkTeachDistTop = 0;
	m_nMarkTeachDistRight = 0;
	m_nMarkTeachDistBottom = 0;
	m_nMaskBoxDistLeft = 0;  //Mask Dist (Edge Align Dat기준)
	m_nMaskBoxDistTop = 0;
	m_nMaskBoxDistRight = 0;
	m_nMaskBoxDistBottom = 0;
	m_nMarkEmpDistLeft = 0;
	m_nMarkEmpDistTop = 0;
	m_nMarkEmpDistRight = 0;
	m_nMarkEmpDistBottom = 0;

	m_nPreMarkDistLeft = 0;
	m_nPreMarkDistTop = 0;
	m_nPreMarkDistRight = 0;
	m_nPreMarkDistBottom = 0;
	m_nPreUnitIDDistLeft = 0;
	m_nPreUnitIDDistTop = 0;
	m_nPreUnitIDDistRight = 0;
	m_nPreUnitIDDistBottom = 0;
	m_nPreEmpDistLeft = 0;
	m_nPreEmpDistTop = 0;
	m_nPreEmpDistRight = 0;
	m_nPreEmpDistBottom = 0;
	
	//}}AFX_DATA_INIT
}


void CMarkTeachPara::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMarkTeachPara)
		// NOTE: the ClassWizard will add DDX and DDV calls here
// 	DDX_Text(pDX, IDC_MARK_TEACH_DIST_LEFT, m_nMarkTeachDistLeft);
// 	DDX_Text(pDX, IDC_MARK_TEACH_DIST_TOP, m_nMarkTeachDistTop);
// 	DDX_Text(pDX, IDC_MARK_TEACH_DIST_RIGHT, m_nMarkTeachDistRight);
// 	DDX_Text(pDX, IDC_MARK_TEACH_DIST_BTM, m_nMarkTeachDistBottom);
	DDX_Text(pDX, IDC_RUN_MARK_DIST_LEFT, m_nRunMarkDistLeft);
	DDX_Text(pDX, IDC_RUN_MARK_DIST_TOP, m_nRunMarkDistTop);
	DDX_Text(pDX, IDC_RUN_MARK_DIST_RIGHT, m_nRunMarkDistRight);
	DDX_Text(pDX, IDC_RUN_MARK_DIST_BTM, m_nRunMarkDistBottom);
	DDX_Text(pDX, IDC_MARK_TEACH_DIST_LEFT, m_nMarkTeachDistLeft);
	DDX_Text(pDX, IDC_MARK_TEACH_DIST_TOP, m_nMarkTeachDistTop);
	DDX_Text(pDX, IDC_MARK_TEACH_DIST_RIGHT, m_nMarkTeachDistRight);
	DDX_Text(pDX, IDC_MARK_TEACH_DIST_BTM, m_nMarkTeachDistBottom);
	DDX_Text(pDX, IDC_MASK_BOX_DIST_LEFT, m_nMaskBoxDistLeft); // Mask Dist
	DDX_Text(pDX, IDC_MASK_BOX_DIST_TOP, m_nMaskBoxDistTop);
	DDX_Text(pDX, IDC_MASK_BOX_DIST_RIGHT, m_nMaskBoxDistRight);
	DDX_Text(pDX, IDC_MASK_BOX_DIST_BTM, m_nMaskBoxDistBottom);
	DDX_Text(pDX, IDC_MARK_EMP_DIST_LEFT, m_nMarkEmpDistLeft);
	DDX_Text(pDX, IDC_MARK_EMP_DIST_TOP, m_nMarkEmpDistTop);
	DDX_Text(pDX, IDC_MARK_EMP_DIST_RIGHT, m_nMarkEmpDistRight);
	DDX_Text(pDX, IDC_MARK_EMP_DIST_BTM, m_nMarkEmpDistBottom);
	DDX_Text(pDX, IDC_PRE_MARK_DIST_LEFT, m_nPreMarkDistLeft);
	DDX_Text(pDX, IDC_PRE_MARK_DIST_TOP, m_nPreMarkDistTop);
	DDX_Text(pDX, IDC_PRE_MARK_DIST_RIGHT, m_nPreMarkDistRight);
	DDX_Text(pDX, IDC_PRE_MARK_DIST_BTM, m_nPreMarkDistBottom);
	DDX_Text(pDX, IDC_PRE_UNIT_ID_DIST_LEFT, m_nPreUnitIDDistLeft);
	DDX_Text(pDX, IDC_PRE_UNIT_ID_DIST_TOP, m_nPreUnitIDDistTop);
	DDX_Text(pDX, IDC_PRE_UNIT_ID_DIST_RIGHT, m_nPreUnitIDDistRight);
	DDX_Text(pDX, IDC_PRE_UNIT_ID_DIST_BTM, m_nPreUnitIDDistBottom);
	DDX_Text(pDX, IDC_PRE_EMP_DIST_LEFT, m_nPreEmpDistLeft);
	DDX_Text(pDX, IDC_PRE_EMP_DIST_TOP, m_nPreEmpDistTop);
	DDX_Text(pDX, IDC_PRE_EMP_DIST_RIGHT, m_nPreEmpDistRight);
	DDX_Text(pDX, IDC_PRE_EMP_DIST_BTM, m_nPreEmpDistBottom);
	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMarkTeachPara, CDialog)
	//{{AFX_MSG_MAP(CMarkTeachPara)
	ON_BN_CLICKED(IDC_DISP_MASK_BOX, OnDispMaskBox)
	ON_BN_CLICKED(IDC_DISP_MARK_INSP, OnDispMarkInsp)
	ON_BN_CLICKED(IDC_DISP_RUN_MARK_BOX, OnDispRunMarkBox)
	ON_BN_CLICKED(IDC_DISP_PRE_MARK_INSP, OnDispPreMarkInsp)
	ON_BN_CLICKED(IDC_DISP_UNIT_ID_CHECK, OnDispUnitIdCheck)
	ON_BN_CLICKED(IDC_DISP_MARK_EMP, OnDispMarkEmp)
	ON_BN_CLICKED(IDC_DISP_PRE_EMP, OnDispPreEmp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CMarkTeachPara, CDialog)
//{{AFX_EVENTSINK_MAP(CMarkPara1)
ON_EVENT(CMarkTeachPara, IDC_SAVE, -600 /* Click */, OnClickSave, VTS_NONE)
ON_EVENT(CMarkTeachPara, IDC_CLOSE, -600 /* Click */, OnClickClose, VTS_NONE)
//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMarkTeachPara message handlers

BOOL CMarkTeachPara::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
// 	m_nMarkTeachDistLeft = theApp.MarkPkg.nMarkTeachLeftDist;
// 	m_nMarkTeachDistTop = theApp.MarkPkg.nMarkTeachTopDist;
// 	m_nMarkTeachDistRight = theApp.MarkPkg.nMarkTeachRightDist;
// 	m_nMarkTeachDistBottom = theApp.MarkPkg.nMarkTeachBottomDist;

	m_nRunMarkDistLeft = theApp.MarkPkg.nRunMarkLeftDist;
	m_nRunMarkDistTop = theApp.MarkPkg.nRunMarkTopDist;
	m_nRunMarkDistRight = theApp.MarkPkg.nRunMarkRightDist;
	m_nRunMarkDistBottom = theApp.MarkPkg.nRunMarkBottomDist;

	m_nMarkTeachDistLeft = theApp.MarkPkg.nMarkTeachLeftDist;
	m_nMarkTeachDistTop = theApp.MarkPkg.nMarkTeachTopDist;
	m_nMarkTeachDistRight = theApp.MarkPkg.nMarkTeachRightDist;
	m_nMarkTeachDistBottom = theApp.MarkPkg.nMarkTeachBottomDist;

	m_nMaskBoxDistLeft = theApp.MarkPkg.nFinMaskLeftDist;
	m_nMaskBoxDistTop = theApp.MarkPkg.nFinMaskTopDist;
	m_nMaskBoxDistRight = theApp.MarkPkg.nFinMaskRightDist;
	m_nMaskBoxDistBottom = theApp.MarkPkg.nFinMaskBottomDist;

	m_nMarkEmpDistLeft = theApp.MarkPkg.nFinEmpLeftDist;
	m_nMarkEmpDistTop = theApp.MarkPkg.nFinEmpTopDist;
	m_nMarkEmpDistRight = theApp.MarkPkg.nFinEmpRightDist;
	m_nMarkEmpDistBottom = theApp.MarkPkg.nFinEmpBottomDist;

	m_nPreMarkDistLeft = theApp.MarkPkg.nPreMarkLeftDist;
	m_nPreMarkDistTop = theApp.MarkPkg.nPreMarkTopDist;
	m_nPreMarkDistRight = theApp.MarkPkg.nPreMarkRightDist;
	m_nPreMarkDistBottom = theApp.MarkPkg.nPreMarkBottomDist;

	m_nPreUnitIDDistLeft = theApp.MarkPkg.nPreUnitIDLeftDist;
	m_nPreUnitIDDistTop = theApp.MarkPkg.nPreUnitIDTopDist;
	m_nPreUnitIDDistRight = theApp.MarkPkg.nPreUnitIDRightDist;
	m_nPreUnitIDDistBottom = theApp.MarkPkg.nPreUnitIDBottomDist;

	m_nPreEmpDistLeft = theApp.MarkPkg.nPreEmpLeftDist;
	m_nPreEmpDistTop = theApp.MarkPkg.nPreEmpTopDist;
	m_nPreEmpDistRight = theApp.MarkPkg.nPreEmpRightDist;
	m_nPreEmpDistBottom = theApp.MarkPkg.nPreEmpBottomDist;

	
	UpdateData(FALSE);
	
	RECT Rect;
	GetWindowRect(&Rect);
	MoveWindow(400, 36, Rect.right-Rect.left, Rect.bottom-Rect.top);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMarkTeachPara::OnClickSave()
{
	UpdateData(true);

// 	theApp.MarkPkg.nMarkTeachLeftDist = m_nMarkTeachDistLeft;
// 	theApp.MarkPkg.nMarkTeachTopDist = m_nMarkTeachDistTop;
// 	theApp.MarkPkg.nMarkTeachRightDist = m_nMarkTeachDistRight;
// 	theApp.MarkPkg.nMarkTeachBottomDist = m_nMarkTeachDistBottom;

	theApp.MarkPkg.nRunMarkLeftDist = m_nRunMarkDistLeft;
	theApp.MarkPkg.nRunMarkTopDist = m_nRunMarkDistTop;
	theApp.MarkPkg.nRunMarkRightDist = m_nRunMarkDistRight;
	theApp.MarkPkg.nRunMarkBottomDist = m_nRunMarkDistBottom;

	theApp.MarkPkg.nMarkTeachLeftDist = m_nMarkTeachDistLeft;
	theApp.MarkPkg.nMarkTeachTopDist = m_nMarkTeachDistTop;
	theApp.MarkPkg.nMarkTeachRightDist = m_nMarkTeachDistRight;
	theApp.MarkPkg.nMarkTeachBottomDist = m_nMarkTeachDistBottom;

	theApp.MarkPkg.nFinMaskLeftDist = m_nMaskBoxDistLeft;
	theApp.MarkPkg.nFinMaskTopDist = m_nMaskBoxDistTop;
	theApp.MarkPkg.nFinMaskRightDist = m_nMaskBoxDistRight;
	theApp.MarkPkg.nFinMaskBottomDist = m_nMaskBoxDistBottom;

	theApp.MarkPkg.nFinEmpLeftDist = m_nMarkEmpDistLeft;
	theApp.MarkPkg.nFinEmpTopDist = m_nMarkEmpDistTop;
	theApp.MarkPkg.nFinEmpRightDist = m_nMarkEmpDistRight;
	theApp.MarkPkg.nFinEmpBottomDist = m_nMarkEmpDistBottom;

	theApp.MarkPkg.nPreMarkLeftDist = m_nPreMarkDistLeft;
	theApp.MarkPkg.nPreMarkTopDist = m_nPreMarkDistTop;
	theApp.MarkPkg.nPreMarkRightDist = m_nPreMarkDistRight;
	theApp.MarkPkg.nPreMarkBottomDist = m_nPreMarkDistBottom;

	theApp.MarkPkg.nPreUnitIDLeftDist = m_nPreUnitIDDistLeft;
	theApp.MarkPkg.nPreUnitIDTopDist = m_nPreUnitIDDistTop;
	theApp.MarkPkg.nPreUnitIDRightDist = m_nPreUnitIDDistRight;
	theApp.MarkPkg.nPreUnitIDBottomDist = m_nPreUnitIDDistBottom;

	theApp.MarkPkg.nPreEmpLeftDist = m_nPreEmpDistLeft;
	theApp.MarkPkg.nPreEmpTopDist = m_nPreEmpDistTop;
	theApp.MarkPkg.nPreEmpRightDist = m_nPreEmpDistRight;
	theApp.MarkPkg.nPreEmpBottomDist = m_nPreEmpDistBottom;

}

void CMarkTeachPara::OnClickClose() 
{
	// TODO: Add your control notification handler code here
	DestroyWindow();   
	
	if(pFrame1->ParaWindow.pMarkTeachParaDlg != NULL)
	{
		delete pFrame1->ParaWindow.pMarkTeachParaDlg;
		pFrame1->ParaWindow.pMarkTeachParaDlg =NULL;
    }
}

void CMarkTeachPara::OnDispMaskBox() 
{
	//MaskBox영역 Display 확인용
	pImgScrnView_FIN->GraphicReset();
	pImgScrnView_FIN->ImageUpdate();
	UpdateData(TRUE);
	CRect MaskDisp;
// 	if( !theApp.MarkPkg.bChkFinEdge || pFrame1->bABoard)
// 	{
		pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitEdgeTrack, F_LIGHTGREEN); //LayOut Box Disp                               
		//MaskDisp.left = theApp.MarkPkg.OutUnitAreaBox[0].x1 + m_nMaskBoxDistLeft;
		//MaskDisp.top = theApp.MarkPkg.OutUnitAreaBox[0].y1 + m_nMaskBoxDistTop;
		//MaskDisp.right = theApp.MarkPkg.OutUnitAreaBox[0].x2 - m_nMaskBoxDistRight;
		//MaskDisp.bottom = theApp.MarkPkg.OutUnitAreaBox[0].y2 - m_nMaskBoxDistBottom;
		MaskDisp.left = theApp.MarkPkg.OutUnitEdgeTrack.left + m_nMaskBoxDistLeft;
		MaskDisp.top = theApp.MarkPkg.OutUnitEdgeTrack.top + m_nMaskBoxDistTop;
		MaskDisp.right = theApp.MarkPkg.OutUnitEdgeTrack.right - m_nMaskBoxDistRight;
		MaskDisp.bottom = theApp.MarkPkg.OutUnitEdgeTrack.bottom - m_nMaskBoxDistBottom;
// 	}
// 	else
// 	{
// 		pImgScrnView_FIN->BorderRect(pFrame1->MBoard.Insp1.Out_ch_Rect, F_LIGHTGREEN); //LayOut Box Disp
// 		MaskDisp.left = pFrame1->MBoard.Insp1.Out_ch_Rect.left + m_nMaskBoxDistLeft;
// 		MaskDisp.top = pFrame1->MBoard.Insp1.Out_ch_Rect.top + m_nMaskBoxDistTop;
// 		MaskDisp.right = pFrame1->MBoard.Insp1.Out_ch_Rect.right - m_nMaskBoxDistRight;
// 		MaskDisp.bottom = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - m_nMaskBoxDistBottom;
// 	}
//------------------Display전 예외처리
	if(MaskDisp.left <0 || MaskDisp.left >IMAGE_X_SIZE_FINAL || MaskDisp.right <0 || MaskDisp.right >IMAGE_X_SIZE_FINAL
		||MaskDisp.top <0 || MaskDisp.top >IMAGE_Y_SIZE_FINAL || MaskDisp.bottom <0 || MaskDisp.bottom >IMAGE_Y_SIZE_FINAL)
	{
		pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[0].x1, theApp.MarkPkg.OutUnitAreaBox[0].y1, "Mask Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
//------------------
	pImgScrnView_FIN->BorderRect(MaskDisp, F_LIGHTBLUE); // Mask Box Disp 20190513 JW
	pImgScrnView_FIN->TextOut((short)MaskDisp.left, (short)MaskDisp.top-15, "Mask Box", F_LIGHTBLUE, F_LIGHTBLUE, 10);
	
}

void CMarkTeachPara::OnDispMarkInsp() 
{
	pImgScrnView_FIN->GraphicReset();
	pImgScrnView_FIN->ImageUpdate();
	UpdateData(TRUE);
	CRect MarkDisp;
// 	if( !theApp.MarkPkg.bChkFinEdge || pFrame1->bABoard)
// 	{
		pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitAreaBox[0], F_LIGHTGREEN); //LayOut Box Disp
		MarkDisp.left = theApp.MarkPkg.OutUnitAreaBox[0].x1 + m_nMarkTeachDistLeft;
		MarkDisp.top = theApp.MarkPkg.OutUnitAreaBox[0].y1 + m_nMarkTeachDistTop;
		MarkDisp.right = theApp.MarkPkg.OutUnitAreaBox[0].x2 - m_nMarkTeachDistRight;
		MarkDisp.bottom = theApp.MarkPkg.OutUnitAreaBox[0].y2 - m_nMarkTeachDistBottom;
// 	}
// 	else
// 	{
// 		pImgScrnView_FIN->BorderRect(pFrame1->MBoard.Insp1.Out_ch_Rect, F_LIGHTGREEN); 
// 		MarkDisp.left = pFrame1->MBoard.Insp1.Out_ch_Rect.left + m_nMarkTeachDistLeft;
// 		MarkDisp.top = pFrame1->MBoard.Insp1.Out_ch_Rect.top + m_nMarkTeachDistTop;
// 		MarkDisp.right = pFrame1->MBoard.Insp1.Out_ch_Rect.right - m_nMarkTeachDistRight;
// 		MarkDisp.bottom = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - m_nMarkTeachDistBottom;
// 	}
	//------------------Display전 예외처리
	if(MarkDisp.left <0 || MarkDisp.left >IMAGE_X_SIZE_FINAL || MarkDisp.right <0 || MarkDisp.right >IMAGE_X_SIZE_FINAL
		||MarkDisp.top <0 || MarkDisp.top >IMAGE_Y_SIZE_FINAL || MarkDisp.bottom <0 || MarkDisp.bottom >IMAGE_Y_SIZE_FINAL)
	{
		pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[0].x1, theApp.MarkPkg.OutUnitAreaBox[0].y1, "Mask Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
	//----------------------------------------------------
	pImgScrnView_FIN->BorderRect(MarkDisp, F_LIGHTCYAN);
	pImgScrnView_FIN->TextOut((short)MarkDisp.left, (short)MarkDisp.top-15, "Mark Box", F_LIGHTCYAN, F_LIGHTCYAN, 10);
}

void CMarkTeachPara::OnDispRunMarkBox() 
{
	pImgScrnView_FIN->GraphicReset();
	pImgScrnView_FIN->ImageUpdate();
	UpdateData(TRUE);
	CRect RunMarkDisp;//Bottom 기준
// 	if( !theApp.MarkPkg.bChkFinEdge || pFrame1->bABoard)
// 	{
		pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitEdgeTrack, F_LIGHTGREEN);
		RunMarkDisp.left = theApp.MarkPkg.OutUnitEdgeTrack.left + m_nRunMarkDistLeft;
		RunMarkDisp.top = theApp.MarkPkg.OutUnitEdgeTrack.bottom - m_nRunMarkDistTop;
		RunMarkDisp.right = theApp.MarkPkg.OutUnitEdgeTrack.right - m_nRunMarkDistRight;
		RunMarkDisp.bottom = theApp.MarkPkg.OutUnitEdgeTrack.bottom - m_nRunMarkDistBottom;
//	}
// 	else
// 	{
// 		pImgScrnView_FIN->BorderRect(pFrame1->MBoard.Insp1.Out_ch_Rect, F_LIGHTGREEN); //LayOut Box Disp
// 		RunMarkDisp.left = pFrame1->MBoard.Insp1.Out_ch_Rect.left + m_nRunMarkDistLeft;
// 		RunMarkDisp.top = pFrame1->MBoard.Insp1.Out_ch_Rect.top - m_nRunMarkDistTop;
// 		RunMarkDisp.right = pFrame1->MBoard.Insp1.Out_ch_Rect.right - m_nRunMarkDistRight;
// 		RunMarkDisp.bottom = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - m_nRunMarkDistBottom;
// 	}
	//------------------Display전 예외처리
	if(RunMarkDisp.left <0 || RunMarkDisp.left >IMAGE_X_SIZE_FINAL || RunMarkDisp.right <0 || RunMarkDisp.right >IMAGE_X_SIZE_FINAL
		||RunMarkDisp.top <0 || RunMarkDisp.top >IMAGE_Y_SIZE_FINAL || RunMarkDisp.bottom <0 || RunMarkDisp.bottom >IMAGE_Y_SIZE_FINAL)
	{
		pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[0].x1, theApp.MarkPkg.OutUnitAreaBox[0].y1, "Mask Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
	//---------------------------------------------------
	pImgScrnView_FIN->BorderRect(RunMarkDisp, F_LIGHTGRAY);
	pImgScrnView_FIN->TextOut((short)RunMarkDisp.left, (short)RunMarkDisp.top-15, "RunMark Box", F_LIGHTGRAY, F_LIGHTGRAY, 10);
}

void CMarkTeachPara::OnDispMarkEmp() 
{
	pImgScrnView_FIN->GraphicReset();	
	pImgScrnView_FIN->ImageUpdate();
	UpdateData(TRUE);
	pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitAreaBox[0], F_LIGHTGREEN);
	CRect MarkEmpDisp;//Bottom 기준
	MarkEmpDisp.left = theApp.MarkPkg.OutUnitAreaBox[0].x1 + m_nMarkEmpDistLeft;
	MarkEmpDisp.top = theApp.MarkPkg.OutUnitAreaBox[0].y2 - m_nMarkEmpDistTop;
	MarkEmpDisp.right = theApp.MarkPkg.OutUnitAreaBox[0].x2 - m_nMarkEmpDistRight;
	MarkEmpDisp.bottom = theApp.MarkPkg.OutUnitAreaBox[0].y2 - m_nMarkEmpDistBottom;
	//------------------Display전 예외처리
	if(MarkEmpDisp.left <0 || MarkEmpDisp.left >IMAGE_X_SIZE_FINAL || MarkEmpDisp.right <0 || MarkEmpDisp.right >IMAGE_X_SIZE_FINAL
		||MarkEmpDisp.top <0 || MarkEmpDisp.top >IMAGE_Y_SIZE_FINAL || MarkEmpDisp.bottom <0 || MarkEmpDisp.bottom >IMAGE_Y_SIZE_FINAL)
	{
		pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[0].x1, theApp.MarkPkg.OutUnitAreaBox[0].y1, "Mark Emp Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
	//---------------------------------------------------
	pImgScrnView_FIN->BorderRect(MarkEmpDisp, F_LIGHTGRAY);
	pImgScrnView_FIN->TextOut((short)MarkEmpDisp.left, (short)MarkEmpDisp.top-15, "Mark Emp Box", F_LIGHTGRAY, F_LIGHTGRAY, 10);
	
}

void CMarkTeachPara::OnDispPreMarkInsp() 
{
	pImgScrnView_PRE->GraphicReset();
	pImgScrnView_PRE->ImageUpdate();
	CRect PreMarkDisp;
	UpdateData(TRUE);
// 	if( !theApp.MarkPkg.bChkPreEdge || pFrame1->bABoard)
// 	{
		pImgScrnView_PRE->BorderRect(theApp.MarkPkg.InUnitPitchTrack, F_LIGHTGREEN);
		PreMarkDisp.left = theApp.MarkPkg.InUnitPitchTrack.left + m_nPreMarkDistLeft;
		PreMarkDisp.top = theApp.MarkPkg.InUnitPitchTrack.top + m_nPreMarkDistTop;
		PreMarkDisp.right = theApp.MarkPkg.InUnitPitchTrack.right - m_nPreMarkDistRight;
		PreMarkDisp.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom - m_nPreMarkDistBottom;
// 	}
// 	else
// 	{
// 		pImgScrnView_PRE->BorderRect(pFrame1->MBoard.Insp2.In_EdgeRect, F_LIGHTGREEN);
// 		PreMarkDisp.left = pFrame1->MBoard.Insp2.In_EdgeRect.left + m_nPreMarkDistLeft;
// 		PreMarkDisp.top = pFrame1->MBoard.Insp2.In_EdgeRect.top + m_nPreMarkDistTop;
// 		PreMarkDisp.right = pFrame1->MBoard.Insp2.In_EdgeRect.right - m_nPreMarkDistRight;
// 		PreMarkDisp.bottom = pFrame1->MBoard.Insp2.In_EdgeRect.bottom - m_nPreMarkDistBottom;
//	}
	//------------------Display전 예외처리
	if(PreMarkDisp.left <0 || PreMarkDisp.left >IMAGE_X_SIZE_PRE || PreMarkDisp.right <0 || PreMarkDisp.right >IMAGE_X_SIZE_PRE
		||PreMarkDisp.top <0 || PreMarkDisp.top >IMAGE_Y_SIZE_PRE || PreMarkDisp.bottom <0 || PreMarkDisp.bottom >IMAGE_Y_SIZE_PRE)
	{
		pImgScrnView_PRE->TextOut((short)theApp.MarkPkg.InUnitPitchTrack.left, (short)theApp.MarkPkg.InUnitPitchTrack.top, "Pre Mark Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
	//---------------------------------------------------
	pImgScrnView_PRE->BorderRect(PreMarkDisp, F_LIGHTGRAY);
	pImgScrnView_PRE->TextOut((short)PreMarkDisp.left, (short)PreMarkDisp.top-15, "Pre Mark Box", F_LIGHTGRAY, F_LIGHTGRAY, 10);
	
}

void CMarkTeachPara::OnDispUnitIdCheck() 
{
	pImgScrnView_PRE->GraphicReset();
	pImgScrnView_PRE->ImageUpdate();
	UpdateData(TRUE);
	CRect UnitIdDisp;
// 	if( !theApp.MarkPkg.bChkPreEdge || pFrame1->bABoard)
// 	{
		pImgScrnView_PRE->BorderRect(theApp.MarkPkg.InUnitPitchTrack, F_LIGHTGREEN);
		UnitIdDisp.left = theApp.MarkPkg.InUnitPitchTrack.left + m_nPreUnitIDDistLeft;
		UnitIdDisp.top = theApp.MarkPkg.InUnitPitchTrack.top + m_nPreUnitIDDistTop;
		UnitIdDisp.right = theApp.MarkPkg.InUnitPitchTrack.right - m_nPreUnitIDDistRight;
		UnitIdDisp.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom - m_nPreUnitIDDistBottom;
// 	}
// 	else
// 	{
// 		pImgScrnView_PRE->BorderRect(pFrame1->MBoard.Insp2.In_EdgeRect, F_LIGHTGREEN);
// 		UnitIdDisp.left = pFrame1->MBoard.Insp2.In_EdgeRect.left + m_nPreUnitIDDistLeft;
// 		UnitIdDisp.top = pFrame1->MBoard.Insp2.In_EdgeRect.top + m_nPreUnitIDDistTop;
// 		UnitIdDisp.right = pFrame1->MBoard.Insp2.In_EdgeRect.right - m_nPreUnitIDDistRight;
// 		UnitIdDisp.bottom = pFrame1->MBoard.Insp2.In_EdgeRect.bottom - m_nPreUnitIDDistBottom;
// 	}
	//------------------Display전 예외처리
	if(UnitIdDisp.left <0 || UnitIdDisp.left >IMAGE_X_SIZE_PRE || UnitIdDisp.right <0 || UnitIdDisp.right >IMAGE_X_SIZE_PRE
		||UnitIdDisp.top <0 || UnitIdDisp.top >IMAGE_Y_SIZE_PRE || UnitIdDisp.bottom <0 || UnitIdDisp.bottom >IMAGE_Y_SIZE_PRE)
	{
		pImgScrnView_PRE->TextOut((short)theApp.MarkPkg.InUnitPitchTrack.left, (short)theApp.MarkPkg.InUnitPitchTrack.top, "Unit ID Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
	//---------------------------------------------------
	pImgScrnView_PRE->BorderRect(UnitIdDisp, F_LIGHTGRAY);
	pImgScrnView_PRE->TextOut((short)UnitIdDisp.left, (short)UnitIdDisp.top-15, "Unit ID Box", F_LIGHTGRAY, F_LIGHTGRAY, 10);
	
}

void CMarkTeachPara::OnDispPreEmp() 
{
	pImgScrnView_PRE->GraphicReset();
	pImgScrnView_PRE->ImageUpdate();
	UpdateData(TRUE);
	pImgScrnView_PRE->BorderRect(theApp.MarkPkg.InUnitPitchTrack, F_LIGHTGREEN);
	CRect PreEmpDisp;//Bottom 기준
	PreEmpDisp.left = theApp.MarkPkg.InUnitPitchTrack.left + m_nPreEmpDistLeft;
	PreEmpDisp.top = theApp.MarkPkg.InUnitPitchTrack.bottom - m_nPreEmpDistTop;
	PreEmpDisp.right = theApp.MarkPkg.InUnitPitchTrack.right - m_nPreEmpDistRight;
	PreEmpDisp.bottom = theApp.MarkPkg.InUnitPitchTrack.bottom - m_nPreEmpDistBottom;
	//------------------Display전 예외처리
	if(PreEmpDisp.left <0 || PreEmpDisp.left >IMAGE_X_SIZE_PRE || PreEmpDisp.right <0 || PreEmpDisp.right >IMAGE_X_SIZE_PRE
		||PreEmpDisp.top <0 || PreEmpDisp.top >IMAGE_Y_SIZE_PRE || PreEmpDisp.bottom <0 || PreEmpDisp.bottom >IMAGE_Y_SIZE_PRE)
	{
		pImgScrnView_PRE->TextOut((short)theApp.MarkPkg.InUnitPitchTrack.left, (short)theApp.MarkPkg.InUnitPitchTrack.top, "Pre Emp Box 영역 오류", F_LIGHTBLUE, F_LIGHTBLUE, 10);
		return;
	}
	//---------------------------------------------------
	pImgScrnView_PRE->BorderRect(PreEmpDisp, F_LIGHTGRAY);
	pImgScrnView_PRE->TextOut((short)PreEmpDisp.left, (short)PreEmpDisp.top-15, "Pre Emp Box", F_LIGHTGRAY, F_LIGHTGRAY, 10);
	
}
