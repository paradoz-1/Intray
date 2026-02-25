// EasyFind.cpp : implementation file
//

#include "stdafx.h"
#include "hits.h"
#pragma pack(push, 8)
#include "EasyFind.h"
#pragma pack(pop, 8)
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEasyFind
#define USE_MATCH 

CEasyFind::CEasyFind()
{
	ESetTraceMode(E_TRACE_SILENT);

	m_Find = NULL;
}

CEasyFind::~CEasyFind()
{
	//for ( int i=0 ; i < 1; i++)
	//{
	//	for (int j=0 ; j<2; j++)
	//	{
	//		delete []m_Find[i][j];
	//	}
	//}
/*
	for( int i = 0; i< 2; i++)
	{
		delete[] m_Find[i];
	}

	delete [] m_Find;*/
	//for( int i=0 ; i<2 ; i++ )
	//{
	//	for( int x = 0 ; x<2 ; x++ )
	//	{
	//		delete &m_Find[i][x];
	//	}
	//}
/*	delete[] m_Find;

	for( i = 0 ; i<2; i++ )
		delete[] m_Find[i];

	m_Find = NULL;
*/ 
//	free(m_Find);

}


BEGIN_MESSAGE_MAP(CEasyFind, CWnd)
	//{{AFX_MSG_MAP(CEasyFind)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


void CEasyFind::ImageTransfer(int Cam,int ImgSizeX,int ImgSizeY, BYTE *Img)
{
	m_Image[Cam].SetImagePtr(ImgSizeX, ImgSizeY, Img, 0);
//	m_Image[Cam].Save("c:\\Imgtransfer.bmp",E_FILE_FORMAT_AUTO);	//dihans_지울것
}


void CEasyFind:: MakeModelArray_Inlet(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize)
{
	/*
	if((x < 0) || (x > ImgXsize)) x =1;
	if((y < 0) || (y > ImgYsize)) y =1;
	*/

	if( (x < 0) || (x + dx > ImgXsize - 1 ) || (y < 0) || (y + dy > ImgYsize - 1) || 
		(x + dx < 0) || (y + dy < 0) || CamNo < 0 || CamNo >= 2 || ModelNo < 0 || ModelNo >= 20 )
	{
		CString strMsg;
		strMsg.Format("[Error] MakeModelArray ROI : Inlet - (Model%d)%d,%d,%d,%d", ModelNo,x,y,x+dx,y+dy);
		pFrame1->WriteLog(strMsg);
		return;
	}


	ESetTraceMode(E_TRACE_SILENT);
	
	EImageBW8& Src =m_Image[CamNo];
	EROIBW8 ROI(&Src, x, y, dx, dy);

#ifdef USE_MATCH
	//if(CamNo==0 && (ModelNo ==0 || ModelNo ==1))
	//    m_Match[CamNo][ModelNo].SetDontCareThreshold(60);
// 	m_Match[CamNo][ModelNo].SetFilteringMode(MCH_UNIFORM);
// 	m_Match[CamNo][ModelNo].SetMinReducedArea(64);

	m_Match[CamNo][ModelNo].SetMinReducedArea(64);

	EMatch &Match = m_Match[CamNo][ModelNo];

//	Match.SetFilteringMode(MCH_LOWPASS);

	//dihans_131116 , Match MakeModelArray , 수정
	Match.LearnPattern(&ROI);

	if( CamNo == CN_FINAL && ModelNo == 0 )
	{	
		/*
		CString strMsg;
		strMsg.Format("[PGM] Model Area : %d, %d, %d, %d",x,y,dx,dy);
		OutputDebugString(strMsg);
		Src.Save("c:\\hitvwork\\last-src.bmp",E_FILE_FORMAT_AUTO);
		strMsg.Format("c:\\hitvwork\\last-roi.bmp",E_FILE_FORMAT_AUTO);
		ROI.Save(strMsg,E_FILE_FORMAT_AUTO);
		Match.Save("c:\\hitvwork\\last.mch");
		*/
	}


	//m_Match[CamNo][ModelNo].LearnPattern(&ROI);

#else
	if( CamNo > CN_PRE || CamNo < CN_FINAL || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
	EFind Find = m_Find[CamNo][ModelNo];
	
	Find.Learn(&ROI);
	
	if (EFailure()) 
	{
		//AfxMessageBox(" EasyFind Learn error");
		return;
	}

#endif
}

void CEasyFind:: MakeModelArray_Outlet(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize)
{
	/*
	if((x < 0) || (x > ImgXsize)) x =1;
	if((y < 0) || (y > ImgYsize)) y =1;
	*/

	if( (x < 0) || (x + dx > ImgXsize - 1 ) || (y < 0) || (y + dy > ImgYsize - 1) || 
		(x + dx < 0) || (y + dy < 0) || CamNo < 0 || CamNo >= 2 || ModelNo < 0 || ModelNo >= 20 )
	{
		CString strMsg;
		strMsg.Format("[Error] MakeModelArray ROI : Outlet - (Model%d)%d,%d,%d,%d", ModelNo,x,y,x+dx,y+dy);
		pFrame1->WriteLog(strMsg);
		return;
	}


	ESetTraceMode(E_TRACE_SILENT);
	
	EImageBW8& Src =m_Image[CamNo];
	EROIBW8 ROI(&Src, x, y, dx, dy);

#ifdef USE_MATCH
	//if(CamNo==0 && (ModelNo ==0 || ModelNo ==1))
	//    m_Match[CamNo][ModelNo].SetDontCareThreshold(60);
// 	m_Match[CamNo][ModelNo].SetFilteringMode(MCH_UNIFORM);
// 	m_Match[CamNo][ModelNo].SetMinReducedArea(64);

	EMatch &Match = m_Match[CamNo][ModelNo];

//	Match.SetFilteringMode(MCH_LOWPASS);

	//dihans_131116 , Match MakeModelArray , 수정
	Match.LearnPattern(&ROI);

	if( CamNo == CN_FINAL && ModelNo == 0 )
	{	
		/*
		CString strMsg;
		strMsg.Format("[PGM] Model Area : %d, %d, %d, %d",x,y,dx,dy);
		OutputDebugString(strMsg);
		Src.Save("c:\\hitvwork\\last-src.bmp",E_FILE_FORMAT_AUTO);
		strMsg.Format("c:\\hitvwork\\last-roi.bmp",E_FILE_FORMAT_AUTO);
		ROI.Save(strMsg,E_FILE_FORMAT_AUTO);
		Match.Save("c:\\hitvwork\\last.mch");
		*/
	}


	//m_Match[CamNo][ModelNo].LearnPattern(&ROI);

#else
	if( CN_FINAL > 2 || CN_PRE < 0 || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
	EFind Find = m_Find[CamNo][ModelNo];
	
	Find.Learn(&ROI);
	
	if (EFailure()) 
	{
		//AfxMessageBox(" EasyFind Learn error");
		return;
	}

#endif
}

void CEasyFind::FindModelArray_Inlet(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle)
{
   	char buf[100];
	double x =0.0, y =0.0, Score =0.0;     
	int sx =0, sy =0, ddx =0, ddy =0;
	
	m_ResultX[CamNo][ModelNo]     =0.0;	
	m_ResultY[CamNo][ModelNo]     =0.0;
	m_ResultScore[CamNo][ModelNo] =0.0;
	
	sx	= x1 - AliMaginX;
	sy	= y1 - AliMaginY;
	ddx = dx + (AliMaginX*2);
	ddy = dy + (AliMaginY*2);

	//dihans_150801 , 영역 체크 추가
	if( FALSE == IsValidArea_Inlet(CamNo,sx,sy,sx+ddx,sy+ddy) )
	{
		///////:: Mornitoring :: 250527 kms
		CString strMsg;
		strMsg.Format(_T("[ CEasyFind::IsValidArea ] IsValidArea Size Over [ Inlet = %d,%d,%d,%d]"), sx, sy, sx+ddx, sy+ddy);
		pFrame1->WriteLog(strMsg);
		return;
	}

	if( ModelNo >= 21 )
	{
		return;
	}
	
	if( sx < 1 )    sx = 1;
    if( sy < 1 )    sy = 1;
	if( (sx+ddx) > ImgXsize )    ddx = ImgXsize-sx-1;
	if( (sy+ddy) > ImgYsize )    ddy = ImgYsize-sy-1;
	
	ESetTraceMode(E_TRACE_SILENT);	
	EImageBW8& Src = m_Image[CamNo];

	if( ddx <= 0 ) ddx = 100; 
	if( ddy <= 0 ) ddy = 100;

	box		boxDraw;
	boxDraw.x1 = sx;
	boxDraw.x2 = sx + ddx;
	boxDraw.y1 = sy;
	boxDraw.y2 = sy + ddy;
//	pImgScrnView_FIN->BorderRect(boxDraw, F_ORANGE);

	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);

	/*
	Src.Save("d:\\org.bmp",E_FILE_FORMAT_AUTO);
	ROI.Save("d:\\roi.bmp",E_FILE_FORMAT_AUTO);
	if( CamNo == CN_FINAL )
	{
		//if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		//	pImgScrnView_FIN->BorderRect(sx, sy, sx+ddx, sy+ddy, F_YELLOW);
	}
	else if(CamNo == CN_PRE) 
	{		
		//if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		//	//pImgScrnView_PRE->BorderRect(sx, sy, sx+ddx, sy+ddy, F_LIGHTGREEN); // 251014 :: kms
	}
	*/
	
	
#ifdef USE_MATCH

	m_Match[CamNo][ModelNo].SetContrastMode(MCH_CONTRAST_NORMAL);		//(MCH_CONTRAST_ANY);			// MCH_CONTRAST_NORMAL
	m_Match[CamNo][ModelNo].SetCorrelationMode(E_MATCH_NORMALIZED);		//E_MATCH_NORMALIZED); 	
	m_Match[CamNo][ModelNo].SetInterpolate(TRUE);						// Subpixel Matching
	m_Match[CamNo][ModelNo].SetMinScore(0.2f);							// 허용되는 Matching Score
	m_Match[CamNo][ModelNo].SetMinAngle(-Angle);						// 허용 각도 
	m_Match[CamNo][ModelNo].SetMaxAngle(Angle);							// 허용 각도

	int nInitNum = 3;
	if(ModelNo == 2)   // angle  구하는 match 
	{
		m_Match[CamNo][ModelNo].SetMaxInitialPositions(0);					// Matching Ratio를 향상 시킨다.(검사 시간은 증가)
		m_Match[CamNo][ModelNo].SetMinScale((FLOAT32)(90.00f / 100));    // size 적용 
		m_Match[CamNo][ModelNo].SetMaxScale((FLOAT32)(110.00f / 100));
	}
	else
	{
		m_Match[CamNo][ModelNo].SetMaxInitialPositions(0);					// Matching Ratio를 향상 시킨다.(검사 시간은 증가)
	}

	m_Match[CamNo][ModelNo].SetMaxPositions(nInitNum);
	m_Match[CamNo][ModelNo].Match(&ROI);
   
	double dlScore = 0.f;
	double dlPosX = 0.f;
	double dlPosY = 0.f;
	double dlAngle = 0.f;
	int nPosition = 0;
	double dlTempScore = 0.f;
	EMatchPosition* ePosition;

	int nNum = m_Match[CamNo][ModelNo].GetNumPositions();
	//for(int i = 0; i < nInitNum; i++)
	for(int i = 0; i < nNum; i++)
	{
		ePosition = m_Match[CamNo][ModelNo].GetPosition(i);
		dlTempScore = (double)(ePosition->m_f32Score * 100.0f);	
		if(dlScore <= dlTempScore)
		{
			dlScore = dlTempScore;
			dlPosX = ePosition->m_f32CenterX + sx;
			dlPosY = ePosition->m_f32CenterY + sy;
			dlAngle = ePosition->m_f32Angle;
		}
	}

//	if( dlScore > 4. )
//	{
//		ROI.Save(_T("D:\\ROI.bmp"));
//
//		
//		EGenericROI* eRoi;
//		EImageBW8 eImg;
//		eRoi = m_Match[CamNo][ModelNo].CreatePatternCopy();
//
//		int nWidth = eRoi->GetWidth();
//		int nHeight = eRoi->GetHeight();
//		eImg.SetSize(nWidth,nHeight);
//		eImg.SetImagePtr(eRoi->GetImagePtr(0,0));
//		eImg.Save("D:\\match.bmp",E_FILE_FORMAT_AUTO);
//	}

	m_ResultScore[CamNo][ModelNo]	= dlScore;	//(double)(m_MatchPos[CamNo][ModelNo]->m_f32Score * 100.0f);	
	m_ResultX[CamNo][ModelNo]		= dlPosX;	//(double)(m_MatchPos[CamNo][ModelNo]->m_f32CenterX + sx);
	m_ResultY[CamNo][ModelNo]		= dlPosY;	//(double)(m_MatchPos[CamNo][ModelNo]->m_f32CenterY + sy);
	m_ResultAngle[CamNo][ModelNo]	= dlAngle;	//(double)m_MatchPos[CamNo][ModelNo]->m_f32Angle; 

	
	if( ModelNo == 1 ) // Drawing center of the Teach model with a yellow Cross. else Green
		pImgScrnView_PRE->CrossDraw( (short)((short)dlPosX+0.5), (short)((short)dlPosY+0.5), 10, F_YELLOW);	
	else
		pImgScrnView_PRE->CrossDraw( (short)((short)dlPosX+0.5), (short)((short)dlPosY+0.5), 10, F_LIGHTGREEN);	
	
#else
//	EFind &Find = *m_Find[CamNo][ModelNo];
	if( CamNo >= 2 || CamNo < 0 || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
	EFind &Find = m_Find[CamNo][ModelNo];

	if( !Find.GetLearnt() )
	{
		return;
	}

	Find.SetContrastMode(FND_CONTRAST_ANY);
	Find.SetAngleTolerance(4.f);
	Find.SetScaleTolerance(0.06f);
	Find.SetInterpolate(true);
	Find.SetMinScore(0.6f);

	Find.Find(&ROI);

	ResultScore[CamNo][ModelNo] = Find.GetScore() *100.0;
	if(ResultScore[CamNo][ModelNo] == -100.0)    
		ResultScore[CamNo][ModelNo] = 0.0;	
	ResultX[CamNo][ModelNo] = Find.GetCenterX();
	ResultY[CamNo][ModelNo] = Find.GetCenterY();
	
#endif
	if( CamNo == CN_PRE )
	{
		if( theApp.MarkPkg.ChkPin1Insp )
		{
			pImgScrnView_PRE->BorderRect( (short)((m_ResultX[CamNo][ModelNo] - dx/2) + 0.5), (short)((m_ResultY[CamNo][ModelNo] - dy/2) + 0.5),
									   (short)((m_ResultX[CamNo][ModelNo] + dx/2) + 0.5), (short)((m_ResultY[CamNo][ModelNo] + dy/2) + 0.5), 
										F_LIGHTGREEN);	

			pImgScrnView_PRE->CrossDraw((short)(m_ResultX[CamNo][ModelNo] +0.5), (short)(m_ResultY[CamNo][ModelNo] +0.5), 10, F_LIGHTGREEN);
			sprintf_s(buf, "%.f",m_ResultScore[CamNo][ModelNo]);

			if( m_ResultScore[CamNo][ModelNo] < theApp.MarkPkg.Pin1AcceptRaio )
				pImgScrnView_PRE->TextOut(	(short)(m_ResultX[CamNo][ModelNo]-30), (short)(m_ResultY[CamNo][ModelNo]-35), 
									buf, F_LIGHTRED, F_LIGHTRED, 15);
			else
				pImgScrnView_PRE->TextOut(	(short)(m_ResultX[CamNo][ModelNo]-30), (short)(m_ResultY[CamNo][ModelNo]-35), 
									buf, F_LIGHTGREEN, F_LIGHTGREEN, 15);
		}
	}
}

void CEasyFind::FindModelArray_Outlet(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle)
{
   	char buf[100];
	double x =0.0, y =0.0, Score =0.0;     
	int sx =0, sy =0, ddx =0, ddy =0;
	
	m_ResultX[CamNo][ModelNo]     =0.0;	
	m_ResultY[CamNo][ModelNo]     =0.0;
	m_ResultScore[CamNo][ModelNo] =0.0;
	
	sx	= x1 - AliMaginX;
	sy	= y1 - AliMaginY;
	ddx = dx + (AliMaginX*2);
	ddy = dy + (AliMaginY*2);

	//dihans_150801 , 영역 체크 추가
	if( FALSE == IsValidArea_Outlet(CamNo,sx,sy,sx+ddx,sy+ddy) )
	{
		///////:: Mornitoring :: 250527 kms
		CString strMsg;
		strMsg.Format(_T("[ CEasyFind::IsValidArea ] IsValidArea Size Over [ Outlet = %d,%d,%d,%d]"),  sx, sy, sx+ddx, sy+ddy);
		pFrame1->WriteLog(strMsg);
		return;
	}

	if( ModelNo >= 21 )
	{
		return;
	}
	
	if( sx < 1 )    sx = 1;
    if( sy < 1 )    sy = 1;
	if( (sx+ddx) > ImgXsize )    ddx = ImgXsize-sx-1;
	if( (sy+ddy) > ImgYsize )    ddy = ImgYsize-sy-1;
	
	ESetTraceMode(E_TRACE_SILENT);	
	EImageBW8& Src = m_Image[CamNo];

	if( ddx <= 0 ) ddx = 100; 
	if( ddy <= 0 ) ddy = 100;

	box		boxDraw;
	boxDraw.x1 = sx;
	boxDraw.x2 = sx + ddx;
	boxDraw.y1 = sy;
	boxDraw.y2 = sy + ddy;
//	pImgScrnView_FIN->BorderRect(boxDraw, F_ORANGE);

	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	/*
	Src.Save("d:\\org.bmp",E_FILE_FORMAT_AUTO);
	ROI.Save("d:\\roi.bmp",E_FILE_FORMAT_AUTO);
	if( CamNo == MARK )
	{
		//if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		//	pImgScrnView_FIN->BorderRect(sx, sy, sx+ddx, sy+ddy, F_YELLOW);
	}
	else if(CamNo == INLET) 
	{		
		//if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		//	//pImgScrnView_PRE->BorderRect(sx, sy, sx+ddx, sy+ddy, F_LIGHTGREEN); // 251014 :: kms
	}
	*/
	
	
#ifdef USE_MATCH

	m_Match[CamNo][ModelNo].SetContrastMode(MCH_CONTRAST_NORMAL);		// (MCH_CONTRAST_ANY);			// MCH_CONTRAST_NORMAL
	m_Match[CamNo][ModelNo].SetCorrelationMode(E_MATCH_NORMALIZED);		// E_MATCH_NORMALIZED); 	
	m_Match[CamNo][ModelNo].SetInterpolate(TRUE);						// Subpixel Matching
	m_Match[CamNo][ModelNo].SetMinScore(0.2f);							// 허용되는 Matching Score
	m_Match[CamNo][ModelNo].SetMinAngle(-Angle);						// 허용 각도 
	m_Match[CamNo][ModelNo].SetMaxAngle(Angle);							// 허용 각도

	int nInitNum = 3;
	if(ModelNo == 2)   // angle  구하는 match 
	{
		m_Match[CamNo][ModelNo].SetMaxInitialPositions(0);					// Matching Ratio를 향상 시킨다.(검사 시간은 증가)
		m_Match[CamNo][ModelNo].SetMinScale((FLOAT32)(90.00f / 100));    // size 적용 
		m_Match[CamNo][ModelNo].SetMaxScale((FLOAT32)(110.00f / 100));
	}
	else
	{
		m_Match[CamNo][ModelNo].SetMaxInitialPositions(0);					// Matching Ratio를 향상 시킨다.(검사 시간은 증가)
	}

	m_Match[CamNo][ModelNo].SetMaxPositions(nInitNum);
	m_Match[CamNo][ModelNo].Match(&ROI);
   
	double dlScore = 0.f;
	double dlPosX = 0.f;
	double dlPosY = 0.f;
	double dlAngle = 0.f;
	int nPosition = 0;
	double dlTempScore = 0.f;
	EMatchPosition* ePosition;

	int nNum = m_Match[CamNo][ModelNo].GetNumPositions();
	//for(int i = 0; i < nInitNum; i++)
	for(int i = 0; i < nNum; i++)
	{
		ePosition = m_Match[CamNo][ModelNo].GetPosition(i);
		dlTempScore = (double)(ePosition->m_f32Score * 100.0f);	
		if(dlScore <= dlTempScore)
		{
			dlScore = dlTempScore;
			dlPosX = ePosition->m_f32CenterX + sx;
			dlPosY = ePosition->m_f32CenterY + sy;
			dlAngle = ePosition->m_f32Angle;
		}
	}

//	if( dlScore > 4. )
//	{
//		ROI.Save(_T("D:\\ROI.bmp"));
//
//		
//		EGenericROI* eRoi;
//		EImageBW8 eImg;
//		eRoi = m_Match[CamNo][ModelNo].CreatePatternCopy();
//
//		int nWidth = eRoi->GetWidth();
//		int nHeight = eRoi->GetHeight();
//		eImg.SetSize(nWidth,nHeight);
//		eImg.SetImagePtr(eRoi->GetImagePtr(0,0));
//		eImg.Save("D:\\match.bmp",E_FILE_FORMAT_AUTO);
//	}

	m_ResultScore[CamNo][ModelNo]	= dlScore;//(double)(m_MatchPos[CamNo][ModelNo]->m_f32Score * 100.0f);	
	m_ResultX[CamNo][ModelNo]		= dlPosX;//(double)(m_MatchPos[CamNo][ModelNo]->m_f32CenterX + sx);
	m_ResultY[CamNo][ModelNo]		= dlPosY;//(double)(m_MatchPos[CamNo][ModelNo]->m_f32CenterY + sy);
	m_ResultAngle[CamNo][ModelNo]	= dlAngle;//(double)m_MatchPos[CamNo][ModelNo]->m_f32Angle; 

	//Outlet
	pImgScrnView_FIN->CrossDraw( (short)((short)dlPosX+0.5), (short)((short)dlPosY+0.5), 10, F_LIGHTGREEN);	
	
#else
//	EFind &Find = *m_Find[CamNo][ModelNo];
	if( CamNo >= 2 || CamNo < 0 || ModelNo >= 2 || ModelNo < 0 )
		ASSERT(FALSE);
	EFind &Find = m_Find[CamNo][ModelNo];

	if( !Find.GetLearnt() )
	{
		m_Cs.Unlock();
		return;
	}

	Find.SetContrastMode(FND_CONTRAST_ANY);
	Find.SetAngleTolerance(4.f);
	Find.SetScaleTolerance(0.06f);
	Find.SetInterpolate(true);
	Find.SetMinScore(0.6f);

	Find.Find(&ROI);

	ResultScore[CamNo][ModelNo] = Find.GetScore() *100.0;
	if(ResultScore[CamNo][ModelNo] == -100.0)    
		ResultScore[CamNo][ModelNo] = 0.0;	
	ResultX[CamNo][ModelNo] = Find.GetCenterX();
	ResultY[CamNo][ModelNo] = Find.GetCenterY();
	
#endif

	if( CamNo == CN_FINAL )
	{
		if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
			pImgScrnView_FIN->CrossDraw( (short)((short)m_ResultX[CamNo][ModelNo] +0.5), (short)((short)m_ResultY[CamNo][ModelNo] +0.5), 10, F_LIGHTGREEN);		
//		pImgScrnView_FIN->BorderRect(
//									(ResultX[CamNo][ModelNo] - ddx/2) + 0.5,
//									(ResultY[CamNo][ModelNo] - ddy/2) + 0.5,
//									(ResultX[CamNo][ModelNo] + ddx/2) + 0.5,
//									(ResultY[CamNo][ModelNo] + ddy/2) + 0.5, 
//									F_LIGHTGREEN
//								  );			
		sprintf_s(buf,"%.2f",m_ResultScore[CamNo][ModelNo]);
									
		//Juns////////////////////////////////////////////////////////////////////
		//	매칭을 마킹 영역을 찾아서 박스를 그리는 영역 - 한두픽셀 정도는
		//	차이가 나는 것 같다. 거리 영역를 제대로 못 찾는듯 하다.
		//////////////////////////////////////////////////////////////////////////
		theApp.MarkPkg.MatchBox.left	= (LONG)m_ResultX[ CamNo ][ ModelNo ] - dx / 2 + 2;
		theApp.MarkPkg.MatchBox.top		= (LONG)m_ResultY[ CamNo ][ ModelNo ] - dy / 2 + 2;
		theApp.MarkPkg.MatchBox.right	= (LONG)m_ResultX[ CamNo ][ ModelNo ] + dx / 2 + 2;
		theApp.MarkPkg.MatchBox.bottom	= (LONG)m_ResultY[ CamNo ][ ModelNo ] + dy / 2 + 2; 
		// 여기서 마킹 인스펙션 박스를 잡음.

		/*
		pImgScrnView_FIN->TextOut(
									(short)ResultX[CamNo][ModelNo], (short)ResultY[CamNo][ModelNo], 
									buf, F_LIGHTGREEN, F_LIGHTGREEN, 20
							  );
		*/
		//dihans-061204
//		if(pFrame1->nOperationLevel == PROGRAMMER)
//		if(pFrame1->MarkProc.bFindConfirm) pImgScrnView_FIN->TextOut((short)sx, sy , buf, F_LIGHTGREEN, F_LIGHTGREEN, 15);

	}//IntersectRect
}

/////////////////////////////////////////////////////////////////////////////
// CEasyFind message handlers

void CEasyFind::Init()
{
/*	int i=0;
	//RestoreToolDefalutModel();
	m_Find =  new EFind*[2];

	for( i = 0 ; i<2; i++ ){
		m_Find[i] = new EFind[2];
		//memset(m_Find[i], 0, sizeof(EFind)*2);   
	}
*/
	//for( i=0 ; i<1 ; i++ )
	//{
	//	m_Find[i] = new EFind*[2];
	//	for( int j = 0 ; j<2 ; j++ )
	//	{
	//		m_Find[i][j] = new EFind[20]; //check
	//	}
	//}

	//m_Find =  new EFind*[];
	//for(int i = 0 ; i<2; i++ )
	//	m_Find[i] = new EFind[2];

	//for(int i=0 ; i<2 ; i++ )
	//{
	//	for( int x = 0 ; x<2 ; x++ )
	//	{
	//		m_Find[i][x] = new EFind[];//Check
	//	}
	//}

	m_Find =  new EFind**[2];
	for(int i = 0 ; i<2; i++ )
		m_Find[i] = new EFind*[2];

	for(int i=0 ; i<CN_MAX ; i++ )
	{
		for( int x = 0 ; x<2 ; x++ )
		{
			m_Find[i][x] = new EFind[];
		}
	}

	for(int i=0; i<CN_MAX; i++)
	{
		for(int j=0; j<RESULT_20; j++)
		{
			m_ResultX[i][j]     =0;
			m_ResultY[i][j]     =0;
			m_ResultScore[i][j] =0;
		}
	}
	
	//ESetAngleUnit(E_ANGLE_UNIT_RADIANS);    //Angle 값이 Radians 단위로 넘어오기 때문에(0~2PI) 
	ESetAngleUnit(E_ANGLE_UNIT_DEGREES);      //Angle 값이 Degrees 단위로 넘어오기 때문에(0~360)

	//RestoreToolDefalutModel();
}


void CEasyFind::RestoreModels(char *model)
{
	ESetTraceMode(E_TRACE_SILENT);
    char buf[255];
	CFileFind finder;
	BOOL bResult;
	int k = 0;
	for( k=0; k<CN_MAX; k++ )
	{
  	   for( int m=0; m<RESULT_20; m++ )
	   {
		   sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.mch", model,k,m);
		   //Match 파일이 없는 경우 프로그램이 다운되는 현상을 막기위해 사용 
		   bResult =finder.FindFile(buf);
		   
		   if(!bResult)
		   {
			   AfxMessageBox(buf);	   
			   pFrame1->FileManager.m_bNoMatchFile =true;
			   
			   return;
		   }
		 
		   pFrame1->FileManager.m_bNoMatchFile =false;
		   m_Match[k][m].Load(buf);	    
	       
			   
		   if (EFailure())
		   {
			   pFrame1->DebugDlg.Trace(EGetErrorText());
			   return;
		   }	  
	   }
	}
	
	for( int xx = 0 ; xx< RESULT_50; xx++ )
	{
		sprintf_s(buf, "C:\\HitvWork\\NBModel\\%s%d.mch", model, xx);
		bResult =finder.FindFile(buf);
		if(!bResult)
		{
			AfxMessageBox("Model File not Found!");
			pFrame1->FileManager.m_bNoMatchFile =true;
			return;
		}
		m_NBMatch[xx].Load(buf);
		if(EFailure())
		{
			pFrame1->DebugDlg.Trace(EGetErrorText());
			return;
		}	
	}

//	for( k=0; k<2; k++)
//	{
//  	   for(int m=0; m<2; m++)
//	   {
//		   sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.fnd", model,k,m);
//		   //Match 파일이 없는 경우 프로그램이 다운되는 현상을 막기위해 사용 
//		   bResult =finder.FindFile(buf);
//		   if(!bResult)
//		   {
//			   AfxMessageBox("Model File not Found!");
//			   AfxMessageBox(buf);
//			   pFrame1->FileManager.m_bNoMatchFile =true;
//			   
//			   return;
//		   }
//		 
//		   pFrame1->FileManager.m_bNoMatchFile =false;
//		   
//		   (*(*(m_Find+k))[m]).Load(buf);	    
////		   (*(*(m_Find+k))[m]).Load(buf);	    
//		   if (EFailure())
//		   {
//			   pFrame1->DebugDlg.Trace(EGetErrorText());
//			//   return;
//		   }	  
//	   }
//	}
}

void CEasyFind::SaveModels(char *model)
{
	char buf[255];

    for(int k=0; k<CN_MAX; k++)
	{
		for(int m=0; m<RESULT_20; m++)
		{
			sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.mch", model,k,m);
			m_Match[k][m].Save(buf);
		}
	}
	for(int xx = 0 ; xx< RESULT_50 ; xx++ )
	{
		sprintf_s(buf, "C:\\HitvWork\\NBModel\\%s%d.mch", model, xx);
		m_NBMatch[ xx ].Save(buf);
	}
	//for(int k=0; k<2; k++)
	//{
	//	for(int m=0; m<2; m++)
	//	{
	//		sprintf_s(buf, "C:\\HitvWork\\Model\\%s%d%d.fnd", model,k,m);
	//		(*m_Find[k][m]).Save(buf);
	//		//(*m_Find[k][m]).Save(buf);
	//		//(*(*(m_Find+k))[m]).Save(buf);
	//	}
	//}
	
}

void CEasyFind::ReNameFile(const char* oldmodel, const char* newmodel)
{
    char oldbuf[255];
	char newbuf[255];

	int i=0; int m=0;
	//CFileFind file;
	memset(oldbuf,0,255);
	memset(newbuf,0,255);

    for(int k=0; k<CN_MAX; k++)
	{
  	   for(int m=0; m<RESULT_20; m++)
	   {
		   sprintf_s(oldbuf, "C:\\HitvWork\\Model\\%s%d%d.mch", oldmodel,k,m);
		   sprintf_s(newbuf, "C:\\HitvWork\\Model\\%s%d%d.mch", newmodel,k,m);
		   m_Match[k][m].Load(oldbuf);
		   m_Match[k][m].Save(newbuf);
	   }
	}
	for( int xx = 0; xx< RESULT_50 ; xx++ )
	{
		sprintf_s(oldbuf, "C:\\HitvWork\\NBModel\\%s%d.mch", oldmodel,xx);
		sprintf_s(newbuf, "C:\\HitvWork\\NBModel\\%s%d.mch", newmodel,xx);
		m_NBMatch[ xx ].Load(oldbuf);
		m_NBMatch[ xx ].Save(newbuf);
	}
}

void CEasyFind::NBMakeModelArray( int ModelNo, short x, short y, short dx, short dy, int ImgXsize, int ImgYsize)
{
	if( ModelNo >= RESULT_50 )
		return;

	if((x < 0) || (x > ImgXsize)) x =1;
	if((y < 0) || (y > ImgYsize)) y =1;
	EImageBW8& Src =m_Image[0];
	EROIBW8 ROI(&Src, x, y, dx, dy);
	EMatch &Match =m_NBMatch[ ModelNo ];
	Match.SetMinReducedArea(48);
	Match.LearnPattern(&ROI);
}

void CEasyFind::NBFindModelArray( int ModelNo, short x1, short y1, short dx, short dy, int AliMaginX, int AliMaginY, int ImgXsize, int ImgYsize)
{
	if( ModelNo >= RESULT_50 )
	{
		CString strMsg;
		strMsg.Format("NBModel number over(50), %d",ModelNo);
		pFrame1->WriteLog(strMsg);
		return;
	}

	double x =0.0, y =0.0, Score =0.0;     
	int sx =0, sy =0, ddx =0, ddy =0;
	m_NBResultX[ ModelNo ] =0.0;	
	m_NBResultY[ ModelNo ] =0.0;
	m_NBResultScore[ ModelNo ] =0.0;
	sx =x1 -AliMaginX;
	sy =y1 -AliMaginY;
	ddx =dx +(AliMaginX*2);
	ddy =dy +(AliMaginY*2);
	if(sx < 1)    sx =1; 
	if(sy < 1)    sy =1;
	if((sx +ddx) > ImgXsize)    ddx =ImgXsize-1 -sx;
	if((sy +ddy) > ImgYsize)    ddy =ImgYsize-1 -sy;

	if( FALSE == IsValidArea_Outlet(CN_FINAL,sx,sy,sx+ddx,sy+ddy) )
		return;

	ESetTraceMode(E_TRACE_SILENT);
	EImageBW8& Src =m_Image[ CN_FINAL ];
	EROIBW8 ROI(&Src, sx, sy, ddx, ddy);
	
	/*
	//m_NBMatch[ ModelNo ].SetContrastMode(MCH_CONTRAST_ANY);    
	int nMaxPos = 3;	//dihans_140605 , add
	m_NBMatch[ ModelNo ].SetContrastMode(MCH_CONTRAST_NORMAL);		//dihans_140605 , any -> normal    
	m_NBMatch[ ModelNo ].SetCorrelationMode(E_MATCH_NORMALIZED);
	m_NBMatch[ ModelNo ].SetInterpolate(true);
	m_NBMatch[ ModelNo ].SetMinScore((FLOAT32)0.4f); 
	m_NBMatch[ ModelNo ].SetMinAngle((FLOAT32)-4.0f);
	m_NBMatch[ ModelNo ].SetMaxAngle((FLOAT32)4.0f);
	m_NBMatch[ ModelNo ].SetMaxInitialPositions(nMaxPos); 
	m_NBMatch[ ModelNo ].SetMinScale((FLOAT32)(70.00f / 100));    // size 적용 
	m_NBMatch[ ModelNo ].SetMaxScale((FLOAT32)(150.00f / 100));
	m_NBMatch[ ModelNo ].Match(&ROI);
	*/
	int nMaxPos = 3;	//dihans_140605 , add
	m_NBMatch[ ModelNo ].SetContrastMode(MCH_CONTRAST_NORMAL);		//dihans_140605 , any -> normal    
	m_NBMatch[ ModelNo ].SetCorrelationMode(E_MATCH_NORMALIZED);
	m_NBMatch[ ModelNo ].SetInterpolate(true);
	m_NBMatch[ ModelNo ].SetMinScore((FLOAT32)0.4f); 
	m_NBMatch[ ModelNo ].SetMinAngle((FLOAT32)-4.0f);
	m_NBMatch[ ModelNo ].SetMaxAngle((FLOAT32)4.0f);
	m_NBMatch[ ModelNo ].SetMaxInitialPositions(8); 
	//m_NBMatch[ ModelNo ].SetMaxPositions(nMaxPos);
	//m_NBMatch[ ModelNo ].SetFinalReduction(0);

	m_NBMatch[ ModelNo ].SetMinScale((FLOAT32)(70.00f / 100));    // size 적용 
	m_NBMatch[ ModelNo ].SetMaxScale((FLOAT32)(150.00f / 100));
	m_NBMatch[ ModelNo ].Match(&ROI);

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
	double dlScore = 0.f;
	double dlPosX = 0.f;
	double dlPosY = 0.f;
	double dlAngle = 0.f;
	int nPosition = 0;
	double dlTempScore = 0.f;
	EMatchPosition* ePosition;

	int nNum = m_NBMatch[ ModelNo ].GetNumPositions();
	
	for(int i = 0; i < nNum; i++)
	{
		ePosition = m_NBMatch[ ModelNo ].GetPosition(i);
		dlTempScore = (double)(ePosition->m_f32Score * 100.0f);	
		if(dlScore <= dlTempScore)
		{
			dlScore = dlTempScore;
			dlPosX = ePosition->m_f32CenterX + (double)sx;
			dlPosY = ePosition->m_f32CenterY + (double)sy;
		}
	}
	m_NBResultScore[ ModelNo ]    = dlScore;
	m_NBResultX[ ModelNo ]		= dlPosX;
	m_NBResultY[ ModelNo ]		= dlPosY;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

// 	m_NBMatchPos[ ModelNo ] =m_NBMatch[ ModelNo ].GetPosition(0);
// 	NBResultScore[ ModelNo ] =(double)m_NBMatchPos[ ModelNo ]->m_f32Score *100.0;
// 	NBResultX[ ModelNo ] =(double)m_NBMatchPos[ ModelNo ]->m_f32CenterX +(double)sx;
// 	NBResultY[ ModelNo ] =(double)m_NBMatchPos[ ModelNo ]->m_f32CenterY +(double)sy;

	if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
	{
		if(pFrame1->MarkProc.bTeaching == TRUE)
		{
			pImgScrnView_FIN->CrossDraw((short)(m_NBResultX[ ModelNo ] +0.5), (short)(m_NBResultY[ ModelNo ] +0.5), 15, F_LIGHTGREEN);
			pImgScrnView_FIN->BorderRect((short)((m_NBResultX[ ModelNo ] -dx /2) +0.5),
			(short)((m_NBResultY[ ModelNo ] -dy/ 2) +0.5),
			(short)((m_NBResultX[ ModelNo ] +dx /2) +0.5),
			(short)((m_NBResultY[ ModelNo ] +dy /2) +0.5), F_LIGHTBLUE);

			pFrame1->MarkProc.bTeaching = FALSE;
		}
	}
}

BOOL CEasyFind::IsValidArea_Inlet(int nCamNo, short x1, short y1, short x2, short y2)
{
	if(nCamNo == CN_FINAL )
	{
		if( x1 < 0 || y1 < 0 || x1 > IMAGE_X_SIZE_FINAL - 1 || y1 > IMAGE_Y_SIZE_FINAL - 1|| 
			x2 < 0 || y2 < 0 || x2 > IMAGE_X_SIZE_FINAL - 1 || y2 > IMAGE_Y_SIZE_FINAL - 1 )
			return FALSE;
	}
	else if( nCamNo == CN_PRE )
	{
		if( x1 < 0 || y1 < 0 || x1 > IMAGE_X_SIZE_PRE - 1 || y1 > IMAGE_Y_SIZE_PRE - 1 || 
			x2 < 0 || y2 < 0 || x2 > IMAGE_X_SIZE_PRE - 1 || y2 > IMAGE_Y_SIZE_PRE - 1 )
			return FALSE;

	}
	else
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CEasyFind::IsValidArea_Outlet(int nCamNo, short x1, short y1, short x2, short y2)
{
	if(nCamNo == CN_FINAL )
	{
		if( x1 < 0 || y1 < 0 || x1 > IMAGE_X_SIZE_FINAL - 1 || y1 > IMAGE_Y_SIZE_FINAL - 1|| 
			x2 < 0 || y2 < 0 || x2 > IMAGE_X_SIZE_FINAL - 1 || y2 > IMAGE_Y_SIZE_FINAL - 1 )
			return FALSE;
	}
	else if( nCamNo == CN_PRE )
	{
		if( x1 < 0 || y1 < 0 || x1 > IMAGE_X_SIZE_PRE - 1 || y1 > IMAGE_Y_SIZE_PRE - 1 || 
			x2 < 0 || y2 < 0 || x2 > IMAGE_X_SIZE_PRE - 1 || y2 > IMAGE_Y_SIZE_PRE - 1 )
			return FALSE;

	}
	else
	{
		return FALSE;
	}

	return TRUE;
}