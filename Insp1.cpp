// Insp1.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#include "Insp1.h"
#include "ResultValue.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInsp1

CInsp1::CInsp1()
{
   RestoreTest=false;
   bChkAutoTeachFinish=false;
   m_Out_TestMode = FALSE;  
   m_CntOut = 0;
   m_AutoPopup = FALSE;
   Out_ch_left = 0;
   Out_ch_top = 0;
   Out_ch_right = 0;
   Out_ch_bottom = 0;
   Edge1.x = 0;
   Edge1.y = 0;
   Edge2.x = 0;
   Edge2.y = 0;
   Edge3.x = 0;
   Edge3.y = 0;
   Edge4.x = 0;
   Edge4.y = 0;
   Edge5.x = 0;
   Edge5.y = 0;
   Edge6.x = 0;
   Edge6.y = 0;
   Edge7.x = 0;
   Edge7.y = 0;
   Edge8.x = 0;
   Edge8.y = 0;
   ResShutNum = 0;
   for(int i=0; i<50; i++)
   {
	   for(int j=0; j<10; j++)
	   {
		   Out_Edge_left[i][j] = 0;
		   Out_Edge_right[i][j] = 0;
		   Out_Edge_top[i][j] = 0;
		   Out_Edge_bottom[i][j] = 0;
	   }
   }
   for(int i=0; i<50; i++)
   {
	   for(int j=0; j<10; j++)
	   {
		   Out_ch_Rect_Res[i][j].left = 0;
		   Out_ch_Rect_Res[i][j].top = 0;
		   Out_ch_Rect_Res[i][j].right = 0;
		   Out_ch_Rect_Res[i][j].bottom = 0;
		   Re_Edge1[i][j].x = 0;
		   Re_Edge1[i][j].y = 0;
		   Re_Edge2[i][j].x = 0;
		   Re_Edge2[i][j].y = 0;
		   Re_Edge3[i][j].x = 0;
		   Re_Edge3[i][j].y = 0;
		   Re_Edge4[i][j].x = 0;
		   Re_Edge4[i][j].y = 0;
		   Re_Edge5[i][j].x = 0;
		   Re_Edge5[i][j].y = 0;
		   Re_Edge6[i][j].x = 0;
		   Re_Edge6[i][j].y = 0;
		   Re_Edge7[i][j].x = 0;
		   Re_Edge7[i][j].y = 0;
		   Re_Edge8[i][j].x = 0;
		   Re_Edge8[i][j].y = 0;
	   }
   }

   LeftTop.x		= LeftTop.y		= 0;
   RightTop.x		= RightTop.y	= 0;
   LeftBottom.x		= LeftBottom.y	= 0;
   RightBottom.x	= RightBottom.y = 0;

   ShutNum = 0;
   dChipAngle = 0.0f;
   dTeachChipAngle = 0.0f;
   bWithOutGrab = FALSE;
}

CInsp1::~CInsp1()
{
//	delete[] bFlag;
//	AfxMessageBox("CInsp1");


}


BEGIN_MESSAGE_MAP(CInsp1, CWnd)
	//{{AFX_MSG_MAP(CInsp1)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CInsp1 message handlers

void CInsp1::Init()
{
}

////////////////////////////////////
// Mark Manual Inspection Process //
////////////////////////////////////

void CInsp1::_OutletManualInsp()
{
 	if( pFrame1->AutoTeachDlg.m_ChkAutoTeach )		// Auto Teach 인 경우 
	{
	    pImgScrnView_FIN->GraphicReset();
		pImgScrnView_FIN->Invalidate(false);
	    if(pFrame1->TeachProc.MarkAreaTeach())
		{
			bChkAutoTeachFinish = true;         
			pFrame1->AutoTeachDlg.m_ChkAutoTeach = false;
			pFrame1->MarkProc.m_AutoTeaching = false; 
		}
		else
		{
			pFrame1->AutoTeachDlg.m_ChkAutoTeach = false;
			pFrame1->MarkProc.m_AutoTeaching = false;
			pFrame1->AutoTeachDlg.SetCheck(false);
			//////////////////////////////////////////////////////////////////////////
			CString m_szSendStr;
			m_szSendStr.Format("!ATH%%005%%MFAIL");
//			m_szSendStr.Format("!ATH");
//			m_szSendStr+="%005%MFAIL";

			pImgScrnView_FIN->m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));
			//////////////////////////////////////////////////////////////////////////
		}
//		pFrame1->AutoTeachDlg.m_ChkAutoTeach = false;
//		pFrame1->MarkProc.m_AutoTeaching	 = false;
//		pFrame1->AutoTeachDlg.SetCheck(false);	 AutoTeaching 후에 Control Error 발생때문에 
		if(bChkAutoTeachFinish)     
		{
			//////////////////////////////////////////////////////////////////////////
			CString m_szSendStr;
			m_szSendStr.Format("!ATH%%003%%MOK");
			pImgScrnView_FIN->m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));
			//////////////////////////////////////////////////////////////////////////
			bChkAutoTeachFinish =false;
			pFrame1->Desc.DlgDesc1.OutSRej++;
			pFrame1->AutoTeachDlg.SetCheck(false);    
		}
		return;
	}
	
	if( GetOperationMode() == LIVEMODE )    //Live 
	{
		pImgScrnView_FIN->GraphicReset();
		pImgScrnView_FIN->Invalidate(false);
	    pFrame1->TeachProc.Cam0FlagInitial();		
		pImgScrnView_FIN->ImageUpdate();

		pFrame1->MBoard.InternalImageRead(0);    	
	}	
	else if( GetOperationMode()==TESTMODE || GetOperationMode()==CONTINUTESTMODE)    // Test or Continue Test
	{
		///////////////////////////////////////////////////////////////////////////////////////////
		m_Out_TestMode = TRUE;  
	   	int stime1 = timeGetTime();

		pImgScrnView_FIN->GraphicReset();
		pImgScrnView_FIN->Invalidate(false);
		pFrame1->TeachProc.Cam0FlagInitial();		
		pImgScrnView_FIN->ImageUpdate();

		pFrame1->EFind.ImageTransfer(IT_FINAL, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL]);

		if(theApp.MarkPkg.bChkFinEdge == TRUE)
		{
			pFrame1->EFind.ImageTransfer(IT_FINAL_EDGE, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL_EDGE]);

			if( (theApp.MarkPkg.bChkFinCrack == TRUE) || (theApp.MarkPkg.bChkFinChipOut == TRUE) )
			{
				pFrame1->EFind.ImageTransfer(IT_FINAL_CRACK, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL_CRACK]);
			}
		}

		Out_ch_left = 0;
		Out_ch_top = 0;
		Out_ch_right = 0;
		Out_ch_bottom = 0;    //수동 검사전 초기화
		
		if( !pFrame1->MarkProc.InspMark(0, 1) )
		{
			pImgScrnView_FIN->ResultDraw(false);
			if( pFrame1->AutoProc.GetFinAutoMode() && !RestoreTest )
				{
					CResultValue ResVal(0);				
					m_CntOut = ResVal.SetOutletRejImg(m_CntOut);
				}
		}
		else 
			pImgScrnView_FIN->ResultDraw(true);
       
		int etime1=timeGetTime();
		///////////////////////////////////////////////////////////////////////////////////////////

        CString strInspT;
		strInspT.Format("InspTime:%d", etime1-stime1);
	    pImgScrnView_FIN->pChildFrame->m_InfoBar.UpdateInfoMessage(strInspT);

		pImgScrnView_FIN->ImageUpdate();	// DK
		pImgScrnView_FIN->Invalidate(false);
		
		if( GetOperationMode() == CONTINUTESTMODE )
		{
			pFrame1->MBoard.InternalImageRead(0);
		}
		else  
			SetOperationMode(-1);
		m_Out_TestMode = FALSE;  
	}	
	else if(GetOperationMode() == TEACHMODE)    //Teach
	{
		SetOperationMode(-1);
		pImgScrnView_FIN->GraphicReset();
	    pImgScrnView_FIN->ImageUpdate();
		
		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE)
			pFrame1->EFind.ImageTransfer(IT_FINAL, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL]);
		else
			pFrame1->EFind.ImageTransfer(IT_FINAL, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL_EDGE]);
		
		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE)
		{
			if(pFrame1->TeachProc.bUnitAreaTeach == true)
			{
				// 중복 조건이 될것 같아 삭제
				//	pFrame1->TeachProc.bUnitAreaTeach =true;
				pImgScrnView_FIN->NextTeachPosScroll(theApp.MarkPkg.UnitPitchTrack);

			}
// #ifdef _DEBUG
// 		if( pFrame1->TeachProc.bSurfaceTeach == false )
// 		{
// 			pFrame1->TeachProc.bSurfaceTeach=true;			
// 			pImgScrnView_FIN->NextTeachPosScroll(theApp.MarkPkg.SurfaceTrack );
// 
// 			return;
// 		}
// #endif

			if(pFrame1->TeachProc.bMarkOCRTeach == true)
			{
				pImgScrnView_FIN->NextTeachPosScroll(theApp.MarkPkg.MarkOCRTrack);
			}
		
			if((pFrame1->TeachProc.bUnitAreaTeach == false) && (pFrame1->TeachProc.bOutTHRES == false )
				 && (pFrame1->TeachProc.bPreAlignTeach == false) && (pFrame1->TeachProc.bMarkOCRTeach == false))
			{
				pFrame1->TeachProc.bMarkAreaTeach=true;
				pImgScrnView_FIN->Invalidate(false);	
				pImgScrnView_FIN->NextTeachPosScroll(theApp.MarkPkg.MarkTrack);
				pImgScrnView_FIN->ImageUpdate();
			}
			if( pFrame1->TeachProc.bOutTHRES == true )
			{											
				pImgScrnView_FIN->NextTeachPosScroll(theApp.MarkPkg.OutTHRESTracker);
			}
		}
		else
		{
			if(pFrame1->TeachProc.bOutUnitEdgeTeach == true)
			{																													
				pImgScrnView_FIN->NextTeachPosScroll(theApp.MarkPkg.OutUnitEdgeTrack);
			}
		}
		pImgScrnView_FIN->Invalidate(false);
	}
}

int CInsp1::GetOperationMode()
{
  return OperationMode;
}

void CInsp1::SetOperationMode(int mode)
{
    OperationMode =mode;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// Outlet Auto Run Inspection Process  
///////////////////////////////////////////////////////////////////////////////////////////////////
void CInsp1::_OutletAutoInsp(int HorGrabNo,int VerGrabNo)
{
    int stime1 = 0, etime1  = 0;
    int nError = 0, ShutNum = 0;
	CString m_szSendStr;

	pImgScrnView_FIN->GraphicReset();

	pFrame1->EFind.ImageTransfer(IT_FINAL, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL]);
	pFrame1->EFind.ImageTransfer(IT_FINAL_EDGE, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL_EDGE]);
	pFrame1->EFind.ImageTransfer(IT_FINAL_CRACK, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL_CRACK]);
		
	pImgScrnView_FIN->ImageUpdate();
		
	if(pFrame1->AutoTeachDlg.m_ChkAutoTeach)
	{
		//if(pFrame1->TeachProc.MarkAreaTeach())
		if(pFrame1->TeachProc.MarkAreaAutoTeach())	//dihans_131113 , 마크 오토 티칭 
		{
			ErrMessage("Final : Mark auto teach OK.",1);
			bChkAutoTeachFinish = true;
			pFrame1->MarkProc.m_AutoTeaching = false;
			pFrame1->AutoTeachDlg.SetCheckFinalAuto(false);
			pFrame1->Desc.DlgDesc1.OutSRej++;

			//m_szSendStr.Format("!ATH%%003%%MOK");
		}
		else
		{
			//ErrMessage("Final : Mark auto teach Fail.",1);
			//pFrame1->AutoTeachDlg.m_ChkAutoTeach = false;
			//pFrame1->MarkProc.m_AutoTeaching = false; 

			//m_szSendStr.Format("!ATH%005%MFAIL");
		}

		m_szSendStr.Format("!ATH%%003%%MOK");
		pImgScrnView_FIN->m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));

		//dihans_131125 , 오토티칭 방법이 바뀌어서 스킵
		//pFrame1->AutoTeachDlg.SetCheck(false); 
		//pImgScrnView_FIN->m_pNetWallTalk->SendData((BYTE*)(LPCTSTR)m_szSendStr, strlen((LPCTSTR)m_szSendStr));

		//pFrame1->pio.SignalOutput(_OFINAL_VIS_READY_CLEAR);
		//Sleep(300);
		//pFrame1->pio.SignalOutput(_OFINAL_VIS_READY);
		////////////////////
	}

	//else	//dihans_131125 , 오토티칭 방법이 바뀌어서 스킵	
	{
						
		if( !pFrame1->MarkProc.InspMark(HorGrabNo, VerGrabNo) )
		{
			pImgScrnView_FIN->ResultDraw(false);
				
			if( pFrame1->AutoProc.GetFinAutoMode() && !RestoreTest )
			{
				CResultValue ResVal(0);				
				m_CntOut = ResVal.SetOutletRejImg(m_CntOut);
			}
		}
		else  
			pImgScrnView_FIN->ResultDraw(true);
		
		pFrame1->MBoard.Insp1.m_AutoPopup = FALSE;
	}
}

void CInsp1::SignalClear()
{
	GrabNo    =0; 

	pFrame1->MBoard.bFinVisEvenGrab=false;
	pFrame1->MBoard.HorFinGrabNo=0;
	pFrame1->MBoard.VerFinGrabNo=0;
	
	pFrame1->Chart.DlgChart1.Reset();
	memset(ResData,0,sizeof(ResData));
}

void CInsp1::DataWrite()
{
	int Col =theApp.MarkPkg.TrayColNum;
	int Row =theApp.MarkPkg.TrayRowNum;
	int DefCnt=0;
	int DefPosCnt=1;
	
	int DefData[1000];
	memset(DefData,0,1000);
	
	for(int c=0; c<Col; c++)
	{
		for(int r=Row-1; r>=0; r--)
		{
			if(ResData[c][r] ==0) 
			{  
				DefData[DefCnt] =DefPosCnt;
				DefCnt++;
			}
			DefPosCnt++;
		}
	}
	// if(GrabNo == theApp.MarkPkg.ShutTray)
	pFrame1->LanInface.WriteFinalVisData(DefData,DefCnt);
}

BOOL CInsp1::InspFinEdge(int ni,int nj,int nRangeX,int nRangeY)
{
	//현재 에지 이미지는 Insp2.InspImg[IT_PRE_EDGE]임.
	int	PitchX = theApp.MarkPkg.OutPkgPitchX;
	int	PitchY = theApp.MarkPkg.OutPkgPitchY;

	//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE_PRE, IMAGE_Y_SIZE_PRE, InspRealImg3);  //20170914 test

	EImageBW8& Src = pFrame1->EFind.m_Image[2];
	CRect rcInsp;

	Out_ch_left = 0;
	Out_ch_top = 0;
	Out_ch_right = 0;
	Out_ch_bottom = 0;


	if(m_Out_TestMode == FALSE)
	{
		Out_Edge_left[ShutNum][nj+ni*2] = 0;
		Out_Edge_top[ShutNum][nj+ni*2] = 0;
		Out_Edge_right[ShutNum][nj+ni*2] = 0;
		Out_Edge_bottom[ShutNum][nj+ni*2] = 0;
	}

	int EdgeCol;
	
	//int cnt = 0,i,j;
	int bkCnt = 0;
	BOOL bRet = TRUE;
	if(m_Out_TestMode)
	{
		rcInsp.left =  theApp.MarkPkg.OutUnitEdgeTrack.left	  - (PitchX*ni) - nRangeX;
		rcInsp.top =  theApp.MarkPkg.OutUnitEdgeTrack.top	  + (PitchY*nj) - nRangeY;
		rcInsp.right =  theApp.MarkPkg.OutUnitEdgeTrack.right	  - (PitchX*ni) - nRangeX;
		rcInsp.bottom =  theApp.MarkPkg.OutUnitEdgeTrack.bottom	  + (PitchY*nj) - nRangeY;

		if (ni == 0)
		{
			EdgeCol = theApp.MarkPkg.nFinEdgeCol0;
		}
		if (ni == 1)
		{
			EdgeCol = theApp.MarkPkg.nFinEdgeCol1;
		}
		if (ni == 2)
		{
			EdgeCol = theApp.MarkPkg.nFinEdgeCol2;
		}
	}
	else
	{
		rcInsp.left =  theApp.MarkPkg.OutUnitEdgeTrack.left	- (PitchX*ni) - nRangeX;
		rcInsp.top =  theApp.MarkPkg.OutUnitEdgeTrack.top + (PitchY*nj) - nRangeY;
		rcInsp.right =  theApp.MarkPkg.OutUnitEdgeTrack.right - (PitchX*ni) - nRangeX;
		rcInsp.bottom =  theApp.MarkPkg.OutUnitEdgeTrack.bottom	 + (PitchY*nj) - nRangeY;
		if (nj == 0)
		{
			EdgeCol = theApp.MarkPkg.nFinEdgeCol0;
		}
		if (nj == 1)
		{
			EdgeCol = theApp.MarkPkg.nFinEdgeCol1;
		}
		if (nj == 2)
		{
			EdgeCol = theApp.MarkPkg.nFinEdgeCol2;
		}
	}

	int cx = rcInsp.left + rcInsp.Width()/2;
	int cy = rcInsp.top + rcInsp.Height()/2;

	CRect edgebox1;
	edgebox1.SetRect(rcInsp.left-theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol, 
					 rcInsp.left+theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol);

	CRect edgebox2;
	edgebox2.SetRect(cx-theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, rcInsp.top-theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol, 
					 cx-theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, rcInsp.top+theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol);

	CRect edgebox3;
	edgebox3.SetRect(cx+theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, rcInsp.top-theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol, 
					 cx+theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, rcInsp.top+theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol);

	CRect edgebox4;
	edgebox4.SetRect(rcInsp.right-theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol, 
					 rcInsp.right+theApp.MarkPkg.nFinEdgeLength2/2, cy-theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol);

	CRect edgebox5;
	edgebox5.SetRect(rcInsp.right-theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol, 
					 rcInsp.right+theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol);

	CRect edgebox6;
	edgebox6.SetRect(cx-theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, rcInsp.bottom-theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol, 
					 cx-theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, rcInsp.bottom+theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol);

	CRect edgebox7;
	edgebox7.SetRect(cx+theApp.MarkPkg.nPreEdgePara7/2-theApp.MarkPkg.nPreEdgePara6/2, rcInsp.bottom-theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol, 
					 cx+theApp.MarkPkg.nPreEdgePara7/2+theApp.MarkPkg.nPreEdgePara6/2, rcInsp.bottom+theApp.MarkPkg.nPreEdgePara5/2 - EdgeCol);

	CRect edgebox8;
	edgebox8.SetRect(rcInsp.left-theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2-theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol, 
					 rcInsp.left+theApp.MarkPkg.nFinEdgeLength2/2, cy+theApp.MarkPkg.nPreEdgePara8/2+theApp.MarkPkg.nPreEdgePara6/2 - EdgeCol);

	//예외검사 후 박스 그리기
	if(edgebox1.left < 0 || edgebox1.right < 0 || edgebox1.left > IMAGE_X_SIZE_FINAL || edgebox1.right > IMAGE_X_SIZE_FINAL ||
	   edgebox1.top < 0 || edgebox1.bottom < 0 || edgebox1.top > IMAGE_Y_SIZE_FINAL || edgebox1.bottom > IMAGE_Y_SIZE_FINAL)
		{
		//AfxMessageBox("edgebox1 size가 이미지 영역을 벗어납니다");
		return FALSE;
		}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
//  	pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
 	

	if(edgebox2.left < 0 || edgebox2.right < 0 || edgebox2.left > IMAGE_X_SIZE_FINAL || edgebox2.right > IMAGE_X_SIZE_FINAL ||
		edgebox2.top < 0 || edgebox2.bottom < 0 || edgebox2.top > IMAGE_Y_SIZE_FINAL || edgebox2.bottom > IMAGE_Y_SIZE_FINAL)
	{
		//AfxMessageBox("edgebox2 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->BorderRect(edgebox2, F_LIGHTBLUE);


	if(edgebox3.left < 0 || edgebox3.right < 0 || edgebox3.left > IMAGE_X_SIZE_FINAL || edgebox3.right > IMAGE_X_SIZE_FINAL ||
	   edgebox3.top < 0 || edgebox3.bottom < 0 || edgebox3.top > IMAGE_Y_SIZE_FINAL || edgebox3.bottom > IMAGE_Y_SIZE_FINAL)
	{
		//AfxMessageBox("edgebox3 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->BorderRect(edgebox3, F_LIGHTBLUE);

	if(edgebox4.left < 0 || edgebox4.right < 0 || edgebox4.left > IMAGE_X_SIZE_FINAL || edgebox4.right > IMAGE_X_SIZE_FINAL ||
		edgebox4.top < 0 || edgebox4.bottom < 0 || edgebox4.top > IMAGE_Y_SIZE_FINAL || edgebox4.bottom > IMAGE_Y_SIZE_FINAL)
	{
		//AfxMessageBox("edgebox4 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
//  	pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);

	if(edgebox5.left < 0 || edgebox5.right < 0 || edgebox5.left > IMAGE_X_SIZE_FINAL || edgebox5.right > IMAGE_X_SIZE_FINAL ||
		edgebox5.top < 0 || edgebox5.bottom < 0 || edgebox5.top > IMAGE_Y_SIZE_FINAL || edgebox5.bottom > IMAGE_Y_SIZE_FINAL)
	{
		//AfxMessageBox("edgebox5 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);

	if(edgebox6.left < 0 || edgebox6.right < 0 || edgebox6.left > IMAGE_X_SIZE_FINAL || edgebox6.right > IMAGE_X_SIZE_FINAL ||
		edgebox6.top < 0 || edgebox6.bottom < 0 || edgebox6.top > IMAGE_Y_SIZE_FINAL || edgebox6.bottom > IMAGE_Y_SIZE_FINAL)
	{
		//AfxMessageBox("edgebox6 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->BorderRect(edgebox6, F_LIGHTBLUE);

	if(edgebox7.left < 0 || edgebox7.right < 0 || edgebox7.left > IMAGE_X_SIZE_FINAL || edgebox7.right > IMAGE_X_SIZE_FINAL ||
		edgebox7.top < 0 || edgebox7.bottom < 0 || edgebox7.top > IMAGE_Y_SIZE_FINAL || edgebox7.bottom > IMAGE_Y_SIZE_FINAL)
	{
		//AfxMessageBox("edgebox7 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->BorderRect(edgebox7, F_LIGHTBLUE);

	if(edgebox8.left < 0 || edgebox8.right < 0 || edgebox8.left > IMAGE_X_SIZE_FINAL || edgebox8.right > IMAGE_X_SIZE_FINAL ||
		edgebox8.top < 0 || edgebox8.bottom < 0 || edgebox8.top > IMAGE_Y_SIZE_FINAL || edgebox8.bottom > IMAGE_Y_SIZE_FINAL)
	{
		//AfxMessageBox("edgebox8 size가 이미지 영역을 벗어납니다");
		return FALSE;
	}
// 	else if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);

	
	int nEdgeRange = theApp.MarkPkg.nFinEdgeRange;
	int Gray_Total1 = 0;
	int Gray_Total2 = 0;
	int Gray_Avg1 = 0;
	int Gray_Avg2 = 0;
	int nEdge1, nEdge2, nEdge3, nEdge4, nEdge5, nEdge6, nEdge7, nEdge8 = 0;
	int nThres = 0;
	int nAddThres = 20;

//---------------------------------------------------------------------------------------nEdge2 Thres
	EROIBW8 ROI(&Src,edgebox2.left, edgebox2.top , edgebox2.Width(), edgebox2.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;
	nEdge2 = Out_EdgeBoxInsp(edgebox2,1,0, nThres);

	if( nEdge2 == -1 || nEdge2 > rcInsp.top+nEdgeRange || nEdge2 < rcInsp.top-nEdgeRange )
	{
// 		edgebox2.left -= 20;
// 		edgebox2.right -= 20
		if(nEdge2 != -1)
			pImgScrnView_FIN->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2-1, 1, F_LIGHTRED);
		nEdge2 = Out_EdgeBoxInsp(edgebox2,1,-2, nThres);
		if( nEdge2 == -1 || nEdge2 > rcInsp.top+nEdgeRange || nEdge2 < rcInsp.top-nEdgeRange )
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox2, F_LIGHTRED);
				if(nEdge2 != -1)
					pImgScrnView_FIN->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2-1, 1, F_LIGHTRED);

			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox2, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2-1, 3, F_LIGHTGREEN);
			}
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		{
			pImgScrnView_FIN->BorderRect(edgebox2, F_LIGHTBLUE);
			pImgScrnView_FIN->CrossDraw( (short)(edgebox2.right-(edgebox2.Width()/2)),nEdge2-1, 3, F_LIGHTGREEN);
		}
	}

//----------------------------------------------------------------------------------------nEdge3 Thres
	ROI.SetPlacement(edgebox3.left, edgebox3.top , edgebox3.Width(), edgebox3.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;
	
	nEdge3 = Out_EdgeBoxInsp(edgebox3,1,0, nThres);

	if( nEdge3 == -1 || nEdge3 > rcInsp.top+nEdgeRange || nEdge3 < rcInsp.top-nEdgeRange )
	{
		if(nEdge3 != -1)
			pImgScrnView_FIN->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3-1, 1, F_LIGHTRED);
		nEdge3 = Out_EdgeBoxInsp(edgebox3,1,-2, nThres);
		if( nEdge3 == -1 || nEdge3 > rcInsp.top+nEdgeRange || nEdge3 < rcInsp.top-nEdgeRange )
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox3, F_LIGHTRED);
				if(nEdge3 != -1)
					pImgScrnView_FIN->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3-1, 1, F_LIGHTRED);
			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox3, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3-1, 3, F_LIGHTGREEN);
			}
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		{
			pImgScrnView_FIN->BorderRect(edgebox3, F_LIGHTBLUE);
			pImgScrnView_FIN->CrossDraw( (short)(edgebox3.right-(edgebox3.Width()/2)),nEdge3-1, 3, F_LIGHTGREEN);
		}
	}

//----------------------------------------------------------------------------------------nEdge6 Thres
	ROI.SetPlacement(edgebox6.left, edgebox6.top , edgebox6.Width(), edgebox6.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;
	
	nEdge6 = Out_EdgeBoxInsp(edgebox6,3,0, nThres);

	if( nEdge6 == -1 || nEdge6 > rcInsp.bottom+nEdgeRange || nEdge6 < rcInsp.bottom-nEdgeRange )
	{
		if(nEdge6 != -1)
			pImgScrnView_FIN->CrossDraw( (short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 1, F_LIGHTRED);
		nEdge6 = Out_EdgeBoxInsp(edgebox6,3,2, nThres);
		
		if( nEdge6 == -1 || nEdge6 > rcInsp.bottom+nEdgeRange || nEdge6 < rcInsp.bottom-nEdgeRange )
		{

			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox6, F_LIGHTRED);
				if(nEdge6 != -1)
					pImgScrnView_FIN->CrossDraw( (short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 1, F_LIGHTRED);
			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{				
				pImgScrnView_FIN->BorderRect(edgebox6, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw( (short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 3, F_LIGHTGREEN);
			}
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		{
			pImgScrnView_FIN->BorderRect(edgebox6, F_LIGHTBLUE);
			pImgScrnView_FIN->CrossDraw((short)(edgebox6.right-(edgebox6.Width()/2)),nEdge6+1, 3, F_LIGHTGREEN);
		}
	}

//----------------------------------------------------------------------------------------nEdge7 Thres
	ROI.SetPlacement(edgebox7.left, edgebox7.top , edgebox7.Width(), edgebox7.Height());
	nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
	if (nThres >= 255)
		nThres = 255;
	
	nEdge7 = Out_EdgeBoxInsp(edgebox7,3,0, nThres);

	if( nEdge7 == -1 || nEdge7 > rcInsp.bottom+nEdgeRange || nEdge7 < rcInsp.bottom-nEdgeRange )
	{
		if(nEdge7 != -1)
			pImgScrnView_FIN->CrossDraw( (short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 1, F_LIGHTRED);
		nEdge7 = Out_EdgeBoxInsp(edgebox7,3,2, nThres);
		
		if( nEdge7 == -1 || nEdge7 > rcInsp.bottom+nEdgeRange || nEdge7 < rcInsp.bottom-nEdgeRange )
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox7, F_LIGHTRED);
				if(nEdge7 != -1)
					pImgScrnView_FIN->CrossDraw( (short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 1, F_LIGHTRED);

			}
			bRet = FALSE;
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox7, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw( (short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 3, F_LIGHTGREEN);
			}
		}
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		{
			pImgScrnView_FIN->BorderRect(edgebox7, F_LIGHTBLUE);
			pImgScrnView_FIN->CrossDraw((short)(edgebox7.right-(edgebox7.Width()/2)),nEdge7+1, 3, F_LIGHTGREEN);
		}
	}
//------------------------------------------------------------------------------------------------------------------
	int gap; //Edge틀어짐 검사용

	//if(abs(edgebox1.top - nEdge2) < 70)
	if( (abs(edgebox1.top - nEdge2) < 70) && (abs(edgebox2.right - edgebox1.right) < 70) )
	{
		gap = 15;

		if( nEdge2 > 1 && (nEdge2+35) < IMAGE_Y_SIZE_FINAL-1)
		{
			edgebox1.top = nEdge2 +10;
			edgebox1.bottom = nEdge2 +35;
		}
		if(nEdge3 > 1 && (nEdge3+35) < IMAGE_Y_SIZE_FINAL-1)
		{
			edgebox4.top = nEdge3 +10;
			edgebox4.bottom = nEdge3 +35;
		}
		if( (nEdge7-35) > 1 && nEdge7 < IMAGE_Y_SIZE_FINAL-1)
		{
			edgebox5.top = nEdge7 -35;
			edgebox5.bottom = nEdge7 -10;
		}
		if( (nEdge6-35) > 1 && nEdge6 < IMAGE_Y_SIZE_FINAL-1)
		{
			edgebox8.top = nEdge6 -35;
			edgebox8.bottom = nEdge6 -10;
		}

//-----------------------------------------------------------------------------------------------------------------nEdge1

		ROI.SetPlacement(edgebox1.left, edgebox1.top , edgebox1.Width(), edgebox1.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;
		nEdge1 = Out_EdgeBoxInsp(edgebox1,0,0, nThres);

		if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+nEdgeRange || nEdge1 < rcInsp.left-nEdgeRange)
		{
			if(nEdge1 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge1,(short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);

			nEdge1 = Out_EdgeBoxInsp(edgebox1,0,-1, nThres);
			if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+nEdgeRange || nEdge1 < rcInsp.left-nEdgeRange)
			{
				if(nEdge1 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge1,(short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
				
				nEdge1 = Out_EdgeBoxInsp(edgebox1,0,-2, nThres);
			
				if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+nEdgeRange || nEdge1 < rcInsp.left-nEdgeRange)
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTRED);
						if(nEdge1 != -1)
						pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
					}
					bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge1,(short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
					pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
//-----------------------------------------------------------------------------------------------------------------nEdge4
		ROI.SetPlacement(edgebox4.left, edgebox4.top , edgebox4.Width(), edgebox4.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge4 = Out_EdgeBoxInsp(edgebox4,2,0, nThres);

		if( nEdge4 == -1 || nEdge4 > rcInsp.right+nEdgeRange || nEdge4 < rcInsp.right-nEdgeRange)
		{
			if(nEdge4 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTRED);

			nEdge4 = Out_EdgeBoxInsp(edgebox4,2,1, nThres);
				
			if( nEdge4 == -1 || nEdge4 > rcInsp.right+nEdgeRange || nEdge4 < rcInsp.right-nEdgeRange)
			{
				if(nEdge4 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTRED);
				nEdge4 = Out_EdgeBoxInsp(edgebox4,2,2, nThres);
				if( nEdge4 == -1 || nEdge4 > rcInsp.right+nEdgeRange || nEdge4 < rcInsp.right-nEdgeRange)
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTRED);
						if(nEdge4 != -1)
							pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
					}
					bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
//-----------------------------------------------------------------------------------------------------------------nEdge5
		ROI.SetPlacement(edgebox5.left, edgebox5.top , edgebox5.Width(), edgebox5.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge5 = Out_EdgeBoxInsp(edgebox5,2,0, nThres);

		if( nEdge5 == -1 || nEdge5 > rcInsp.right+nEdgeRange || nEdge5 < rcInsp.right-nEdgeRange)
		{
			if(nEdge5 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
				
			nEdge5 = Out_EdgeBoxInsp(edgebox5,2,1, nThres);
				
			if( nEdge5 == -1 || nEdge5 > rcInsp.right+nEdgeRange || nEdge5 < rcInsp.right-nEdgeRange )
			{
				if(nEdge5 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
					
					nEdge5 = Out_EdgeBoxInsp(edgebox5,2,2, nThres);
						
				if( nEdge5 == -1 || nEdge5 > rcInsp.right+nEdgeRange || nEdge5 < rcInsp.right-nEdgeRange )
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTRED);
						if(nEdge5 != -1)
							pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
					}
					bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);
					pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
//-----------------------------------------------------------------------------------------------------------------nEdge8
		ROI.SetPlacement(edgebox8.left, edgebox8.top , edgebox8.Width(), edgebox8.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge8 = Out_EdgeBoxInsp(edgebox8,0,0, nThres);

		if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+nEdgeRange || nEdge8 < rcInsp.left-nEdgeRange)
		{
			if(nEdge8 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);

				nEdge8 = Out_EdgeBoxInsp(edgebox8,0,-1, nThres);
				
			if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+nEdgeRange || nEdge8 < rcInsp.left-nEdgeRange)
			{
				if(nEdge8 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);

					nEdge8 = Out_EdgeBoxInsp(edgebox8,0,-2, nThres);
					
				if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+nEdgeRange || nEdge8 < rcInsp.left-nEdgeRange)
				{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTRED);
							if(nEdge8 != -1)
								pImgScrnView_FIN->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);
					pImgScrnView_FIN->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge8, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
			}
		}

		
	}
//-----------------------------------------------------------------------------------------------------------------------
	else
	{
		gap = 20;
//----------------------------------------------------------------------------------------------nEdge1
		ROI.SetPlacement(edgebox1.left, edgebox1.top , edgebox1.Width(), edgebox1.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge1 = Out_EdgeBoxInsp(edgebox1,0,0, nThres);

		if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+nEdgeRange || nEdge1 < rcInsp.left-nEdgeRange)
		{
			if(nEdge1 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
			edgebox1.top += 20;
			edgebox1.bottom += 20;
			nEdge1 = Out_EdgeBoxInsp(edgebox1,0,0, nThres);
		
			if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+nEdgeRange || nEdge1 < rcInsp.left-nEdgeRange)
			{
				if(nEdge1 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
				edgebox1.top -= 20;
				edgebox1.bottom -= 20;
				nEdge1 = Out_EdgeBoxInsp(edgebox1,0,-2, nThres);
			
				if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+nEdgeRange || nEdge1 < rcInsp.left-nEdgeRange)
				{
					if(nEdge1 != -1)
						pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
					edgebox1.top += 20;
					edgebox1.bottom += 20;
					nEdge1 = Out_EdgeBoxInsp(edgebox1,0,-2, nThres);
					if( nEdge1 == -1 ||  nEdge1 > rcInsp.left+nEdgeRange || nEdge1 < rcInsp.left-nEdgeRange)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTRED);
							if(nEdge1 != -1)
								pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
							pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
					pImgScrnView_FIN->CrossDraw(nEdge1, (short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox1, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge1,(short)(edgebox1.bottom-(edgebox1.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
//--------------------------------------------------------------------------------------------------------------nEdge4
		ROI.SetPlacement(edgebox4.left, edgebox4.top , edgebox4.Width(), edgebox4.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge4 = Out_EdgeBoxInsp(edgebox4,2,0, nThres);

		if( nEdge4 == -1 || nEdge4 > rcInsp.right+nEdgeRange || nEdge4 < rcInsp.right-nEdgeRange)
		{
			if(nEdge4 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge4+1,(short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTRED);
			edgebox4.top += 20;
			edgebox4.bottom += 20;
			nEdge4 = Out_EdgeBoxInsp(edgebox4,2,0, nThres);
			if( nEdge4 == -1 || nEdge4 > rcInsp.right+nEdgeRange || nEdge4 < rcInsp.right-nEdgeRange)
			{
				if(nEdge4 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTRED);
				edgebox4.top -= 20;
				edgebox4.bottom -= 20;
				nEdge4 = Out_EdgeBoxInsp(edgebox4,2,2, nThres);
				
				if( nEdge4 == -1 || nEdge4 > rcInsp.right+nEdgeRange || nEdge4 < rcInsp.right-nEdgeRange)
				{
					if(nEdge4 != -1)
						pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTRED);
					edgebox4.top += 20;
					edgebox4.bottom += 20;
					nEdge4 = Out_EdgeBoxInsp(edgebox4,2,2, nThres);
					if( nEdge4 == -1 || nEdge4 > rcInsp.right+nEdgeRange || nEdge4 < rcInsp.right-nEdgeRange)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTRED);
							if(nEdge4 != -1)
								pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);
							pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);
					pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox4, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge4+1, (short)(edgebox4.bottom-(edgebox4.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
//-----------------------------------------------------------------------------------------------------------nEdge5
		ROI.SetPlacement(edgebox5.left, edgebox5.top , edgebox5.Width(), edgebox5.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge5 = Out_EdgeBoxInsp(edgebox5,2,0, nThres);

		if( nEdge5 == -1 || nEdge5 > rcInsp.right+nEdgeRange || nEdge5 < rcInsp.right-nEdgeRange)
		{
			if(nEdge5 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
			//pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTRED);
			edgebox5.top -= 20;
			edgebox5.bottom -= 20;
			nEdge5 = Out_EdgeBoxInsp(edgebox5,2,0, nThres);
			
			if( nEdge5 == -1 || nEdge5 > rcInsp.right+nEdgeRange || nEdge5 < rcInsp.right-nEdgeRange )
			{
				if(nEdge5 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
				edgebox5.top += 20;
				edgebox5.bottom += 20;
				nEdge5 = Out_EdgeBoxInsp(edgebox5,2,2, nThres);
				
				if( nEdge5 == -1 || nEdge5 > rcInsp.right+nEdgeRange || nEdge5 < rcInsp.right-nEdgeRange )
				{
					if(nEdge5 != -1)
						pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
					edgebox5.top -= 20;
					edgebox5.bottom -= 20;
					nEdge5 = Out_EdgeBoxInsp(edgebox5,2,2, nThres);
					
					if( nEdge5 == -1 || nEdge5 > rcInsp.right+nEdgeRange || nEdge5 < rcInsp.right-nEdgeRange )
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTRED);
							if(nEdge5 != -1)
								pImgScrnView_FIN->CrossDraw(nEdge5+1,(short)(edgebox5.bottom-(edgebox5.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);
							pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);
					pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox5, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge5+1, (short)(edgebox5.bottom-(edgebox5.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
//------------------------------------------------------------------------------------------------------------nEdge8
		ROI.SetPlacement(edgebox8.left, edgebox8.top , edgebox8.Width(), edgebox8.Height());
		nThres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD) +nAddThres;
		if (nThres >= 255)
			nThres = 255;

		nEdge8 = Out_EdgeBoxInsp(edgebox8,0,0, nThres);

		if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+nEdgeRange || nEdge8 < rcInsp.left-nEdgeRange)
		{
			if(nEdge8 != -1)
				pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
			edgebox8.top -= 20;
			edgebox8.bottom -= 20;
			nEdge8 = Out_EdgeBoxInsp(edgebox8,0,0 ,nThres);
			
			if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+nEdgeRange || nEdge8 < rcInsp.left-nEdgeRange)
			{
				if(nEdge8 != -1)
					pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
				edgebox8.top += 20;
				edgebox8.bottom += 20;
				nEdge8 = Out_EdgeBoxInsp(edgebox8,0,-2, nThres);
				
				if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+nEdgeRange || nEdge8 < rcInsp.left-nEdgeRange)
				{
					if(nEdge8 != -1)
						pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
					edgebox8.top -= 20;
					edgebox8.bottom -= 20;
					nEdge8 = Out_EdgeBoxInsp(edgebox8,0,-2, nThres);
					
					if( nEdge8 == -1 ||  nEdge8 > rcInsp.left+nEdgeRange || nEdge8 < rcInsp.left-nEdgeRange)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTRED);
							if(nEdge8 != -1)
								pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 1, F_LIGHTRED);
						}
						bRet = FALSE;
					}
					else
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
						{
							pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);
							pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
						}
					}
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
					{
						pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);
						pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
					}
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
				{
					pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);
					pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
				}
			}
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->BorderRect(edgebox8, F_LIGHTBLUE);
				pImgScrnView_FIN->CrossDraw(nEdge8-1, (short)(edgebox8.bottom-(edgebox8.Height()/2)), 3, F_LIGHTGREEN);
			}
		}
	}

//-----------------------------------------------------------------------------------------------------
// 	if(abs(Edge1-Edge8)>5)
// 	{
// 		if(Edge1 < Edge8)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
//	}
// 	if(abs(Edge2-Edge3)>5)
// 	{
// 		if(Edge2 < Edge3)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
// 	}
// 	if(abs(Edge1-Edge8)>5)
// 	{
// 		if(Edge1 < Edge8)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
// 	}
// 	if(abs(Edge1-Edge8)>5)
// 	{
// 		if(Edge1 < Edge8)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
// 	}
// 	if(abs(Edge1-Edge8)>5)
// 	{
// 		if(Edge1 < Edge8)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
// 	}
// 	if(abs(Edge1-Edge8)>5)
// 	{
// 		if(Edge1 < Edge8)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
// 	}
// 	if(abs(Edge1-Edge8)>5)
// 	{
// 		if(Edge1 < Edge8)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
// 	}
// 	if(abs(Edge1-Edge8)>5)
// 	{
// 		if(Edge1 < Edge8)
// 			Edge1 = Edge8;
// 		else
// 			Edge8 = Edge1;
// 	}

//-----------------------------------------------------------------------------------------------------

// 	if(bRet == TRUE && pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->TextOut(	rcInsp.left+10, rcInsp.top+10, "OK", F_LIGHTGREEN, F_LIGHTGREEN, 30);
// 
// 	else if(bRet == FALSE && pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 	pImgScrnView_FIN->TextOut(	rcInsp.left+10, rcInsp.top+10, "NG", F_LIGHTRED, F_LIGHTRED, 30);

	if( bRet != FALSE)
	{

		if( abs(nEdge1-nEdge8) > gap )
		{
			bRet = FALSE;
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->LineDraw( nEdge1, (short)edgebox1.top, nEdge8, (short)edgebox8.bottom, F_LIGHTRED);
				pImgScrnView_FIN->TextOut( nEdge1+2, (short)((edgebox1.top + edgebox8.bottom)/2) , "Angle", F_LIGHTRED, F_LIGHTRED, 10);
			}
		}
		else if( abs(nEdge2-nEdge3) > gap )
		{
			bRet = FALSE;
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->LineDraw( (short)edgebox2.left, nEdge2, (short)edgebox3.right, nEdge3, F_LIGHTRED);
				pImgScrnView_FIN->TextOut( (short)((edgebox2.left + edgebox3.right)/2), nEdge2+2, "Angle", F_LIGHTRED, F_LIGHTRED, 10);
			}
		}
		else if( abs(nEdge4-nEdge5) > gap )
		{
			bRet = FALSE;
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->LineDraw( nEdge4, (short)edgebox4.top, nEdge5, (short)edgebox5.bottom, F_LIGHTRED);
				pImgScrnView_FIN->TextOut( nEdge4+2, (short)((edgebox4.top + edgebox5.bottom)/2) , "Angle", F_LIGHTRED, F_LIGHTRED, 10);
			}
		}
		else if( abs(nEdge6-nEdge7) > gap )
		{
			bRet = FALSE;
			if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
			{
				pImgScrnView_FIN->LineDraw( (short)edgebox6.left, nEdge6, (short)edgebox7.right, nEdge7, F_LIGHTRED);
				pImgScrnView_FIN->TextOut( (short)((edgebox6.left + edgebox7.right)/2), nEdge6+2, "Angle", F_LIGHTRED, F_LIGHTRED, 10);
			}
		}
	}


	Out_ch_left = nEdge1 - (rcInsp.left);
	Out_ch_top = nEdge3 - (rcInsp.top);
	Out_ch_right = nEdge5 - (rcInsp.right);
	Out_ch_bottom = nEdge7 - (rcInsp.bottom);

	//Rect 및 Point 초기화-------------------------------------------------
	if(m_Out_TestMode == FALSE)
	{
		Out_ch_Rect_Res[ShutNum][nj+ni*2].left = Out_ch_Rect.left = 0;
		Out_ch_Rect_Res[ShutNum][nj+ni*2].top = Out_ch_Rect.top = 0;
		Out_ch_Rect_Res[ShutNum][nj+ni*2].right = Out_ch_Rect.right = 0;
		Out_ch_Rect_Res[ShutNum][nj+ni*2].bottom = Out_ch_Rect.bottom = 0;

		Re_Edge1[ShutNum][nj+ni*2].x = 0;
		Re_Edge1[ShutNum][nj+ni*2].y = 0;
	
		Re_Edge2[ShutNum][nj+ni*2].x = 0;
		Re_Edge2[ShutNum][nj+ni*2].y = 0;
	
		Re_Edge3[ShutNum][nj+ni*2].x = 0;
		Re_Edge3[ShutNum][nj+ni*2].y = 0;
	
		Re_Edge4[ShutNum][nj+ni*2].x = 0;
		Re_Edge4[ShutNum][nj+ni*2].y = 0; 
	
		Re_Edge5[ShutNum][nj+ni*2].x = 0;
		Re_Edge5[ShutNum][nj+ni*2].y = 0;
	
		Re_Edge6[ShutNum][nj+ni*2].x = 0;
		Re_Edge6[ShutNum][nj+ni*2].y = 0;
	
		Re_Edge7[ShutNum][nj+ni*2].x = 0;
		Re_Edge7[ShutNum][nj+ni*2].y = 0;
	
		Re_Edge8[ShutNum][nj+ni*2].x = 0;
		Re_Edge8[ShutNum][nj+ni*2].y = 0;
	}
//--------------------------------------------------------------------------
	if(bRet == FALSE)
			return bRet;

	if(m_Out_TestMode == FALSE)
	{
		Out_Edge_left[ShutNum][nj+ni*2] = nEdge1 - (rcInsp.left);
		Out_Edge_top[ShutNum][nj+ni*2] = nEdge3 - (rcInsp.top);
		Out_Edge_right[ShutNum][nj+ni*2] = nEdge5 - (rcInsp.right);
		Out_Edge_bottom[ShutNum][nj+ni*2] = nEdge7 - (rcInsp.bottom);

		Re_Edge1[ShutNum][nj+ni*2].x = Edge1.x = nEdge1-1;
		Re_Edge1[ShutNum][nj+ni*2].y = Edge1.y = edgebox1.bottom-(edgebox1.Height()/2);
		
		Re_Edge2[ShutNum][nj+ni*2].x = Edge2.x = edgebox2.right-(edgebox2.Width()/2);
		Re_Edge2[ShutNum][nj+ni*2].y = Edge2.y = nEdge2-1;
		
		Re_Edge3[ShutNum][nj+ni*2].x = Edge3.x = edgebox3.right-(edgebox3.Width()/2);
		Re_Edge3[ShutNum][nj+ni*2].y = Edge3.y = nEdge3-1;
		
		Re_Edge4[ShutNum][nj+ni*2].x = Edge4.x = nEdge4-1;
		Re_Edge4[ShutNum][nj+ni*2].y = Edge4.y = edgebox4.bottom-(edgebox4.Height()/2); 
		
		Re_Edge5[ShutNum][nj+ni*2].x = Edge5.x = nEdge5-1;
		Re_Edge5[ShutNum][nj+ni*2].y = Edge5.y =  edgebox5.bottom-(edgebox5.Height()/2);
		
		Re_Edge6[ShutNum][nj+ni*2].x = Edge6.x = edgebox6.right-(edgebox6.Width()/2);
		Re_Edge6[ShutNum][nj+ni*2].y = Edge6.y = nEdge6-1;
		
		Re_Edge7[ShutNum][nj+ni*2].x = Edge7.x = edgebox7.right-(edgebox7.Width()/2);
		Re_Edge7[ShutNum][nj+ni*2].y = Edge7.y = nEdge7-1;
		
		Re_Edge8[ShutNum][nj+ni*2].x = Edge8.x = nEdge8-1;
		Re_Edge8[ShutNum][nj+ni*2].y = Edge8.y = edgebox8.bottom-(edgebox8.Height()/2);
		
		//--------------------------------------------------------------------------EdgeRect
		////// Edge Rect Point Edit :: 251110 kms
		//-- Left --//
		if( nEdge1 > nEdge8 )
			Out_ch_Rect_Res[ShutNum][nj+ni*2].left = Out_ch_Rect.left = nEdge8;
		else
			Out_ch_Rect_Res[ShutNum][nj+ni*2].left = Out_ch_Rect.left = nEdge1;
		//-- Top --//
		if( nEdge2 > nEdge3 )
			Out_ch_Rect_Res[ShutNum][nj+ni*2].top = Out_ch_Rect.top = nEdge3;
		else
			Out_ch_Rect_Res[ShutNum][nj+ni*2].top = Out_ch_Rect.top = nEdge2;
		//-- Right -- //
		if( nEdge4 > nEdge5 )
			Out_ch_Rect_Res[ShutNum][nj+ni*2].right = Out_ch_Rect.right = nEdge4;
		else
			Out_ch_Rect_Res[ShutNum][nj+ni*2].right = Out_ch_Rect.right = nEdge5;
		//-- Bottom -- // 
		if( nEdge6 > nEdge7 )
			Out_ch_Rect_Res[ShutNum][nj+ni*2].bottom = Out_ch_Rect.bottom = nEdge6;
		else
			Out_ch_Rect_Res[ShutNum][nj+ni*2].bottom = Out_ch_Rect.bottom = nEdge7;
		//-----------------------------left
		/*
		if(abs(nEdge1-nEdge8)>12)
		{
			if(nEdge1> nEdge8)
				Out_ch_Rect_Res[ShutNum][nj+ni*2].left = Out_ch_Rect.left = nEdge1;
			else
				Out_ch_Rect_Res[ShutNum][nj+ni*2].left = Out_ch_Rect.left = nEdge8;
		}
		else
			Out_ch_Rect_Res[ShutNum][nj+ni*2].left = Out_ch_Rect.left = nEdge1;
		//-----------------------------top
		Out_ch_Rect_Res[ShutNum][nj+ni*2].top = Out_ch_Rect.top = nEdge3;
		//-----------------------------right
		if(abs(nEdge4-nEdge5)>12)
		{
			if(nEdge4> nEdge5)
				Out_ch_Rect_Res[ShutNum][nj+ni*2].right = Out_ch_Rect.right = nEdge5;
			else
				Out_ch_Rect_Res[ShutNum][nj+ni*2].right = Out_ch_Rect.right = nEdge4;
		}
		else
			Out_ch_Rect_Res[ShutNum][nj+ni*2].right = Out_ch_Rect.right = nEdge5;
		//-----------------------------bottom
		Out_ch_Rect_Res[ShutNum][nj+ni*2].bottom = Out_ch_Rect.bottom = nEdge7;
		*/
		//------------------------------------------------------------------------------------
	}
	else
	{
//		Out_Edge_left[ShutNum][nj+ni*2] = nEdge1 - (rcInsp.left-Out_ch_x);
//		Out_Edge_top[ShutNum][nj+ni*2] = nEdge3 - (rcInsp.top-Out_ch_y);
//		Out_Edge_right[ShutNum][nj+ni*2] = nEdge5 - (rcInsp.right-Out_ch_x);
//		Out_Edge_bottom[ShutNum][nj+ni*2] = nEdge7 - (rcInsp.bottom-Out_ch_y);
		
		Edge1.x = nEdge1-1;
		Edge1.y = edgebox1.bottom-(edgebox1.Height()/2);
		
		Edge2.x = edgebox2.right-(edgebox2.Width()/2);
		Edge2.y = nEdge2-1;
		
		Edge3.x = edgebox3.right-(edgebox3.Width()/2);
		Edge3.y = nEdge3-1;
		
		Edge4.x = nEdge4-1;
		Edge4.y = edgebox4.bottom-(edgebox4.Height()/2); 
		
		Edge5.x = nEdge5-1;
		Edge5.y =  edgebox5.bottom-(edgebox5.Height()/2);
		
		Edge6.x = edgebox6.right-(edgebox6.Width()/2);
		Edge6.y = nEdge6-1;
		
		Edge7.x = edgebox7.right-(edgebox7.Width()/2);
		Edge7.y = nEdge7-1;
		
		Edge8.x = nEdge8-1;
		Edge8.y = edgebox8.bottom-(edgebox8.Height()/2);
		
		//--------------------------------------------------------------------------EdgeRect
			////// Edge Rect Point Edit :: 251110 kms
		//-- Left --//
		if( nEdge1 > nEdge8 )
			Out_ch_Rect.left = nEdge8;
		else
			Out_ch_Rect.left = nEdge1;
		//-- Top --//
		if( nEdge2 > nEdge3 )
			Out_ch_Rect.top = nEdge3;
		else
			Out_ch_Rect.top = nEdge2;
		//-- Right -- //
		if( nEdge4 > nEdge5 )
			Out_ch_Rect.right = nEdge4;
		else
			Out_ch_Rect.right = nEdge5;
		//-- Bottom -- // 
		if( nEdge6 > nEdge7 )
			Out_ch_Rect.bottom = nEdge6;
		else
			Out_ch_Rect.bottom = nEdge7;
		/*
		//-----------------------------left
		if(abs(nEdge1-nEdge8)>12)
		{
			if(nEdge1> nEdge8)
				Out_ch_Rect.left = nEdge1;
			else
				Out_ch_Rect.left = nEdge8;
		}
		else
			Out_ch_Rect.left = nEdge1;
		//-----------------------------top
		Out_ch_Rect.top = nEdge3;
		//-----------------------------right
		if(abs(nEdge4-nEdge5)>12)
		{
			if(nEdge4> nEdge5)
				Out_ch_Rect.right = nEdge5;
			else
				Out_ch_Rect.right = nEdge4;
		}
		else
			Out_ch_Rect.right = nEdge5;
		//-----------------------------bottom
		Out_ch_Rect.bottom = nEdge7;
		*/
	}

//----------------------------------------------------------------------------- 사각형의 각 꼭지점의 좌표
	float a1, a2;
	float b1, b2;    
	int x1, x2, y1, y2;
	LeftTop.x		= LeftTop.y		= 0;
	RightTop.x		= RightTop.y	= 0;
	LeftBottom.x	= LeftBottom.y	= 0;
	RightBottom.x	= RightBottom.y = 0;
//---------------------------------------- LeftTop
	a1 = a2 = b1 = b2 = 0;
	x1 = x2 = y1 = y2 = 0;
	x1 = edgebox2.left + (edgebox2.Width()/2);
	x2 = edgebox3.left+ (edgebox3.Width()/2);
	y1 = edgebox1.top+ (edgebox1.Height()/2);
	y2 = edgebox8.top+ (edgebox8.Height()/2);

	AngleEq(&a1, &b1,  x1, nEdge2, x2, nEdge3);
	AngleEq(&a2, &b2, nEdge1, y1, nEdge8, y2);
	
//	fChipAngle = a1*RAD_TO_DEG;
//	fChipAngle = a2*RAD_TO_DEG;

	double dChipAngle1, dChipAngle2;
	dChipAngle1 = 0.0f;
	dChipAngle2 = 0.0f;

	if( a2!=0)
	{
		dChipAngle1 = (atan2(y2-y1, nEdge8-nEdge1)*RAD_TO_DEG) -90.;
	}
	else
		dChipAngle1 = a2;

// 	CString strMsg;
// 	strMsg.Format("ChipAngle( %.2f )", fChipAngle);
// 	pImgScrnView_FIN->TextOut(nEdge1+20, edgebox1.bottom+10,  strMsg, F_BLACK, F_BLACK, 12); 
		
	if(a1==0 && a2==0)
	{
		LeftTop.x = nEdge8;
		LeftTop.y = nEdge2;
	}
	else if(a1 == 0)
	{
		LeftTop.x = (LONG)((b2-b1) / (a1-a2));
		LeftTop.y = nEdge2;
	}
	else if(a2 == 0)
	{
		LeftTop.x = nEdge1;
		LeftTop.y = (LONG)(a1*nEdge1+b1);
	}
	else
	{	
		LeftTop.x = (LONG)((b2-b1) / (a1-a2));
		LeftTop.y = (LONG)(a1*((b2-b1) / (a1-a2)) + b1);
	}
//	pImgScrnView_FIN->CrossDraw(LeftTop.x, LeftTop.y, 10, F_LIGHTBLUE);
//---------------------------------------- RightTop
	a1 = a2 = b1 = b2 = 0;
	x1= x2 = y1= y2 = 0;
	x1 = edgebox2.left+ (edgebox2.Width()/2);
	x2 = edgebox3.left+ (edgebox3.Width()/2);
	y1 = edgebox4.top+ (edgebox4.Height()/2);
	y2 = edgebox5.top+ (edgebox5.Height()/2);
	AngleEq(&a1, &b1, x1, nEdge2, x2, nEdge3);
	AngleEq(&a2, &b2, nEdge4, y1, nEdge5, y2);

	if( a2!=0)
	{
		dChipAngle2 = float((atan2(y2-y1, nEdge5-nEdge4)*RAD_TO_DEG) -90);
	}
	else
		dChipAngle2 = a2;

	dChipAngle = (dChipAngle1+dChipAngle2)/2.;
	
	if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
	{
		CString strMsg;
		strMsg.Format("ChipAngle( %.2f )", dChipAngle);
		pImgScrnView_FIN->TextOut(nEdge1+20, (short)(edgebox1.bottom+10),  strMsg, F_BLACK, F_BLACK, 12);
	}

	if(a1==0 && a2==0)
	{
		RightTop.x = nEdge4;
		RightTop.y = nEdge2;
	}
	else if(a1 == 0)
	{
		RightTop.x = (LONG)((b2-b1) / (a1-a2));
		RightTop.y = nEdge2;
	}
	else if(a2 == 0)
	{
		RightTop.x = nEdge4;
		RightTop.y = (LONG)(a1*nEdge4+b1);
	}
	else
	{	
		RightTop.x = (LONG)((b2-b1) / (a1-a2)+1);
		RightTop.y = (LONG)(a1*((b2-b1) / (a1-a2))+b1);
	}

//	pImgScrnView_FIN->CrossDraw(RightTop.x, RightTop.y, 10, F_LIGHTBLUE);
//----------------------------------------LeftBottom
	a1 = a2 = b1 = b2 = 0;
	x1 = x2 = y1= y2 = 0;
	x1 = edgebox7.left+ (edgebox7.Width()/2);
	x2 = edgebox6.left+ (edgebox6.Width()/2);
	y1 = edgebox8.top+ (edgebox8.Height()/2);
	y2 = edgebox1.top+ (edgebox1.Height()/2);
	AngleEq(&a1, &b1, x1, nEdge7, x2, nEdge6);
	AngleEq(&a2, &b2, nEdge8, y1, nEdge1, y2);

	if(a1==0 && a2==0)
	{
		LeftBottom.x = nEdge8;
		LeftBottom.y = nEdge7;
	}
	else if(a1 == 0)
	{
		LeftBottom.x = (LONG)( (nEdge7-b2)/a2 );
		LeftBottom.y = nEdge7;
	}
	else if(a2 == 0)
	{
		LeftBottom.x = nEdge8;
		LeftBottom.y = (LONG)(a1*nEdge8+b1);
	}
	else
	{
		LeftBottom.x = (LONG)((b2-b1) / (a1-a2));
		LeftBottom.y = (LONG)(a1*((b2-b1) / (a1-a2)) + b1 +1);
	}
//	pImgScrnView_FIN->CrossDraw(LeftBottom.x, LeftBottom.y, 10, F_LIGHTBLUE);
//----------------------------------------RightBottom
	a1 = a2 = b1 = b2 = 0;
	x1= x2 = y1= y2 = 0;
	x1 = edgebox7.left+ (edgebox7.Width()/2);
	x2 = edgebox6.left+ (edgebox6.Width()/2);
	y1 = edgebox5.top+ (edgebox5.Height()/2);
	y2 = edgebox4.top+ (edgebox4.Height()/2);
	AngleEq(&a1, &b1, x1, nEdge7, x2, nEdge6);
	AngleEq(&a2, &b2, nEdge5, y1, nEdge4, y2);

	if(a1==0 && a2==0)
	{
		RightBottom.x = nEdge5;
		RightBottom.y = nEdge7;
	}
	else if(a1 == 0)
	{
		RightBottom.x = (LONG)((nEdge7-b2)/a2);
		RightBottom.y = nEdge7;
	}
	else if(a2 == 0)
	{
		RightBottom.x = nEdge5;
		RightBottom.y = (LONG)(a1*nEdge5+b1);
	}
	else
	{
		RightBottom.x = (LONG)((b2-b1) / (a1-a2) +1);
		RightBottom.y = (LONG)(a1*((b2-b1) / (a1-a2)) + b1 +1);
	}
	//pImgScrnView_FIN->CrossDraw(RightBottom.x, RightBottom.y, 10, F_LIGHTBLUE);
// 	float angle = ((float)RightTop.y - (float)LeftTop.y) / ((float)RightTop.x - (float)LeftTop.x);
// 	fChipAngle = angle*RAD_TO_DEG;

//	int angleangle = fChipAngle;

//----------------------------------------------


	return bRet;
}

void CInsp1::AngleEq(float *a, float *b, int n1, int m1, int n2, int m2)
{
	if( (n2-n1) == 0)
		*a = 0;
	else
		*a = ((float)m2-(float)m1) / ((float)n2-(float)n1);
	
	*b = m1 - (*a*n1);
	
	return;
}

int CInsp1::Out_EdgeBoxInsp(CRect box, int type, int Range, int Thres)
{
	int Gray_Value = 0;
	int Gray_Total1 = 0;
	int Gray_Total2 = 0;
	int Gray_Total3 = 0;
	int Gray_Avg1 = 0;
	int Gray_Avg2 = 0;
	int Gray_Avg3 = 0;
	int nEdge = -1;
	int EdgeVal = 0;

	if(theApp.MarkPkg.OutEdgeValue < 50)
		EdgeVal = 50;
	else
		EdgeVal = theApp.MarkPkg.OutEdgeValue;



	if(box.left == box.right || box.bottom == box.top)
	{
		

		if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
		pImgScrnView_FIN->BorderRect(box, F_LIGHTRED);
		//AfxMessageBox("Edgebox 크기오류")

		return nEdge;
	}

	switch(type)
	{
	case 0:
		{
		for(int i = box.right; i >= box.left+2; i--)
		{
			for( int j = box.top; j <= box.bottom; j++)	
			{
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i +j*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total1 += 255;
			}

			Gray_Avg1 = Gray_Total1/(box.bottom-box.top);
			Gray_Total1 = 0;
			
			for( int k = box.top; k <= box.bottom; k++)	
			{
				//Gray_Total2 += pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-4 +k*IMAGE_X_SIZE_FINAL];
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-2+Range +k*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total2 += 255;
			}
			
			Gray_Avg2 = Gray_Total2/(box.bottom-box.top);
			Gray_Total2 = 0;
			if( (Gray_Avg1-Gray_Avg2) < 10-EdgeVal)
				continue;
			if((Gray_Avg1-Gray_Avg2) > EdgeVal)
			{
				for( int k = box.top; k <= box.bottom; k++)	
				{
					//Gray_Total3 += pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-5 +k*IMAGE_X_SIZE_FINAL];
					Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-3+Range +k*IMAGE_X_SIZE_FINAL];

					if( Gray_Value >= Thres )
					Gray_Total3 += 255;
				}
				
				Gray_Avg3 = Gray_Total3/(box.bottom-box.top);
				Gray_Total3 = 0;

				if((Gray_Avg1-Gray_Avg3) > EdgeVal)
				{
// 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 					pImgScrnView_FIN->CrossDraw(i-1,box.bottom-(box.Height()/2), 3, F_LIGHTGRAY);
					//pImgScrnView_FIN->CrossDraw(i-3,box.bottom-(box.Height()/2), 3, F_LIGHTGREEN);

				nEdge = i-1;
				break;
				}
			}
		}
		}
		break;
	case 1:
		{
		for(int i = box.bottom; i >= box.top+2; i--)
		{
			for( int j = box.left; j <= box.right; j++)	
			{
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][j +i*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total1 += 255;
			}
			
			Gray_Avg1 = Gray_Total1/(box.right-box.left);
			Gray_Total1 = 0;

			
			for( int k = box.left; k <= box.right; k++)	
			{
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i-2+Range)*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total2 += 255;
			}
			
			Gray_Avg2 = Gray_Total2/(box.right-box.left);
			Gray_Total2 = 0;
			if( (Gray_Avg1-Gray_Avg2) < 10-EdgeVal)
				continue;
			if((Gray_Avg1-Gray_Avg2) > EdgeVal)
			{
				for( int k = box.left; k <= box.right; k++)	
				{
					Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i-3+Range)*IMAGE_X_SIZE_FINAL];

					if( Gray_Value >= Thres )
						Gray_Total3 += 255;
				}
				Gray_Avg3 = Gray_Total3/(box.right-box.left);
				Gray_Total3 = 0;

				if((Gray_Avg1-Gray_Avg3) > EdgeVal)
				{
// 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 					pImgScrnView_FIN->CrossDraw(box.right-(box.Width()/2),i-1, 3, F_LIGHTGRAY);
				
				nEdge = i-1;	
				break;
				}
			}
		}
		}
		break;
	case 2:
		{
			
		for(int i = box.left; i <= box.right-2; i++)
		{
			int n =0;
			for( int j = box.top; j <= box.bottom; j++)	
			{
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i +j*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total1 += 255;
			}
			
			Gray_Avg1 = Gray_Total1/(box.bottom-box.top);
			Gray_Total1 = 0;

			
			for( int k = box.top; k <= box.bottom; k++)	
			{
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i+2+Range +k*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total2 += 255;
			}
			
			Gray_Avg2 = Gray_Total2/(box.bottom-box.top);
			Gray_Total2 = 0;
			if( (Gray_Avg1-Gray_Avg2) < 10-EdgeVal)
				continue;
			if((Gray_Avg1-Gray_Avg2) > EdgeVal)
			{
				for( int k = box.top; k <= box.bottom; k++)	
				{
					Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i+3+Range +k*IMAGE_X_SIZE_FINAL];

					if( Gray_Value >= Thres )
						Gray_Total3 += 255;
				}
				
				Gray_Avg3 = Gray_Total3/(box.bottom-box.top);
				Gray_Total3 = 0;

				if((Gray_Avg1-Gray_Avg3) > EdgeVal)
				{
// 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 					pImgScrnView_FIN->CrossDraw(i+2,box.bottom-(box.Height()/2), 3, F_LIGHTGRAY);
				
				nEdge = i+1;	
				break;
				}
			}
		}
		}
		break;
	case 3:
		{
		for(int i = box.top; i <= box.bottom-2; i++)
		{
			for( int j = box.left; j <= box.right; j++)	
			{
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][j +i*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total1 += 255;
			}
			
			Gray_Avg1 = Gray_Total1/(box.right-box.left);
			Gray_Total1 = 0;
			
			for( int k = box.left; k <= box.right; k++)	
			{
				Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i+2+Range)*IMAGE_X_SIZE_FINAL];

				if( Gray_Value >= Thres )
					Gray_Total2 += 255;
			}
			
			Gray_Avg2 = Gray_Total2/(box.right-box.left);
			Gray_Total2 = 0;
			if( (Gray_Avg1-Gray_Avg2) < 10-EdgeVal)
				continue;
			if((Gray_Avg1-Gray_Avg2) > EdgeVal)
			{
				for( int k = box.left; k <= box.right; k++)	
				{
					Gray_Value = pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i+3+Range)*IMAGE_X_SIZE_FINAL];

					if( Gray_Value >= Thres )
						Gray_Total3 += 255;
				}
				
				Gray_Avg3 = Gray_Total3/(box.right-box.left);
				Gray_Total3 = 0;

				if((Gray_Avg1-Gray_Avg3) > EdgeVal)
				{
// 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 					pImgScrnView_FIN->CrossDraw(box.right-(box.Width()/2),i+2, 3, F_LIGHTGRAY);
				
				nEdge = i+1;	
				break;
				}
			}
		}
		break;
		}
		}

	return nEdge;
}

// int CInsp1::Out_EdgeBoxInsp(CRect box, int type, int Range)
// {
// 	int Gray_Total1 = 0;
// 	int Gray_Total2 = 0;
// 	int Gray_Total3 = 0;
// 	int Gray_Avg1 = 0;
// 	int Gray_Avg2 = 0;
// 	int Gray_Avg3 = 0;
// 	int nEdge = -1;
// 
// 	int gbuf[256];
// 	memset(gbuf, 0, sizeof(gbuf));
// 	int tcount1 = 0; //토탈카운트1
// 	int tcount2 = 0; //토탈카운트2
// 	int mcount = 0; //미듐카운트
// 	int lcount = 0; //로우카운트
// 	int hcount = 0; //하이카운트
// 	int lvalue = 0; //로우
// 	int mvalue = 0; //미듐
// 	int hvalue = 0; //하이
// 	float lRatio = 0.05; //0.1
// 	float hRatio = 0.1	; //0.3
// 	int lRatioCount = 0;
// 	int hRatioCount = 0;
// 	int cutflag = 0;
// 	BOOL breakpoint;
// 
// 	if(box.left == box.right || box.bottom == box.top)
// 	{
// 		
// 
// 		if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// 		pImgScrnView_FIN->BorderRect(box, F_LIGHTRED);
// 		//AfxMessageBox("Edgebox 크기오류")
// 
// 		return nEdge;
// 	}
// 
// 	switch(type)
// 	{
// 	case 0:
// 		{
// 		for(int i = box.right; i >= box.left+2; i--)
// 		{
// 			for( int j = box.top; j <= box.bottom; j++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[i +j*IMAGE_X_SIZE_FINAL]]++;
// 				else
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i +j*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			lRatioCount = (box.bottom-box.top)*lRatio;
// 			hRatioCount = (box.bottom-box.top)*hRatio;
// 			breakpoint = FALSE;
// 
// 			for(int g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 						break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						lcount += gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 			for( g=255; g>(cutflag-1); g--)
// 			{
// 				tcount2 += gbuf[g];
// 				if( hcount < hRatioCount )
// 				{
// 					if( (hcount + gbuf[g]) > hRatioCount )
// 					{
// 						for( int c = 1; hcount < hRatioCount; c++)
// 						{
// 							hcount++;
// 							hvalue += g;
// 							if( hcount == (hRatioCount-1))
// 							{
// 								mcount += (gbuf[g]-c);
// 								mvalue += (gbuf[g]-c)*g;
// 							}
// 						}
// 
// 					}
// 		
// 					else
// 					{
// 						hcount += gbuf[g];
// 						hvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					mcount += gbuf[g];
// 					mvalue += gbuf[g]*g;
// 				}
// 			}
// 			}
// 
// //--------------------------------------------------------------------------------------------------------------------
// 			if( mcount == 0)
// 			Gray_Avg1 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else	
// 			Gray_Avg1 = mvalue/mcount;
// 
// 			Gray_Total1 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 			
// 			for( int k = box.top; k <= box.bottom; k++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[i-2-Range +k*IMAGE_X_SIZE_FINAL]]++;
// 				else
// 				//Gray_Total2 += pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-4 +k*IMAGE_X_SIZE_FINAL];
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-2-Range +k*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			breakpoint =FALSE;
// 
// 			for( g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 						break;
// 
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						lcount += gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 			for( g=255; g>(cutflag-1); g--)
// 			{
// 				tcount2 += gbuf[g];
// 				if( hcount < hRatioCount )
// 				{
// 					if( (hcount + gbuf[g]) > hRatioCount )
// 					{
// 						for(int c = 1; hcount < hRatioCount; c++)
// 						{
// 							hcount++;
// 							hvalue += g;
// 							if( hcount == (hRatioCount-1))
// 							{
// 								mcount += (gbuf[g]-c);
// 								mvalue += (gbuf[g]-c)*g;
// 							}
// 						}
// 						
// 					}
// 				
// 					else
// 					{
// 						hcount += gbuf[g];
// 						hvalue += gbuf[g]*g;
// 					}
// 				}
// 			
// 				else
// 				{
// 					mcount += gbuf[g];
// 					mvalue += gbuf[g]*g;
// 				}
// 			}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 			
// 			if( mcount == 0)
// 				Gray_Avg2 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else
// 				Gray_Avg2 = mvalue/mcount;
// 
// 			Gray_Total2 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 
// 			if( (Gray_Avg1-Gray_Avg2) < 10-theApp.MarkPkg.OutEdgeValue)
// 				continue;
// 			if((Gray_Avg1-Gray_Avg2) > theApp.MarkPkg.OutEdgeValue)
// 			{
// 				for( int k = box.top; k <= box.bottom; k++)	
// 				{
// 					if(pFrame1->bABoard)
// 					gbuf[pFrame1->Board.InspImg1[i-3-Range +k*IMAGE_X_SIZE_FINAL]]++;
// 					else
// 					//Gray_Total3 += pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-5 +k*IMAGE_X_SIZE_FINAL];
// 					gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i-3-Range +k*IMAGE_X_SIZE_FINAL]]++;
// 				}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 				breakpoint = FALSE;
// 
// 				for( g=0; g<255; g++)
// 				{
// 					if (breakpoint == TRUE)
// 						break;
// 					tcount1 += gbuf[g];
// 					if(lcount < lRatioCount )
// 					{
// 						if( (lcount + gbuf[g]) > lRatioCount )
// 						{
// 							for(int c=1; lcount < lRatioCount; c++)
// 							{
// 								lcount++;
// 								lvalue += g;
// 								if( lcount == (lRatioCount-1) )
// 								{
// 									cutflag = g;
// 									gbuf[g] -= c;
// 									breakpoint = TRUE;
// 									break;
// 								}
// 							}
// 						}
// 						else
// 						{
// 							lcount += gbuf[g];
// 							lvalue += gbuf[g]*g;
// 						}
// 					}
// 					else
// 					{
// 						cutflag = g;
// 						break;
// 					}
// 				}
// 				if(cutflag < 256)
// 				{
// 				for( g=255; g>(cutflag-1); g--)
// 				{
// 					tcount2 += gbuf[g];
// 					if( hcount < hRatioCount )
// 					{
// 						if( (hcount + gbuf[g]) > hRatioCount )
// 						{
// 							for(int c = 1; hcount < hRatioCount; c++)
// 							{
// 								hcount++;
// 								hvalue += g;
// 								if( hcount == (hRatioCount-1))
// 								{
// 									mcount += (gbuf[g]-c);
// 									mvalue += (gbuf[g]-c)*g;
// 								}
// 							}
// 							
// 						}
// 						else
// 						{
// 							hcount += gbuf[g];
// 							hvalue += gbuf[g]*g;
// 						}
// 					}
// 					else
// 					{
// 						mcount += gbuf[g];
// 						mvalue += gbuf[g]*g;
// 					}
// 				}
// 				}
// 				
// //--------------------------------------------------------------------------------------------------------------------
// 				if( mcount == 0)
// 					Gray_Avg3 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 				else
// 					Gray_Avg3 = mvalue/mcount;
// 				Gray_Total3 = 0;
// 				tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 				lvalue = mvalue = hvalue = 0;
// 				memset(gbuf, 0, sizeof(gbuf));
// 
// 				if((Gray_Avg1-Gray_Avg3) > theApp.MarkPkg.OutEdgeValue)
// 				{
// // 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// // 					pImgScrnView_FIN->CrossDraw(i-1,box.bottom-(box.Height()/2), 3, F_LIGHTGRAY);
// 					//pImgScrnView_FIN->CrossDraw(i-3,box.bottom-(box.Height()/2), 3, F_LIGHTGREEN);
// 
// 				nEdge = i;
// 				break;
// 				}
// 			}
// 		}
// 		}
// 		break;
// 	case 1:
// 		{
// 		for(int i = box.bottom; i >= box.top+2; i--)
// 		{
// 			for( int j = box.left; j <= box.right; j++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[j +i*IMAGE_X_SIZE_FINAL]] ++;
// 				else
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][j +i*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			lRatioCount = (box.right-box.left)*lRatio;
// 			hRatioCount = (box.right-box.left)*hRatio;
// 			breakpoint = FALSE;
// 
// 			for(int g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 						break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{	lcount += gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 			for( g=255; g>(cutflag-1); g--)
// 			{
// 				tcount2 += gbuf[g];
// 				if(hcount < hRatioCount )
// 				{
// 					if( (hcount + gbuf[g]) > hRatioCount )
// 					{
// 						for( int c = 1; hcount < hRatioCount; c++)
// 						{
// 							hcount++;
// 							hvalue += g;
// 							if( hcount == (hRatioCount-1))
// 							{
// 								mcount += gbuf[g]-c;
// 								mvalue += (gbuf[g]-c)*g;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						hcount += gbuf[g];
// 						hvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					mcount += gbuf[g];
// 					mvalue += gbuf[g]*g;
// 				}
// 			}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 			if( mcount == 0)
// 				Gray_Avg1 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else
// 				Gray_Avg1 = mvalue/mcount;
// 
// 			Gray_Total1 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 			
// 			for( int k = box.left; k <= box.right; k++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[k +(i-2+Range)*IMAGE_X_SIZE_FINAL]]++;
// 				else
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i-2+Range)*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			breakpoint = FALSE;
// 			
// 			for( g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 					break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{	lcount += gbuf[g];
// 					lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 				for( g=255; g>(cutflag-1); g--)
// 				{
// 					tcount2 += gbuf[g];
// 					if(hcount < hRatioCount )
// 					{
// 						if( (hcount + gbuf[g]) > hRatioCount )
// 						{
// 							for( int c = 1; hcount < hRatioCount; c++)
// 							{
// 								hcount++;
// 								hvalue += g;
// 								if( hcount == (hRatioCount-1))
// 								{
// 									mcount += gbuf[g]-c;
// 									mvalue += (gbuf[g]-c)*g;
// 								}
// 							}
// 						}
// 						else
// 						{
// 							hcount += gbuf[g];
// 							hvalue += gbuf[g]*g;
// 						}
// 					}
// 					else
// 					{
// 						mcount += gbuf[g];
// 						mvalue += gbuf[g]*g;
// 					}
// 				}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 			if( mcount == 0)
// 				Gray_Avg2 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else
// 				Gray_Avg2 = mvalue/mcount;
// 			Gray_Total2 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 
// 			if( (Gray_Avg1-Gray_Avg2) < 10-theApp.MarkPkg.OutEdgeValue)
// 				continue;
// 			if((Gray_Avg1-Gray_Avg2) > theApp.MarkPkg.OutEdgeValue)
// 			{
// 				for( int k = box.left; k <= box.right; k++)	
// 				{
// 					if(pFrame1->bABoard)
// 					gbuf[pFrame1->Board.InspImg1[k +(i-3+Range)*IMAGE_X_SIZE_FINAL]]++;
// 					else
// 					gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i-3+Range)*IMAGE_X_SIZE_FINAL]]++;
// 				}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			breakpoint = FALSE;
// 
// 			for( g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 						break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{	lcount += gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 			for( g=255; g>(cutflag-1); g--)
// 			{
// 				tcount2 += gbuf[g];
// 				if(hcount < hRatioCount )
// 				{
// 					if( (hcount + gbuf[g]) > hRatioCount )
// 					{
// 						for( int c = 1; hcount < hRatioCount; c++)
// 						{
// 							hcount++;
// 							hvalue += g;
// 							if( hcount == (hRatioCount-1))
// 							{
// 								mcount += gbuf[g]-c;
// 								mvalue += (gbuf[g]-c)*g;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						hcount += gbuf[g];
// 						hvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					mcount += gbuf[g];
// 					mvalue += gbuf[g]*g;
// 				}
// 			}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 				if( mcount == 0)
// 					Gray_Avg3 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 				else
// 					Gray_Avg3 = mvalue/mcount;
// 				Gray_Total3 = 0;
// 				tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 				lvalue = mvalue = hvalue = 0;
// 				memset(gbuf, 0, sizeof(gbuf));
// 
// 				if((Gray_Avg1-Gray_Avg3) > theApp.MarkPkg.OutEdgeValue)
// 				{
// // 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// // 					pImgScrnView_FIN->CrossDraw(box.right-(box.Width()/2),i-1, 3, F_LIGHTGRAY);
// 				
// 				nEdge = i;	
// 				break;
// 				}
// 			}
// 		}
// 		}
// 		break;
// 	case 2:
// 		{
// 			
// 		for(int i = box.left; i <= box.right-2; i++)
// 		{
// 			int n =0;
// 			for( int j = box.top; j <= box.bottom; j++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[i +j*IMAGE_X_SIZE_FINAL]]++;
// 				else
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i +j*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			lRatioCount = (box.bottom-box.top)*lRatio;
// 			hRatioCount = (box.bottom-box.top)*hRatio;
// 			breakpoint = FALSE;
// 
// 			for( int g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 						break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{	
// 						lcount += gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 			for( g=255; g>(cutflag-1); g--)
// 			{
// 				tcount2 += gbuf[g];
// 				if(hcount < hRatioCount )
// 				{
// 					if( (hcount + gbuf[g]) > hRatioCount )
// 					{
// 						for( int c = 1; hcount < hRatioCount; c++)
// 						{
// 							hcount++;
// 							hvalue += g;
// 							if( hcount == (hRatioCount-1))
// 							{
// 								mcount += gbuf[g]-c;
// 								mvalue += (gbuf[g]-c)*g;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						hcount += gbuf[g];
// 						hvalue += gbuf[g]*g;
// 					}
// 				}
// 
// 				else
// 				{
// 					mcount += gbuf[g];
// 					mvalue += gbuf[g]*g;
// 				}
// 			}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 			if( mcount == 0)
// 				Gray_Avg1 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else
// 				Gray_Avg1 = mvalue/mcount;
// 			Gray_Total1 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 
// 			
// 			for( int k = box.top; k <= box.bottom; k++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[i+2+Range +k*IMAGE_X_SIZE_FINAL]]++;
// 				else
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i+2+Range +k*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			breakpoint = FALSE;
// 			
// 			for( g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 					break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{	
// 						lcount += gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 				for( g=255; g>(cutflag-1); g--)
// 				{
// 					tcount2 += gbuf[g];
// 					if(hcount < hRatioCount )
// 					{
// 						if( (hcount + gbuf[g]) > hRatioCount )
// 						{
// 							for( int c = 1; hcount < hRatioCount; c++)
// 							{
// 								hcount++;
// 								hvalue += g;
// 								if( hcount == (hRatioCount-1))
// 								{
// 									mcount += gbuf[g]-c;
// 									mvalue += (gbuf[g]-c)*g;
// 								}
// 							}
// 						}
// 						else
// 						{
// 							hcount += gbuf[g];
// 							hvalue += gbuf[g]*g;
// 						}
// 					}
// 					
// 					else
// 					{
// 						mcount += gbuf[g];
// 						mvalue += gbuf[g]*g;
// 					}
// 				}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 			
// 			if( mcount == 0)
// 				Gray_Avg2 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else
// 				Gray_Avg2 = mvalue/mcount;
// 			Gray_Total2 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 
// 			if( (Gray_Avg1-Gray_Avg2) < 10-theApp.MarkPkg.OutEdgeValue)
// 				continue;
// 			if((Gray_Avg1-Gray_Avg2) > theApp.MarkPkg.OutEdgeValue)
// 			{
// 				for( int k = box.top; k <= box.bottom; k++)	
// 				{
// 					if(pFrame1->bABoard)
// 					gbuf[pFrame1->Board.InspImg1[i+3+Range +k*IMAGE_X_SIZE_FINAL]]++;
// 					else
// 					gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][i+3+Range +k*IMAGE_X_SIZE_FINAL]]++;
// 				}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 				breakpoint = FALSE;
// 				
// 				for( g=0; g<255; g++)
// 				{
// 					if (breakpoint == TRUE)
// 						break;
// 					tcount1 += gbuf[g];
// 					if(lcount < lRatioCount )
// 					{
// 						if( (lcount + gbuf[g]) > lRatioCount )
// 						{
// 							for(int c=1; lcount < lRatioCount; c++)
// 							{
// 								lcount++;
// 								lvalue += g;
// 								if( lcount == (lRatioCount-1) )
// 								{
// 									cutflag = g;
// 									gbuf[g] -= c;
// 									breakpoint = TRUE;
// 									break;
// 								}
// 							}
// 						}
// 						else
// 						{	
// 							lcount += gbuf[g];
// 							lvalue += gbuf[g]*g;
// 						}
// 					}
// 					else
// 					{
// 						cutflag = g;
// 						break;
// 					}
// 				}
// 				if(cutflag < 256)
// 				{
// 					for( g=255; g>(cutflag-1); g--)
// 					{
// 						tcount2 += gbuf[g];
// 						if(hcount < hRatioCount )
// 						{
// 							if( (hcount + gbuf[g]) > hRatioCount )
// 							{
// 								for( int c = 1; hcount < hRatioCount; c++)
// 								{
// 									hcount++;
// 									hvalue += g;
// 									if( hcount == (hRatioCount-1))
// 									{
// 										mcount += gbuf[g]-c;
// 										mvalue += (gbuf[g]-c)*g;
// 									}
// 								}
// 							}
// 							else
// 							{
// 								hcount += gbuf[g];
// 								hvalue += gbuf[g]*g;
// 							}
// 						}
// 						
// 						else
// 						{
// 							mcount += gbuf[g];
// 							mvalue += gbuf[g]*g;
// 						}
// 					}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 				
// 				if( mcount == 0)
// 					Gray_Avg3 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 				else
// 					Gray_Avg3 = mvalue/mcount;
// 				Gray_Total3 = 0;
// 				tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 				lvalue = mvalue = hvalue = 0;
// 				memset(gbuf, 0, sizeof(gbuf));
// 
// 				if((Gray_Avg1-Gray_Avg3) > theApp.MarkPkg.OutEdgeValue)
// 				{
// // 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// // 					pImgScrnView_FIN->CrossDraw(i+2,box.bottom-(box.Height()/2), 3, F_LIGHTGRAY);
// 				
// 				nEdge = i;	
// 				break;
// 				}
// 			}
// 		}
// 		}
// 		break;
// 	case 3:
// 		{
// 		for(int i = box.top; i <= box.bottom-2; i++)
// 		{
// 			for( int j = box.left; j <= box.right; j++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[j +i*IMAGE_X_SIZE_FINAL]]++;
// 				else
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][j +i*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			lRatioCount = (box.right-box.left)*lRatio;
// 			hRatioCount = (box.right-box.left)*hRatio;
// 			breakpoint = FALSE;
// 
// 			for(int g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 						break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						lcount +=gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 			for( g=255; g>(cutflag-1); g--)
// 			{
// 				tcount2 += gbuf[g];
// 				if(hcount < hRatioCount )
// 				{
// 					if( (hcount + gbuf[g]) > hRatioCount )
// 					{
// 						for( int c = 1; hcount < hRatioCount; c++)
// 						{
// 							hcount++;
// 							hvalue += g;
// 							if( hcount == (hRatioCount-1))
// 							{
// 								mcount += gbuf[g]-c;
// 								mvalue += (gbuf[g]-c)*g;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						hcount += gbuf[g];
// 						hvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					mcount += gbuf[g];
// 					mvalue += gbuf[g]*g;
// 				}
// 			}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 			
// 			if( mcount == 0)
// 				Gray_Avg1 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else
// 				Gray_Avg1 = mvalue/mcount;
// 			Gray_Total1 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 			
// 			for( int k = box.left; k <= box.right; k++)	
// 			{
// 				if(pFrame1->bABoard)
// 				gbuf[pFrame1->Board.InspImg1[k +(i+2+Range)*IMAGE_X_SIZE_FINAL]]++;
// 				else
// 				gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i+2+Range)*IMAGE_X_SIZE_FINAL]]++;
// 			}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 			breakpoint = FALSE;
// 
// 			for( g=0; g<255; g++)
// 			{
// 				if (breakpoint == TRUE)
// 						break;
// 				tcount1 += gbuf[g];
// 				if(lcount < lRatioCount )
// 				{
// 					if( (lcount + gbuf[g]) > lRatioCount )
// 					{
// 						for(int c=1; lcount < lRatioCount; c++)
// 						{
// 							lcount++;
// 							lvalue += g;
// 							if( lcount == (lRatioCount-1) )
// 							{
// 								cutflag = g;
// 								gbuf[g] -= c;
// 								breakpoint = TRUE;
// 								break;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						lcount +=gbuf[g];
// 						lvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					cutflag = g;
// 					break;
// 				}
// 			}
// 			if(cutflag < 256)
// 			{
// 			for( g=255; g>(cutflag-1); g--)
// 			{
// 				tcount2 += gbuf[g];
// 				if(hcount < hRatioCount )
// 				{
// 					if( (hcount + gbuf[g]) > hRatioCount )
// 					{
// 						for( int c = 1; hcount < hRatioCount; c++)
// 						{
// 							hcount++;
// 							hvalue += g;
// 							if( hcount == (hRatioCount-1))
// 							{
// 								mcount += gbuf[g]-c;
// 								mvalue += (gbuf[g]-c)*g;
// 							}
// 						}
// 					}
// 					else
// 					{
// 						hcount += gbuf[g];
// 						hvalue += gbuf[g]*g;
// 					}
// 				}
// 				else
// 				{
// 					mcount += gbuf[g];
// 					mvalue += gbuf[g]*g;
// 				}
// 			}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 			
// 			if( mcount == 0)
// 				Gray_Avg2 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 			else
// 				Gray_Avg2 = mvalue/mcount;
// 			Gray_Total2 = 0;
// 			tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 			lvalue = mvalue = hvalue = 0;
// 			memset(gbuf, 0, sizeof(gbuf));
// 
// 			if( (Gray_Avg1-Gray_Avg2) < 10-theApp.MarkPkg.OutEdgeValue)
// 				continue;
// 			if((Gray_Avg1-Gray_Avg2) > theApp.MarkPkg.OutEdgeValue)
// 			{
// 				for( int k = box.left; k <= box.right; k++)	
// 				{
// 					if(pFrame1->bABoard)
// 					gbuf[pFrame1->Board.InspImg1[k +(i+3+Range)*IMAGE_X_SIZE_FINAL]]++;
// 					else
// 					gbuf[pFrame1->MBoard.InspImg[IT_FINAL_EDGE][k +(i+3+Range)*IMAGE_X_SIZE_FINAL]]++;
// 				}
// //--------------------------------------------------------------------------------------------------gbuf 분류
// 				breakpoint = FALSE;
// 				
// 				for( g=0; g<255; g++)
// 				{
// 					if (breakpoint == TRUE)
// 						break;
// 					tcount1 += gbuf[g];
// 					if(lcount < lRatioCount )
// 					{
// 						if( (lcount + gbuf[g]) > lRatioCount )
// 						{
// 							for(int c=1; lcount < lRatioCount; c++)
// 							{
// 								lcount++;
// 								lvalue += g;
// 								if( lcount == (lRatioCount-1) )
// 								{
// 									cutflag = g;
// 									gbuf[g] -= c;
// 									breakpoint = TRUE;
// 									break;
// 								}
// 							}
// 						}
// 						else
// 						{
// 							lcount +=gbuf[g];
// 							lvalue += gbuf[g]*g;
// 						}
// 					}
// 					else
// 					{
// 						cutflag = g;
// 						break;
// 					}
// 				}
// 				if(cutflag < 256)
// 				{
// 					for( g=255; g>(cutflag-1); g--)
// 					{
// 						tcount2 += gbuf[g];
// 						if(hcount < hRatioCount )
// 						{
// 							if( (hcount + gbuf[g]) > hRatioCount )
// 							{
// 								for( int c = 1; hcount < hRatioCount; c++)
// 								{
// 									hcount++;
// 									hvalue += g;
// 									if( hcount == (hRatioCount-1))
// 									{
// 										mcount += gbuf[g]-c;
// 										mvalue += (gbuf[g]-c)*g;
// 									}
// 								}
// 							}
// 							else
// 							{
// 								hcount += gbuf[g];
// 								hvalue += gbuf[g]*g;
// 							}
// 						}
// 						else
// 						{
// 							mcount += gbuf[g];
// 							mvalue += gbuf[g]*g;
// 						}
// 					}
// 			}
// //--------------------------------------------------------------------------------------------------------------------
// 				
// 				if( mcount == 0)
// 					Gray_Avg3 = (lvalue+mvalue+hvalue) / (lcount+mcount+hcount);
// 				else
// 					Gray_Avg3 = mvalue/mcount;
// 				Gray_Total3 = 0;
// 				tcount1 = tcount2 = mcount = lcount = hcount = 0;
// 				lvalue = mvalue = hvalue = 0;
// 				memset(gbuf, 0, sizeof(gbuf));
// 
// 				if((Gray_Avg1-Gray_Avg3) > theApp.MarkPkg.OutEdgeValue)
// 				{
// // 					if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
// // 					pImgScrnView_FIN->CrossDraw(box.right-(box.Width()/2),i+2, 3, F_LIGHTGRAY);
// 				
// 				nEdge = i;	
// 				break;
// 				}
// 			}
// 		}
// 		break;
// 		}
// 		}
// 
// 
// 	return nEdge;
// }

BOOL CInsp1::InspFinChipOut(CRect AlignRect)
{
	int x1,y1,dx,dy,j,lv=0,mv=0,hv=0;
	int nBoxsize = 16; 
	int nma = 0;
	CRect AlignRect2;
	float a, b;
	int ChipOutCount = 0;
	int RecentChip = 0;
 	CRect RealChipRect;
	int ChipOutFlag = 0;
	int RealChipout = 0;

	nma = theApp.MarkPkg.OutChipMargin;

	int ChipWidth = theApp.MarkPkg.OutChipWidth;
	int ChipHeight = theApp.MarkPkg.OutChipHeight;

// 	int sx = (LeftTop.x + LeftBottom.x)/2 -10;
// 	int sy = (LeftTop.y + RightTop.y)/2 -10;
// 	int widht = (RightTop.x + RightBottom.x)/2 - sx +20;
// 	int height = (LeftBottom.y + RightBottom.y)/2 - sy +20;
// 
// 	EImageBW8& Src = pFrame1->MarkProc.Obj.m_Image[2];
// 	EROIBW8 ROI(&Src, sx, sy, widht, height);
// 	int thres = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);
	//int thres = ImgAutoThreshold(&ROI, IMG_MAX_ENTROPY_THRESHOLD);
//--------------------------------------------------------------------- Left
	
// 	pImgScrnView_FIN->CrossDraw(LeftTop.x, LeftTop.y, 5, F_LIGHTBLUE);
// 	pImgScrnView_FIN->CrossDraw(RightTop.x, RightTop.y, 5, F_LIGHTBLUE);
// 	pImgScrnView_FIN->CrossDraw(LeftBottom.x, LeftBottom.y, 5, F_LIGHTBLUE);
// 	pImgScrnView_FIN->CrossDraw(RightBottom.x, RightBottom.y, 5, F_LIGHTBLUE);

	a = b = 0;
	AngleEq(&a, &b, LeftTop.x, LeftTop.y, LeftBottom.x , LeftBottom.y);
	x1 = LeftTop.x+nma;
	y1 = LeftTop.y+nma;
	dx = (AlignRect.right - AlignRect.left)-nma*2;
	dy = (AlignRect.bottom - AlignRect.top)-nma*2;
	RecentChip = -1;
	CRect ThresArea;

	ThresArea.left = LeftTop.x -40;
	ThresArea.top = LeftTop.y -50;
	ThresArea.right = LeftTop.x +40;
	ThresArea.bottom = LeftBottom.y +50;

		for( j=0; j<dy/5; j++)
		{
			if(j == 0 || a == 0)
			{
				AlignRect2.left = x1;
				AlignRect2.top = y1+j*5;
				AlignRect2.right = x1+20;
				AlignRect2.bottom = y1+10+j*5;

				if(AlignRect2.bottom > (LeftBottom.y-nma-1) || AlignRect2.top > (LeftBottom.y-nma-1) )
				{
					// 					AlignRect2.bottom = LeftBottom.y-nma;
					// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
					// 					Out_FindCrack(AlignRect2);
					continue;
				}

				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					if( (j!=0) && RecentChip == j-1 )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}

				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
			}
			else
			{
				
				AlignRect2.top = y1+j*5;
				AlignRect2.bottom = y1+10+j*5;

				AlignRect2.left = (LONG)((AlignRect2.top - b)/a +nma);
				AlignRect2.right = AlignRect2.left+20;

				if(AlignRect2.bottom > (LeftBottom.y-nma-1) || AlignRect2.top > (LeftBottom.y-nma-1) )
				{
// 					AlignRect2.bottom = LeftBottom.y-nma;
// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
// 					Out_FindCrack(AlignRect2);
					continue;
				}

				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					if( (RecentChip!=0) && RecentChip == j-1 )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}
					RecentChip=j;
					
				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
 			}
			if(ChipOutFlag == 2)
			{
				OBJINFO obj;
				//RealChipRect로 Blob 검사
				CEasyObject Obj;
				Obj.ImageTransfer(IT_FINAL_CRACK,IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL,pFrame1->MBoard.InspImg[IT_FINAL_CRACK]);
				Obj.FindChipOutObject(IT_FINAL_CRACK, RealChipRect.left, RealChipRect.top, RealChipRect.Width(), RealChipRect.Height(), IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 0, &obj, ThresArea );
				int objcnt = obj.Cnt;
				if(objcnt >0)
				{
					for(int i=0, j=0; j<objcnt; j++)
					{
						if( obj.width[j] > ChipHeight && obj.height[j] > ChipWidth)
						{
							if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
							pImgScrnView_FIN->BorderRect((short)(obj.cx[j]-obj.width[j]/2), (short)(obj.cy[j]-obj.height[j]/2), 
							(short)(obj.cx[j]+obj.width[j]/2), (short)(obj.cy[j]+obj.height[j]/2), F_MAGENTA);
							
							RealChipout++;
						}

					}
				}

				ChipOutFlag = 0;
			}
		}
//------------------------------------------------------------------------- Top
		a = b = 0;
		AngleEq(&a, &b, LeftTop.x, LeftTop.y, RightTop.x, RightTop.y);
		x1 = LeftTop.x+nma;
		y1 = LeftTop.y+nma;
		dx = (AlignRect.right - AlignRect.left)-nma*2;
		dy = (AlignRect.bottom - AlignRect.top)-nma*2;

		ThresArea.left = LeftTop.x -50;
		ThresArea.top = LeftTop.y -40;
		ThresArea.right = RightTop.x +50;
		ThresArea.bottom = LeftTop.y +40;

		RecentChip = -1;
		ChipOutFlag = 0;
		
		for( j=0; j<dx/5; j++)
		{
			if(j == 0 || a ==0 )
			{
				AlignRect2.left = x1+j*5;
				AlignRect2.top = y1;
				AlignRect2.right = x1+j*5 + 10;
				AlignRect2.bottom = y1 + 20;

				if( AlignRect2.left > (RightTop.x-nma-1) || AlignRect2.right > (RightTop.x-nma-1))
				{
					// 					AlignRect2.right = RightTop.x-nma;
					// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
					// 					Out_FindCrack(AlignRect2);
					continue;
				}
				
				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					if( j!=0 && RecentChip == j-1 )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}
					RecentChip=j;
					
				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
			}
			else
			{
				AlignRect2.left = x1+j*5;
				AlignRect2.right = x1+j*5+10;

				AlignRect2.top = (LONG)(a*AlignRect2.left+b+nma);
				AlignRect2.bottom = (LONG)(a*AlignRect2.left+b+20+nma);
				
				
				
				if( AlignRect2.left > (RightTop.x-nma-1) || AlignRect2.right > (RightTop.x-nma-1))
				{
// 					AlignRect2.right = RightTop.x-nma;
// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
// 					Out_FindCrack(AlignRect2);
					continue;
				}
				
				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					
					if( (RecentChip == j-1) )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}
					RecentChip = j;
					
				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
			}
			if(ChipOutFlag == 2)
			{
				OBJINFO obj;
				//RealChipRect로 Blob 검사
				CEasyObject Obj;
				Obj.ImageTransfer(IT_FINAL_CRACK, IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL,pFrame1->MBoard.InspImg[IT_FINAL_CRACK]);
				
				Obj.FindChipOutObject(IT_FINAL_CRACK, RealChipRect.left, RealChipRect.top, RealChipRect.Width(), RealChipRect.Height(), IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 0, &obj, ThresArea );
				int objcnt = obj.Cnt;
				if(objcnt >0)
				{
					for(int i=0, j=0; j<objcnt; j++)
					{
						if( obj.width[j] > ChipWidth  && obj.height[j] > ChipHeight )
						{
							if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
							pImgScrnView_FIN->BorderRect((short)(obj.cx[j]-obj.width[j]/2), (short)(obj.cy[j]-obj.height[j]/2), 
							(short)(obj.cx[j]+obj.width[j]/2), (short)(obj.cy[j]+obj.height[j]/2), F_MAGENTA);
							
							RealChipout++;
						}
						
					}
				}

				ChipOutFlag = 0;
			}
		}
//--------------------------------------------------------------------- Right
		a = b = 0;
		AngleEq(&a, &b, RightTop.x, RightTop.y, RightBottom.x , RightBottom.y);
		x1 = RightTop.x-nma;
		y1 = RightTop.y+nma;
		dx = (AlignRect.right - AlignRect.left)-nma*2;
		dy = (AlignRect.bottom - AlignRect.top)-nma*2;

		ThresArea.left = RightTop.x -40;
		ThresArea.top = RightTop.y -50;
		ThresArea.right = RightTop.x +40;
		ThresArea.bottom = RightBottom.y +50;

		RecentChip = -1;
		ChipOutFlag = 0;
		
		
		for( j=0; j<dy/5; j++)
		{
			if(j == 0 || a == 0)
			{
				AlignRect2.left = x1-20;
				AlignRect2.top = y1+j*5;
				AlignRect2.right = x1;
				AlignRect2.bottom = y1+10+j*5;

				if( AlignRect2.bottom > (RightBottom.y-nma-1) || AlignRect2.top > (RightBottom.y-nma-1) )
				{
					// 					AlignRect2.bottom = RightBottom.y-nma;
					// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
					// 					Out_FindCrack(AlignRect2);
					continue;
				}
				
				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					if( j!=0 && RecentChip == j-1 )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}
					RecentChip=j;
					
				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
			}
			else
			{
				
				AlignRect2.top = y1+j*5;
				AlignRect2.bottom = y1+10+j*5;
				
				AlignRect2.left = LONG((AlignRect2.top - b)/a -20 - nma);
				AlignRect2.right = AlignRect2.left+20;
				
				if( AlignRect2.bottom > (RightBottom.y-nma-1) || AlignRect2.top > (RightBottom.y-nma-1) )
				{
// 					AlignRect2.bottom = RightBottom.y-nma;
// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
// 					Out_FindCrack(AlignRect2);
					continue;
				}
				
				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					if( j!=0 && RecentChip == j-1 )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}
					RecentChip=j;
					
				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
 			}
			if(ChipOutFlag == 2)
			{
				OBJINFO obj;
				//RealChipRect로 Blob 검사
				CEasyObject Obj;
				Obj.ImageTransfer(IT_FINAL_CRACK,IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL,pFrame1->MBoard.InspImg[IT_FINAL_CRACK]);
				
				Obj.FindChipOutObject(IT_FINAL_CRACK, RealChipRect.left-30, RealChipRect.top, RealChipRect.Width(), RealChipRect.Height(), IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 0, &obj, ThresArea );
				int objcnt = obj.Cnt;
				if(objcnt >0)
				{
					for(int i=0, j=0; j<objcnt; j++)
					{
						if( obj.width[j] > ChipHeight && obj.height[j] > ChipWidth )
						{
							if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
							pImgScrnView_FIN->BorderRect((short)(obj.cx[j]-obj.width[j]/2), (short)(obj.cy[j]-obj.height[j]/2), 
							(short)(obj.cx[j]+obj.width[j]/2), (short)(obj.cy[j]+obj.height[j]/2), F_MAGENTA);
							
							RealChipout++;
						}
						
					}
				}

				ChipOutFlag = 0;
			}
		}
//------------------------------------------------------------------------- Bottom
		a = b = 0;
		AngleEq(&a, &b, LeftBottom.x, LeftBottom.y, RightBottom.x, RightBottom.y);
		x1 = LeftBottom.x+nma;
		y1 = LeftBottom.y-nma;
		dx = (AlignRect.right - AlignRect.left)-nma*2;
		dy = (AlignRect.bottom - AlignRect.top)-nma*2;

		ThresArea.left = LeftBottom.x -50;
		ThresArea.top = LeftBottom.y -40;
		ThresArea.right = RightBottom.x +50;
		ThresArea.bottom = LeftBottom.y +40;

		RecentChip = -1;
		ChipOutFlag = 0;
		
		for( j=0; j<dx/5; j++)
		{
			if(j == 0 || a ==0 )
			{
				AlignRect2.left = x1+j*5;
				AlignRect2.top = y1-20;
				AlignRect2.right = x1+j*5 + 10;
				AlignRect2.bottom = y1;

				if( AlignRect2.right > (RightBottom.x-nma-1) || AlignRect2.left > (RightBottom.x-nma-1) )
				{
					// 					AlignRect2.right = RightBottom.x-nma;
					// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
					// 					Out_FindCrack(AlignRect2);
					continue;
				}

				if(AlignRect2.left < 0 || AlignRect2.left > IMAGE_X_SIZE_FINAL || AlignRect2.right < 0 || AlignRect2.right > IMAGE_X_SIZE_FINAL ||
					AlignRect2.top < 0 || AlignRect2.top >IMAGE_Y_SIZE_FINAL || AlignRect2.bottom < 0 || AlignRect2.bottom > IMAGE_Y_SIZE_FINAL)
				   return FALSE;
				
				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					if( j!=0 && RecentChip == j-1 )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}
					RecentChip=j;
					
				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
			}
			else
			{
				AlignRect2.left = x1+j*5;
				AlignRect2.right = x1+j*5+10;
				
				AlignRect2.top = (LONG)(a*AlignRect2.left+b-20-nma);
				AlignRect2.bottom = (LONG)(a*AlignRect2.left+b-nma);
				
				
				
				if( AlignRect2.right > (RightBottom.x-nma-1) || AlignRect2.left > (RightBottom.x-nma-1) )
				{
// 					AlignRect2.right = RightBottom.x-nma;
// 					pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
// 					Out_FindCrack(AlignRect2);
					continue;
				}
				if(AlignRect2.left < 0 || AlignRect2.left > IMAGE_X_SIZE_FINAL || AlignRect2.right < 0 || AlignRect2.right > IMAGE_X_SIZE_FINAL ||
				   AlignRect2.top < 0 || AlignRect2.top >IMAGE_Y_SIZE_FINAL || AlignRect2.bottom < 0 || AlignRect2.bottom > IMAGE_Y_SIZE_FINAL)
				   return FALSE;

				//pImgScrnView_FIN->BorderRect( AlignRect2, F_LIGHTRED);
				if(Out_FindChipOut(AlignRect2))
				{
					ChipOutFlag = 1;
					ChipOutCount++;
					if( j!=0 && RecentChip == j-1 )
					{
						RealChipRect.right = AlignRect2.right;
					}
					else
					{
						RealChipRect = AlignRect2;
					}
					RecentChip=j;
					
				}
				else
				{
					if( ChipOutFlag == 1)
						ChipOutFlag =2;
				}
			}
			if(ChipOutFlag == 2)
			{
				OBJINFO obj;
				//RealChipRect로 Blob 검사
				CEasyObject Obj;
				Obj.ImageTransfer(IT_FINAL_CRACK,IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL,pFrame1->MBoard.InspImg[IT_FINAL_CRACK]);
				
				Obj.FindChipOutObject(IT_FINAL_CRACK, RealChipRect.left, RealChipRect.top, RealChipRect.Width(), RealChipRect.Height(), IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 0, &obj, ThresArea );
				int objcnt = obj.Cnt;
				if(objcnt >0)
				{
					for(int i=0, j=0; j<objcnt; j++)
					{
						if( obj.width[j] > ChipWidth && obj.height[j] > ChipHeight )
						{
							if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
							pImgScrnView_FIN->BorderRect((short)(obj.cx[j]-obj.width[j]/2), (short)(obj.cy[j]-obj.height[j]/2), 
							(short)(obj.cx[j]+obj.width[j]/2), (short)(obj.cy[j]+obj.height[j]/2), F_MAGENTA);
							
							RealChipout++;
						}
						
					}
				}

				ChipOutFlag = 0;
			}
		}
//--------------------------------------------------------------------------
	if( (RealChipout > 0) || (ChipOutCount > 100) )
		return TRUE;
	else
		return FALSE;

}

BOOL CInsp1::Out_FindChipOut(CRect AlignRect)
{
	
	int LowCount = 0;
	
	int dx = AlignRect.right - AlignRect.left;
	int dy = AlignRect.bottom - AlignRect.top;
	int ChipThres = theApp.MarkPkg.OutChipThres;
	int ChipRatio = theApp.MarkPkg.OutChipRatio;
	int LowCut = (int)(dx*dy*ChipRatio*0.01);
	
	
	if(AlignRect.left < 0 || AlignRect.left > IMAGE_X_SIZE_FINAL || AlignRect.right < 0 || AlignRect.right > IMAGE_X_SIZE_FINAL ||
		AlignRect.top < 0 || AlignRect.top > IMAGE_Y_SIZE_FINAL || AlignRect.bottom < 0 || AlignRect.bottom > IMAGE_Y_SIZE_FINAL  )
		return FALSE;
	
	for ( int i = AlignRect.left; i < AlignRect.right+1; i++)
	{
		for ( int j = AlignRect.top; j < AlignRect.bottom+1; j++)
		{
			if(pFrame1->MBoard.InspImg[IT_FINAL_CRACK][ i + j * IMAGE_X_SIZE_FINAL ] < ChipThres)		
				LowCount++;
		}
	}
	
	if(LowCount > LowCut)
	{
		if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
			pImgScrnView_FIN->BorderRect(AlignRect,F_SKY);
		
		return TRUE;
	}
	else
		return FALSE;
}

BOOL CInsp1::inspFinCrack(CRect AlignRect)
{
	OBJINFO obj;
	int CrackCount = 0;
	CRect Crackdisp;
	int sx, sy, ex, ey, width, height, i=0, j=0;
	int nma = 30;
	int total_gray = 0, nCount=0, LowCount=0;
	int th = 0;
	int gbuf[256];
	for(i =0; i<256; i++)
	{
		gbuf[i] =0;
	}
	
	int nDimen;
	int th_offset = 30;

	int MinWidht = theApp.MarkPkg.OutCrackMinWidth;
	int MinHeight = theApp.MarkPkg.OutCrackMinHeight;

	sx = AlignRect.left +nma;
	sy = AlignRect.top +nma;
	width = AlignRect.right - AlignRect.left - nma*2;
	height = AlignRect.bottom - AlignRect.top - nma*2;
	ex = AlignRect.right -nma;
	ey = AlignRect.bottom -nma;
	
	if(sx < 0 || sx > IMAGE_X_SIZE_FINAL || ex < 0 || ex > IMAGE_X_SIZE_FINAL ||
		sy < 0 || sy > IMAGE_Y_SIZE_FINAL || ey < 0 || ey > IMAGE_Y_SIZE_FINAL || 
		width < 0 || width > IMAGE_X_SIZE_FINAL || height < 0 || height > IMAGE_Y_SIZE_FINAL ||
		sx+width > IMAGE_X_SIZE_FINAL || sy+height >IMAGE_Y_SIZE_FINAL)
		return FALSE;
	
	
	
	nDimen = (ex- sx) * (ey - sy);
	
	for ( i = sx; i <ex; i++)
	{
		for ( j = sy; j < ey; j++)
		{
			gbuf[pFrame1->MBoard.InspImg[IT_FINAL_CRACK][ i + j * IMAGE_X_SIZE_FINAL ]]++;
		}
	}
	
	for ( i = 0; i<256; i++)
	{
		nCount += gbuf[i];
		if(nCount <= (int)(nDimen*0.1)) 
		{
			total_gray += (i*gbuf[i]);
			LowCount += gbuf[i];
		}
		else
			break;
	}
	
	
// 	if(total_gray!=0 && LowCount!=0)
// 		th = total_gray/LowCount - th_offset;
// 	else
// 		th = 180;

	th = theApp.MarkPkg.OutCrackThres;
	
	CEasyObject Obj;
	Obj.ImageTransfer(IT_FINAL_CRACK,IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL,pFrame1->MBoard.InspImg[IT_FINAL_CRACK]);

	Obj.FindCrackObject(IT_FINAL_CRACK, sx,sy, width, height, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, th, &obj );
	
	
	for( i=0; i<obj.Cnt; i++)
	{
		Crackdisp.left = (LONG)(obj.cx[i] - obj.width[i]/2);
		Crackdisp.top = (LONG)(obj.cy[i] - obj.height[i]/2);
		Crackdisp.right = (LONG)(obj.cx[i] + obj.width[i]/2);
		Crackdisp.bottom = (LONG)(obj.cy[i] + obj.height[i]/2);	
		
		if(obj.width[i]>MinWidht || obj.height[i]>MinHeight )
		{
			CrackCount++;

			if( (Crackdisp.left < 0) || (Crackdisp.top < 0) || (Crackdisp.right < 0) || (Crackdisp.bottom < 0) ||
				(Crackdisp.left > IMAGE_X_SIZE_FINAL) || (Crackdisp.top > IMAGE_Y_SIZE_FINAL) || (Crackdisp.right > IMAGE_X_SIZE_FINAL) || (Crackdisp.bottom > IMAGE_Y_SIZE_FINAL) )
			{
				CString temp;
				temp.Format("CrackDisp Error(%d, %d, %d, %d)", Crackdisp.left, Crackdisp.top, Crackdisp.right, Crackdisp.bottom);
				if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
					pImgScrnView_FIN->TextOut(200, 545, temp, F_LIGHTMAGENTA, F_LIGHTMAGENTA, 15);

				return TRUE;
			}

			if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
				pImgScrnView_FIN->BorderRect(Crackdisp,F_LIGHTMAGENTA);

		}
	}

	if(CrackCount > 0)
		return TRUE;
	else 
		return FALSE;
	
}

BOOL CInsp1::CheckDarkValue(CRect AlignRect)
{
	CRect CheckRect;
	CheckRect.left = (LONG)(AlignRect.left + (AlignRect.Width()*0.35));
	CheckRect.top = (LONG)(AlignRect.top + (AlignRect.Height()*0.35));
	CheckRect.right = (LONG)(AlignRect.right - (AlignRect.Width()*0.35));
	CheckRect.bottom = (LONG)(AlignRect.bottom - (AlignRect.Height()*0.35));
	
	int nTotalCount = CheckRect.Width() * CheckRect.Height(); 
	int nTotalGray = 0;
	int nAvgGray = 0;

	for(int w = CheckRect.left; w < CheckRect.right; w++)
	{
		for( int h = CheckRect.top; h < CheckRect.bottom; h++)	
		{
			nTotalGray += pFrame1->MBoard.InspImg[IT_FINAL_CRACK][w +h*IMAGE_X_SIZE_FINAL];
		}
	}

	nAvgGray = nTotalGray/nTotalCount;

	CString strMsg;
	strMsg.Format("GV = %d", nAvgGray);

	if(nAvgGray >= theApp.MarkPkg.OutChipPass)
	{
		if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
		{
			pImgScrnView_FIN->BorderRect(CheckRect, F_LIGHTGREEN);
			pImgScrnView_FIN->TextOut((short)CheckRect.left, (short)(CheckRect.bottom +10), strMsg, F_LIGHTGREEN, F_LIGHTGREEN, 10);
		}
		return FALSE;
	}
	else
	{
		if(pFrame1->AutoTeachDlg.m_bFinCrack == TRUE)
		{
			pImgScrnView_FIN->BorderRect(CheckRect, F_LIGHTRED);
			pImgScrnView_FIN->TextOut((short)CheckRect.left, (short)(CheckRect.bottom +10), strMsg, F_LIGHTRED, F_LIGHTRED, 10);
		}
		return TRUE;
	}
}

BOOL CInsp1::Out_EmptyPocketInspection(int col, int row)
{
	int	PitchX = theApp.MarkPkg.OutPkgPitchX;
	int	PitchY = theApp.MarkPkg.OutPkgPitchY;
	EImageBW8& Src = pFrame1->EFind.m_Image[0];


	//------------------------------------------------------------Empty Pocket Inspection
// 				CRect EmptyPocketTrack_Inv;
// 				EmptyPocketTrack_Inv.left = theApp.MarkPkg.EmptyPocketTrack.left;
// 				EmptyPocketTrack_Inv.top = theApp.MarkPkg.InUnitEdgeTrack.top + (theApp.MarkPkg.InUnitEdgeTrack.bottom - theApp.MarkPkg.EmptyPocketTrack.bottom);
// 				EmptyPocketTrack_Inv.right = theApp.MarkPkg.EmptyPocketTrack.right;
// 				EmptyPocketTrack_Inv.bottom = theApp.MarkPkg.InUnitEdgeTrack.top + (theApp.MarkPkg.InUnitEdgeTrack.bottom - theApp.MarkPkg.EmptyPocketTrack.top);

				CRect EPinsp;
				CRect disp_rect;
//				CRect EPinsp_Inv;
				
				if(m_Out_TestMode)
				{
					if(RestoreTest)
					{
// 						if(theApp.MarkPkg.bChkFinEdge ==FALSE)
// 						{
// 							EPinsp.left = theApp.MarkPkg.OutEmptyPocketTrack.left - (PitchX*col);
// 							EPinsp.top = theApp.MarkPkg.OutEmptyPocketTrack.top + (PitchY*row);
// 							EPinsp.right = theApp.MarkPkg.OutEmptyPocketTrack.right - (PitchX*col);
// 							EPinsp.bottom = theApp.MarkPkg.OutEmptyPocketTrack.bottom + (PitchY*row);							
// 							
// 							disp_rect.left = theApp.MarkPkg.UnitPitchTrack.left - (PitchX*col);
// 							disp_rect.top = theApp.MarkPkg.UnitPitchTrack.top + (PitchY*row);
// 							disp_rect.right = theApp.MarkPkg.UnitPitchTrack.right - (PitchX*col);
// 							disp_rect.bottom = theApp.MarkPkg.UnitPitchTrack.bottom + (PitchY*row);
// 						}
// 						else
// 						{
							EPinsp.left = theApp.MarkPkg.UnitPitchTrack.left + theApp.MarkPkg.nFinEmpLeftDist - (PitchX*col);
							EPinsp.top = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpTopDist + (PitchY*row);
							EPinsp.right = theApp.MarkPkg.UnitPitchTrack.right - theApp.MarkPkg.nFinEmpRightDist - (PitchX*col);
							EPinsp.bottom = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpBottomDist + (PitchY*row);	//Top, Bottom모두 BottomTrack기준 얼마나올라갔는지로 변경
							
							disp_rect.left = theApp.MarkPkg.UnitPitchTrack.left - (PitchX*col);
							disp_rect.top = theApp.MarkPkg.UnitPitchTrack.top + (PitchY*row);
							disp_rect.right = theApp.MarkPkg.UnitPitchTrack.right - (PitchX*col);
							disp_rect.bottom = theApp.MarkPkg.UnitPitchTrack.bottom + (PitchY*row);
//						}

					}
					else
					{
						EPinsp.left = theApp.MarkPkg.UnitPitchTrack.left + theApp.MarkPkg.nFinEmpLeftDist - (PitchX*col);
						EPinsp.top = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpTopDist + (PitchY*row);
						EPinsp.right = theApp.MarkPkg.UnitPitchTrack.right - theApp.MarkPkg.nFinEmpRightDist - (PitchX*col);
						EPinsp.bottom = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpBottomDist + (PitchY*row);
					
						disp_rect.left = theApp.MarkPkg.UnitPitchTrack.left - (PitchX*col);
						disp_rect.top = theApp.MarkPkg.UnitPitchTrack.top + (PitchY*row);
						disp_rect.right = theApp.MarkPkg.UnitPitchTrack.right - (PitchX*col);
						disp_rect.bottom = theApp.MarkPkg.UnitPitchTrack.bottom + (PitchY*row);
					}
				}
				else
				{
					if(theApp.MarkPkg.bChkFinEdge ==FALSE)
					{
						EPinsp.left = theApp.MarkPkg.UnitPitchTrack.left + theApp.MarkPkg.nFinEmpLeftDist - (PitchX*col);
						EPinsp.top = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpTopDist + (PitchY*row);
						EPinsp.right = theApp.MarkPkg.UnitPitchTrack.right - theApp.MarkPkg.nFinEmpRightDist - (PitchX*col);
						EPinsp.bottom = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpBottomDist + (PitchY*row);
						
						disp_rect.left = theApp.MarkPkg.UnitPitchTrack.left - (PitchX*col);
						disp_rect.top = theApp.MarkPkg.UnitPitchTrack.top + (PitchY*row);
						disp_rect.right = theApp.MarkPkg.UnitPitchTrack.right - (PitchX*col);
						disp_rect.bottom = theApp.MarkPkg.UnitPitchTrack.bottom + (PitchY*row);
					}
					else
					{
						EPinsp.left = theApp.MarkPkg.UnitPitchTrack.left + theApp.MarkPkg.nFinEmpLeftDist - (PitchX*col);
						EPinsp.top = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpTopDist + (PitchY*row);
						EPinsp.right = theApp.MarkPkg.UnitPitchTrack.right - theApp.MarkPkg.nFinEmpRightDist - (PitchX*col);
						EPinsp.bottom = theApp.MarkPkg.UnitPitchTrack.bottom - theApp.MarkPkg.nFinEmpBottomDist + (PitchY*row);

						disp_rect.left = theApp.MarkPkg.UnitPitchTrack.left - (PitchX*col);
						disp_rect.top = theApp.MarkPkg.UnitPitchTrack.top + (PitchY*row);
						disp_rect.right = theApp.MarkPkg.UnitPitchTrack.right - (PitchX*col);
						disp_rect.bottom = theApp.MarkPkg.UnitPitchTrack.bottom + (PitchY*row);
					}
				}

				//EPinsp 예외처리
				if(EPinsp.left > IMAGE_X_SIZE_FINAL || EPinsp.left < 0)
					return TRUE;
				if(EPinsp.right > IMAGE_X_SIZE_FINAL || EPinsp.right < 0)
					return TRUE;
				if(EPinsp.top > IMAGE_Y_SIZE_FINAL || EPinsp.top < 0)
					return TRUE;
				if(EPinsp.bottom > IMAGE_Y_SIZE_FINAL || EPinsp.bottom < 0)
					return TRUE;
				
				//EPinsp_inv (ocr 반전 검사 박스) 예외처리
// 				if(EPinsp_Inv.left > IMAGE_X_SIZE_PRE || EPinsp_Inv.left < 0)
// 					return TRUE;
// 				if(EPinsp_Inv.right > IMAGE_X_SIZE_PRE || EPinsp_Inv.right < 0)
// 					return TRUE;
// 				if(EPinsp_Inv.top > IMAGE_Y_SIZE_PRE || EPinsp_Inv.top < 0)
// 					return TRUE;
// 				if(EPinsp_Inv.bottom > IMAGE_Y_SIZE_PRE || EPinsp_Inv.bottom < 0)
//					return TRUE;

				//disp_rect 예외처리
				if(disp_rect.left > IMAGE_X_SIZE_FINAL || disp_rect.left < 0)
					return TRUE;
				if(disp_rect.right > IMAGE_X_SIZE_FINAL || disp_rect.right < 0)
					return TRUE;
				if(disp_rect.top > IMAGE_Y_SIZE_FINAL || disp_rect.top < 0)
					return TRUE;
				if(disp_rect.bottom > IMAGE_Y_SIZE_FINAL || disp_rect.bottom < 0)
					return TRUE;
				
				int Gray_Total = 0;
				//int Gray_Total2 = 0;
				int Gray_Count = (EPinsp.right - EPinsp.left) * (EPinsp.bottom - EPinsp.top);
				//int Gray_Count2 = (EPinsp_Inv.right - EPinsp_Inv.left) * (EPinsp_Inv.bottom - EPinsp_Inv.top);
				int T_Gray_Count = 0;
				//int T_Gray_Count2 = 0;
			
				int gv[256];
				memset(gv, 0, sizeof(gv));
				for(int w = EPinsp.left; w < EPinsp.right; w++)
				{
					for( int h = EPinsp.top; h < EPinsp.bottom; h++)	
					{
						gv[pFrame1->MBoard.InspImg[IT_FINAL][w +h*IMAGE_X_SIZE_FINAL]]++;
					}
				}

				int cnt = 0;
				int TotalGv = 0;
				int avgGv = 0;
				int efCnt = (int)(EPinsp.Width()*EPinsp.Height()*0.2);
				for(int w = 255; w>=0; w--)
				{
					if( cnt < efCnt )
					{
						if( (cnt + gv[w]) > efCnt)
						{
							TotalGv += w*(efCnt - cnt);
							cnt +=efCnt - cnt;
						}
						else
						{
							TotalGv += w*gv[w];
							cnt += gv[w];
						}
					}
					else
					{
						if((TotalGv==0)||(cnt==0))
							return FALSE;
						
						avgGv = TotalGv/cnt;
						break;
					}
					
				}
				
				int nThres = 0;
				if(avgGv < theApp.MarkPkg.OutEmptyPocketValue)	
					nThres = theApp.MarkPkg.OutEmptyPocketValue;
				else
					nThres = avgGv;
				
				if( pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					pImgScrnView_FIN->BorderRect(EPinsp, F_LIGHTBLUE);
				
				BYTE* TempInspImg =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
				OBJINFO objinfo;
				int EFObject = 0;
				int OBLimit = 0;
				
				if(theApp.MarkPkg.nFinEmptyCount > 10)
					OBLimit = 5;
				else
					OBLimit = theApp.MarkPkg.nFinEmptyCount;
				
				memcpy(TempInspImg, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
			
				CEasyObject Obj;
				int ObjCnt = Obj.FinEmpRegionChain(TempInspImg, NULL, EPinsp.left, EPinsp.top, EPinsp.Width(), EPinsp.Height(), 
					IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, nThres, &objinfo);
				if(TempInspImg != NULL)
				{
					delete[] TempInspImg;
					TempInspImg =NULL;
				}
				
				if(ObjCnt < 0 || ObjCnt > 200)
					return TRUE;
				
				for(int i=0, j=0; j<ObjCnt; j++)
				{
					if(ObjCnt <= 0)
					{
						EFObject = 0;
						break;
					}

					if( pFrame1->nFontType == 2 )  // Apple Font : Small Font
					{
						if( theApp.MarkPkg.nMarkRotate == 90 || theApp.MarkPkg.nMarkRotate == 270)
						{
							if( (objinfo.width[j] > 25) && (objinfo.height[j] > 12) && (objinfo.width[j] < 60) && (objinfo.height[j] < 42) )
							{
								EFObject++;
							}
						}
						else
						{
							if( (objinfo.width[j] > 12) && (objinfo.height[j] > 25) && (objinfo.width[j] < 42) && (objinfo.height[j] < 60) )
							{
								EFObject++;
							}
						}
					}
					else // else : Old/New Font Type
					{
						if( theApp.MarkPkg.nMarkRotate == 90 || theApp.MarkPkg.nMarkRotate == 270 )
						{
							if( (objinfo.width[j] > 25) && (objinfo.height[j] > 8) && (objinfo.width[j] < 78) && (objinfo.height[j] < 78) )
							{
								EFObject++;
							}
						}
						else
						{
							if( (objinfo.width[j] > 8) && (objinfo.height[j] > 25) && (objinfo.width[j] < 78) && (objinfo.height[j] < 78) )
							{
								EFObject++;
							}
						}		
					}
				}
		
				if( EFObject >= OBLimit )
				{
						if( pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE )
						{
							CString EPStr;
							EPStr.Format("Exist Pocket %d", EFObject);
							pImgScrnView_FIN->TextOut( (short)(disp_rect.left+50), (short)(disp_rect.top-50), EPStr, F_LIGHTGREEN, F_LIGHTGREEN, 15);
							EPStr.Format("%d", nThres);
							pImgScrnView_FIN->TextOut((short)(EPinsp.right+1), (short)EPinsp.top, EPStr, F_LIGHTGRAY, F_LIGHTGRAY, 7);
							
						}
						return FALSE;
				}
				else
				{
					if( pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE )
					{
						CString EPStr;
						EPStr.Format("Empty Pocket %d", EFObject);
						pImgScrnView_FIN->TextOut((short)(disp_rect.left+50), (short)(disp_rect.top-50), EPStr, F_LIGHTRED, F_LIGHTRED, 15);
						EPStr.Format("%d", nThres);
						pImgScrnView_FIN->TextOut( (short)(EPinsp.right+1), (short)EPinsp.top, EPStr, F_LIGHTGRAY, F_LIGHTGRAY, 7);
					}
					return TRUE;
				}
}