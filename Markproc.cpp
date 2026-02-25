// Markproc1.cpp : implementation file
//

#include "stdafx.h"
#include "Hits.h"
#include "HitsDoc.h"
#include "MainFrm.h"
#include "Markproc.h"
#include "gendif.h"
//#include "defcolor.h"
#include "math.h"
#include "myvector.h"
//////////////////////////////////////////////////////////////////////////////////
// for blobbing header file
//////////////////////////////////////////////////////////////////////////////////
#include "Segment.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMarkproc
BOUNDARY_INFO   Chain;
extern CString str_BackUp;
extern int m_TestRun;
//extern _CALIDATA CaliData;
/////////////////////////////////////////////////////////////////////////////
// CMarkproc message handlers
BYTE BrokenImage[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
				   

CMarkproc::CMarkproc()
{
	m_pTempBuf =NULL;
//	ScratchImage = NULL;
	ExtraImage = NULL;
	NBBrokenImage = NULL;
	NBExtraImage = NULL; 
	CvImage = NULL;
	CvImage_NB = NULL;
	plImage1 = plImage2 =plImage1_NB = plImage2_NB= NULL;
	bMarkOCR = FALSE;
	bWMflag = FALSE;
	bWRflag = FALSE;
	bWMflag2 = FALSE;
	bWRflag2 = FALSE;
	bRWRflag = FALSE;
	OCRInspCnt = 0;
	//bFinEmpInsp = FALSE;
	bOCRNotRead = FALSE;
	dMarkTeachAngle = 0.0f;
	bTeaching = FALSE;
}


//float DiffAngle;

CMarkproc::~CMarkproc()
{
	if(m_pTempBuf)
	{
	   delete [] m_pTempBuf;
		m_pTempBuf =NULL;
	}
//  if(ScratchImage)
// 	{
// 	   delete [] ScratchImage;
// 		ScratchImage =NULL;
// 	}
	if(ExtraImage)
	{
	   delete [] ExtraImage;
		ExtraImage =NULL;
	}
	if(NBBrokenImage)
	{
	   delete [] NBBrokenImage;
		NBBrokenImage =NULL;
	}
	if(NBExtraImage)
	{
		delete [] NBExtraImage; 
		NBExtraImage = NULL; 
	}
	if(CvImage)
	{
	   delete [] CvImage;
		CvImage =NULL;
	}
	if(CvImage_NB)
	{
		delete [] CvImage_NB;
		CvImage_NB =NULL;
	}
	if( plImage1 )
	{
		cvReleaseImageHeader( &plImage1 );
		plImage1 = NULL;
	}

	if( plImage2 )
	{
		cvReleaseImageHeader( &plImage2 );
		plImage2 = NULL;
	}
	if( plImage1_NB )
	{
		cvReleaseImageHeader( &plImage1_NB );
		plImage1_NB = NULL;
	}
	
	if( plImage2_NB )
	{
		cvReleaseImageHeader( &plImage2_NB );
		plImage2_NB = NULL;
	}
}


BEGIN_MESSAGE_MAP(CMarkproc, CWnd)
	//{{AFX_MSG_MAP(CMarkproc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

bool CMarkproc::MakeMatchReference(short u_no,short no,int px,int py,short dx,short dy)
{
	if(no > 999)   
	{
		AfxMessageBox("Invalid Teaching");
	
		return false;
	}

	int      counter, lthresh,hthresh;
	unsigned int sumx, sx, sxx;
	unsigned int light, hpix, lcnt=0, hcnt=0;
//	double  temp;
//	double	rad = 180./ANGLE_PI;
	hthresh = theApp.MarkPkg.Threshold+20;
	lthresh = theApp.MarkPkg.Threshold-20;

	counter = 0;

	lcnt=hpix = light = 0;
	sx = sxx = sumx = 0;
	double x1 = pFrame1->EFind.m_ResultX[CN_FINAL][0]; 
	double y1 = pFrame1->EFind.m_ResultY[CN_FINAL][0]; 
	double cx = x1;
	double cy = y1;
	double pdx,pdy;
	double pdis;
	double at, theta;

	pdx = px-cx; 
	pdy = py-cy;
	pdis = hypot(pdx, pdy);
	at = atan(fabs(pdy/pdx))*RAD_TO_DEG;

	if(cy>py)
	{
		if(cx>px)
			theta = at;
		else
			theta = 180.0 - at;
	}
	else
	{
		if(cx>px)
			theta = -at;
		else
			theta = at - 180.0;
	}
	theApp.MarkPkg.SboxAttr[0][no].angle = (float)theta;
	theApp.MarkPkg.SboxAttr[0][no].dist =(float)pdis;// (float)Pdis;
	theApp.MarkPkg.SboxAttr[0][no].dx = (BYTE)dx;
	theApp.MarkPkg.SboxAttr[0][no].dy = (BYTE)dy;
	theApp.MarkPkg.SboxAttr[0][no].x = px;
	theApp.MarkPkg.SboxAttr[0][no].y = py;
			
	return  false;

}

bool CMarkproc::IsInCharBox(short uno,short x,short y)
{
	int i,x1,y1,x2,y2;

	for(i=0; i< theApp.MarkPkg.Sboxno[0]; i++)
	{
		x1 = theApp.MarkPkg.SboxAttr[0][i].x;
		y1 = theApp.MarkPkg.SboxAttr[0][i].y;
		x2 = x1+theApp.MarkPkg.SboxAttr[0][i].dx;
		y2 = y1+theApp.MarkPkg.SboxAttr[0][i].dy;
		if(((x > x1)&&(x < x2))&&((y > y1)&&(y < y2)))
		{
			return true;
		}
	}

	return false;
}

BYTE CMarkproc::IsSmallBox(box b,unsigned char th)
{
	short i,j;
	int cnt=0;
	short BoxSize = (b.x2-b.x1)*(b.y2-b.y1);

	for(i=b.x1; i<=b.x2; i++)
	{
		for(j=b.y1; j<=b.y2;j++)
		{
			if(pFrame1->MBoard.InspImg[IT_FINAL][i+IMAGE_X_SIZE_FINAL * j] > th) 
				cnt++; 	
		}	
	}
	if(BoxSize==0) return 0;

	return ( (cnt*100)/BoxSize );
}

bool CMarkproc::SubBoxRegister(short uno,short cno,BYTE Th)
{
	int dx,dy;
	int DivNumX,DivNumY;
	int Divx,Divy;
	int Rcnt=0;
	box b;
	int SUBBOX_SIZE_X,SUBBOX_SIZE_Y;
	short x1,y1,x2,y2;
	short Pcnt=0,Tcnt=0;
	double Sum=0,Tsum=0;
	x1 = CBox[cno].x1; x2 = CBox[cno].x2;
	y1 = CBox[cno].y1; y2 = CBox[cno].y2;
	dx = x2 - x1;			dy = y2 - y1;
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
    pFrame1->EFind.NBMakeModelArray(cno,x1-4,y1-4,dx+8,dy+8,IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL);	
	bTeaching = TRUE;
	pFrame1->EFind.NBFindModelArray(cno,x1,y1,dx,dy,80,80,IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL);
	bTeaching = FALSE;
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////

	int DefSubBoxSize = 164;
	SUBBOX_SIZE_X = DefSubBoxSize ;	//+ (dx/10)* 3;
	SUBBOX_SIZE_Y = DefSubBoxSize;	//+ (dy/10)* 3;
	DivNumX = (int)(dx / SUBBOX_SIZE_X);	
	DivNumY = (int)(dy / SUBBOX_SIZE_Y);
	bool longy=false;
	if(DivNumY > 2) longy=true;

   if(DivNumY==0 && DivNumX==0)
   {
	    b.x1= x1; b.y1 =y1; 
		b.x2 =x2; b.y2 =y2;
		MakeRealSubBox(uno,b,cno);
   }
   else if(DivNumY ==0 && DivNumX !=0)
   {
       Divx =dx/(DivNumX+1);
       b.y1 =y1;
	   b.y2 =y2;
	    for(int i=0; i<=DivNumX; i++)
		{
			 if(i==0) b.x1 = x1+Divx*i; 
			 else b.x1 = x1+Divx*i-Divx/4;
	  
			 if(i==0) b.x2 = b.x1+Divx*i+Divx;
			 else     b.x2 = b.x1+Divx+Divx/4;
			 MakeRealSubBox(uno,b,cno);
		} 
   }
   else if(DivNumY !=0 && DivNumX ==0)
   {
	    Divy =dy/(DivNumY+1);
        b.x1 =x1;
		b.x2 =x2;
	    for(int j=0; j<=DivNumY; j++)
		 {
   
			 if(j==0) b.y1 = y1+Divy*j;
			 else b.y1 = y1+Divy*j-Divy/4;
		   
			 if(j==0) b.y2 = b.y1+Divy*j+Divy;
			 else     b.y2 = b.y1+Divy+Divy/4;
		     MakeRealSubBox(uno,b,cno);
		}	 
   }
   else if((DivNumY >0) && (DivNumX >0))
   {
     Divx =dx/(DivNumX+1);
     Divy =dy/(DivNumY+1);
     for(int i=0; i<=DivNumX; i++)
	 {
		 for(int j=0; j<=DivNumY; j++)
		 {
           
			 if(i==0) b.x1 = x1+Divx*i; 
			 else b.x1 = x1+Divx*i-Divx/4;
			 if(j==0) b.y1 = y1+Divy*j;
			 else b.y1 = y1+Divy*j-Divy/4;
		   
			 if(i==0) b.x2 = b.x1+Divx*i+Divx;
			 else     b.x2 = b.x1+Divx+Divx/4;
			 if(j==0) b.y2 = b.y1+Divy*j+Divy;
			 else     b.y2 = b.y1+Divy+Divy/4;
		 
			 MakeRealSubBox(uno,b,cno); 		   
		 }
	 }
   }

	return false;
}

bool CMarkproc::MakeRealSubBox(short uno,box b,short no)
{
	int dx=0; int dy=0;
	if( IsSmallBox(b,(unsigned char)theApp.MarkPkg.Threshold) > 5)
	{
		MakeMatchReference(uno,sboxno[uno],b.x1,b.y1,b.x2-b.x1,b.y2-b.y1);
		dx =b.x2-b.x1; dy=b.y2-b.y1;
		if((dx < 10) && (dy <10)){
			theApp.MarkPkg.SboxAttr[uno][sboxno[uno]].status = 2;
		}
		else theApp.MarkPkg.SboxAttr[uno][sboxno[uno]].status = 0;	 //normal char box 	

		sboxno[0]++;
	}
  if(sboxno[uno] >= 999) sboxno[uno] = 999;

  return false;
}

bool CMarkproc::CharSegmentationproc(short pno,box b,BYTE Th)
{
	EdgeCheck(b, Th);
	sboxno[0] =0;
	
	// memset(&theApp.MarkPkg.SboxAttr[0][0], sizeof(S_box)*100, 0); 
	memset(&theApp.MarkPkg.SboxAttr, 0, sizeof(S_box)*1000); 

	for(int i=0; i<CharBoxNbr; i++)
	{
		SubBoxRegister(pno, i, Th);
	}


	theApp.MarkPkg.Sboxno[0] =sboxno[0];
//	theApp.MarkPkg.Sboxno[pno] = CharBoxNbr;

	return false;
}

bool CMarkproc::IsInserBox(short cno, OBJINFO ObjInfo)
{
	int no =0;
	float x1 =0,y1 =0,x2 =0,y2 =0;
	float cx1 =0,cy1 =0,cx2 =0,cy2 =0;

	//cx1 =Chain.cell[cno].x;
	//cy1 =Chain.cell[cno].y;
	//cx2 =cx1 +Chain.cell[cno].dx;
	//cy2 =cy1 +Chain.cell[cno].dy;

	cx1 = ObjInfo.cx[cno]-ObjInfo.width[cno]/2.f;
	cy1 = ObjInfo.cy[cno]-ObjInfo.height[cno]/2.f;
	cx2 = cx1 +ObjInfo.width[cno];
	cy2 = cy1 +ObjInfo.height[no];


	for(no =0; no<cno; no++)
	{
		if((Chain.cell[cno].x) || (Chain.cell[cno].y))
		{
			x1 =ObjInfo.cx[cno];
			y1 =ObjInfo.cy[cno];
			x2 =x1 +ObjInfo.width[cno];
			y2 =y1 +ObjInfo.height[cno];
			
			if(((cx1 >= x1) && (cx2 <= x2)) && ((cy1 >= y1) && (cy2 <= y2)))    return true;
		}
	}
	
	return false;
}

bool CMarkproc::EdgeCheck(box b,BYTE Th)
{
    int r=0, no =0;
	bool err =false;
	short cno =0;
	int x1 =0, y1 =0, x2 =0, y2 =0;
	short MinCharSizeX =(short)theApp.MarkPkg.nMinCharWidth; 
	short MinCharSizeY =(short)theApp.MarkPkg.nMinCharHeight;

	memset(&Chain, 0, sizeof(BOUNDARY_INFO));   
	BYTE* TempInspImg =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	                                                         
	memcpy(TempInspImg, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);

	OBJINFO ObjInfo;
	memset(&ObjInfo, 0, sizeof(ObjInfo));

	CEasyObject Obj;
    r = Obj.RegionChain(TempInspImg,NULL, b.x1, b.y1,
		b.x2 -b.x1, b.y2 -b.y1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, Th, &ObjInfo );

	for(int k=0; k<IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL; k++)
	{
		if(m_pTempBuf[k])
			theApp.MarkPkg.m_CharEdgeBuf[k] =true;
		else
			theApp.MarkPkg.m_CharEdgeBuf[k] =false;
	}

	cno = 0;
    for(no=0; no<ObjInfo.Cnt; no++)
	{
		x1 = (int)(ObjInfo.cx[no]-ObjInfo.width[no]/2.0);
		y1 = (int)(ObjInfo.cy[no]-ObjInfo.height[no]/2.0);
		x2 = (int)(ObjInfo.cx[no]+ObjInfo.width[no]/2.0);
		y2 = (int)(ObjInfo.cy[no]+ObjInfo.height[no]/2.0);
		if(!IsInserBox(no, ObjInfo))
		{
			if((ObjInfo.width[no] >= MinCharSizeX) && (ObjInfo.height[no] >= MinCharSizeY)) 
			{
				CBox[cno].x1 =x1-1;	CBox[cno].y1 =y1-1;	
				CBox[cno].x2 =x2+1;	CBox[cno].y2 =y2+1;	
				pImgScrnView_FIN->BorderRect(CBox[cno].x1, CBox[cno].y1, CBox[cno].x2, CBox[cno].y2, F_LIGHTGRAY);
				cno++;
				if(cno > MAXSUBBOX)
				{					
					CharBoxNbr =MAXSUBBOX -1; 
					if(TempInspImg != NULL)
					{
						delete[] TempInspImg;
						TempInspImg =NULL;
					}
					return true;
				}
			}
		}
	}

	if(TempInspImg != NULL)
	{
	    delete[] TempInspImg;
		TempInspImg =NULL;
	}

	CharBoxNbr =cno;
    return true;
}

bool CMarkproc::EdgeCheckBroken(BYTE* pImg, box b, short Th, int NBtype, int diff_x, int diff_y)
{
	int rejcnt = 0, x1 = 0, y1 = 0, x2 = 0, y2 = 0, no = 0, x = 0, y = 0;
	int trejcnt = 0;
	int i = 0, j = 0, rpcnt = 0, mmg = 0, nDefectnumtol = 0;
	int nSum = 0, nRange = 0, rrpcnt = 0;

	bool bLargeChar = ((b.y2 - b.y1) > theApp.MarkPkg.nMaxCharHeight ||
		(b.x2 - b.x1) > theApp.MarkPkg.nMaxCharWidth);

	if (bLargeChar)
	{
		nRange        = theApp.MarkPkg.ChBroSizeTol + 2;
		nDefectnumtol = nRange * nRange;
		mmg           = nDefectnumtol / 6;
	}
	else
	{
		nRange        = theApp.MarkPkg.ChBroSizeTol;
		nDefectnumtol = nRange * nRange;
		mmg           = nDefectnumtol / 4;
	}

	OBJINFO ObjInfo;
	memset(&ObjInfo, 0, sizeof(ObjInfo));

	CEasyObject Obj;
	int r = Obj.RegionChain(pImg, NULL, b.x1, b.y1,
		b.x2 - b.x1, b.y2 - b.y1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, Th, &ObjInfo);
	if (r == 0)
		return true;

	for (no = 0; no < ObjInfo.Cnt; no++)
	{
		x1 = (int)(ObjInfo.cx[no] - ObjInfo.width[no]  / 2.0);
		y1 = (int)(ObjInfo.cy[no] - ObjInfo.height[no] / 2.0);
		x2 = x1 + (int)ObjInfo.width[no];
		y2 = y1 + (int)ObjInfo.height[no];

		if (pFrame1->nOperationLevel == PROGRAMMER && NBtype == 1)
			//pImgScrnView_FIN->BorderRect(x1, y1, x2 + 1, y2 + 1, F_SKY);

		rejcnt = 0;

		for (y = y1; y < y2; y++)
		{
			for (x = x1; x < x2; x++)
			{
				// 2x2 사전 필터 (>= 3으로 유지)
				rrpcnt = 0;
				for (j = 0; j < 2; j++)
					for (i = 0; i < 2; i++)
						if (pImg[(x + i) + (y + j) * IMAGE_X_SIZE_FINAL] > Th)
							rrpcnt++;

				if (rrpcnt < 3)
					continue;

				// nRange x nRange
				rpcnt = 0;
				nSum  = 0;
				for (j = 0; j < nRange; j++)
				{
					for (i = 0; i < nRange; i++)
					{
						if (pImg[(x + i) + (y + j) * IMAGE_X_SIZE_FINAL] > Th)
						{
							nSum += pImg[(x + i) + (y + j) * IMAGE_X_SIZE_FINAL];
							rpcnt++;
						}
					}
				}

				if (rpcnt < (nDefectnumtol - mmg))
					continue;

				// 결함 크기 조건 판단
				bool bDefect = false;
				if (theApp.MarkPkg.ChBroSizeTol <= 3)
				{
					// 가로/세로 모두 SizeTol 이상이어야 결함
					bDefect = ((x2 - x1) >= theApp.MarkPkg.ChBroSizeTol &&
						(y2 - y1) >= theApp.MarkPkg.ChBroSizeTol);
				}
				else
				{
					// 한쪽이 SizeTol 초과 + 가로세로 모두 2px 이상 (선형 노이즈 제외)
					bDefect = (((x2 - x1) > theApp.MarkPkg.ChBroSizeTol ||
						(y2 - y1) > theApp.MarkPkg.ChBroSizeTol) &&
						((x2 - x1) >= 2 && (y2 - y1) >= 2));
				}

				if (!bDefect)
				{
					break;
				}

				// BrokenSize 계산
				BrokenSize = ((x2 - x1) > (y2 - y1)) ? (x2 - x1) : (y2 - y1);

				// [수정3] BorderRect 중복 코드 통합
				// ex_Chk_Char_Move ON  : NBtype == 1 일때만 그림
				// ex_Chk_Char_Move OFF : 항상 그림
				if (!theApp.MarkPkg.ex_Chk_Char_Move || NBtype == 1)
				{
					pImgScrnView_FIN->BorderRect(
						x1 - 1 - diff_x, y1 - 1 - diff_y,
						x2 + 1 - diff_x, y2 + 1 - diff_y,
						C_MARKOVERPRINT_COLOR);
				}

				rejcnt++;
				return false;  // Tack time 단축 : 첫 결함 발견 시 즉시 종료
			}
		}

		if (rejcnt)
			trejcnt++;
	}

	if (trejcnt)
		return false;

	return true;
}

//bool CMarkproc::EdgeCheckBroken(BYTE *pImg, box b,short Th, int NBtype,int diff_x,int diff_y)
//{
//	int rejcnt =0, x1 =0, y1 =0, x2 =0, y2 =0, no =0, x =0, y =0;
//	int trejcnt =0;
//	int i =0, j =0, rpcnt =0, mmg =0, nDefectnumtol =0;
//	int nSum =0, nRange =0, rrpcnt =0;
//    if((b.y2 -b.y1) > theApp.MarkPkg.nMaxCharHeight || (b.x2 -b.x1) > theApp.MarkPkg.nMaxCharWidth) 
//	{
//		nDefectnumtol =(theApp.MarkPkg.ChBroSizeTol +2) * (theApp.MarkPkg.ChBroSizeTol +2);
//	}
//	else
//	{
//		nDefectnumtol =theApp.MarkPkg.ChBroSizeTol *theApp.MarkPkg.ChBroSizeTol;
//	}
//
//	// [수정1] nRange, mmg, nDefectnumtol 루프 밖으로 이동 (매 픽셀마다 반복 계산 제거)
//	bool bLargeChar = ((b.y2 - b.y1) > theApp.MarkPkg.nMaxCharHeight ||
//						(b.x2 - b.x1) > theApp.MarkPkg.nMaxCharWidth);
//
//	if (bLargeChar)
//	{
//		nRange        = theApp.MarkPkg.ChBroSizeTol + 2;
//		nDefectnumtol = nRange * nRange;
//		mmg           = nDefectnumtol / 6;
//	}
//	else
//	{
//		nRange        = theApp.MarkPkg.ChBroSizeTol;
//		nDefectnumtol = nRange * nRange;
//		mmg           = nDefectnumtol / 4;
//	}
//
//	OBJINFO ObjInfo;
//	memset(&ObjInfo, 0, sizeof(ObjInfo));
//
//	CEasyObject Obj;
//    int r = Obj.RegionChain(pImg,NULL, b.x1, b.y1,
//		b.x2 -b.x1, b.y2 -b.y1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, Th, &ObjInfo );
//	if(r == 0)    return true;
//    for(no=0; no<ObjInfo.Cnt; no++)
//	{
//		x1 = (int)(ObjInfo.cx[no]-ObjInfo.width[no]/2.0);
//		y1 = (int)(ObjInfo.cy[no]-ObjInfo.height[no]/2.0);
//		x2 = x1 + (int)ObjInfo.width[no];
//		y2 = y1 + (int)ObjInfo.height[no];
//		if(pFrame1->nOperationLevel == PROGRAMMER)
//		{
//			if(NBtype == 1)	
//			{
//				pImgScrnView_FIN->BorderRect(x1, y1, x2 +1, y2 +1, F_SKY);
//			}
//		}
//		rejcnt =0;
//		for(y=y1; y<y2; y++)
//		{
//			for(x=x1; x<x2; x++)
//			{
//				rpcnt  =0;
//				rrpcnt =0;
//				mmg    =0;
//				for(j=0; j<2; j++)
//				{
//					for(i=0; i<2; i++)
//					{
//						if(pImg[x +i +(y +j) *IMAGE_X_SIZE_FINAL] > Th)
//						{
//							rrpcnt++;
//						}
//					}
//				}
//				if(rrpcnt >= 3)
//				{
//					if((b.y2 -b.y1) > theApp.MarkPkg.nMaxCharHeight || (b.x2 -b.x1) > theApp.MarkPkg.nMaxCharWidth)	
//						nRange =theApp.MarkPkg.ChBroSizeTol +2;
//					else	
//						nRange =theApp.MarkPkg.ChBroSizeTol;
//					nSum =0;
//					for(j=0; j<nRange; j++)
//					{
//						for(i=0; i< nRange; i++)
//						{
//							if(pImg[(x +i) +(y +j) *IMAGE_X_SIZE_FINAL] > Th)
//							{
//								nSum +=pImg[(x +i) +(y +j) *IMAGE_X_SIZE_FINAL];
//								rpcnt++; 
//							}
//						}
//					}
//					mmg =( nRange * nRange ) / 4;
//					if( (b.y2 -b.y1) > theApp.MarkPkg.nMaxCharHeight || (b.x2 -b.x1) > theApp.MarkPkg.nMaxCharWidth )	
//						mmg =(nRange * nRange) / 6;
//					if( rpcnt >= ( nDefectnumtol - mmg ) )      // ( 3 * 3 ) - ( 3 * 3 ) / 4
//					{
//						//하이테크의 경우에 문자 크기가 많이 변하여 너무 작을 경우 과검 발생.
//						if( theApp.MarkPkg.ChBroSizeTol <= 3 )
//						{
//							if((x2 -x1) >= theApp.MarkPkg.ChBroSizeTol && (y2 -y1) >= theApp.MarkPkg.ChBroSizeTol) 
//							{
//								rejcnt++;
//								if((x2 -x1) > (y2 -y1))
//								{
//									BrokenSize =x2 -x1;
//								}
//								else
//								{
//									BrokenSize =y2 -y1;
//								}
//								if( theApp.MarkPkg.ex_Chk_Char_Move )
//								{
//									if(NBtype == 1)	
//									{
//										pImgScrnView_FIN->BorderRect(x1 -1 - diff_x, y1 -1 - diff_y, x2 +1 - diff_x, y2 +1 - diff_y, C_MARKOVERPRINT_COLOR);
//									}
//								}
//								else
//								{
//									pImgScrnView_FIN->BorderRect(x1 -1 - diff_x, y1 -1 - diff_y, x2 +1 - diff_x, y2 +1 - diff_y, C_MARKOVERPRINT_COLOR);
//								}
//								
//								return false;   
//							}
//							else
//							{
//								break;								
//							}					
//
//						}
//						else
//						{
//							//한 줄로 긴 것은 피함.
//							if( ((x2 - x1) > theApp.MarkPkg.ChBroSizeTol || (y2 - y1) > theApp.MarkPkg.ChBroSizeTol) && ( (x2 - x1) >= 2 && (y2 - y1) >= 2) ) 
//							{
//								rejcnt++;
//								if((x2 -x1) > (y2 -y1))
//								{
//									BrokenSize =x2 -x1;
//								}
//								else
//								{
//									BrokenSize =y2 -y1;
//								}
//								if( theApp.MarkPkg.ex_Chk_Char_Move )
//								{
//									if(NBtype == 1)	
//									{
//										pImgScrnView_FIN->BorderRect(x1 -1 - diff_x, y1 -1 - diff_y, x2 +1 - diff_x, y2 +1 - diff_y, C_MARKOVERPRINT_COLOR);
//									}
//								}
//								else
//								{
//									pImgScrnView_FIN->BorderRect(x1 -1 - diff_x, y1 -1 - diff_y, x2 +1 - diff_x, y2 +1 - diff_y, C_MARKOVERPRINT_COLOR);
//								}
//								
//								return false;   
//							}
//							else
//							{
//								break;								
//							}					
//
//						}
//					}
//				}
//			}
//		}
//		if(rejcnt) 
//		{
//			trejcnt++;
//		}
//	}
//   	if(trejcnt)    return false;
//	return true;
//}



bool CMarkproc::EdgeCheckOverPrint(BYTE *pImg, box b,short Th, int NBtype,int diff_x,int diff_y)
{
	int rejcnt =0, x1 =0, y1 =0, x2 =0, y2 =0, no =0, x =0, y =0;
	int trejcnt =0;
	int i =0, j =0, rpcnt =0, mmg =0, nDefectnumtol =0;
	int nSum  =0, nRange =0, rrpcnt =0;
	
	//Logo 이면 
	if((b.y2 -b.y1) > theApp.MarkPkg.nMaxCharHeight || (b.x2 -b.x1) > theApp.MarkPkg.nMaxCharWidth) 
	{
		nDefectnumtol =(theApp.MarkPkg.OverPrintTol +2) *(theApp.MarkPkg.OverPrintTol +2);
	}
	else
	{
		nDefectnumtol =theApp.MarkPkg.OverPrintTol *theApp.MarkPkg.OverPrintTol;
	}
	
	OBJINFO ObjInfo;
	memset(&ObjInfo, 0, sizeof(ObjInfo));

	CEasyObject Obj;
	int r = Obj.RegionChain(pImg,NULL, b.x1, b.y1,
		b.x2 -b.x1, b.y2 -b.y1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, Th, &ObjInfo );
	if(r == 0)    return true;
	
	for(no=0; no<ObjInfo.Cnt; no++)
	{
		x1 = (int)(ObjInfo.cx[no]-ObjInfo.width[no]/2.0);
		y1 = (int)(ObjInfo.cy[no]-ObjInfo.height[no]/2.0);
		x2 =x1 + (int)ObjInfo.width[no];
		y2 =y1 + (int)ObjInfo.height[no];
		rejcnt =0;
		for(y=y1; y<y2; y++)
		{
			for(x=x1; x<x2; x++)
			{
				rpcnt  =0;
				rrpcnt =0;
				mmg    =0;
				for(j=0; j<2; j++)
				{
					for(i=0; i<2; i++)
					{
						if(pImg[x +i +(y +j) *IMAGE_X_SIZE_FINAL] > Th) 
						{
							rrpcnt++;
						}
					}
				}					
				if(rrpcnt >= 4)
				{
					if((b.y2 -b.y1) > theApp.MarkPkg.nMaxCharHeight || (b.x2 -b.x1) > theApp.MarkPkg.nMaxCharWidth)
					{
						nRange =theApp.MarkPkg.OverPrintTol +2;
					}
					else		
					{
						nRange =theApp.MarkPkg.OverPrintTol;
					}
					nSum =0;
					for(j=0; j<nRange; j++)
					{
						for(i=0; i< nRange; i++)
						{
							if(pImg[x +i +(y +j) *IMAGE_X_SIZE_FINAL] > Th)
							{
								rpcnt++; 
								nSum +=pImg[x +i +(y +j) *IMAGE_X_SIZE_FINAL];
							}
						}
					}
					
					mmg =(nRange *nRange) /4;    //검사 영역의 1/4
					if((b.y2 -b.y1) > theApp.MarkPkg.nMaxCharHeight || (b.x2 -b.x1) > theApp.MarkPkg.nMaxCharWidth)    mmg =(nRange *nRange) /6;    //1/6
					if(rpcnt >= (nDefectnumtol -mmg))// && (nSum/rpcnt) > Th+10))
					{
						if((x2 -x1) > theApp.MarkPkg.OverPrintTol && (y2 -y1) > theApp.MarkPkg.OverPrintTol)  
						{
							rejcnt++;
							if((x2 -x1) > (y2 -y1))
							{
								OverPrintSize =x2 -x1;
							}
							else
							{
								OverPrintSize =y2 -y1;
							}
							if(NBtype == 1)	
								pImgScrnView_FIN->BorderRect(x1 -1- diff_x, y1 -1 - diff_y, x2 +1 - diff_x, y2 +1 - diff_y, F_YELLOW);
							
							return false;
						}
						else    //이하이면 다른 Blob으로 넘어간다. 
						{
							break;								
						}
					}
				}
			}
		}
		
		if(rejcnt)    //Reject Count가 있으면 
		{
			trejcnt++;    //전체 Reject Count 증가 
		}
	}
	
   	if(trejcnt)    //전체 Reject Count 가 있으면 
	{
		return false;    //Reject 일때 결과 false 리턴 
	}
	
	return true;
	
}

/*
	int		pno			: 패키지 번호
	box		Surb		: Marking Rectangle Area의 좌표 
	int		nThreshold	: 가감값
*/
//dihans_150706  함수 수정
/*
bool CMarkproc::ChkMarkAngle( int pno, box Surb, int nThreshold )
{
	//////////////////////////////////////////////////////////////////////////////

    float AngleTol = theApp.MarkPkg.MarkAngleTol;
    CRect r, AngleRect;
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	box Unitb   = theApp.MarkPkg.OutUnitAreaBox[pno];
	CRect realr = theApp.MarkPkg.PreAlignTrack;

	cx			= Unitb.x1 +(Unitb.x2 -Unitb.x1)/2;
	cy			= Unitb.y1 +(Unitb.y2 -Unitb.y1)/2;
	
	dx = realr.right  - realr.left;
	dy = realr.bottom - realr.top;

	sx = cx + theApp.MarkPkg.RefUnitDistX -  (dx/2);
	sy = cy + theApp.MarkPkg.RefUnitDistY -  (dy/2);

	AngleRect.left = sx, AngleRect.right = sx + dx;
	AngleRect.top = sy, AngleRect.bottom = sy + dy;

	if(AngleRect.left<=0)				AngleRect.left=1;
	if(AngleRect.top<=0)				AngleRect.top=1;
	if(AngleRect.right>=IMAGE_X_SIZE_FINAL)  AngleRect.right=IMAGE_X_SIZE_FINAL-1;
	if(AngleRect.bottom>=IMAGE_Y_SIZE_FINAL) AngleRect.bottom=IMAGE_Y_SIZE_FINAL-1;

	if(abs(AngleRect.Width())>IMAGE_X_SIZE_FINAL-1) return false;
	if(abs(AngleRect.Height())>IMAGE_Y_SIZE_FINAL-1) return false;

	
	if( pFrame1->nOperationLevel >= OPERATOR)
		pImgScrnView_FIN->BorderRect(AngleRect, F_WHITE);
	//////////////////////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////////////////////
	// [Angle Inspection ] : Using blob angle
	//////////////////////////////////////////////////////////////////////////////
	int			i, j, nBlobWidth, nBlobHeight, nGV;
	BOOL		bRetal;
	RECT		rInspect;
	LPRECT		pHigher = NULL;
	POINT		drawPt1, drawPt2;
	DWORD		dwCount;
	double		total_degree = 0;
	CSegment	MyBlob;

	nBlobWidth = theApp.MarkPkg.nAngleSizeWidth;
	nBlobHeight = theApp.MarkPkg.nAngleSizeHeight;
		
	rInspect = AngleRect;
	
	nGV = GetAutoThreshold(-1, rInspect.left, rInspect.top, 
		rInspect.right-rInspect.left, rInspect.bottom-rInspect.top);
	
	CString strThreshold;
	
	strThreshold.Format("%d", nGV);
	pImgScrnView_FIN->TextOut(sx, sy-10, strThreshold, F_WHITE, F_WHITE, 8);
	
	if( nThreshold == 1 )
	{
		nGV += theApp.MarkPkg.nMarkAngleBlobPlusGV;
		
		if( theApp.MarkPkg.nMarkAngleBlobPlusGV  == 0 )
		{
			CString	strIndex = "Plus GV is 0";	
			pImgScrnView_FIN->TextOut( rInspect.left, rInspect.top, (LPCTSTR)strIndex, F_SKY, F_SKY, 5);
	
			return FALSE;
		}
	}

	
	else if ( nThreshold == 2 )
	{
		nGV -= theApp.MarkPkg.nMarkAngleBlobMinusGV;
		
		if( theApp.MarkPkg.nMarkAngleBlobMinusGV  == 0 )
		{
			CString	strIndex = "Minus GV is 0";	
			pImgScrnView_FIN->TextOut( rInspect.right - 50, rInspect.top, (LPCTSTR)strIndex, F_SKY, F_SKY, 5);
	
			return FALSE;
		}
	}
	
	if(pFrame1->bABoard)
	{
		bRetal = MyBlob.Blob(pFrame1->Board.InspImg1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL-1, IMAGE_X_SIZE_FINAL, 
		0, nGV-2, FALSE, 1, rInspect, nBlobWidth, nBlobHeight, FALSE, 110, 1);
	}
	else
	{
		bRetal = MyBlob.Blob(pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL-1, IMAGE_X_SIZE_FINAL, 
		0, nGV-2, FALSE, 1, rInspect, nBlobWidth, nBlobHeight, FALSE, 110, 1);
	}
	
	if(bRetal == FALSE) 
	{

		return FALSE;
	}

	pHigher = MyBlob.Select(nBlobWidth, nBlobHeight, &dwCount, FALSE, SEG_HIGHER);
	if( dwCount >= theApp.MarkPkg.nBlobCount ) 
	{
		RECT rTmp;
		for( i = 0; i < dwCount-1; i++) {		// Sorting : Left Standard
			for( j = i+1; j < dwCount; j++) {
				if( pHigher[i].left > pHigher[j].left) {
					rTmp		= pHigher[j];
					pHigher[j]  = pHigher[i];
					pHigher[i]  = rTmp;
//					pImgScrnView_FIN->BorderRect(pHigher[i]->left,pHigher[i]->top,pHigher[i]->right,pHigher[i]->bottom,F_RED);
				}
			}
			
		}
		
		
		
		if( pFrame1->nOperationLevel >= OPERATOR)
		{
			for(i = 1; i < dwCount; i++)
			{
				pImgScrnView_FIN->BorderRect(pHigher[i], F_WHITE);
			}
		}
		
		int nAngleCnt = dwCount/2;
		float * nDegree = new float [nAngleCnt];
		
		drawPt1.x = pHigher[1].left+(pHigher[1].right-pHigher[1].left)/2;
		drawPt2.x = pHigher[dwCount - 1].left+(pHigher[dwCount - 1].right-pHigher[dwCount - 1].left)/2;
		drawPt1.y = pHigher[1].bottom;//.top+(pHigher[0].bottom-pHigher[0].top)/2;
		drawPt2.y = pHigher[dwCount - 1].bottom;//.top+(pHigher[dwCount - 1].bottom-pHigher[dwCount - 1].top)/2;
		
		for(i = 1; i < dwCount/2; i++)
		{
			POINT pt1, pt2;
			
			pt1.x = pHigher[i].left+(pHigher[i].right-pHigher[i].left)/2;
			pt2.x = pHigher[i+nAngleCnt].left+(pHigher[i+nAngleCnt].right-pHigher[i+nAngleCnt].left)/2;
			pt1.y = pHigher[i].bottom;//top+(pHigher[i].bottom-pHigher[i].top)/2;
			pt2.y = pHigher[i+nAngleCnt].bottom;//top+(pHigher[i+nAngleCnt].bottom-pHigher[i+nAngleCnt].top)/2;
			
			if( ( pt1.x - pt2.x ) != 0 )
			{
				float a = (float)( pt1.y -pt2.y ) / ( pt1.x - pt2.x );
				nDegree[i] = a;
			}	
		}
		
		float temp;
		for(i = 1; i < nAngleCnt; i++)
		{
			for(j = i + 1; j < nAngleCnt; j++)
			{
				if(nDegree[i] < nDegree[j])
				{
					temp = nDegree[i];
					nDegree[i] = nDegree[j];
					nDegree[j] = temp;
				}
			}
		}
		float sum = 0;
		for(i = 1; i < nAngleCnt - 1; i++)
			sum += nDegree[i];
		int count = nAngleCnt - 2;
		
		sum = sum / count;
		float sum_degree = atan(-sum) * 180 / PI;
	
		CString	strIndex;	
		strIndex.Format("%.4f", sum_degree);
		pImgScrnView_FIN->TextOut(pHigher[0].left, pHigher[0].bottom + 10, (LPCTSTR)strIndex, F_SKY, F_SKY, 8);
	
		
		if( pHigher != NULL ) 
		{
			MyBlob.Delete(pHigher);
			pHigher = NULL;
		}
		
		delete [] nDegree;
				
		if( AngleTol < fabs(sum_degree))
		{
			pImgScrnView_FIN->LineDraw(drawPt1.x, drawPt1.y, drawPt2.x, drawPt2.y,	F_LIGHTRED);
			return false;
		}
		else
		{
			pImgScrnView_FIN->LineDraw(drawPt1.x, drawPt1.y, drawPt2.x, drawPt2.y, F_LIGHTGREEN);
			return true;
		}
	}
	else
		return false;
}
*/

bool CMarkproc::ChkRunMarkAngle( int pno, box Surb, int nThreshold )
{
	//////////////////////////////////////////////////////////////////////////////
	CString strMsg;

    double dAngleTol = theApp.MarkPkg.RunMarkAngleTol;
    //CRect r, AngleRect;
	CRect AngleRect;
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	box Unitb   = theApp.MarkPkg.OutUnitAreaBox[pno];
	CRect realr = theApp.MarkPkg.PreAlignTrack;

	cx			= Unitb.x1 +(Unitb.x2 -Unitb.x1)/2;
	cy			= Unitb.y1 +(Unitb.y2 -Unitb.y1)/2;
	
	dx = realr.right  - realr.left;
	dy = realr.bottom - realr.top;

	sx = cx + theApp.MarkPkg.RefUnitDistX -  (dx/2);
	sy = cy + theApp.MarkPkg.RefUnitDistY -  (dy/2);

//	AngleRect.left = sx, AngleRect.right = sx + dx;
//	AngleRect.top = sy, AngleRect.bottom = sy + dy;

	AngleRect.left = Surb.x1, AngleRect.right = Surb.x2;
	AngleRect.top = Surb.y1, AngleRect.bottom = Surb.y2;

//	if( AngleRect.top < Surb.y2 )
//		AngleRect.top = Surb.y2;

	if(AngleRect.left<=0)				AngleRect.left=1;
	if(AngleRect.top<=0)				AngleRect.top=1;
	if(AngleRect.right>=IMAGE_X_SIZE_FINAL)  AngleRect.right=IMAGE_X_SIZE_FINAL-1;
	if(AngleRect.bottom>=IMAGE_Y_SIZE_FINAL) AngleRect.bottom=IMAGE_Y_SIZE_FINAL-1;

	if(abs(AngleRect.Width())>IMAGE_X_SIZE_FINAL-1) return false;
	if(abs(AngleRect.Height())>IMAGE_Y_SIZE_FINAL-1) return false;

	if( pFrame1->nOperationLevel >= OPERATOR)
	{
		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
		pImgScrnView_FIN->BorderRect(AngleRect, F_WHITE);
	}
	//////////////////////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////////////////////
	// [Angle Inspection ] : Using blob angle
	//////////////////////////////////////////////////////////////////////////////
	int			i, nBlobWidth, nBlobHeight, nGV;
//	BOOL		bRetal;
	RECT		rInspect;
	LPRECT		pHigher = NULL;
	POINT		drawPt1, drawPt2;
//	DWORD		dwCount;
	double		total_degree = 0;

	nBlobWidth = theApp.MarkPkg.nAngleSizeWidth;
	nBlobHeight = theApp.MarkPkg.nAngleSizeHeight;
	int nAreaMin = nBlobWidth * nBlobHeight;

	rInspect = AngleRect;
	
	nGV = GetAutoThreshold(-1, rInspect.left, rInspect.top, 
		rInspect.right-rInspect.left, rInspect.bottom-rInspect.top);
	
	nGV -= theApp.MarkPkg.nMarkAngleBlobMinusGV;
	if( nGV <= 2 )
		return false;

	CString strThreshold;
	
	OBJINFO ObjInfo;
	memset(&ObjInfo, 0, sizeof(ObjInfo));

	int nNum = 0;

	CEasyObject Obj;
	nNum = Obj.RegionChainArea( pFrame1->MBoard.InspImg[IT_FINAL],NULL, 
		AngleRect.left, AngleRect.top, AngleRect.right - AngleRect.left, AngleRect.bottom - AngleRect.top,
		IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, nGV,nBlobWidth,nBlobHeight, &ObjInfo );


	int cno = 0;
	int no = 0;
//	int x1;

	if( ObjInfo.Cnt < theApp.MarkPkg.nBlobCount ) 
	{
		return false;
	}
	
	CRect rcBlob;
	
	BLOB_ARRAY arBlob;
	BLOB_OBJECT blobObj;

	for(no = 0; no < ObjInfo.Cnt; no++)
	{
		rcBlob.left = (LONG)(ObjInfo.cx[no] - (ObjInfo.width[no]/2.0));
		rcBlob.top = (LONG)(ObjInfo.cy[no] - (ObjInfo.height[no]/2.0));
		rcBlob.right = (LONG)(ObjInfo.cx[no] + (ObjInfo.width[no]/2.0));
		rcBlob.bottom = (LONG)(ObjInfo.cy[no] + (ObjInfo.height[no]/2.0));

		blobObj.x = (float)rcBlob.left;
		blobObj.y = (float)rcBlob.top;
		blobObj.width = (float)rcBlob.Width();
		blobObj.height = (float)rcBlob.Height();

		arBlob.push_back(blobObj);
		if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		pImgScrnView_FIN->BorderRect(rcBlob, F_YELLOW);

	}

	int nRotate = theApp.MarkPkg.RotateImage;
	if( nRotate == 0 )
		std::partial_sort( arBlob.begin(), arBlob.end(),arBlob.end(), comp_less_left() );
	else if( nRotate == 90 )
		std::partial_sort( arBlob.begin(), arBlob.end(),arBlob.end(), comp_less_top() );
	else if ( nRotate == 180 )
		std::partial_sort( arBlob.begin(), arBlob.end(),arBlob.end(), comp_less_right() );
	else 
		std::partial_sort( arBlob.begin(), arBlob.end(),arBlob.end(), comp_less_bottom() );

	/*
	//확인용
	for(i = 0; i < arBlob.size(); i++)
	{
		pImgScrnView_FIN->BorderRect(arBlob[i].x,arBlob[i].y,arBlob[i].x+arBlob[i].width,arBlob[i].y+arBlob[i].height, F_LIGHTMAGENTA);
	}
	*/

	int nAngleCnt = ObjInfo.Cnt/2;
	double * nDegree = new double [nAngleCnt];

	POINT pt1, pt2;
	
	for(i = 0; i < nAngleCnt; i++)
	{
		pt1.x = (LONG)(arBlob[i].x + (arBlob[i].width/2));
		pt2.x = (LONG)(arBlob[i+nAngleCnt].x + (arBlob[i+nAngleCnt].width/2));
		pt1.y = (LONG)(arBlob[i].y + (arBlob[i].height/2));
		pt2.y = (LONG)(arBlob[i+nAngleCnt].y + (arBlob[i+nAngleCnt].height/2));
		
		if( ( pt1.x - pt2.x ) != 0 )
		{
			double a = (double)( pt1.y -pt2.y ) / ( pt1.x - pt2.x );
			nDegree[i] = a;
		}	
	}

	
	double dsum = 0;

	for(i = 0; i < nAngleCnt; i++)
		dsum += nDegree[i];

	dsum = dsum / nAngleCnt;
	double dsum_degree = (atan(-dsum) * 180. / PI);
	
	if( nRotate == 90 || nRotate == 270 )
		dsum_degree = 90.f - fabs(dsum_degree);

	drawPt1.x = (LONG)(arBlob[0].x + (arBlob[0].width / 2));
	drawPt1.y = (LONG)(arBlob[0].y + (arBlob[0].height / 2));
	drawPt2.x = (LONG)(arBlob[ObjInfo.Cnt - 1].x + (arBlob[ObjInfo.Cnt - 1].width / 2));
	drawPt2.y = (LONG)(arBlob[ObjInfo.Cnt - 1].y + (arBlob[ObjInfo.Cnt - 1].height / 2));

	CString	strIndex;
	BOOL bResult = FALSE;
	if( dAngleTol < fabs(dsum_degree) )
		bResult = FALSE;
	else
		bResult = TRUE;

	if( bResult == FALSE )
	{
		if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		{
			pImgScrnView_FIN->LineDraw( (short)drawPt1.x, (short)drawPt1.y, (short)drawPt2.x, (short)drawPt2.y,	F_LIGHTRED);
			strIndex.Format("%.4f", dsum_degree);
			pImgScrnView_FIN->TextOut( (short)drawPt1.x, (short)(drawPt1.y + 20), (LPCTSTR)strIndex, F_LIGHTGREEN, F_LIGHTRED, 8);
		}
	}
	else
	{
		if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		{
			pImgScrnView_FIN->LineDraw( (short)drawPt1.x, (short)drawPt1.y, (short)drawPt2.x, (short)drawPt2.y, F_LIGHTGREEN);
			strIndex.Format("%.4f", dsum_degree);
			pImgScrnView_FIN->TextOut( (short)drawPt1.x, (short)(drawPt1.y + 20), (LPCTSTR)strIndex, F_LIGHTGREEN, F_LIGHTGREEN, 8);
		}
	}

	delete [] nDegree;
	arBlob.clear();

	if(bResult)
		return TRUE;
	else 
		return FALSE;
}


  

//Mark Scratch Check
bool CMarkproc::EdgeCheckScratch(int pno, box b,short Th)
{
// 	int r =0, no =0, rejcnt =0;
// 	short x1 =0, y1 =0, x2 =0, y2 =0;
// 	short ddx =0, ddy =0;
// 	short DefSize1 =0, DefSize2 =0;
// 	
// 	Th +=theApp.MarkPkg.ScrOffsetTol;
// 	
// 	b.x1 +=2;
// 	b.y1 +=2;
// 	b.x2 -=2;
// 	b.y2 -=2;
// 	
//     if((b.x1  > IMAGE_X_SIZE_FINAL) || (b.x1 < 0))    return false; 
//     if((b.x2  > IMAGE_X_SIZE_FINAL) || (b.x2 < 0))    return false; 
// 	if((b.y1  > IMAGE_Y_SIZE_FINAL) || (b.y1 < 0))    return false; 
//     if((b.y2  > IMAGE_Y_SIZE_FINAL) || (b.y2 < 0))    return false; 
// // 	EImageBW8 EBW8_Image1; 
// // 	EBW8_Image1.SetImagePtr(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL,ScratchImage,0); 
// // 	EBW8_Image1.Draw(pFrame1->GetDC()->m_hDC,1.f,1.f); pImgScrnView_PRE
// // 	EBW8_Image1.Draw(pImgScrnView_PRE->GetDC()->m_hDC,1.f,1.f); 
// // 	Sleep(1000); 
// 	memset(&ObjInfo, 0, sizeof(ObjInfo));
//     r =Obj.RegionChain(ScratchImage,NULL, b.x1, b.y1,
// 		b.x2 -b.x1, b.y2 -b.y1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, Th, &ObjInfo );
// 	if(r == 0)    return true;
// 	
// 	for(no=0; no<ObjInfo.Cnt; no++)
// 	{
// 		x1 =ObjInfo.cx[no]-ObjInfo.width[no]/2.0;
// 		y1 =ObjInfo.cy[no]-ObjInfo.height[no]/2.0;
// 		x2 =x1 +ObjInfo.width[no];
// 		y2 =y1 +ObjInfo.height[no];
// 		ddx =x2 -x1; 
// 		ddy =y2 -y1;
// 		DefSize1 =ddx;
// 		DefSize2 =ddy;
// 		if(DefSize1 > theApp.MarkPkg.ScrSizeTol && DefSize2 > theApp.MarkPkg.ScrSizeTol) 
// 		{
// 			if(DefSize1 >= DefSize2)
// 			{
// 				ScratchSize =DefSize2;
// 			}
// 			else
// 			{
// 				ScratchSize =DefSize1;
// 			}
// 			
// 			rejcnt++;
// 			
// 			pImgScrnView_FIN->BorderRect(x1, y1, x2+1, y2+1, C_MARKSCRATCH_COLOR);
// 			
// 			return false; 
// 		}
// 	}
// 	
// 	if(rejcnt)
// 	{
// 		return false;
// 	}
	
	return true;

}

//int HighAutoThreshold;
BYTE CMarkproc::FindAutoThreshold(int pno,box b)
{
	//unsigned int		i, j, k;
	unsigned int		x, y, dx, dy;
	//unsigned int		buffer[256];
	//BYTE gv;
	int cnt=0, sum=0, gsum=0, tsum=0;
    CExceptLib ExLib;

	x = b.x1;//+theApp.AlignDx;
	y = b.y1;//+theApp.AlignDy;
	dx= b.x2-b.x1;
	dy= b.y2-b.y1;

	EImageBW8& Src= pFrame1->EFind.m_Image[0];
	//ESetTraceMode(E_TRACE_SILENT);

	EROIBW8 ROI(&Src,b.x1,b.y1,dx,dy);

	//EImageBW8 Image;
    UINT32 un32Threshold;
	un32Threshold =ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);

	
	CString str;

	str.Format("AutoThreshold =%d", un32Threshold );
	pImgScrnView_FIN->TextOut(b.x1+10, b.y1+30, str, F_LIGHTGREEN, F_LIGHTGREEN, 5);
    m_nAutoThreshold = theApp.MarkPkg.AutoThreshold[pno] = un32Threshold;

	if((theApp.MarkPkg.AutoThreshold[pno] < 5) || (theApp.MarkPkg.AutoThreshold[pno] > 250))
	{
		return	true;
	}

	return	false;
}


//Get AutoThreshold 
int CMarkproc::GetAutoThreshold( int pno,int x,int y,int dx,int dy)
{
	EImageBW8& Src =pFrame1->EFind.m_Image[0];
	if(dx <0 )
	{
		x = x+dx;
		dx = abs(dx);
	}
	if(dy<0)
	{
		y= y+dy;
		dy = abs(dy);
	}

	EROIBW8 ROI(&Src, x, y, dx, dy);
    UINT32 un32Threshold;
//	ROI.Save("d:\\roi.bmp",E_FILE_FORMAT_AUTO);

	un32Threshold =ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);
    m_nAutoThreshold =un32Threshold;

	return	m_nAutoThreshold;



}

//AutoMaticaly Make MarkAlignment 0 &1
BYTE CMarkproc::FindPatternLearning(int pno,int x1,int y1,int x2,int y2,BYTE *Image,box* rTb)
{
	int alix =0, aliy =0, alidx =0, alidy =0;
	int	x =0, y =0, dx =0, dy =0, ResAliDx =0, ResAliDy =0, cfval1 =0, cfval2 =0;
	CExceptLib ExLib;
	bool flag =false;
	CRect area; 
	BYTE th =0;
	
	if(m_AutoTeaching)  
	{
		th = (BYTE)theApp.MarkPkg.AutoThreshold[0];
	}
	else
	{
		th =(BYTE)theApp.MarkPkg.Threshold;
	}
    pFrame1->EFind.MakeModelArray_Outlet(CN_FINAL, 0, x1, y1, x2-x1 , y2-y1 , IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);    //Marking Model 만들기(1ing Model[0][3]) 
	if( pFrame1->nFontType == 2 )
	{
		pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, x1, y1, x2-x1 , y2-y1 , 10, 10, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);    //Model 찾기
		if( pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 70 )
			pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, x1, y1, x2-x1 , y2-y1 , 15, 15, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);    //Model 찾기
		if( pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 70 )
			pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, x1, y1, x2-x1 , y2-y1 , 20, 20, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);    //Model 찾기
	}	
	else
		pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, x1, y1, x2-x1 , y2-y1 , 60, 60, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);    //Model 찾기
	
	theApp.MarkPkg.AlignPt[0][0].x = (float)pFrame1->EFind.m_ResultX[CN_FINAL][0];
	theApp.MarkPkg.AlignPt[0][0].y = (float)pFrame1->EFind.m_ResultY[CN_FINAL][0];
	theApp.MarkPkg.PkgNoDx[0][0] =x2-x1;
	theApp.MarkPkg.PkgNoDy[0][0] =y2-y1;

	CString strMsg;
	strMsg.Format("[PGM] FindPatternLearning , dx : %d, dy : %d",theApp.MarkPkg.PkgNoDx[0][0],theApp.MarkPkg.PkgNoDy[0][0] );
//	OutputDebugString(strMsg);


	return false;
}


//Teaching 시에 Marking Reference Position 얻기 
void CMarkproc::FindUnitRealPosition(int boxIndex)
{
	box Ub;
	int UPitchX =theApp.MarkPkg.OutPkgPitchX;    //UnitPitchX
	int UPitchY =theApp.MarkPkg.OutPkgPitchY;    //UnitPitchY
	int ColNum  =theApp.MarkPkg.PkgCol;       //한 Shut의 Package 열 수 
	int RowNum  =theApp.MarkPkg.PkgRow;      //한 Shut의 Package 행 수 

	//MarkAlign0 과 1의 길이를 얻는다. 
	int Alidx1 =theApp.MarkPkg.PkgNoDx[CN_FINAL][0];
	int Alidy1 =theApp.MarkPkg.PkgNoDy[CN_FINAL][0];
	//int Alidx2 =theApp.MarkPkg.PkgNoDx[MARK][1];
	//int Alidy2 =theApp.MarkPkg.PkgNoDy[MARK][1];	
	
	int preMarkDisX0, preMarkDisY0;    //Unit box와 mark align box와의 대충의 거리만 계산한다. 
	preMarkDisX0 =(int)(theApp.MarkPkg.AlignPt[0][0].x -Alidx1/2 +0.5) -theApp.MarkPkg.OutUnitAreaBox[boxIndex].x1;
	preMarkDisY0 =(int)(theApp.MarkPkg.AlignPt[0][0].y -Alidy1/2 +0.5) -theApp.MarkPkg.OutUnitAreaBox[boxIndex].y1;
	//preMarkDisX1 =(int)(theApp.MarkPkg.AlignPt[0][1].x -Alidx2/2 +0.5) -theApp.MarkPkg.OutUnitAreaBox[boxIndex].x1;
	//preMarkDisY1 =(int)(theApp.MarkPkg.AlignPt[0][1].y -Alidy2/2 +0.5) -theApp.MarkPkg.OutUnitAreaBox[boxIndex].y1;


	for(int i=0; i<ColNum*RowNum; i++)
	{
		Ub =theApp.MarkPkg.OutUnitAreaBox[i];
	
		if(i == boxIndex)    //Teaching Package와 같으면 
		{
			theApp.MarkPkg.PkgNoX[i][0] = (short)theApp.MarkPkg.AlignPt[0][0].x;    //모델의 중심점들 좌표 얻기 
			theApp.MarkPkg.PkgNoY[i][0] = (short)theApp.MarkPkg.AlignPt[0][0].y;
			//theApp.MarkPkg.PkgNoX[i][1] =theApp.MarkPkg.AlignPt[0][1].x;
			//theApp.MarkPkg.PkgNoY[i][1] =theApp.MarkPkg.AlignPt[0][1].y;

			pImgScrnView_FIN->CrossDraw(theApp.MarkPkg.PkgNoX[i][0],theApp.MarkPkg.PkgNoY[i][0], 20, F_YELLOW);
		}
		else     //Teaching Package가 아니면
		{
			//MarkAlign0 과 1 찾기
			pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, (short)(Ub.x1 +preMarkDisX0), (int)(Ub.y1 +preMarkDisY0), Alidx1, Alidy1, 60, 60, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
			if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 80.0)
			{
				pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, (short)(Ub.x1 + preMarkDisX0),(int)(Ub.y1 + preMarkDisY0), Alidx1, Alidy1, 80, 80, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);//, 4.0f);
				if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 80.0)
				{
					theApp.MarkPkg.PkgNoX[i][0] = (short)(Ub.x1 +preMarkDisX0 +(Alidx1/2 +0.5));
					theApp.MarkPkg.PkgNoY[i][0] = (short)(Ub.y1 +preMarkDisY0 +(Alidy1/2 +0.5));
				}
				else
				{
					theApp.MarkPkg.PkgNoX[i][0] = (short)pFrame1->EFind.m_ResultX[CN_FINAL][0]; 
					theApp.MarkPkg.PkgNoY[i][0] = (short)pFrame1->EFind.m_ResultY[CN_FINAL][0];
				}
			}
			else
			{
				theApp.MarkPkg.PkgNoX[i][0] = (short)pFrame1->EFind.m_ResultX[CN_FINAL][0];   
				theApp.MarkPkg.PkgNoY[i][0] = (short)pFrame1->EFind.m_ResultY[CN_FINAL][0];
			}
	
	
			pImgScrnView_FIN->CrossDraw(theApp.MarkPkg.PkgNoX[i][0], 
				                     theApp.MarkPkg.PkgNoY[i][0], 20, F_YELLOW);
            
		}
	}



}


//--------------------------------------------------------------------------//

inline double AngleFromXAxis(double  x1, double  y1, double  x2, double  y2)
{
	return ::Angle(VECTOR2(1, 0), VECTOR2(x2 -x1, y2 -y1));
}


double CMarkproc::Measure_degree2( double  x1, double  y1, double  x2, double  y2)
{
	return AngleFromXAxis(x1, y1, x2, y2)*RAD_TO_DEG;
/*
	double   dx, dy,l,theta,x,y;

	dx = x2 - x1;
	dy = y2 - y1;

	if(dx==0 || dy ==0) return 0;
	l = hypot(dx,dy);
	if(dx < 0)
	{
		if(dy>0)
			theta = acos(-dx/l) * 180.0/ANGLE_PI;
		else 
			theta = acos(dx/l) * 180.0/ANGLE_PI;
	}
	else
	{
		if(dy>0)
			theta = acos(-dx/l) * 180.0/ANGLE_PI;
		else
			theta = acos(dx/l) * 180.0/ANGLE_PI;
	}
	return theta;
*/
/*

	if      (x == 0)    {
		if      (y >  0)    return ( ANGLE_PI * 0.5 );
		return  ( ANGLE_PI * 1.5 );
	}
	if      (y == 0)    {
		if      (x <  0)    return  ( ANGLE_PI );
		return  ( 0 );
	}

	if      (x > 0)     {
		if      (y >  0)    return  atan( y / x )* 180.0/ANGLE_PI;
		return  ( (float)(2.f * ANGLE_PI - atan( -y / x))* 180.0/ANGLE_PI );
	}
	if      (x < 0)     {
		if      (y >  0)    return((float)(ANGLE_PI - atan( y / -x))* 180.0/ANGLE_PI);
		return  ( atan( y / x) + ANGLE_PI* 180.0/ANGLE_PI );
	}
	return  atan( y / x );
*/
}

int CMarkproc::CharPatternMatching( int x1,int y1,int dx,int dy,int adx,int ady)
{			
	BYTE ogv =0, ngv =0;
	int nNowWpixSum =0, nWpixCntr =0, nWpixCntn =0, 
		nNowBpixSum =0, nBpixCnt  =0, nWpixCntnt =0, nRefWpixCntnt =0, 
		nRefWpixCntr =0, nBpixCntr =0;
	int nRefWpixSum =0, nRefBpixSum =0, nWcntInB =0,
		nContdif =0, nCharEdgeCnt =0, nBrokenCnt =0, nExtraCnt =0;
	int nExtraGradient =0, nBrokenGradient =0;
	int x =0, y =0;
	bool bEdge;
 	int nDetectGv = 0; 

	for(y=y1; y<=y1+dy; y++)    
	{
		for(x=x1; x<=x1+dx; x++)
		{
//			ScratchImage[(x +adx) + (y+ady)*IMAGE_X_SIZE_FINAL] =0;
			
			bEdge =theApp.MarkPkg.m_CharEdgeBuf[x + y * IMAGE_X_SIZE_FINAL];
			if(bEdge) 
			{
				nCharEdgeCnt++;    
			}
			ogv =theApp.MarkPkg.ErodeImage[x + y * IMAGE_X_SIZE_FINAL];    
			ngv =CvImage[x + y * IMAGE_X_SIZE_FINAL];
			if(ogv > theApp.MarkPkg.Threshold)
			{
				nBrokenGradient =abs(nPkgTh -m_nAutoThreshold)+theApp.MarkPkg.BrokenOffsetGV;
				if((abs(ogv -ngv) > nBrokenGradient) && (ngv < (nPkgTh +30)))
				{
					BrokenImage[(x +adx) +(y +ady) *IMAGE_X_SIZE_FINAL] =abs(ogv -ngv);
					nBrokenCnt++;
				}
				
			}
			else
			{
				nExtraGradient =abs(nPkgTh -m_nAutoThreshold)+theApp.MarkPkg.OverprintOffsetGV;      
				if((abs(ogv -ngv) > nExtraGradient) && (ngv  > (m_nAutoThreshold +15)))
				{
					ExtraImage[(x + adx) +(y +ady) *IMAGE_X_SIZE_FINAL] =abs(ogv -ngv);
					nExtraCnt++;
				}
			}

			if(ngv >= (m_nAutoThreshold -10)) 
			{
				nWpixCntnt++;    

				nNowWpixSum +=ngv;    
				nWpixCntn++;
			}
			else if(ngv < (m_nAutoThreshold -10))
			{
				nWpixCntnt++;    //현재 Image의 White Pixel Count 
				nNowBpixSum +=ngv;
				nBpixCnt++;
			}
			
			if(ogv >= (theApp.MarkPkg.Threshold -10))
			{
				nRefWpixCntnt++;

				nRefWpixSum +=ogv;
				nRefWpixCntr++;
			}
			else if(ogv < (theApp.MarkPkg.Threshold -10))
			{
				nRefWpixCntnt++;
				
				nRefBpixSum +=ogv;
				nBpixCntr++;
			}
		}
	}
	
	if(theApp.MarkPkg.bIsChBroken)
	{
		if(nBrokenCnt)              
		{
			box b;
			b.x1 =x1   +adx; 
			b.y1 =y1   +ady;
			b.x2 =b.x1 +dx;
			b.y2 =b.y1 +dy;
			bool r1 =EdgeCheckBroken(BrokenImage, b, nBrokenGradient,0);
			if(!r1)
			{
				return 10;
			}
		}
	}
	if(theApp.MarkPkg.bIsOverPrint)
	{
		if(nExtraCnt)              
		{
			box b;
			b.x1 =x1   +adx; 
			b.y1 =y1   +ady;
			b.x2 =b.x1 +dx;
			b.y2 =b.y1 +dy;
		
			bool r1 =EdgeCheckOverPrint(ExtraImage, b, nExtraGradient,0);
			if(!r1)
			{
				return 11;
			}
		}
	}
	
//	if(theApp.MarkPkg.bIsChContrast)
	if(false)
	{
		char buf[40];
		if(nWpixCntn > nRefWpixCntr +(nCharEdgeCnt *2))    //double marking or contaminated
		{
			ContGv =0;
			sprintf_s(buf, "%d", 0);
			pImgScrnView_FIN->TextOut(x1 +adx, y1 +ady, buf, F_YELLOW, F_YELLOW, 4);
			
			return 12;    //contrast marking
		}

		if((nRefWpixCntr == 0) || (nWpixCntn == 0)) 
		{
			ContGv =0;
			sprintf_s(buf, "%d", 0);
			pImgScrnView_FIN->TextOut(x1 +adx, y1 +ady, buf, F_YELLOW, F_YELLOW, 4);
		
			return 12;
		}
		
		nContdif =abs((nRefWpixSum /nRefWpixCntr) -(nNowWpixSum /nWpixCntn));
		nContdif =(int)((float)(nContdif *100.0f) /0xff);
		
		if(theApp.MarkPkg.ChContGvTol < nContdif)
		{
			ContGv =nContdif;
			sprintf_s(buf, "%d", nContdif);
			pImgScrnView_FIN->TextOut(x1 +adx, y1 +ady, buf, F_YELLOW, F_YELLOW, 4);
			
			return 12;
		}
	}
	
	return 0;
	
}

int CMarkproc::NBCharPatternMatching( int x1,int y1,int dx,int dy,int adx,int ady,int diff_x,int diff_y)
{
	BYTE ogv =0, ngv =0 ;
	int nNowWpixSum =0, nWpixCntr =0, nWpixCntn =0, 
		nNowBpixSum =0, nBpixCnt  =0, nWpixCntnt =0, nRefWpixCntnt =0, 
		nRefWpixCntr =0, nBpixCntr =0;
	int nRefWpixSum =0, nRefBpixSum =0, nWcntInB =0,
		nContdif =0, nCharEdgeCnt =0, nBrokenCnt =0, nExtraCnt =0;
	int nExtraGradient =0, nBrokenGradient =0;
	int x =0, y =0;
	bool bEdge;
  
	for(y=y1; y<=y1+dy; y++)   
	{
		for(x=x1; x<=x1+dx; x++)
		{
//			ScratchImage[ (x +adx) + (y+ady)*IMAGE_X_SIZE_FINAL ] =0;
			bEdge =theApp.MarkPkg.m_CharEdgeBuf[x + y*IMAGE_X_SIZE_FINAL];
			if( bEdge ) 
			{
				nCharEdgeCnt++;    //Character Edge Count 증가 
			}
			
			ogv = theApp.MarkPkg.ErodeImage[x + y*IMAGE_X_SIZE_FINAL];    //Teaching Image    
			ngv = CvImage_NB[x + y*IMAGE_X_SIZE_FINAL];				//OpenCV 연산을 거친 Image    
			
			if(ogv > theApp.MarkPkg.Threshold)
			{
				nBrokenGradient = abs(nPkgTh -m_nAutoThreshold) + theApp.MarkPkg.BrokenOffsetGV;

				if((abs(ogv -ngv) > nBrokenGradient) && (ngv < (nPkgTh +30)))
				{
					NBBrokenImage[ (x +adx) +(y +ady) *IMAGE_X_SIZE_FINAL ] =abs(ogv -ngv);
					nBrokenCnt++;
					
					if(pFrame1->nOperationLevel == PROGRAMMER)
						pImgScrnView_FIN->SetPixel( x +adx - diff_x, y +ady - diff_y, F_LIGHTGREEN );
				}
				
			}
			else
			{
				nExtraGradient =abs(nPkgTh -m_nAutoThreshold)+theApp.MarkPkg.OverprintOffsetGV;      

				if((abs(ogv -ngv) > nExtraGradient) && (ngv  > (m_nAutoThreshold +15)))
				{
					NBExtraImage[ (x + adx) +(y +ady) *IMAGE_X_SIZE_FINAL ] =abs(ogv -ngv);
					nExtraCnt++;
				
					if(pFrame1->nOperationLevel == PROGRAMMER)
						pImgScrnView_FIN->SetPixel(x +adx - diff_x, y +ady - diff_y, F_LIGHTRED);
				}
			}

			if(ngv >= (m_nAutoThreshold -10)) 
			{
				nWpixCntnt++;    

				nNowWpixSum +=ngv;    
				nWpixCntn++;
			}
			else if(ngv < (m_nAutoThreshold -10))
			{
				nWpixCntnt++;    
			
				nNowBpixSum +=ngv;
				nBpixCnt++;
			
			}
			if(ogv >= (theApp.MarkPkg.Threshold -10))
			{
				nRefWpixCntnt++;

				nRefWpixSum +=ogv;
				nRefWpixCntr++;
			}
			else if(ogv < (theApp.MarkPkg.Threshold -10))
			{
				nRefWpixCntnt++;
				
				nRefBpixSum +=ogv;
				nBpixCntr++;
			}
		}
	}
	
	//CString strImgName,strImgName1,strImgName2;
	//strImgName.Format("D:\\ErodeImage.bmp");
	//strImgName1.Format("D:\\CvImage_NB.bmp");
	//strImgName2.Format("D:\\NBBrokenImage.bmp");

	//EImageBW8 eImg;
	//eImg.SetSize(IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL);
	//eImg.SetImagePtr(theApp.MarkPkg.ErodeImage,0);
	//eImg.Save(strImgName);

	//EImageBW8 eImg1;
	//eImg1.SetSize(IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL);
	//eImg1.SetImagePtr(CvImage_NB,0);
	//eImg1.Save(strImgName1);

	//EImageBW8 eImg2;
	//eImg2.SetSize(IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL);
	//eImg2.SetImagePtr(NBBrokenImage,0);
	//eImg2.Save(strImgName2);

	
	if(theApp.MarkPkg.bIsChBroken)
	{
		if(nBrokenCnt)              
		{
			box b;
			b.x1 =x1   +adx; 
			b.y1 =y1   +ady;
			b.x2 =b.x1 +dx;
			b.y2 =b.y1 +dy;
			bool r1 =EdgeCheckBroken(NBBrokenImage, b, nBrokenGradient,1, diff_x,diff_y);
			
			if(!r1) 
			{
				return 10;
			}
		}
	}
	
	if(theApp.MarkPkg.bIsOverPrint)
	{
		if(nExtraCnt)              
		{
			box b;
			b.x1 =x1   +adx; 
			b.y1 =y1   +ady;
			b.x2 =b.x1 +dx;
			b.y2 =b.y1 +dy;
		
			bool r1 =EdgeCheckOverPrint(NBExtraImage, b, nExtraGradient,1, diff_x,diff_y);
			if(!r1)
			{
				return 11;
			}
		}
	}
	
	if(theApp.MarkPkg.bIsChContrast)
	{					
		char buf[100];
		if(nWpixCntn > nRefWpixCntr +(nCharEdgeCnt *2))   
		{
			ContGv =0;
			sprintf_s(buf, "%d", 0);
			pImgScrnView_FIN->TextOut(x1 +adx, y1 +ady, buf, F_YELLOW, F_YELLOW, 4);
			
			return 12;    
		}

		if((nRefWpixCntr == 0) || (nWpixCntn == 0)) 
		{
			ContGv =0;
			sprintf_s(buf, "%d", 0);
			pImgScrnView_FIN->TextOut(x1 +adx, y1 +ady, buf, F_YELLOW, F_YELLOW, 4);
		
			return 12;
		}
		
		nContdif =abs((nRefWpixSum /nRefWpixCntr) -(nNowWpixSum /nWpixCntn));
		nContdif =(int)((float)(nContdif *100.0f) /0xff);
		
		if(theApp.MarkPkg.ChContGvTol < nContdif)
		{
			ContGv =nContdif;
			sprintf_s(buf, "%d", nContdif);
			pImgScrnView_FIN->TextOut(x1 +adx, y1 +ady, buf, F_YELLOW, F_YELLOW, 4);
			
			return 12;
		}
	}
	
	return 0;
	
}

//Outelt Mark Inspection 
short CMarkproc::SubBoxCorr2(BYTE uno,box ab)
{  
	//uno-> Unit Number, ab-> Surface Area
	int x1 =0, y1 =0, dx =0, dy =0;
	int adx =0, ady =0, i =0;
	double dOldDeg =0.0, dNowDeg =0.0, dNowCalcDeg = 0.0;
	int SearchRangeX = theApp.MarkPkg.OutPkgRangeX;
	int SearchRangeY = theApp.MarkPkg.OutPkgRangeY;
	char  chErr[50];
//	char  chCounteErr[50];
	
	if( theApp.MarkPkg.bChkFinEdge == FALSE )
	{
		dNowDeg  = pFrame1->EFind.m_ResultAngle[CN_FINAL][0];
		dNowCalcDeg = pFrame1->EFind.m_ResultAngle[CN_FINAL][0] - pFrame1->MarkProc.dMarkTeachAngle;
	}
	else
	{
		dNowDeg  = pFrame1->EFind.m_ResultAngle[CN_FINAL][0];
		dNowCalcDeg = pFrame1->EFind.m_ResultAngle[CN_FINAL][0] - pFrame1->MBoard.Insp1.dChipAngle - pFrame1->MarkProc.dMarkTeachAngle; // 2012
//			nNowCalcDeg = pFrame1->EFind.m_ResultAngle[CN_FINAL][0] - pFrame1->MBoard.Insp1.fChipAngle + pFrame1->MBoard.Insp1.fTeachChipAngle; // 6.0
		//티칭시 자재의 Angle값과 ChipAngle값을 빼서 보상해줌
	}

	CString strMsg;
	//strMsg.Format("ChipAngle : %.2f, MarkAngle : %.2f, TeachChipAngle = %.2f, RealAngle = %.2f", pFrame1->MBoard.Insp1.fChipAngle, pFrame1->EFind.m_ResultAngle[CN_FINAL][0], 
	//	pFrame1->MBoard.Insp1.fTeachChipAngle, nNowCalcDeg );
	double dChipAngle;
	dChipAngle = pFrame1->MBoard.Insp1.dChipAngle;

	strMsg.Format("Angle : %.2f, ChipAngle : %.2f", dNowCalcDeg, dChipAngle);
	pFrame1->WriteLog(strMsg);

	CString disp_CalcAngle, disp_ChipAngle;
	disp_CalcAngle.Format("%.2f", dNowCalcDeg);
	disp_ChipAngle.Format("Chip(%.2f)", dChipAngle);

	if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
	{
		pImgScrnView_FIN->TextOut(ab.x2, ab.y2-20, disp_CalcAngle, F_LIGHTCYAN, F_LIGHTCYAN, 15, FW_HEAVY);
		pImgScrnView_FIN->TextOut(ab.x2-15, ab.y2, disp_ChipAngle, F_LIGHTCYAN, F_LIGHTCYAN, 7, FW_HEAVY);
	}

	//Mark Angle 디스플레이 20170912 JW

	//Surface 영역에 Margin 값으로 5Pixel씩 영역을 확장한다.
	ab.x1 -=5;    ab.y1 -=5;
	ab.x2 +=5;	  ab.y2 +=5;
    
	if(ab.x1<=0) ab.x1=1; 
	if(ab.y1<=0) ab.y1=1;
	if(ab.x2>=IMAGE_X_SIZE_FINAL) ab.x2=IMAGE_X_SIZE_FINAL;
	if(ab.y2>=IMAGE_Y_SIZE_FINAL) ab.y2=IMAGE_Y_SIZE_FINAL;
    if( (theApp.MarkPkg.bIsMarkAngle == TRUE) && (fabs(dNowCalcDeg) > theApp.MarkPkg.MarkAngleTol) ) 
	{
		sprintf_s(chErr, "MARK_ANGLE_NG");
		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE )
		pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chErr, F_RED, F_RED, 35);	

//		theApp.MarkPkg.OutletRej = "_MARK_ANGLE_NG";
		return 8;    //각도 차가 4도 초과이면 리턴 reject  9  //4도  -> theApp.MarkPkg.MarkAngleTol 로 변경 JW
	}
	if((ab.x2-ab.x1)>=IMAGE_X_SIZE_FINAL) return 9;
	if((ab.y2-ab.y1)>=IMAGE_Y_SIZE_FINAL) return 9;

	RotateImage(uno, pFrame1->MBoard.InspImg[IT_FINAL], ab, (float)(-dNowDeg),
		(float)pFrame1->EFind.m_ResultX[CN_FINAL][0],
		(float)pFrame1->EFind.m_ResultY[CN_FINAL][0]);		

	//MarkAlign0 과 1의 중심점을 얻는다. 
	int Alidx1 =theApp.MarkPkg.PkgNoDx[CN_FINAL][0];
	int Alidy1 =theApp.MarkPkg.PkgNoDy[CN_FINAL][0];


	float fRatio = 60.f;
	//dihans_131205 , SubBoxCorr2 에서 FindModelArray제외 , 이미 구했으니까..
	
	//pFrame1->EFind.FindModelArray(MARK, 0, (short)(pFrame1->EFind.m_ResultX[MARK][0] - Alidx1/2),
	//	(int)(pFrame1->EFind.m_ResultY[MARK][0] -Alidy1 /2), Alidx1, Alidy1, SearchRangeX+ 20, SearchRangeY+20, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
	//if(pFrame1->EFind.m_ResultScore[MARK][0] < fRatio)
	//{
	//   pFrame1->EFind.FindModelArray(MARK, 0, (int)(pFrame1->EFind.m_ResultX[MARK][0] - Alidx1 /2),
	//   (int)(pFrame1->EFind.m_ResultY[MARK][0] -Alidy1 /2), Alidx1, Alidy1, SearchRangeX +30, SearchRangeY +30, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);//, 4.0f);
	//	if(pFrame1->EFind.m_ResultScore[MARK][0] < fRatio)
	//	{
	//		return 9;
	//	}
	//}
		pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, (short)(pFrame1->EFind.m_ResultX[CN_FINAL][0] - Alidx1/2),
		(int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] -Alidy1 /2), Alidx1, Alidy1, SearchRangeX+ 10, SearchRangeY+10, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
	if( (theApp.MarkPkg.bChkDotMark == FALSE) && (theApp.MarkPkg.bChkMarkCenterInsp == TRUE) )
	{
		if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 60.0)
		{
			pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, (short)(pFrame1->EFind.m_ResultX[CN_FINAL][0] - Alidx1/2),
				(int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] -Alidy1 /2), Alidx1, Alidy1, SearchRangeX+ 20, SearchRangeY+20, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
			if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 60.0)
			{
				pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, (int)(pFrame1->EFind.m_ResultX[CN_FINAL][0] - Alidx1 /2),
				(int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] -Alidy1 /2), Alidx1, Alidy1, SearchRangeX +30, SearchRangeY +30, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);//, 4.0f);
				if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 60.0)
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					{
//						sprintf(chCounteErr, "MARK_CENTER_NG");
//						pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chCounteErr, F_RED, F_RED, 35);
					}
//					theApp.MarkPkg.OutletRej = "_MARK_CENTER_NG";
					return 9;
				}
			}
		}
	}
	else
	{
		if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 60.0)
		{
			pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, (int)(pFrame1->EFind.m_ResultX[CN_FINAL][0] - Alidx1 /2),
				(int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] -Alidy1 /2), Alidx1, Alidy1, SearchRangeX +15, SearchRangeY +15, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);//, 4.0f);
			if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < 60.0)
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				{
//					sprintf(chCounteErr, "MARK_CENTER_NG");
//					pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chCounteErr, F_RED, F_RED, 35);
				}
//				theApp.MarkPkg.OutletRej = "_MARK_CENTER_NG";
				return 9;
			}
		}
	}


	int offsetx =0, offsety =0;
	float fadx =0.0f, fady =0.0f;
	fadx =(float)pFrame1->EFind.m_ResultX[CN_FINAL][0]-(float)theApp.MarkPkg.AlignPt[CN_FINAL][0].x ;
	fady =(float)pFrame1->EFind.m_ResultY[CN_FINAL][0]-(float)theApp.MarkPkg.AlignPt[CN_FINAL][0].y ;
	adx = (int)(fadx +0.5f);
	ady = (int)(fady +0.5f);
	
	int ret =0, nBrokenErr =0, nContErr =0, nOverPrintErr =0, nMatchErr =0;
	CvPoint2D32f center;		
	CvRect rect, rect2;				
//	BYTE* NBRebxImg =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	
	box Unitb  =theApp.MarkPkg.OutUnitAreaBox[uno];
	int UnitDx =Unitb.x2 -Unitb.x1;
	int UnitDy =Unitb.y2 -Unitb.y1;
	if(Unitb.x1<=0)  Unitb.x1=1;
	if(Unitb.y1<=0)  Unitb.y1=1;
	if(Unitb.x2>=IMAGE_X_SIZE_FINAL)  Unitb.x2=IMAGE_X_SIZE_FINAL-1;
    if(Unitb.y2>=IMAGE_Y_SIZE_FINAL)  Unitb.y2=IMAGE_Y_SIZE_FINAL-1;	
	
	UnitDx =Unitb.x2 -Unitb.x1;
	UnitDy =Unitb.y2 -Unitb.y1;


	for(int j=Unitb.y1; j<=Unitb.y1+UnitDy; j++)
        memset(CvImage +Unitb.x1 +j*IMAGE_X_SIZE_FINAL, 0, UnitDx);
	for(int j=Unitb.y1; j<=Unitb.y1+UnitDy; j++)
        memset(CvImage_NB +Unitb.x1 +j*IMAGE_X_SIZE_FINAL, 0, UnitDx);
// 	if(pFrame1->bABoard)
// 	{
// 		memcpy( pFrame1->Board.NBRebxImg , pFrame1->Board.InspImg1, IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
// 	}
// 	else
// 	{
// 		memcpy( pFrame1->MBoard.NBRebxImg, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
// 	}

	cvSetData(plImage1, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL);	

	cvSetData(plImage2, CvImage, IMAGE_X_SIZE_FINAL);

   
	float neeblex =fadx -(int)(fadx);
	float neebley =fady -(int)(fady);

	box NBbx;//,NBRebx; 
	
	if(theApp.MarkPkg.bIsChCounte == TRUE &&
	  (theApp.MarkPkg.Sboxno[0] < theApp.MarkPkg.nCharacter_Counte_Min ||
	   theApp.MarkPkg.Sboxno[0] > theApp.MarkPkg.nCharacter_Counte_Max))
	{
		sprintf(chErr, "Character_Counte_NG");
		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
		pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chErr, F_RED, F_RED, 35);	

		theApp.MarkPkg.OutletRej = "_Character_Counte_NG";
		return 9;
	}
	else if( theApp.MarkPkg.Sboxno[0] <= 0 )
	{
		sprintf(chErr, "Character_Counte_NG");
		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
		pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chErr, F_RED, F_RED, 35);	

		theApp.MarkPkg.OutletRej = "_Character_Counte_NG";
		return 9;
	}

	//if( theApp.MarkPkg.Sboxno[0] <= 0 )
	//	return 9;

	for( i=0; i< theApp.MarkPkg.Sboxno[0]; i++)
	{
		ret =0;
		x1 =theApp.MarkPkg.SboxAttr[0][i].x;   
		y1 =theApp.MarkPkg.SboxAttr[0][i].y;
		dx =theApp.MarkPkg.SboxAttr[0][i].dx;
		dy =theApp.MarkPkg.SboxAttr[0][i].dy+1;
		
		rect.x =x1 +(int)fadx;
		rect.y =y1 +(int)fady;
		rect.width  =dx;
		rect.height =dy;

		rect2.x =x1;
		rect2.y =y1;
		rect2.width  =dx;
		rect2.height =dy;
		
		center.x =(float)(dx -1) /2.0f +neeblex;
		center.y =(float)(dy -1) /2.0f +neebley;
	
		if((rect.x <= 0) || (rect.y <= 0) || (dx > (IMAGE_X_SIZE_FINAL /4)) || (dy > (IMAGE_Y_SIZE_FINAL /4)))
		{			
			sprintf(chErr, "MARK_SBOX_NG");
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chErr, F_RED, F_RED, 35);	
			theApp.MarkPkg.OutletRej = "_MARK_SBOX_NG";
			return 9;
		}
		if((rect2.x <= 0) || (rect2.y <= 0) || (dx > (IMAGE_X_SIZE_FINAL /4)) || (dy > (IMAGE_Y_SIZE_FINAL /4))) //20170905 JW 예외처리 추가
		{			
			CString str;
			str.Format("[JW]rect2 Error");
			pFrame1->WriteLog(str);
			sprintf(chErr, "MARK_SBOX2_NG");
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chErr, F_RED, F_RED, 35);	
			theApp.MarkPkg.OutletRej = "_MARK_SBOX2_NG";
			return 9;
		}
		if((center.x <= -1) || (center.x >= IMAGE_X_SIZE_FINAL) || (center.y <= -1) || (center.y >= IMAGE_Y_SIZE_FINAL))
		{				
			sprintf(chErr, "MARK_S_CENTER_NG");
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chErr, F_RED, F_RED, 35);	
			theApp.MarkPkg.OutletRej = "_MARK_S_CENTER_NG";
			return 9;
		}
		if( ((rect.x + dx) > IMAGE_X_SIZE_FINAL) || ((rect.y + dy) > IMAGE_Y_SIZE_FINAL) )	//20170905 JW 예외처리 추가
		{
			sprintf(chErr, "MARK_SBOX_NG");
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->TextOut( ab.x1 - 10, ab.y1 - 35 , chErr, F_RED, F_RED, 35);	
			theApp.MarkPkg.OutletRej = "MARK_SBOX_NG";
			
			CString strTemp;
			strTemp.Format("[JW]CV Error - %d, %d, %d, %d, %d, %d", rect.x, rect.y, rect2.x, rect2.y, dx, dy);
			pFrame1->WriteLog(strTemp);
		}
		
		cvSetImageROI(plImage1, rect);
		cvSetImageROI(plImage2, rect2);
		cvGetRectSubPix(plImage1, plImage2, center);  
		cvResetImageROI(plImage1);
		cvResetImageROI(plImage2);
		
		if(theApp.MarkPkg.bCharInsp[i])
		{				
			ret = CharPatternMatching(x1, y1, dx, dy, adx, ady);
			if( theApp.MarkPkg.ex_Chk_Char_Move )
			{									
				if( (ret == 10) || (ret == 11) || (ret == 12) /*|| (ret == 0)*/ )		//dihans_140605 , (ret == 0) 추가 해야함. 그러지 않으면 브로큰 검사 하지 않고 넘어감.
				{					
					int diff_x = 0, diff_y = 0; 
					int diff_comx = 0, diff_comy = 0 ;
					char  chErr[50];
					cvSetData(plImage1_NB, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL);	
				
					cvSetData(plImage2_NB, CvImage_NB, IMAGE_X_SIZE_FINAL);
					ret =0;
					x1 =theApp.MarkPkg.SboxAttr[0][i].x;   
					y1 =theApp.MarkPkg.SboxAttr[0][i].y;
					dx =theApp.MarkPkg.SboxAttr[0][i].dx;
					dy =theApp.MarkPkg.SboxAttr[0][i].dy+1;
					//////////////////////////////////////////////////////////////////////////
					rect.x =x1 +(int)fadx;
					rect.y =y1 +(int)fady;
					rect.width  =dx;
					rect.height =dy;
					NBbx.x1 = rect.x - theApp.MarkPkg.ex_nChar_Move ;
					NBbx.y1 = rect.y - theApp.MarkPkg.ex_nChar_Move;
					NBbx.x2 = rect.x + rect.width + theApp.MarkPkg.ex_nChar_Move;
					NBbx.y2 = rect.y + rect.height + theApp.MarkPkg.ex_nChar_Move;	

					/////////////// EMatch를 사용하여 움직인 캐릭터를 잡아 가는 루틴 시작 ////////////////////
					//dihans_140605 , 인자값 수정
					//pFrame1->EFind.NBFindModelArray(i,NBbx.x1,NBbx.y1,NBbx.x2 - NBbx.x1, NBbx.y2 - NBbx.y1, 10, 0, IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL); //by chin reduce margine 10 -> 0
					pFrame1->EFind.NBFindModelArray(i,NBbx.x1,NBbx.y1,NBbx.x2 - NBbx.x1, NBbx.y2 - NBbx.y1, 0, 0, IMAGE_X_SIZE_FINAL,IMAGE_Y_SIZE_FINAL);
					
					diff_comx = abs((int)(rect.x  - ( pFrame1->EFind.m_NBResultX[ i ] -  dx/2)) )  ;
					diff_comy = abs((int)(rect.y  - ( pFrame1->EFind.m_NBResultY[ i ] -  dy/2)) )  ;					
					if( ((diff_comx > theApp.MarkPkg.ex_nCHMOVE_DISTANCE) || (diff_comy > theApp.MarkPkg.ex_nCHMOVE_DISTANCE))  || ((pFrame1->EFind.m_NBResultScore[ i ] < theApp.MarkPkg.ex_nChar_Move_Rej) ) )
					{
						nBrokenErr++;
						diff_x = 0  ;
						diff_y = 0  ;
						rect.x = x1 +(int)fadx; 
						rect.y = y1 +(int)fady;
						rect.width  =dx;										
						rect.height =dy;						
						if( diff_comx > theApp.MarkPkg.ex_nCHMOVE_DISTANCE )
						{				
							sprintf_s(chErr, "ERROR:DIS X = %d",diff_comx);
						}
						else if(diff_comy > theApp.MarkPkg.ex_nCHMOVE_DISTANCE)
						{
							sprintf_s(chErr, "ERROR:DIS Y = %d",diff_comy);
						}
						else					
						{						
							sprintf_s(chErr, "ERROR:SHAPE");
						}
						
						pImgScrnView_FIN->TextOut( rect.x+ 10, rect.y , chErr, F_YELLOW, F_YELLOW, 6);	
						for(int xx = 0 ; xx< 2; xx++)
						{									
							pImgScrnView_FIN->BorderRect( (short)(rect.x + 1.0 - xx), (short)(rect.y + 1.0 - xx), (short)(rect.x +rect.width + xx), (short)(rect.y + rect.height + xx), F_RED );
						}		
						continue;
					}
					else
					{
						diff_x = (int)(rect.x  - ( pFrame1->EFind.m_NBResultX[ i ] -  dx/2))  ;
						diff_y = (int)(rect.y  - ( pFrame1->EFind.m_NBResultY[ i ] -  dy/2))  ;
						rect.x = (int)( pFrame1->EFind.m_NBResultX[ i ] -  dx/2) ;
						rect.y = (int)( pFrame1->EFind.m_NBResultY[ i ] -  dy/2)  ;
						rect.width  =dx;
						rect.height =dy;
					}
					
					rect2.x =x1;
					rect2.y =y1;
					rect2.width  =dx;
					rect2.height =dy;
					
					cvSetImageROI(plImage1_NB, rect);
					cvSetImageROI(plImage2_NB, rect2);
					cvGetRectSubPix(plImage1_NB, plImage2_NB, center);  
					cvResetImageROI(plImage1_NB);
					cvResetImageROI(plImage2_NB);
					x1 = x1 - ((x1  + (int)fadx) - rect.x);
					y1 = y1 - ((y1  + (int)fady) - rect.y);
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					pImgScrnView_FIN->BorderRect( (short)(rect.x + 1.0), (short)(rect.y + 1.0), (short)(rect.x +rect.width), (short)(rect.y + rect.height), F_LIGHTGRAY );
					ret =NBCharPatternMatching(x1, y1, dx, dy, adx, ady, diff_x, diff_y);
				}
				else
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					pImgScrnView_FIN->BorderRect( (short)(rect.x+1.0), (short)(rect.y+1.0), (short)(rect.x +rect.width), (short)(rect.y +rect.height), F_LIGHTGRAY);
				}
			}
			else
			{
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				pImgScrnView_FIN->BorderRect( (short)(rect.x + 1.0), (short)(rect.y + 1.0), 
				rect.x +rect.width, rect.y + rect.height, F_LIGHTGRAY );
			}
		}
		else   
		{
// 			for(int y=y1; y<=y1+dy; y++)   
// 			{
// 				for(int x=x1; x<=x1+dx; x++)
// 				{			
// 					ScratchImage[(x +adx) + (y+ady)*IMAGE_X_SIZE_FINAL] =0; 
// 				}
// 			}
		}
	
		if(ret == 10) 
		{
			nBrokenErr++;
			sprintf_s(chErr, "ERROR:BROKEN");
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->TextOut( rect.x+ 10, rect.y , chErr, F_RED, F_RED, 6);	
		}
		if(ret == 11)
		{
			nOverPrintErr++;
			sprintf_s(chErr, "ERROR:OVERPRINT");
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->TextOut( rect.x+ 10, rect.y , chErr, F_LIGHTRED, F_LIGHTRED, 6);	
		}
		
		if(ret == 12)
		{
		//	nContErr++;
		}
		
	}
	


	if(nBrokenErr >= 1)       return 10;
	if(nOverPrintErr >= 1)    return 11;
	if(nContErr >= 1)         return 12;
	pFrame1->WriteLog("[CMarkproc::SubBoxCorr2] - Insp End");
	return 0;

}

void CMarkproc::RotateImage(int uno,BYTE* dstImg,box b,float degree,float pcx,float pcy)
{
	int i,j,y;
	int dx,dy; 
	float cenx =(float)( b.x1 +(b.x2 -b.x1)/2 +0.5f);
	float ceny =(float)( b.y1 +(b.y2 -b.y1)/2 +0.5f);
	
	//ESetAngleUnit(E_ANGLE_UNIT_RADIANS);    //Angle 값이 Radians 단위로 넘어오기 때문에(0~2PI) 
	//ESetAngleUnit(E_ANGLE_UNIT_DEGREES);      //Angle 값이 Degrees 단위로 넘어오기 때문에(0~360)
	dx =b.x2 -b.x1;
	dy =b.y2 -b.y1;

    i=b.x1; j=b.y1;
	if( (i>IMAGE_X_SIZE_FINAL) || (i<0)) return ; 
    if( (i+dx>IMAGE_X_SIZE_FINAL) || (i<0)) return ; 
	if( (j>IMAGE_Y_SIZE_FINAL) || (j<0)) return ; 
    if( (j+dy>IMAGE_Y_SIZE_FINAL) || (j<0)) return ; 
	
	//unsigned char *Img = new unsigned char[dx*dy];
    //if(uno==0)	TempRotImg = new unsigned char[dx*dy];
	EImageBW8& Src =pFrame1->EFind.m_Image[0];
	EImageBW8 Src2;
 	Src2.SetSize(dx, dy);
    if(Src.Void())    return;
	EROIBW8 ROI(&Src, b.x1, b.y1, dx, dy);

	ImgScaleRotate(&ROI, pcx-(float)b.x1, pcy-(float)b.y1, pcx-(float)b.x1, pcy-(float)b.y1, 1.000f, 1.000f, -degree, &Src2, 8);
   	
	for(j=b.y1,y=0; j<b.y1+dy;j++,y++)  
	{
		memcpy(dstImg +i +j*IMAGE_X_SIZE_FINAL, Src2.GetImagePtr(0, y), dx);  
	}


/*	MbufAlloc2d(MilSystem1, dx,dy,8L+M_UNSIGNED, M_IMAGE+M_PROC, &MilModelImage1);
	MbufAlloc2d(MilSystem1, dx,dy,8L+M_UNSIGNED, M_IMAGE+M_PROC, &MilTargetImage1);
    
	for(j=b.y1,y=0; j<b.y1+dy;j++,y++)  
		memcpy(Img+y*dx,dstImg+i+j*IMAGE_X_SIZE,dx);

	MbufPut2d(MilModelImage1,0,0,dx,dy,Img);
	MbufPut2d(MilTargetImage1,0,0,dx,dy,Img);
    
	MimRotate(MilModelImage1, MilTargetImage1, degree, 
                  M_DEFAULT, M_DEFAULT, M_DEFAULT, M_DEFAULT, 
                  M_BILINEAR+M_OVERSCAN_CLEAR);

	MbufGet(MilTargetImage1,Img);

	for(j=b.y1,y=0; j<b.y1+dy;j++,y++)  
		memcpy(dstImg+i+j*IMAGE_X_SIZE,Img+y*dx,dx);
*/
	
//	MbufFree(MilTargetImage1);
//	MbufFree(MilModelImage1);

}



void CMarkproc::Init()
{
//	ScratchImage     =new unsigned char[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
    ExtraImage       =new unsigned char[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
    CvImage          =new unsigned char[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
    CvImage_NB       =new unsigned char[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	m_pTempBuf       =new unsigned char[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
    NBBrokenImage    =new unsigned char[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	NBExtraImage     =new unsigned char[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];
	m_AutoTeaching   =false;

	CvSize Size;
	Size.width  =IMAGE_X_SIZE_FINAL;
	Size.height =IMAGE_Y_SIZE_FINAL;
    plImage1 =cvCreateImageHeader(Size, 8, 1);
    plImage2 =cvCreateImageHeader(Size, 8, 1);
	plImage1_NB =cvCreateImageHeader(Size, 8, 1);
    plImage2_NB =cvCreateImageHeader(Size, 8, 1);
	BrokenSize =ContGv =OverPrintSize = ScratchSize =0;
}

//PreAlign, MarkAlign 0 &1 찾기 
bool CMarkproc::FindAlign(short pno,int Col,int Row)
{
	box insp;
	CString strMsg;
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	
	////PreAlign
	box Unitb   =theApp.MarkPkg.OutUnitAreaBox[pno];
	CRect realr =theApp.MarkPkg.PreAlignTrack;
	cx =Unitb.x1 +(Unitb.x2 -Unitb.x1)/2;
	cy =Unitb.y1 +(Unitb.y2 -Unitb.y1)/2;

	//PreAlign 찾을 영역 
    dx =realr.right  -realr.left;
	dy =realr.bottom -realr.top;
	sx =cx +theApp.MarkPkg.RefUnitDistX -dx/2;    
 	sy =cy +theApp.MarkPkg.RefUnitDistY -dy/2;

	int SearchRangeX = theApp.MarkPkg.OutPkgRangeX;
	int SearchRangeY = theApp.MarkPkg.OutPkgRangeY;

	int ShutNum = 0;
	ShutNum = pFrame1->MBoard.Insp1.ResShutNum;

	//PreAlign 보정 값 얻기 
	//움직인 보정값 얻기(PreAlign 이동 오차)
	double rDx =pFrame1->EFind.m_ResultX[CN_FINAL][PRE_ALIGN] -theApp.MarkPkg.AlignPt[CN_FINAL][PRE_ALIGN].x;
	double rDy =pFrame1->EFind.m_ResultY[CN_FINAL][PRE_ALIGN] -theApp.MarkPkg.AlignPt[CN_FINAL][PRE_ALIGN].y;

	//Reference 
	insp.x1 = (int)(theApp.MarkPkg.PkgNoX[pno][0] -dx/2 +rDx);   
	insp.y1 = (int)(theApp.MarkPkg.PkgNoY[pno][0] -dy/2 +rDy);
	insp.x2 =insp.x1 +dx;
	insp.y2 =insp.y1 +dy;
	rDx =0.0;
	rDy =0.0;

	dx =theApp.MarkPkg.PkgNoDx[CN_FINAL][0];
	dy =theApp.MarkPkg.PkgNoDy[CN_FINAL][0]; 

	if(pFrame1->MBoard.Insp1.m_Out_TestMode == TRUE)
	{
		if( (theApp.MarkPkg.bChkFinEdge ==TRUE) &&
			( (pFrame1->MBoard.Insp1.bWithOutGrab == FALSE) || (pFrame1->MBoard.Insp1.RestoreTest == TRUE) ) )
		{
			insp.x1 = (int)(theApp.MarkPkg.PkgNoX[pno][0] -dx/2 +rDx + pFrame1->MBoard.Insp1.Out_ch_left);
			insp.y1 = (int)(theApp.MarkPkg.PkgNoY[pno][0] -dy/2 +rDy + pFrame1->MBoard.Insp1.Out_ch_top);
			insp.x2 =insp.x1 +dx + pFrame1->MBoard.Insp1.Out_ch_right;
			insp.y2 =insp.y1 +dy + pFrame1->MBoard.Insp1.Out_ch_bottom;
		}
		else
		{
			insp.x1 = (int)(theApp.MarkPkg.PkgNoX[pno][0] -dx/2 +rDx);
			insp.y1 = (int)(theApp.MarkPkg.PkgNoY[pno][0] -dy/2 +rDy);
			insp.x2 =insp.x1 +dx;
			insp.y2 =insp.y1 +dy;
		}
	}
	else
	{
		if(theApp.MarkPkg.bChkFinEdge ==FALSE)
		{
			insp.x1 = (int)(theApp.MarkPkg.PkgNoX[pno][0] -dx/2 +rDx);		
			insp.y1 = (int)(theApp.MarkPkg.PkgNoY[pno][0] -dy/2 +rDy);
			insp.x2 =insp.x1 +dx;
			insp.y2 =insp.y1 +dy;
		}
		else
		{
			insp.x1 = (int)(theApp.MarkPkg.PkgNoX[pno][0] -dx/2 +rDx + pFrame1->MBoard.Insp1.Out_ch_left);			//Check_JW
			insp.y1 = (int)(theApp.MarkPkg.PkgNoY[pno][0] -dy/2 +rDy + pFrame1->MBoard.Insp1.Out_ch_top);
			insp.x2 =insp.x1 +dx + pFrame1->MBoard.Insp1.Out_ch_right;
			insp.y2 =insp.y1 +dy + pFrame1->MBoard.Insp1.Out_ch_bottom;
		}
	}

	pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy, SearchRangeX+5,SearchRangeY+5,IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 5.0f);

	float fRatio = 45.0f;
	//dihans_131207 , FindAlign , 3회 -> 2회
	if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < fRatio)
	{
		pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy,SearchRangeX+10, SearchRangeY+10, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 5.0f);
		if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < fRatio)
		{
			pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy,SearchRangeX+20, SearchRangeY+20, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 5.0f);
			if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < fRatio)
			{
				pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy,SearchRangeX+30, SearchRangeY+30, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 5.0f);
				if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < fRatio)
				{
					EVal[Col][Row] = (float)pFrame1->EFind.m_ResultScore[CN_FINAL][0];

					return false;
				}
			}
		}
	}

	//dihans_150723 , angle 추가
// 	if( fabs(Wconfig.fFinAngle) < pFrame1->EFind.m_ResultAngle[CN_FINAL][0] )
// 	{
// 		if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
// 		{
// 			strMsg.Format("Angle : %.2f",pFrame1->EFind.m_ResultAngle[CN_FINAL][0]);
// 			pImgScrnView_FIN->TextOut( insp.x1, insp.x1+10, strMsg, F_LIGHTRED, F_LIGHTRED,10);
// 		}
// 		return false;
// 	}
	
	box boxResult;
	boxResult.x1 = (int)(pFrame1->EFind.m_ResultX[CN_FINAL][0] - (dx / 2.f));
	boxResult.y1 = (int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] - (dy / 2.f));
	boxResult.x2 = (int)(pFrame1->EFind.m_ResultX[CN_FINAL][0] + (dx / 2.f));
	boxResult.y2 = (int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] + (dy / 2.f));

	if( (pFrame1->AutoTeachDlg.m_bFinEdge == FALSE) && (pFrame1->AutoTeachDlg.m_bFinCrack == FALSE) )
		pImgScrnView_FIN->BorderRect(boxResult.x1, boxResult.y1, boxResult.x2,boxResult.y2, F_LIGHTGREEN);

  	return true;
}

//dihans_131111 , 오토티칭시에는 매칭률을 낮추어 사용함.
bool CMarkproc::FindAlignAutoTeach(short pno,int Col,int Row)
{
	box insp; 
	int sx =0, sy =0, dx =0, dy =0, cx =0, cy =0;
	CString strMsg;
	
	////PreAlign
	box Unitb   =theApp.MarkPkg.OutUnitAreaBox[pno];
	CRect realr =theApp.MarkPkg.PreAlignTrack;
	cx =Unitb.x1 +(Unitb.x2 -Unitb.x1)/2;
	cy =Unitb.y1 +(Unitb.y2 -Unitb.y1)/2;
	
	//PreAlign 찾을 영역 
    dx =realr.right  -realr.left;
	dy =realr.bottom -realr.top;
	sx =cx +theApp.MarkPkg.RefUnitDistX -dx/2;
	sy =cy +theApp.MarkPkg.RefUnitDistY -dy/2;
	
	int SearchRangeX = theApp.MarkPkg.OutPkgRangeX;
	int SearchRangeY = theApp.MarkPkg.OutPkgRangeY;
	
	
	//PreAlign 보정 값 얻기 
	//움직인 보정값 얻기(PreAlign 이동 오차)
	double rDx =pFrame1->EFind.m_ResultX[CN_FINAL][PRE_ALIGN] -theApp.MarkPkg.AlignPt[CN_FINAL][PRE_ALIGN].x;
	double rDy =pFrame1->EFind.m_ResultY[CN_FINAL][PRE_ALIGN] -theApp.MarkPkg.AlignPt[CN_FINAL][PRE_ALIGN].y;
	
	//Reference 
	insp.x1 = (int)(theApp.MarkPkg.PkgNoX[pno][0] -dx/2 +rDx);   
	insp.y1 = (int)(theApp.MarkPkg.PkgNoY[pno][0] -dy/2 +rDy);
	insp.x2 =insp.x1 +dx;
	insp.y2 =insp.y1 +dy;
	rDx =0.0;
	rDy =0.0;
	
	dx =theApp.MarkPkg.PkgNoDx[CN_FINAL][0];
	dy =theApp.MarkPkg.PkgNoDy[CN_FINAL][0]; 

	//dihans_140402 , 가끔씩 값이 이상해짐, 지울 것.
	strMsg.Format("[PGM] Auto Teach Are , dx : %d , dy : %d",dx,dy);
//	OutputDebugString(strMsg);
	
	insp.x1 = (int)(theApp.MarkPkg.PkgNoX[pno][0] -dx/2 +rDx);   
	insp.y1 = (int)(theApp.MarkPkg.PkgNoY[pno][0] -dy/2 +rDy);
	insp.x2 =insp.x1 +dx;
	insp.y2 =insp.y1 +dy;
	pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy, SearchRangeX+5,SearchRangeY+5,IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);

	//FLOAT32 fResultScore = 35.0f;	//dihans_131211 , 45 -> 
	FLOAT32 fResultScore = (FLOAT32)Wconfig.nAutoTeachRatioFinal;

	strMsg.Format("[PGM] Auto Teach Ratio : %.2f",fResultScore);
//	OutputDebugString(strMsg);

	if(pFrame1->EFind.m_ResultScore[CN_FINAL][0] < fResultScore)
	{
        pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy,SearchRangeX+15, SearchRangeY+15, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		if(pFrame1->EFind.m_ResultScore[0][0] < fResultScore)
		{
			pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy,SearchRangeX+30, SearchRangeY+30, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
			if(pFrame1->EFind.m_ResultScore[0][0] < fResultScore)
			{
				pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy,SearchRangeX+40, SearchRangeY+40, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
				if(pFrame1->EFind.m_ResultScore[0][0] < fResultScore)
				{
					pFrame1->EFind.FindModelArray_Outlet(CN_FINAL, 0, insp.x1, insp.y1, dx, dy,SearchRangeX+50, SearchRangeY+50, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
					if(pFrame1->EFind.m_ResultScore[0][0] < fResultScore)
					{
						EVal[Col][Row] = (float)pFrame1->EFind.m_ResultScore[CN_FINAL][0];
						strMsg.Format("[PGM] Match result : %f < %f",pFrame1->EFind.m_ResultScore[CN_FINAL][0],fResultScore);
						//				OutputDebugString(strMsg);
						return false;
					}
				}
			}
		}
	}
	
	//pImgScrnView_FIN->BorderRect(ResultBox[PkgNo], C_MARKALIGN_COLOR);
	return true;
}



//이미지 변화(경사도) 구하기 
void CMarkproc::GetGradient(box b,BYTE* Gradient)
{
    int dx =b.x2 -b.x1, dy =b.y2 -b.y1;
	int buf[256];
	int gSum =0, gCnt =0, i =0, j =0;
	int LowVal =0, HighVal =0;

	for(int i=0; i<256; i++)    buf[i] =0;    //Buffer 초기화 

	//
	for(int i=b.x1; i<b.x2; i++)
	{
		for(j=b.y1; j<b.y2; j++)
		{
			if((i <= 0) || (j <= 0))    continue;
			if((i >= IMAGE_X_SIZE_FINAL) || (j >=IMAGE_Y_SIZE_FINAL))    continue;
		
			buf[pFrame1->MBoard.InspImg[IT_FINAL][i +j*IMAGE_X_SIZE_FINAL]]++; 
		   //
		}
	}
	
	//
	for(int i=0; i<256; i++)
	{
		gCnt +=buf[i];
		gSum +=buf[i] *i;
	
		if(gCnt > (int)(dx *dy *0.4))    break;
	}
	if(gCnt <= 0)    
	{
		*Gradient =50; 
		return;
	}
	LowVal =(int)(gSum /gCnt);
	nPkgTh =LowVal +10;

	//
	gCnt =0; 
	gSum =0;
	for(int i=255; i>=0; i--)
	{
		gCnt +=buf[i];
		gSum +=buf[i] *i;
		if(gCnt > (int)(dx *dy *0.3))    break;
	}

	if(gCnt <= 0)
	{
		*Gradient =50;
		return; 
	}
	HighVal =(int)(gSum /gCnt);

	if(HighVal > LowVal)
	{
		*Gradient = (int)((HighVal +LowVal) /2);
	}
	else 
	{
		*Gradient =0;
	}
}



//Outlet Mask 영역 만들기 
void CMarkproc::SetMask(int pno, box ISBox,bool Teach)
{
	RECT    rAngleRect; 

// 	if(pno == 0)
// 	{
// 		rAngleDiff.left = ISBox.x1 - theApp.MarkPkg.MaskTrack.left;
// 		rAngleDiff.top = ISBox.y1 - theApp.MarkPkg.MaskTrack.top;
// 		rAngleDiff.right = ISBox.x2 - theApp.MarkPkg.MaskTrack.right;
// 		rAngleDiff.bottom = ISBox.y2 - theApp.MarkPkg.MaskTrack.bottom;
// 	}
// 
// 		rAngleRect.left = ISBox.x1 - rAngleDiff.left;
// 		rAngleRect.top = ISBox.y1 - rAngleDiff.top;
// 		rAngleRect.right = ISBox.x2 - rAngleDiff.right;
// 		rAngleRect.bottom = ISBox.y2 - rAngleDiff.bottom;

 		rAngleRect.left = ISBox.x1;
 		rAngleRect.top = ISBox.y1;
 		rAngleRect.right = ISBox.x2;
 		rAngleRect.bottom = ISBox.y2;



	for(int i=rAngleRect.left; i<rAngleRect.right; i++)
	{
		for(int j=rAngleRect.top; j<rAngleRect.bottom; j++) 
		{
			if((i <= 0) || (i >= IMAGE_X_SIZE_FINAL))    continue;
			if((j <= 0) || (j >= IMAGE_Y_SIZE_FINAL))    continue;
			
			pFrame1->MBoard.InspImg[IT_FINAL][ i + j * IMAGE_X_SIZE_FINAL ] =0;	
		}
	}
}

void CMarkproc::ConfirmBoxRegion(box* b)
{
	if(b->x1 <=0)  b->x1 = 1;
	if(b->y1 <=0)  b->y1 = 1;

	if(b->x2 >=IMAGE_X_SIZE_FINAL)  b->x2 = IMAGE_X_SIZE_FINAL-1;
	if(b->y2 >=IMAGE_Y_SIZE_FINAL)  b->y2 = IMAGE_Y_SIZE_FINAL-1;
}

bool CMarkproc::InspMark(int HorGrabNo, int VerGrabNo)
{
	m_strResultDesc = "";
	
	box TeachBox, b, Ub, Surb; 
	short i =0, j =0, ErrorCnt =0, ma =0;
	int dx =0, dy =0, cx =0, cy =0, ret =0, nErrorNo =0, m =0, n =0;

	memset(ExtraImage,   0, IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	memset(BrokenImage,  0, IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	memset(NBBrokenImage,   0, IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	memset(NBExtraImage, 0 ,IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	for(m = 0; m < 100; m++)//Error Buffer Initial
	{
		for(n = 0; n < 100; n++)
		{
			ErrorNo[m][n] = C_MARKGOOD;
			EVal[m][n]    = 0;
		}
	}                                  

    int PkgNo	= 0;
    int PkgCol	= theApp.MarkPkg.PkgCol; //VER 3
	int PkgRow	= theApp.MarkPkg.PkgRow; //Hor 2

	//dihans_140609
	if( (PkgCol * PkgRow) <= 0 )
		return false;
	
	int m_TrayColNum = theApp.MarkPkg.TrayColNum; // 8
	int m_TrayRowNum = theApp.MarkPkg.TrayRowNum; // 20

	if( PkgCol <= 0 ) PkgCol = 1;
	if (PkgRow <= 0 ) PkgRow = 1;
	int HorGrabNum = m_TrayColNum/PkgCol;
	if( m_TrayColNum%PkgCol ) 
		HorGrabNum+=1;
	int VerGrabNum = 
		m_TrayRowNum/PkgRow;
	if( m_TrayRowNum%PkgRow ) 
		VerGrabNum+=1;

	int NonInspCol,NonInspRow;

	NonInspCol = m_TrayColNum%PkgCol;
	NonInspRow = m_TrayRowNum%PkgRow;
	CString strError, strVal, strErrMsg;

	
	// 움직인 보정값 얻기(PreAlign 이동 오차)	
	double rDx = pFrame1->EFind.m_ResultX[CN_FINAL][PRE_ALIGN] -theApp.MarkPkg.AlignPt[CN_FINAL][PRE_ALIGN].x;
	double rDy = pFrame1->EFind.m_ResultY[CN_FINAL][PRE_ALIGN] -theApp.MarkPkg.AlignPt[CN_FINAL][PRE_ALIGN].y;
	rDx = 0.0;
	rDy = 0.0;

	BOOL bFinEdgeResult = FALSE;
	BOOL bChipOutResult = FALSE;
	BOOL bCrackResult = FALSE;
	BOOL bDarkResult = FALSE;
 
	for(i = 0; i < theApp.MarkPkg.PkgRow; i++)
	{
		for(j = 0; j < theApp.MarkPkg.PkgCol; j++)
		{
			// 토탈 유닛개수와 한번찍을 때 검사하는 유닛의 개수가 일치하지 않을경우를 체크해 준다. 
			if( HorGrabNo == (HorGrabNum-1) )	// 마지막 Col 인 경우  
			{
				if(NonInspCol  !=0) 
					if(j >= NonInspCol) { 
						PkgNo++;
						continue; 
					}
			}
			
			if( VerGrabNo == (VerGrabNum-1) )	// 마지막 Col 인 경우  
			{
				if(NonInspRow  !=0) 
					if(i >= NonInspRow) { 
						PkgNo++; 
						continue; 
					}
			}			
			BrokenSize = ContGv = OverPrintSize = XmarkSize = ScratchSize = 0;
			
			Ub = theApp.MarkPkg.OutUnitAreaBox[PkgNo];	// Package Area
			cx = Ub.x1 + (Ub.x2 -Ub.x1)/2;				// Package 중심 좌표 
			cy = Ub.y1 + (Ub.y2 -Ub.y1)/2;

//			pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitAreaBox[PkgNo], C_MARKGOOD_COLOR);	

			//결과 Display 를 위한 Box 
			ResultBox[PkgNo].x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + (int)rDx;
			ResultBox[PkgNo].y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + (int)rDy;
			ResultBox[PkgNo].x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 + (int)rDx;
			ResultBox[PkgNo].y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 + (int)rDy;

			BOOL Test_Mode = false;
			BOOL Restore_Mode = false;
			int ShutNum = 0;

			Test_Mode = pFrame1->MBoard.Insp1.m_Out_TestMode;
			Restore_Mode = pFrame1->MBoard.Insp1.RestoreTest;

			if(Test_Mode)
			{
				if(Restore_Mode)
				{
					ShutNum = pFrame1->MBoard.Insp1.ResShutNum;

					pFrame1->MBoard.Insp1.Out_ch_left =0;
					pFrame1->MBoard.Insp1.Out_ch_top =0;
					pFrame1->MBoard.Insp1.Out_ch_right =0;
					pFrame1->MBoard.Insp1.Out_ch_bottom =0;
				}
				else
				{
					pFrame1->MBoard.Insp1.Out_ch_left =0;
					pFrame1->MBoard.Insp1.Out_ch_top =0;
					pFrame1->MBoard.Insp1.Out_ch_right =0;
					pFrame1->MBoard.Insp1.Out_ch_bottom =0;
				}
			}

			if(Test_Mode == FALSE)
			{
				ShutNum = pFrame1->MBoard.Insp1.ShutNum;
				pFrame1->MBoard.Insp1.Out_ch_left =0;
				pFrame1->MBoard.Insp1.Out_ch_top =0;
				pFrame1->MBoard.Insp1.Out_ch_right =0;
				pFrame1->MBoard.Insp1.Out_ch_bottom =0;

				pFrame1->MBoard.Insp1.Out_Edge_left[ShutNum][i*2+j] = 0;
				pFrame1->MBoard.Insp1.Out_Edge_top[ShutNum][i*2+j] = 0;
				pFrame1->MBoard.Insp1.Out_Edge_right[ShutNum][i*2+j] = 0;
				pFrame1->MBoard.Insp1.Out_Edge_bottom[ShutNum][i*2+j] = 0;

			}

			if(theApp.MarkPkg.bChkFinEmp == TRUE)
			{
				BOOL bEmptyPocket = false;

				if(Test_Mode)
				{
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					{
						bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);

						if(bEmptyPocket == TRUE )
						{
							PkgNo++;
							continue;
						}
					}
				}
				else
				{
					bEmptyPocket = pFrame1->MBoard.Insp1.Out_EmptyPocketInspection(i,j);

					if(bEmptyPocket == TRUE)
					{
						ErrorNo[j][i] = C_MARKALIGN;
						ErrorCnt++;
						PkgNo++;
						continue;
					}
				}
			}

			//171127 , Outlet edge 구현 (ChipOut, Crack 추가)
			CRect AlignRect;
			double dnowChipAngle;
			BOOL bWithOutGrab = FALSE;
			bWithOutGrab = pFrame1->MBoard.Insp1.bWithOutGrab;

			if( (Test_Mode == TRUE) )
			{
				if( (theApp.MarkPkg.bChkFinEdge == TRUE) && ((pFrame1->AutoTeachDlg.m_bFinEdge == TRUE) || (pFrame1->AutoTeachDlg.m_bFinCrack == TRUE) 
					|| (bWithOutGrab==TRUE) || (Restore_Mode == TRUE) ) )
				{
					bFinEdgeResult = pFrame1->MBoard.Insp1.InspFinEdge(i,j,0,0);

					//AlignRect.left = theApp.MarkPkg.OutUnitEdgeTrack.left - theApp.MarkPkg.OutPkgPitchX*i + pFrame1->MBoard.Insp1.Out_ch_left;
					//AlignRect.top = theApp.MarkPkg.OutUnitEdgeTrack.top + theApp.MarkPkg.OutPkgPitchY*j + pFrame1->MBoard.Insp1.Out_ch_top;
					//AlignRect.right = theApp.MarkPkg.OutUnitEdgeTrack.right - theApp.MarkPkg.OutPkgPitchX*i + pFrame1->MBoard.Insp1.Out_ch_right;
					//AlignRect.bottom = theApp.MarkPkg.OutUnitEdgeTrack.bottom + theApp.MarkPkg.OutPkgPitchY*j + pFrame1->MBoard.Insp1.Out_ch_bottom;
					AlignRect.left = pFrame1->MBoard.Insp1.Out_ch_Rect.left;
					AlignRect.top = pFrame1->MBoard.Insp1.Out_ch_Rect.top;
					AlignRect.right = pFrame1->MBoard.Insp1.Out_ch_Rect.right;
					AlignRect.bottom = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom;
					dnowChipAngle = pFrame1->MBoard.Insp1.dChipAngle;

					//ErrorNo[j][i] = C_MARKPOS_X;
					//pImgScrnView_FIN->BorderRect(ResultBox[PkgNo], C_MARKPOS_COLOR);

					//ErrorCnt++;

					if(AlignRect.left < 1 || AlignRect.left > IMAGE_X_SIZE_FINAL
						|| AlignRect.right < 1 || AlignRect.right > IMAGE_X_SIZE_FINAL
						|| AlignRect.top < 1 || AlignRect.top > IMAGE_Y_SIZE_FINAL
						|| AlignRect.bottom < 1 || AlignRect.bottom > IMAGE_Y_SIZE_FINAL)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
							pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1,"AlignRect NG", C_MARKALIGN, C_MARKALIGN, 10);

						PkgNo++;
						continue;
					}

					if(bFinEdgeResult == FALSE)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
							pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+10, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "NG", F_LIGHTRED, F_LIGHTRED, 25);

						PkgNo++;
						continue;
					}

					if( fabs(dnowChipAngle) > theApp.MarkPkg.dFinEdgeAngle)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "Angle NG", F_LIGHTRED, F_LIGHTRED, 25);

						PkgNo++;
						continue;
					}


					if(theApp.MarkPkg.bChkFinChipOut == TRUE || theApp.MarkPkg.bChkFinCrack == TRUE)
					{
						if( theApp.MarkPkg.bChkChipPass == TRUE )
						{
							bDarkResult = pFrame1->MBoard.Insp1.CheckDarkValue(AlignRect);
						}
						if(bDarkResult == FALSE)
						{
							if(theApp.MarkPkg.bChkFinChipOut == TRUE)
								bChipOutResult = pFrame1->MBoard.Insp1.InspFinChipOut(AlignRect);
							if(theApp.MarkPkg.bChkFinCrack == TRUE)
								bCrackResult = pFrame1->MBoard.Insp1.inspFinCrack(AlignRect);
						}

						if(bChipOutResult == TRUE)
						{
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "NG", F_LIGHTRED, F_LIGHTRED, 25);
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+30) , (short)(AlignRect.top+50), "Chip Out NG", F_LIGHTMAGENTA, F_LIGHTMAGENTA, 15);

							PkgNo++;
							continue;
						}
						if(bCrackResult == TRUE)
						{
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "NG", F_LIGHTRED, F_LIGHTRED, 25);
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+30) , (short)(AlignRect.top+50), "Crack NG",F_LIGHTMAGENTA, F_LIGHTMAGENTA,15);
	
							PkgNo++;
							continue;
						}

					}
					if( pFrame1->AutoTeachDlg.m_bFinEdge == TRUE || pFrame1->AutoTeachDlg.m_bFinEdge == TRUE )
					{
						pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "OK", F_LIGHTGREEN, F_LIGHTGREEN, 25);

						PkgNo++;
						continue;
					}
				}

			}
			else
			{

				if(theApp.MarkPkg.bChkFinEdge == TRUE)
				{
					//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL]);
					bFinEdgeResult = pFrame1->MBoard.Insp1.InspFinEdge(i,j,0,0);
					//pFrame1->EFind.ImageTransfer(1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, pFrame1->MBoard.InspImg[IT_FINAL_EDGE]);
// 					AlignRect.left = theApp.MarkPkg.OutUnitEdgeTrack.left - theApp.MarkPkg.OutPkgPitchX*i + pFrame1->MBoard.Insp1.Out_ch_left;
// 					AlignRect.top = theApp.MarkPkg.OutUnitEdgeTrack.top + theApp.MarkPkg.OutPkgPitchY*j + pFrame1->MBoard.Insp1.Out_ch_top;
// 					AlignRect.right = theApp.MarkPkg.OutUnitEdgeTrack.right - theApp.MarkPkg.OutPkgPitchX*i + pFrame1->MBoard.Insp1.Out_ch_right;
// 					AlignRect.bottom = theApp.MarkPkg.OutUnitEdgeTrack.bottom + theApp.MarkPkg.OutPkgPitchY*j + pFrame1->MBoard.Insp1.Out_ch_bottom;
					AlignRect.left = pFrame1->MBoard.Insp1.Out_ch_Rect.left;
					AlignRect.top = pFrame1->MBoard.Insp1.Out_ch_Rect.top;
					AlignRect.right = pFrame1->MBoard.Insp1.Out_ch_Rect.right;
					AlignRect.bottom = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom;
					dnowChipAngle = pFrame1->MBoard.Insp1.dChipAngle;

					if(AlignRect.left < 1 || AlignRect.left > IMAGE_X_SIZE_FINAL
						|| AlignRect.right < 1 || AlignRect.right > IMAGE_X_SIZE_FINAL
						|| AlignRect.top < 1 || AlignRect.top > IMAGE_Y_SIZE_FINAL
						|| AlignRect.bottom < 1 || AlignRect.bottom > IMAGE_Y_SIZE_FINAL)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
							pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1,"AlignRect NG", C_MARKALIGN, C_MARKALIGN, 10);

						ErrorNo[j][i] = C_EDGEALIGN;

						ErrorCnt++;

						PkgNo++;
						continue;
					}

					if(bFinEdgeResult == FALSE)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
							pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+10 , theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "NG", F_LIGHTRED, F_LIGHTRED, 25);

						ErrorNo[j][i] = C_EDGEALIGN;

						ErrorCnt++;

						PkgNo++;
						continue;
					}

					if( fabs(dnowChipAngle) > theApp.MarkPkg.dFinEdgeAngle)
					{
						if(pFrame1->AutoTeachDlg.m_bFinEdge == TRUE)
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "Angle NG", F_LIGHTRED, F_LIGHTRED, 25);

						ErrorNo[j][i] = C_EDGEALIGN;

						ErrorCnt++;

						PkgNo++;
						continue;
					}
					//-------------------------------------------------------------------------------------------------------------------ChipOut, Crack 검사
					//CRect AlignRect;

					if(theApp.MarkPkg.bChkFinChipOut == TRUE || theApp.MarkPkg.bChkFinCrack == TRUE)
					{
						if( theApp.MarkPkg.bChkChipPass == TRUE )
						{
							bDarkResult = pFrame1->MBoard.Insp1.CheckDarkValue(AlignRect);
						}
						if(bDarkResult == FALSE)
						{
							if(theApp.MarkPkg.bChkFinChipOut == TRUE)
								bChipOutResult = pFrame1->MBoard.Insp1.InspFinChipOut(AlignRect);
							if(theApp.MarkPkg.bChkFinCrack == TRUE)
								bCrackResult = pFrame1->MBoard.Insp1.inspFinCrack(AlignRect);
						}
						//--------------------------------------------------------------------------------------------------------------------------------------------
						if(bChipOutResult == TRUE)
						{
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "NG", F_LIGHTRED, F_LIGHTRED, 25);
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+30) , (short)(AlignRect.top+50), "Chip Out NG", F_LIGHTMAGENTA, F_LIGHTMAGENTA, 15);
							ErrorNo[j][i] = C_MARKCONTRAST;

							ErrorCnt++;

							PkgNo++;

							continue;
						}
						if(bCrackResult == TRUE)
						{
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "NG", F_LIGHTRED, F_LIGHTRED, 25);
							pImgScrnView_FIN->TextOut( (short)(AlignRect.left+30) , (short)(AlignRect.top+50), "Crack NG",F_LIGHTMAGENTA, F_LIGHTMAGENTA,15);
							ErrorNo[j][i] = C_MARKSCRATCH;

							ErrorCnt++;

							PkgNo++;

							continue;
						}

					}
					if( pFrame1->AutoTeachDlg.m_bFinEdge == TRUE || pFrame1->AutoTeachDlg.m_bFinCrack == TRUE )
						pImgScrnView_FIN->TextOut( (short)(AlignRect.left+10) , (short)(AlignRect.top+10), "OK", F_LIGHTGREEN, F_LIGHTGREEN, 25);
				}


			}
			if(theApp.MarkPkg.bChkFinEdge == TRUE)
			{
				if( pFrame1->MBoard.Insp1.bWithOutGrab == FALSE )
				{
					if(pFrame1->MBoard.Insp1.Edge1.x-3 < 0 || pFrame1->MBoard.Insp1.Edge1.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge1.y-3 < 0 || pFrame1->MBoard.Insp1.Edge1.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point1 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}
					if(pFrame1->MBoard.Insp1.Edge2.x-3 < 0 || pFrame1->MBoard.Insp1.Edge2.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge2.y-3 < 0 || pFrame1->MBoard.Insp1.Edge2.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point2 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}
					if(pFrame1->MBoard.Insp1.Edge3.x-3 < 0 || pFrame1->MBoard.Insp1.Edge3.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge3.y-3 < 0 || pFrame1->MBoard.Insp1.Edge3.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point3 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}
					if(pFrame1->MBoard.Insp1.Edge4.x-3 < 0 || pFrame1->MBoard.Insp1.Edge4.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge4.y-3 < 0 || pFrame1->MBoard.Insp1.Edge4.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point4 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}
					if(pFrame1->MBoard.Insp1.Edge5.x-3 < 0 || pFrame1->MBoard.Insp1.Edge5.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge5.y-3 < 0 || pFrame1->MBoard.Insp1.Edge5.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point5 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}
					if(pFrame1->MBoard.Insp1.Edge6.x-3 < 0 || pFrame1->MBoard.Insp1.Edge6.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge6.y-3 < 0 || pFrame1->MBoard.Insp1.Edge6.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point6 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}
					if(pFrame1->MBoard.Insp1.Edge7.x-3 < 0 || pFrame1->MBoard.Insp1.Edge7.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge7.y-3 < 0 || pFrame1->MBoard.Insp1.Edge7.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point7 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}
					if(pFrame1->MBoard.Insp1.Edge8.x-3 < 0 || pFrame1->MBoard.Insp1.Edge8.x > IMAGE_X_SIZE_FINAL-3
						|| pFrame1->MBoard.Insp1.Edge8.y-3 < 0 || pFrame1->MBoard.Insp1.Edge8.y > IMAGE_Y_SIZE_FINAL-3)
					{
						pImgScrnView_FIN->TextOut(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1+5, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1+10, "Edge Point8 NG", F_LIGHTRED, F_LIGHTRED, 15);
						PkgNo++;
						continue;
					}

					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge1.x, (short)pFrame1->MBoard.Insp1.Edge1.y, 3, F_LIGHTGREEN);
					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge2.x, (short)pFrame1->MBoard.Insp1.Edge2.y, 3, F_LIGHTGREEN);
					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge3.x, (short)pFrame1->MBoard.Insp1.Edge3.y, 3, F_LIGHTGREEN);
					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge4.x, (short)pFrame1->MBoard.Insp1.Edge4.y, 3, F_LIGHTGREEN);
					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge5.x, (short)pFrame1->MBoard.Insp1.Edge5.y, 3, F_LIGHTGREEN);
					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge6.x, (short)pFrame1->MBoard.Insp1.Edge6.y, 3, F_LIGHTGREEN);
					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge7.x, (short)pFrame1->MBoard.Insp1.Edge7.y, 3, F_LIGHTGREEN);
					pImgScrnView_FIN->CrossDraw((short)pFrame1->MBoard.Insp1.Edge8.x, (short)pFrame1->MBoard.Insp1.Edge8.y, 3, F_LIGHTGREEN);
				}
			}
			else
			{
				//if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				//{
				//	//
				//	if(CheckChipRotate( PkgNo, j, i, theApp.MarkPkg.OutUnitAreaBox[PkgNo] ))
				//	{
				//		pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitAreaBox[PkgNo], C_MARKGOOD_COLOR);
				//	}
				//	else
				//	{
				//		pImgScrnView_FIN->BorderRect(theApp.MarkPkg.OutUnitAreaBox[PkgNo], C_MARKCHIPROTATE_COLOR);

				//		ErrorNo[j][i] = C_MARKALIGN;
				//		
				//		OutputDebugString("[PGM] Final-Chip Rotate Error");
				//		m_strResultDesc.Format("[ERR] FINAL-CHIP ROTATE_%d_%d",i,j);
				//		pFrame1->WriteLog(m_strResultDesc);

				//		ErrorCnt++;	
				//		PkgNo++;
				//		continue;
				//	}
				//}

				
			}
					
			CString strXmarkGV;			
			if( !FindAlign(PkgNo, j, i) )  
			{
				ErrorNo[j][i] = C_MARKALIGN;
				ErrorCnt++;	
				//pImgScrnView_FIN->BorderRect(ResultBox[PkgNo], C_MARKALIGN_COLOR);
//				OutputDebugString("[PGM] Final-FindAlign Error");
				m_strResultDesc.Format("Pre_Align_%d_%d",i,j);
				pFrame1->WriteLog(m_strResultDesc);
			}
			else							// Align Fail 이 아닌 경우 
			{
				//MarkOCR
#ifdef _DEBUG
				bMarkOCR = FALSE; //test용
#endif

				if(bMarkOCR == FALSE)
				{
					
					if( theApp.MarkPkg.bChkMarkOCR == TRUE )
					{
						int sx,sy,ex,ey = 0;
						if( theApp.MarkPkg.nMarkRotate == 0 || theApp.MarkPkg.nMarkRotate == 180)
						{
							sx = theApp.MarkPkg.MatchBox.left-15;
							sy = theApp.MarkPkg.MatchBox.bottom - theApp.MarkPkg.MarkOCRTrack.Height()-10;
							ex = theApp.MarkPkg.MatchBox.right+15;
							ey = theApp.MarkPkg.MatchBox.bottom+10;
							//CString strRectMsg2;
							//strRectMsg2.Format(_T("Vertical MatchBox : L:%d,T:%d,R:%d,B:%d"), sx, sy, ex, ey);
							//pFrame1->WriteLog(strRectMsg2);
						}
						else
						{
							sx = theApp.MarkPkg.MatchBox.left-15;
							sy = theApp.MarkPkg.MatchBox.top-10;
							ex = theApp.MarkPkg.MatchBox.left + theApp.MarkPkg.MarkOCRTrack.Width()+10;
							ey = theApp.MarkPkg.MatchBox.bottom+10;
							//CString strRectMsg2;
							//strRectMsg2.Format(_T("Vertical MatchBox : L:%d,T:%d,R:%d,B:%d"), sx, sy, ex, ey);
							//pFrame1->WriteLog(strRectMsg2);
						}

						OCRInspCnt++;
						if(Out_OCR_Insp(sx, sy, ex, ey))
						{
							//pFrame1->WriteLog("[CMarkproc::Inspmark] Out_OCR_Insp OK! ");
							pFrame1->LanInface.WriteFinalOcrRead();
							//pFrame1->WriteLog("[CMarkproc::Inspmark] WriteFinalOcrRead Out ");
						}
						else
						{
							if(OCRInspCnt == theApp.MarkPkg.PkgCol*theApp.MarkPkg.PkgRow)
							{
								bOCRNotRead = TRUE;
								//pFrame1->WriteLog("[CMarkproc::Inspmark] bOCRNotRead - TRUE");
								pFrame1->LanInface.WriteFinalOcrRead();
								bOCRNotRead = FALSE;
								//pFrame1->WriteLog("[CMarkproc::Inspmark] bOCRNotRead - FALSE");
							}
						}
					}
				}

				//pFrame1->WriteLog("[CMarkproc::Inspmark] GetAutoThreshold ROI Box Cal Before");

				TeachBox.x1 = theApp.MarkPkg.RMarkTeachBox.x1 +(int)rDx;
				TeachBox.y1 = theApp.MarkPkg.RMarkTeachBox.y1 +(int)rDy; 
				TeachBox.x2 = theApp.MarkPkg.RMarkTeachBox.x2 +(int)rDx; 
				TeachBox.y2 = theApp.MarkPkg.RMarkTeachBox.y2 +(int)rDy;
				dx = TeachBox.x2 -TeachBox.x1;
				dy = TeachBox.y2 -TeachBox.y1;
				b.x1 = (int)(pFrame1->EFind.m_ResultX[CN_FINAL][0] + theApp.MarkPkg.RefMarkDistX - (theApp.MarkPkg.MarkTrack.Width()/2  +0.5));
				b.y1 = (int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] + theApp.MarkPkg.RefMarkDistY - (theApp.MarkPkg.MarkTrack.Height()/2 +0.5));				
				b.x2 = b.x1 +theApp.MarkPkg.MarkTrack.Width();
				b.y2 = b.y1 +theApp.MarkPkg.MarkTrack.Height();	
				
				//CString strRectMsg3;
				//strRectMsg3.Format(_T("AutoThreshold ROI Box(&b) : L:%d,T:%d,R:%d,B:%d"), b.x1, b.y1, b.x2, b.y2);
				//pFrame1->WriteLog(strRectMsg3);

				ConfirmBoxRegion(&b);
				//pFrame1->WriteLog("[CMarkproc::Inspmark] ConfirmBoxRegion OK");

				int nThreshold = GetAutoThreshold(PkgNo, b.x1, b.y1, b.x2 -b.x1, b.y2 -b.y1);

				//CString strRectMsg4;
				//strRectMsg4.Format(_T("nThreshold : %d"), nThreshold);
				//pFrame1->WriteLog(strRectMsg4);
				
				///////////////////////////////////////////////////////////////////////////////////
//				if( theApp.MarkPkg.bIsMarkPosition )    // Mark Position Check 
//				{						
//					int difx = 0, dify = 0;
//					int nowcx, nowcy, oldcx, oldcy;
//					
//					if(theApp.MarkPkg.bChkFinEdge == FALSE)
//					{
//						if(Test_Mode)
//						{
//							nowcx = (int)abs(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1-pFrame1->EFind.m_ResultX[CN_FINAL][0]);
//							nowcy = (int)abs(theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1-pFrame1->EFind.m_ResultY[CN_FINAL][0]);					
//							oldcx = abs(theApp.MarkPkg.OutUnitAreaBox[0].x1-theApp.MarkPkg.PkgNoX[CN_FINAL][0]);
//							oldcy = abs(theApp.MarkPkg.OutUnitAreaBox[0].y1-theApp.MarkPkg.PkgNoY[CN_FINAL][0]);
//						}
//						else
//						{
//							nowcx = (int)abs(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1-pFrame1->EFind.m_ResultX[CN_FINAL][0]);
//							nowcy = (int)abs(theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1-pFrame1->EFind.m_ResultY[CN_FINAL][0]);					
//							oldcx = abs(theApp.MarkPkg.OutUnitAreaBox[0].x1-theApp.MarkPkg.PkgNoX[CN_FINAL][0]);
//							oldcy = abs(theApp.MarkPkg.OutUnitAreaBox[0].y1-theApp.MarkPkg.PkgNoY[CN_FINAL][0]);
//						}
//					}
//					else
//					{
//						nowcx = (int)abs(theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1-pFrame1->EFind.m_ResultX[CN_FINAL][0]); 
//						nowcy = (int)abs(theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1-pFrame1->EFind.m_ResultY[CN_FINAL][0]);					
//						oldcx = abs(theApp.MarkPkg.OutUnitAreaBox[0].x1-theApp.MarkPkg.PkgNoX[CN_FINAL][0]);
//						oldcy = abs(theApp.MarkPkg.OutUnitAreaBox[0].y1-theApp.MarkPkg.PkgNoY[CN_FINAL][0]);
//					}
//					
//					difx = abs(oldcx - nowcx);
//					dify = abs(oldcy - nowcy);
//									
//					if( (difx > theApp.MarkPkg.MarkPosTol) || (dify > theApp.MarkPkg.MarkPosTol) ) 
//					{
//						ErrorNo[j][i] = C_MARKPOS;
//						if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
//						pImgScrnView_FIN->BorderRect(ResultBox[PkgNo], C_MARKPOS_COLOR);
//						
//						if(difx > dify)	EVal[j][i] = (float)difx;
//						else			EVal[j][i] = (float)dify;
//						
//						ErrorCnt++;
//
//						PkgNo++;
////						OutputDebugString("[PGM] Final-C_MARKPOS Error");
//						m_strResultDesc.Format("Pos_%d_%d",i,j);
//						pFrame1->WriteLog(m_strResultDesc);
//						continue;
//					}
//				}		
				if( theApp.MarkPkg.bIsMarkPosition2 )
				{	
					//////////////////////////////////////////////////////////////////////////
					pFrame1->WriteLog("[CMarkproc::Inspmark] - Mark Position Insp Start ");
					box PosBox;
					box MaskBox;
					int	MaskPitchX = theApp.MarkPkg.OutPkgPitchX;
					int	MaskPitchY = theApp.MarkPkg.OutPkgPitchY;
					//int nHeight = (theApp.MarkPkg.SurfaceTrack.top-theApp.MarkPkg.OutUnitAreaBox[0].y1) - theApp.MarkPkg.MarkPosTol;
					
					if( (Test_Mode == TRUE) && (bWithOutGrab == TRUE) )
					{
						PosBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1;
						PosBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1;
						PosBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2;			
						PosBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2;
						
						MaskBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
						MaskBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
						MaskBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;			
						MaskBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;
					}
					else
					{
						if(theApp.MarkPkg.bChkFinEdge == FALSE)
						{
							PosBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1;
							PosBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1;
							PosBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2;			
							PosBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2;
							
							MaskBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
							MaskBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
							MaskBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;			
							MaskBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;
						}
						else
						{
							PosBox.x1 = pFrame1->MBoard.Insp1.Out_ch_Rect.left;
							PosBox.y1 = pFrame1->MBoard.Insp1.Out_ch_Rect.top;
							PosBox.x2 = pFrame1->MBoard.Insp1.Out_ch_Rect.right;
							PosBox.y2 = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom;

							MaskBox.x1 = pFrame1->MBoard.Insp1.Out_ch_Rect.left + theApp.MarkPkg.nFinMaskLeftDist;
							MaskBox.y1 = pFrame1->MBoard.Insp1.Out_ch_Rect.top + theApp.MarkPkg.nFinMaskTopDist;
							MaskBox.x2 = pFrame1->MBoard.Insp1.Out_ch_Rect.right - theApp.MarkPkg.nFinMaskRightDist;			
							MaskBox.y2 = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - theApp.MarkPkg.nFinMaskBottomDist;
						}
					}

					if(PosBox.x1 < 0 || PosBox.x1 >IMAGE_X_SIZE_FINAL
						|| PosBox.x2 < 0 || PosBox.x2 > IMAGE_X_SIZE_FINAL
						|| PosBox.y1 < 0 || PosBox.y1 > IMAGE_Y_SIZE_FINAL
						|| PosBox.y2 < 0 || PosBox.y2 > IMAGE_Y_SIZE_FINAL)
					{
						strErrMsg.Format("[Error] Mark Pos [Pkg %d/%d] - Insp ROI", i, j);  
						pFrame1->WriteLog("[CMarkproc::Inspmark] - Mark Position Fail ");
						ErrMessage(strErrMsg,1);	

						ErrorNo[j][i] = C_MARKPOS;
						ErrorCnt++;
						PkgNo++;
						continue;
					}
						

					if( IS_Position(PkgNo,PosBox, MaskBox) ) {
						ErrorNo[j][i] = C_MARKPOS;
						if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
						pImgScrnView_FIN->BorderRect(PosBox, C_MARKPOS_COLOR);
							
						CString strThreshold;									
						strThreshold.Format("GV = %d", nThreshold);			
						if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
						pImgScrnView_FIN->TextOut(PosBox.x1+10, PosBox.y1+10, (LPCTSTR)strThreshold, F_LIGHTGREEN, F_LIGHTGREEN, 15, FW_HEAVY);
						ErrorCnt++;
						PkgNo++;
//						OutputDebugString("[PGM] Final- bIsMarkPosition2 Error");
						m_strResultDesc.Format("Pos2_%d_%d",i,j);
						pFrame1->WriteLog(m_strResultDesc);
						continue;
					}
				}
				///////////////////////////////////////////////////////////////////////////////////
				
				GetGradient(b, &Gradient);				// Marking 영역의 이미지 경사도 구하기 

				CString strSCRGV;
				
				// Mark 검사 영역은 mark align0의 위치로 부터 Mark Area 까지의 거리를 기준으로 정함. 							
				Surb.x1 = (int)(pFrame1->EFind.m_ResultX[CN_FINAL][0] -(theApp.MarkPkg.MarkTrack.Width()/2  +0.5));
				Surb.y1 = (int)(pFrame1->EFind.m_ResultY[CN_FINAL][0] -(theApp.MarkPkg.MarkTrack.Height()/2 +0.5));			
				Surb.x2 = Surb.x1 +theApp.MarkPkg.MarkTrack.Width();
				Surb.y2 = Surb.y1 +theApp.MarkPkg.MarkTrack.Height();
				
				//pImgScrnView_FIN->BorderRect(Surb, F_LIGHTGREEN);
				box RunAngleBox;

				if( (Test_Mode == TRUE) && (bWithOutGrab == TRUE) )
				{
					RunAngleBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nRunMarkLeftDist;
					RunAngleBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nRunMarkTopDist;
					RunAngleBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nRunMarkRightDist;
					RunAngleBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nRunMarkBottomDist;  // y1, y2모두 박스 하단기준으로 Dist만큼 올라가 영역설정
				}
				else
				{
					if(theApp.MarkPkg.bChkFinEdge == FALSE)
					{
						RunAngleBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nRunMarkLeftDist;
						RunAngleBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nRunMarkTopDist;
						RunAngleBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nRunMarkRightDist;
						RunAngleBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nRunMarkBottomDist;
					}
					else
					{
						RunAngleBox.x1 = pFrame1->MBoard.Insp1.Out_ch_Rect.left + theApp.MarkPkg.nRunMarkLeftDist;
						RunAngleBox.y1 = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - theApp.MarkPkg.nRunMarkTopDist;
						RunAngleBox.x2 = pFrame1->MBoard.Insp1.Out_ch_Rect.right - theApp.MarkPkg.nRunMarkRightDist;
						RunAngleBox.y2 = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - theApp.MarkPkg.nRunMarkBottomDist;
					}
				}

				if( theApp.MarkPkg.bIsRunMarkAngle )
				{
					if( !ChkRunMarkAngle( PkgNo, RunAngleBox, 0 ) )
					{	
						ErrorNo[j][i] = C_RUNMARKANGLE;    // Mark Angle Error 
//						EVal[j][i]    = DiffAngle;						
						ErrorCnt++;
						m_strResultDesc.Format("Angle_%d_%d",i,j);
						pFrame1->WriteLog(m_strResultDesc);
						PkgNo++;
						continue;
					}
				}
	
				/************************************************************************/
 				/*  패키지 별로 마스크 처리                                             */
 				/************************************************************************/
				if(theApp.MarkPkg.bChkMask)
				{
					int	MaskPitchX = theApp.MarkPkg.OutPkgPitchX;
					int	MaskPitchY = theApp.MarkPkg.OutPkgPitchY;

 					box PosBox;
					if( (Test_Mode == TRUE) && (bWithOutGrab == TRUE) )
					{
						PosBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
						PosBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
						PosBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;			
						PosBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;
					}
					else
					{
						if (theApp.MarkPkg.bChkFinEdge == FALSE)
						{
							PosBox.x1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1 + theApp.MarkPkg.nFinMaskLeftDist;
							PosBox.y1 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1 + theApp.MarkPkg.nFinMaskTopDist;
							PosBox.x2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 - theApp.MarkPkg.nFinMaskRightDist;			
							PosBox.y2 = theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 - theApp.MarkPkg.nFinMaskBottomDist;
						}
			
						else
						{
							PosBox.x1 = pFrame1->MBoard.Insp1.Out_ch_Rect.left + theApp.MarkPkg.nFinMaskLeftDist;
							PosBox.y1 = pFrame1->MBoard.Insp1.Out_ch_Rect.top + theApp.MarkPkg.nFinMaskTopDist;
							PosBox.x2 = pFrame1->MBoard.Insp1.Out_ch_Rect.right - theApp.MarkPkg.nFinMaskRightDist;			
							PosBox.y2 = pFrame1->MBoard.Insp1.Out_ch_Rect.bottom - theApp.MarkPkg.nFinMaskBottomDist;
						}
					}
					
					SetMask(PkgNo, PosBox);								
				}	
			
				ret = SubBoxCorr2(PkgNo, Surb);			// Marking 품질 검사		
				if( ret == 8 ) 
				{						// Mark Angle Error   				
					ErrorNo[j][i] = C_MARKANGLE;					
					ErrorCnt++;
				}
				else if( ret == 9 ) 
				{						// Mark Align Error   				
					ErrorNo[j][i] = C_MARKALIGN;					
					ErrorCnt++;
					m_strResultDesc.Format("C_Align_%d_%d",i,j);
				}
				else if( ret == 10 ) 
				{					// Mark Broken Error 				
					ErrorNo[j][i] = C_MARKBROKEN;
					EVal[j][i]    = (float)BrokenSize;					
					ErrorCnt++;				
					m_strResultDesc.Format("Broken_%d_%d",i,j);
				}
				else if( ret == 11 ) 
				{					// Mark OverPrint Error 				
					ErrorNo[j][i] = C_MARKOVERPRINT;
					EVal[j][i]    = (float)OverPrintSize;					
					ErrorCnt++;					
					m_strResultDesc.Format("OPrint_%d_%d",i,j);
				}						
				else if( ret == 12 ) 
				{					// Mark Contrast Error  				
					ErrorNo[j][i] = C_MARKCONTRAST;
					EVal[j][i]    = (float)ContGv;					
					ErrorCnt++;			
					m_strResultDesc.Format("Cont_%d_%d",i,j);
				}
				
				if( ret == 8 || ret == 9 || ret == 10 || ret == 11 || ret == 12 )
					pFrame1->WriteLog(m_strResultDesc);

				if( theApp.MarkPkg.bIsScratch )			// Scratch 검사 하는 경우 
				{		
					if( !EdgeCheckScratch(PkgNo, Surb, Gradient) )
					{
						ErrorNo[j][i] = C_MARKSCRATCH;	// Mark Scratch Error 
						EVal[j][i]    = (float)ScratchSize;						
						ErrorCnt++;
						m_strResultDesc.Format("Scratch_%d_%d",i,j);
						pFrame1->WriteLog(m_strResultDesc);
					}
				}				
			}
		
			PkgNo++;
		}
	}
	
    if(VerGrabNo == 0)
	{
		

	}
    ErrMsgDisplay(HorGrabNo,VerGrabNo);					// Display Error Massage & Save Error Image 
	
	if( ErrorCnt > 0 )
		return false;
	
	return true;	
}

//Display of Mark Error
void CMarkproc::ErrMsgDisplay(int HorGrabNo, int VerGrabNo)
{
	int pno =0, sx =0, sy =0, nErrNum =0;
	CString sErr, sFErrMsg;
	
    int PkgNo			= 0;
	int PkgCol			= theApp.MarkPkg.PkgCol;
	int PkgRow			= theApp.MarkPkg.PkgRow;	
	int m_TrayColNum	= theApp.MarkPkg.TrayColNum;
	int m_TrayRowNum	= theApp.MarkPkg.TrayRowNum;

	
	if( PkgCol <= 0 ) 
		PkgCol=1;
	int HorGrabNum = m_TrayColNum/PkgCol;
	if(m_TrayColNum%PkgCol) 
		HorGrabNum += 1;
	if( PkgRow <=0 ) 
		PkgRow = 1;
	int VerGrabNum = m_TrayRowNum/PkgRow;
	if(m_TrayRowNum%PkgRow) 
		VerGrabNum += 1;

	int NonInspCol = m_TrayColNum%PkgCol;
	int NonInspRow = m_TrayRowNum%PkgRow;
    bool bAutoMode = pFrame1->AutoProc.GetFinAutoMode();

	for(int j = 0; j < theApp.MarkPkg.PkgRow; j++)
	{
		for(int i=0; i<theApp.MarkPkg.PkgCol; i++)
		{
			if(HorGrabNo == HorGrabNum-1)		// 마지막 Col 인 경우  
			{
				if(NonInspCol  !=0) 
				  if(i >= NonInspCol)   { PkgNo++; continue; }
			}

			if(VerGrabNo == VerGrabNum-1)		// 마지막 Col 인 경우   
			{
               if(NonInspRow  !=0) 
				   if(j >= NonInspRow)  { PkgNo++; continue; }
			}

			sErr     ="";
			sFErrMsg ="";

			sx = ResultBox[PkgNo].x1 ;
			sy = ResultBox[PkgNo].y1 -10;
			
			if( ErrorNo[i][j] == C_MARKGOOD )			// Good 인 경우 
			{
				if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode)		// Save Image Test 가 아니면 
				{
					if(m_TestRun != 1)
					{
						if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
						{
							pFrame1->Desc.DlgDesc1.OutGood++;					// Outlet Good Count 증가 
						}
					}
					pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKGOOD);
					pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=1;
				}		
			
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				pImgScrnView_FIN->TextOut(sx, sy, "OK", F_LIGHTGREEN, F_LIGHTGREEN, 15, FW_HEAVY);				
			}			
			else if( ErrorNo[i][j] == C_NOMARK )		// No Mark 인 경우 
			{
				if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode)
					pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_NOMARK);

				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					pImgScrnView_FIN->TextOut(sx, sy, "OK", F_LIGHTGREEN, F_LIGHTGREEN, 15, FW_HEAVY);
				pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
			}			
			else if( ErrorNo[i][j] == C_MARKXMARK )		// Xmark 인 경우 
			{	
				if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
				{

					if(m_TestRun != 1)
					{
						if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
						{
							pFrame1->Desc.DlgDesc1.XMark++;					
						}
					}
					pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKXMARK);
					pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
				}			

				sErr	+= "XMARK ERROR!";
				nErrNum  = C_MARKXMARK;				
				if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE)
				pImgScrnView_FIN->TextOut(sx, sy, "XMARK", F_LIGHTMAGENTA, F_LIGHTMAGENTA, 15, FW_HEAVY);
			}
			else										// Reject 인 경우 
			{
				sErr ="OUTLET REJECT-";
				if(m_TestRun != 1)
				{
					if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
					{
						pFrame1->Desc.DlgDesc1.OutRej++;		// Outlet Good Count 증가 
					}	
				//	pImgScrnView_FIN->TextOut(sx, sy, "NG", F_LIGHTGREEN, F_LIGHTGREEN, 15, FW_HEAVY);
				}

				if( ErrorNo[i][j] == C_MARKSCRATCH )  
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.Scratch++;
							}
						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKSCRATCH);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}	

					sErr	+= "SCRATCH ERROR!";
					nErrNum  = C_MARKSCRATCH;
					pImgScrnView_FIN->TextOut(sx, sy, "NG", F_LIGHTRED, F_LIGHTRED, 15, FW_HEAVY);
				}
				else if( ErrorNo[i][j] == C_MARKBROKEN )
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.Broken++;						
							}

						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKBROKEN);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}	

					sErr	+= "BROKEN ERROR!";
					nErrNum  = C_MARKBROKEN;
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					pImgScrnView_FIN->TextOut(sx, sy, "NG", F_LIGHTRED, F_LIGHTRED, 15, FW_HEAVY);
				}
				else if( ErrorNo[i][j] == C_MARKCONTRAST )
				{
					if(!pFrame1->MBoard.Insp1.RestoreTest && bAutoMode)
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.Contrast++;					    
							}

						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKCONTRAST);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}	

					sErr	+= "CONTRAST ERROR!";
					nErrNum  = C_MARKCONTRAST;
				}
				else if( ErrorNo[i][j] == C_MARKALIGN ) 
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.Align++;					    
							}

						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKALIGN);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}	

					sErr	+= "M_ALIGN ERROR!";
					nErrNum  = C_MARKALIGN;
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					pImgScrnView_FIN->TextOut(sx, sy, "NG", F_LIGHTRED, F_LIGHTRED, 15, FW_HEAVY);
				}
				else if( ErrorNo[i][j] == C_MARKPOS ) 
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.MarkPos++;						
							}
						}

						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKPOS);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}

					sErr	+= "POS. ERROR!";
					nErrNum  = C_MARKPOS;
					pImgScrnView_FIN->TextOut(sx, sy, "NG_POS",F_LIGHTRED, F_LIGHTRED, 15, FW_HEAVY);
				}
				else if( ErrorNo[i][j] == C_MARKANGLE ) 
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.MarkAngle++;						
							}
						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKANGLE);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}	

					sErr	+= "MARK ANGLE. ERROR!";
					nErrNum  = C_MARKANGLE;
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
						pImgScrnView_FIN->TextOut(sx, sy, "NG", F_LIGHTRED, F_LIGHTRED, 15, FW_HEAVY);
				}
				else if( ErrorNo[i][j] == C_RUNMARKANGLE ) 
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								//pFrame1->Desc.DlgDesc1.MarkAngle++;						
							}
						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKPOS);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}	

					sErr	+= "RUNMARK ANGLE. ERROR!";				
					nErrNum  = C_RUNMARKANGLE;

					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
						pImgScrnView_FIN->TextOut(sx, sy, "RUNMARK ANGLE NG", F_LIGHTRED, F_LIGHTRED, 35, FW_HEAVY);
				}
				else if( ErrorNo[i][j] == C_MARKOVERPRINT )
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.OverPrint++;						
							}
						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_MARKOVERPRINT);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}					

					sErr	+= "O_PRINT ERROR!";
					nErrNum  = C_MARKOVERPRINT;
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
					pImgScrnView_FIN->TextOut(sx, sy, "NG", F_LIGHTRED, F_LIGHTRED, 15, FW_HEAVY);
				}

				else if( ErrorNo[i][j] == C_EDGEALIGN ) 
				{
					if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
					{
						if(m_TestRun != 1)
						{
							if(pFrame1->MBoard.Insp1.m_Out_TestMode == FALSE)
							{
								pFrame1->Desc.DlgDesc1.EdgeAlign++;					    
							}

						}
						pFrame1->Chart.DlgChart1.SetError(i+HorGrabNo*PkgCol, j+VerGrabNo*PkgRow,0,C_NOMARK);
						pFrame1->MBoard.Insp1.ResData[i+HorGrabNo*PkgCol][j+VerGrabNo*PkgRow]=0;
					}	
					
					sErr	+= "M_EDGE ALIGN ERROR!";
					nErrNum  = C_EDGEALIGN;
					
					if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
						pImgScrnView_FIN->TextOut(sx, sy, "NG", F_LIGHTRED, F_LIGHTRED, 35, FW_HEAVY);
				}
				
				if( !pFrame1->MBoard.Insp1.RestoreTest && bAutoMode )
				{
					pFrame1->pErrLogDb.AddLog(pFrame1->MBoard.InspImg[IT_FINAL], sErr, theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1
						, theApp.MarkPkg.OutUnitAreaBox[PkgNo].x2 -theApp.MarkPkg.OutUnitAreaBox[PkgNo].x1
						, theApp.MarkPkg.OutUnitAreaBox[PkgNo].y2 -theApp.MarkPkg.OutUnitAreaBox[PkgNo].y1
						, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, true);
				}				
			}
			PkgNo++;			
		}	
   }
   pFrame1->Desc.DlgDesc1.OutCountUpdate();
   pFrame1->Desc.DlgDesc1.OutDescCountUpdate(); 
}

//Outlet Mark PreAlign 찾기 

BOOL CMarkproc::GetMarkOutLine(box b, box *outb, BYTE Th)
{
	int r=0,no;
	bool err=false;
	short cno=0;
	long x1,y1,x2,y2;
	short MinCharSizeX =(short)theApp.MarkPkg.nMinCharWidth;
	short MinCharSizeY =(short)theApp.MarkPkg.nMinCharHeight;
	CPoint OBJpoint[200];

	OBJINFO ObjInfo;
	memset(&ObjInfo, 0, sizeof(ObjInfo));
	
	CEasyObject Obj;
	r = Obj.RegionChain(pFrame1->MBoard.InspImg[IT_FINAL],NULL, b.x1, b.y1,
		b.x2 -b.x1, b.y2 -b.y1, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, Th, &ObjInfo );

	if(r == 0)    return FALSE;

	float fMinHeight = 10000;		// 글자 높이 최소값
	float fMaxHeight = 0;			// 글자 높이 최대값
	int nRowsCY[10];			// 글자 한 줄의 센터Y값
	int nRowsEndX[10];			// 글자 한 줄에서 맨 우측의 X값
	int nGroupNo = 0;			// 글자 구성 줄 수
	memset(nRowsCY, 0, sizeof(int)*10);
	memset(nRowsEndX, 0, sizeof(int)*10);

	for(no=0; no<ObjInfo.Cnt; no++)
	{
		x1 = (long)(ObjInfo.cx[no]-ObjInfo.width[no]/2.0);
		y1 = (long)(ObjInfo.cy[no]-ObjInfo.height[no]/2.0);
		x2 = (long)(ObjInfo.cx[no]+ObjInfo.width[no]/2.0 +1);
		y2 = (long)(ObjInfo.cy[no]+ObjInfo.height[no]/2.0 +1);

		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->BorderRect((short)x1,(short)y1,(short)x2,(short)y2,F_LIGHTBLUE);

		if(!IsInserBox(no, ObjInfo) )
		{
			if((ObjInfo.width[no] > MinCharSizeX) && (ObjInfo.height[no] > MinCharSizeY))
			{
				if(cno > MAXSUBBOX-1)    continue;
				CharTempBox[cno].x1 =x1 -1;	   CharTempBox[cno].y1 =y1 -1;	
				CharTempBox[cno].x2 =x2 +1;	   CharTempBox[cno].y2 =y2 +1;	
				OBJpoint[cno].x = (LONG)ObjInfo.cx[no];
				OBJpoint[cno].y = (LONG)ObjInfo.cy[no];

				// End Line 비교를 위해 사용할 변수 2줄 추가
				int nCurrCY = (CharTempBox[cno].y2 + CharTempBox[cno].y1) / 2;
				int nRightX = CharTempBox[cno].x2;

				cno++;

				// End Line 비교를 위해 추가(가로마킹일 경우만)----------------------------------
				if((theApp.MarkPkg.bChkEndLineDiff == TRUE) && (theApp.MarkPkg.nMarkRotate == 0 ))
				{
					if(ObjInfo.height[no] < fMinHeight)
						fMinHeight = ObjInfo.height[no];

					if(ObjInfo.height[no] > fMaxHeight)
						fMaxHeight = ObjInfo.height[no];

					if(nGroupNo == 0)
						nGroupNo = 1;

					BOOL bCalcDone = FALSE;

					for(int nRows = 0 ; nRows < nGroupNo ; nRows++)
					{
						if(bCalcDone)
							continue;

						if(nGroupNo > 9)	// 예외처리
							continue;

						if(nRowsCY[nRows] == 0)
						{
							nRowsCY[nRows] = nCurrCY;
							nRowsEndX[nRows] = nRightX;
							nGroupNo++;
							bCalcDone = TRUE;
						}
						else if(nCurrCY >= (nRowsCY[nRows] - int(fMaxHeight / 1.5)) && nCurrCY <= (nRowsCY[nRows] + int(fMaxHeight / 1.5)))
						{
							// 현재의 줄에 있을 때
							nRowsCY[nRows] = (nRowsCY[nRows] + nCurrCY) / 2;

							if(nRightX > nRowsEndX[nRows])
								nRowsEndX[nRows] = nRightX;

							bCalcDone = TRUE;
						}
					}
				}
				//---------------------------------------------------------------------------
			}
		}
	}

	int OcrLen = pFrame1->m_strMarkOCR.GetLength();
	//theApp.MarkPkg.bChkMarkOCRDownChar;
	int selCnt = OcrLen - theApp.MarkPkg.nMarkLineOCRNum;
//	CPoint cptemp;
//	CPoint SelPoint[200];
   //-----------------------------정렬
//	for(int t=0; t<cno; t++)
//	{
//		for(int k=t+1; k<cno; k++)
//		{
//			if(OBJpoint[t].y < OBJpoint[k].y)
//			{
//				cptemp = OBJpoint[t];
//				OBJpoint[t] = OBJpoint[k];
//				OBJpoint[k] = cptemp;
//			}
//	
//		}
//	}
	//---------------------------------------------------------
//	for( t=0; t<selCnt; t++)
//	{
//		SelPoint[t].x = OBJpoint[t].x;
//		SelPoint[t].y = OBJpoint[t].y;
//	}
//
//
//	for( t=0; t<selCnt; t++)
//	{
//		for(int k=t+1; k<selCnt; k++)
//		{
//			if(SelPoint[t].x > SelPoint[k].x)
//			{
//				cptemp = SelPoint[t];
//				SelPoint[t] = SelPoint[k];
//				SelPoint[k] = cptemp;
//			}
//		
//		}
//	}
//	float fMarkAngle = 0.0f;
//	if(!((SelPoint[selCnt-1].y == SelPoint[0].y) || (SelPoint[selCnt-1].x == SelPoint[0].x)) )
//	{
//		fMarkAngle = ((float)SelPoint[selCnt-1].y - (float)SelPoint[0].y)/((float)SelPoint[selCnt-1].x - (float)SelPoint[0].x);
//		fMarkAngle = fMarkAngle*RAD_TO_DEG;
//	}
//	
//	pImgScrnView_FIN->CrossDraw(SelPoint[0].x, SelPoint[0].y, 30, F_LIGHTRED);
//	pImgScrnView_FIN->CrossDraw(SelPoint[selCnt-1].x, SelPoint[selCnt-1].y, 30, F_LIGHTRED);
//----------------------------------------------------------------------------------------------------------------------------------
	if((theApp.MarkPkg.bChkEndLineDiff == TRUE) && (theApp.MarkPkg.nMarkRotate == 0 ))
	{
	   // 정렬
		for(int k = 0 ; k < 9 ; k++)
		{
			if(nRowsCY[k] == 0)
				continue;
		
			for(int j = k+1 ; j < 10 ; j++)
			{
				if( nRowsCY[j] == 0 )
					continue;
			
				if(nRowsCY[j] < nRowsCY[k])
				{
					int nTempY = nRowsCY[k];
					int nTempX = nRowsEndX[k];
				
					nRowsCY[k] = nRowsCY[j];
					nRowsEndX[k] = nRowsEndX[j];
				
					nRowsCY[j] = nTempY;
					nRowsEndX[j] = nTempX;
				}
			}
		}
	
		int nNum;
		if(theApp.MarkPkg.nTeachLineNum == 3)
			nNum = 1;
		else
			nNum = 0;	
		
		if( abs(nRowsEndX[nNum] - nRowsEndX[nNum+1]) > theApp.MarkPkg.nDiff_EndLine )	// 190715 DK : 여기 수정 10은 px 단위인데 파라미터로 뺄 것
		{
			pImgScrnView_FIN->LineDraw(nRowsEndX[nNum], short(nRowsCY[nNum] - fMaxHeight/2), nRowsEndX[nNum], short(nRowsCY[nNum] + fMaxHeight/2), F_LIGHTRED);
			pImgScrnView_FIN->LineDraw(nRowsEndX[nNum+1], short(nRowsCY[nNum+1] - fMaxHeight/2), nRowsEndX[nNum+1], short(nRowsCY[nNum+1] + fMaxHeight/2), F_LIGHTRED);
			return FALSE;
		}
		else
		{
			pImgScrnView_FIN->LineDraw(nRowsEndX[nNum], nRowsCY[nNum]-10, nRowsEndX[nNum]+10, nRowsCY[nNum]-10, F_LIGHTGREEN);
			pImgScrnView_FIN->LineDraw(nRowsEndX[nNum]+10, nRowsCY[nNum]-10, nRowsEndX[nNum+1]+10, nRowsCY[nNum+1]+10, F_LIGHTGREEN);
			pImgScrnView_FIN->LineDraw(nRowsEndX[nNum+1], nRowsCY[nNum+1]+10, nRowsEndX[nNum+1]+10, nRowsCY[nNum+1]+10, F_LIGHTGREEN);
		}
   }
//-----------------------------------------------------------------------------------------------------------------------------------------------------------
    
	if(cno > MAXSUBBOX)    cno =MAXSUBBOX-1;    
	int min=10000, max=0;
	box ChBox[MAXSUBBOX]; // MAXSUBBOX 크기로 배열 선언

	for(int i=0; i<cno; i++)
	{
		ChBox[i].x1 =CharTempBox[i].x1;
		ChBox[i].y1 =CharTempBox[i].y1;
		ChBox[i].x2 =CharTempBox[i].x2;
		ChBox[i].y2 =CharTempBox[i].y2;
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	///// Edit for Find Two Point Char (Red Cross) Only Same Line :: 250616 kms

	for(int i=0; i<cno; i++)
	{
		if(ChBox[i].y1 < min)
		{
			min =ChBox[i].y1; 
		}
	}
	outb->y1 =min;
	min=10000;    max =0;

	for(int i=0; i<cno; i++)
	{
		if(ChBox[i].x1 < min) 
		{
			min =ChBox[i].x1; 
		}
	}
	outb->x1 =min;
	min=10000; max=0;

	for(int i=0; i<cno; i++)
	{
		if(ChBox[i].x2 > max)
		{
			max =ChBox[i].x2; 
		}
	}
	outb->x2 =max;
	min=10000; max=0;

	for(int i=0; i<cno; i++)
	{
		if(ChBox[i].y2 > max)
		{
			max =ChBox[i].y2; 
		}
	}
	outb->y2 =max;

	//-------------------------------------------------------------------------마킹 각도 측정
	int nScore[MAXSUBBOX]; 
	memset(nScore, 0, sizeof(int)*MAXSUBBOX); 

	/// :: Find First Red Cross 
	int nX_k = outb->x1;
	int nY_k = outb->y2;
	for(int i=0; i<cno; i++)
	{
		int chX1 = ChBox[i].x1;
		int chY2 = ChBox[i].y2;
		nScore[i] =  abs(nX_k - chX1) + abs(nY_k - chY2);
	}
	int	k = 0;
	for(int i=0; i<cno-1; i++)
	{
		if( nScore[k] > nScore[i+1] )
		{
			k = i+1;
		}
	}
	pImgScrnView_FIN->CrossDraw( (ChBox[k].x1+ChBox[k].x2)/2, (ChBox[k].y1+ChBox[k].y2)/2, 30, F_LIGHTRED);
	/// :: Find First Red Cross End

	// Only characters on the same line in ChBox[k]
	std::vector<int> same_line_indices;
	int k_center_x = (ChBox[k].x1 + ChBox[k].x2) / 2; // Hor. Center Coordinate
	int k_center_y = (ChBox[k].y1 + ChBox[k].y2) / 2; // Ver. Center Coordinate

	int tolerance_x = 0; 
	int tolerance_y = 0; 
	int nMinWidth = 10000;
	int nMaxWidth = 0;

	for(int i=0; i<cno; i++)
	{
		int currentWidth = ChBox[i].x2 - ChBox[i].x1;
		if(currentWidth < nMinWidth)
			nMinWidth = currentWidth;
		if(currentWidth > nMaxWidth)
			nMaxWidth = currentWidth;
	}

	if (theApp.MarkPkg.nMarkRotate == 90 || theApp.MarkPkg.nMarkRotate == 270)
		tolerance_x = (nMaxWidth > 0) ? int(nMaxWidth / 1.5) : 10; 
	else
		tolerance_y = (fMaxHeight > 0) ? int(fMaxHeight / 1.5) : 10; 


	for(int i=0; i<cno; i++)
	{
		int current_center_x = (ChBox[i].x1 + ChBox[i].x2) / 2;
		int current_center_y = (ChBox[i].y1 + ChBox[i].y2) / 2;

		if (theApp.MarkPkg.nMarkRotate == 90 || theApp.MarkPkg.nMarkRotate == 270 )
		{
			if (std::abs(current_center_x - k_center_x) <= tolerance_x)
			{
				same_line_indices.push_back(i); 
			}
		} 
		else 
		{
			if (std::abs(current_center_y - k_center_y) <= tolerance_y)
			{
				same_line_indices.push_back(i);
			}
		}
	}

	/// :: Find Second Red Cross 
	int nX_k2 = 0;
	int nY_k2 = 0;

	if ( theApp.MarkPkg.nMarkRotate == 90 || theApp.MarkPkg.nMarkRotate == 270 )
	{
		nX_k2 = (outb->x1 + outb->x2)/2; 
		nY_k2 = outb->y1;
	}
	else
	{
		nX_k2 = outb->x2;
		nY_k2 = outb->y2;
	}

	memset(nScore, 0, sizeof(int)*MAXSUBBOX);

	int min_score_k2 = 10000; 
	int k2 = -1; 

	for(int idx : same_line_indices)
	{
		
		//if (idx == k) 
		//	continue;
		//if (std::abs(((ChBox[k].x1+ChBox[k].x2)/2) - ((ChBox[idx].x1+ChBox[idx].x2)/2)) < 5) 
		//  continue;
		int chX2 = (ChBox[idx].x1 + ChBox[idx].x2) / 2;//ChBox[idx].x2;
		int chY2 = (ChBox[idx].y1 + ChBox[idx].y2) / 2;//ChBox[idx].y2;
		int current_score = std::abs(nX_k2 - chX2) + std::abs(nY_k2 - chY2);


		if (current_score < min_score_k2)
		{
			min_score_k2 = current_score;
			k2 = idx; 
		}
	}
	/// :: Find Second Red Cross End
	if ( !theApp.MarkPkg.bChkDotMark ) // Dotmark 일 때 FALSE되면 안됨. Dot Mark = 글자 1개의 Chip ::250714 KMS
	{
		if (k2 == -1)
			return FALSE;
	}

	pImgScrnView_FIN->CrossDraw( (ChBox[k2].x1+ChBox[k2].x2)/2, (ChBox[k2].y1+ChBox[k2].y2)/2, 30, F_LIGHTRED);

	CPoint Cp1, Cp2;
	Cp1.x = (ChBox[k].x1+ChBox[k].x2)/2;
	Cp1.y = (ChBox[k].y1+ChBox[k].y2)/2;
	Cp2.x = (ChBox[k2].x1+ChBox[k2].x2)/2;
	Cp2.y = (ChBox[k2].y1+ChBox[k2].y2)/2;

	double dMarkAngle = 0.0f;

	if(!((Cp1.y == Cp2.y) || (Cp1.x == Cp2.x)))
	{
		if ( theApp.MarkPkg.nMarkRotate == 90 || theApp.MarkPkg.nMarkRotate == 270 )
			dMarkAngle = ((double)Cp2.x - (double)Cp1.x)/((double)Cp1.y - (double)Cp2.y);
		else
			dMarkAngle = ((double)Cp2.y - (double)Cp1.y)/((double)Cp1.x - (double)Cp2.x);

		dMarkAngle = dMarkAngle*RAD_TO_DEG;
	}

	dMarkTeachAngle = dMarkAngle; 

	if( theApp.MarkPkg.bChkEndLineDiff && theApp.MarkPkg.nMarkRotate != 0 )
	{
		if( std::abs(ChBox[k].y2 - ChBox[k2].y2) > theApp.MarkPkg.nDiff_EndLine )
		{
			pImgScrnView_FIN->LineDraw(ChBox[k].x1, ChBox[k].y2, ChBox[k].x2, ChBox[k].y2, F_LIGHTRED);
			pImgScrnView_FIN->LineDraw(ChBox[k2].x1, ChBox[k2].y2, ChBox[k2].x2, ChBox[k2].y2, F_LIGHTRED);
			return FALSE;
		}
		else
		{
			pImgScrnView_FIN->LineDraw(ChBox[k].x1+5, ChBox[k].y2, ChBox[k].x1+5, ChBox[k].y2+10, F_LIGHTGREEN);
			pImgScrnView_FIN->LineDraw(ChBox[k].x1+5, ChBox[k].y2+10, ChBox[k2].x2-5, ChBox[k2].y2+10, F_LIGHTGREEN);
			pImgScrnView_FIN->LineDraw(ChBox[k2].x2-5, ChBox[k2].y2, ChBox[k2].x2-5, ChBox[k2].y2+10, F_LIGHTGREEN);
		}
	}

	//-----------------------------------------------------------------------------------------------------------------
	//	CString strMsg;
	//	strMsg.Format("%.2f", fMarkAngle);
	//	pImgScrnView_FIN->TextOut(outb->x2, outb->y1,  strMsg, F_LIGHTGRAY, F_LIGHTGRAY, 10);

	return TRUE;
}

BOOL CMarkproc::IS_Position(int PkgNo,box ISBox, box MaskBox)
{
	box		boxDraw;
	RECT	rInspect;
	RECT	rMask;
	CRect	interRect;
	RECT    rAngleRect; 

	if(theApp.MarkPkg.bChkMask)
	{	
// 		rAngleDiff.left = MaskBox.x1;
// 		rAngleDiff.top = MaskBox.y1;
// 		rAngleDiff.right = MaskBox.x2;			
// 		rAngleDiff.bottom = MaskBox.y2;

		rAngleRect.left = MaskBox.x1;
		rAngleRect.top = MaskBox.y1;
		rAngleRect.right = MaskBox.x2;			
		rAngleRect.bottom = MaskBox.y2;
// 		if(PkgNo == 0)
// 		{
// 			rAngleDiff.left = ISBox.x1 - theApp.MarkPkg.MaskTrack.left;
// 			rAngleDiff.top = ISBox.y1 - theApp.MarkPkg.MaskTrack.top;
// 			rAngleDiff.right = ISBox.x2 - theApp.MarkPkg.MaskTrack.right;
// 			rAngleDiff.bottom = ISBox.y2 - theApp.MarkPkg.MaskTrack.bottom;
// 		}
		///////////////////////////////////////////////////////////////////////
// 		if(pFrame1->bABoard)
// 		{
// 			rAngleRect.left = ISBox.x1 - rAngleDiff.left;
// 			rAngleRect.top = ISBox.y1 - rAngleDiff.top;
// 			rAngleRect.right = ISBox.x2 - rAngleDiff.right;
// 			rAngleRect.bottom = ISBox.y2 - rAngleDiff.bottom;
// 		}
// 		else
// 		{
// 			if(pFrame1->MBoard.Insp1.m_Out_TestMode == TRUE)
// 			{
// 				if(pFrame1->MBoard.Insp1.RestoreTest == TRUE)
// 				{
// 					rAngleRect.left = ISBox.x1 - rAngleDiff.left/* + Edge_left*/;
// 					rAngleRect.top = ISBox.y1 - rAngleDiff.top/* + Edge_top*/;
// 					rAngleRect.right = ISBox.x2 - rAngleDiff.right/* + Edge_left*/;//Edge_right;
// 					rAngleRect.bottom = ISBox.y2 - rAngleDiff.bottom/* + Edge_top*/;//Edge_bottom;
// 				}
// 				else
// 				{
// 					rAngleRect.left = ISBox.x1 - rAngleDiff.left;
// 					rAngleRect.top = ISBox.y1 - rAngleDiff.top;
// 					rAngleRect.right = ISBox.x2 - rAngleDiff.right;
// 					rAngleRect.bottom = ISBox.y2 - rAngleDiff.bottom;
// 				}
// 			}
// 			else
// 			{
// 				if(theApp.MarkPkg.bChkFinEdge == FALSE)
// 				{
// 					rAngleRect.left = ISBox.x1 - rAngleDiff.left;
// 					rAngleRect.top = ISBox.y1 - rAngleDiff.top;
// 					rAngleRect.right = ISBox.x2 - rAngleDiff.right;
// 					rAngleRect.bottom = ISBox.y2 - rAngleDiff.bottom;
// 				}
// 				else
// 				{
// 					rAngleRect.left = ISBox.x1 - rAngleDiff.left/* + pFrame1->MBoard.Insp1.Out_ch_left*/;
// 					rAngleRect.top = ISBox.y1 - rAngleDiff.top/* + pFrame1->MBoard.Insp1.Out_ch_top*/;
// 					rAngleRect.right = ISBox.x2 - rAngleDiff.right/* + pFrame1->MBoard.Insp1.Out_ch_left*/;//pFrame1->MBoard.Insp1.Out_ch_right;
// 					rAngleRect.bottom = ISBox.y2 - rAngleDiff.bottom/* + pFrame1->MBoard.Insp1.Out_ch_top*/;//pFrame1->MBoard.Insp1.Out_ch_bottom;
// 				}
// 			}
// 
// 		}
		/////////////////////////////////////////////////////////////////////////////////////////////////
	}

	boxDraw.x1 = rInspect.left	= ISBox.x1 + theApp.MarkPkg.nMarkPosLeft/* + pFrame1->MBoard.Insp1.Out_ch_left*/;
	boxDraw.x2 = rInspect.right	= ISBox.x2 - theApp.MarkPkg.nMarkPosRight/* + pFrame1->MBoard.Insp1.Out_ch_right*/;
	boxDraw.y1 = rInspect.top	= ISBox.y1 + theApp.MarkPkg.nMarkPosTop/* + pFrame1->MBoard.Insp1.Out_ch_top*/;
	boxDraw.y2 = rInspect.bottom = ISBox.y2 - theApp.MarkPkg.nMarkPosBtm/* + pFrame1->MBoard.Insp1.Out_ch_bottom*/;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	boxDraw.x1 = rMask.left		= rInspect.left		+ theApp.MarkPkg.nMarkPosLeftEx;
	boxDraw.x2 = rMask.right	= rInspect.right	- theApp.MarkPkg.nMarkPosRightEx;
	boxDraw.y1 = rMask.top		= rInspect.top		+ theApp.MarkPkg.nMarkPosTopEx;
	boxDraw.y2 = rMask.bottom	= rInspect.bottom	- theApp.MarkPkg.nMarkPosBtmEx;

	if(boxDraw.x1 < 0 || boxDraw.x1 > IMAGE_X_SIZE_FINAL
		|| boxDraw.x2 < 0 || boxDraw.x2 > IMAGE_X_SIZE_FINAL
		|| boxDraw.y1 < 0 || boxDraw.y1 > IMAGE_Y_SIZE_FINAL
		|| boxDraw.y2 < 0 || boxDraw.y2 > IMAGE_Y_SIZE_FINAL)
		return TRUE;
	/////////////////////////////////////////////////////////////////////////////////
	///////////////-- Blob Area Edit Test ::  260107 kms
	int nMatchBox_centerX = (theApp.MarkPkg.MatchBox.left + theApp.MarkPkg.MatchBox.right) / 2;
	int nMatchBox_centerY = (theApp.MarkPkg.MatchBox.top + theApp.MarkPkg.MatchBox.bottom) / 2;

	int nBoxDraw_centerX = (boxDraw.x1 + boxDraw.x2) / 2;
	int nBoxDraw_centerY = (boxDraw.y1 + boxDraw.y2) / 2;

	int nDiffX = abs(nMatchBox_centerX - nBoxDraw_centerX);
	int nDiffY = abs(nMatchBox_centerY - nBoxDraw_centerY);

	if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
	{
		pImgScrnView_FIN->CrossDraw( (short)((short)nMatchBox_centerX+0.5), (short)((short)nMatchBox_centerY+0.5), 10, F_MAGENTA);
		pImgScrnView_FIN->CrossDraw( (short)((short)nBoxDraw_centerX+0.5), (short)((short)nBoxDraw_centerY+0.5), 10, F_YELLOW);
	}

	if (nDiffX > 50 || nDiffY > 50)
	{
		pImgScrnView_FIN->CrossDraw( (short)((short)nMatchBox_centerX+0.5), (short)((short)nMatchBox_centerY+0.5), 10, F_MAGENTA);
		pImgScrnView_FIN->CrossDraw( (short)((short)nBoxDraw_centerX+0.5), (short)((short)nBoxDraw_centerY+0.5), 10, F_YELLOW);
		pImgScrnView_FIN->BorderRect(boxDraw, F_RED);
		return TRUE;
	}
	/////////////////////////////////////////////////////////////////////////////////
											
	if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
	pImgScrnView_FIN->BorderRect(boxDraw, F_MAGENTA);
										
	BYTE* pImg = (BYTE*)malloc(IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	{
		memcpy(pImg, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);	
	}
		
	for(int i = rMask.top; i < rMask.bottom; i++)
		memset(pImg + (IMAGE_X_SIZE_FINAL*i + rMask.left), 0x00, rMask.right-rMask.left);
	if(theApp.MarkPkg.bChkMask)
	{

		for(int i=rAngleRect.left; i<rAngleRect.right; i++)
		{
			for(int j=rAngleRect.top; j<rAngleRect.bottom; j++) 
			{
				if((i <= 0) || (i >= IMAGE_X_SIZE_FINAL))    continue;
				if((j <= 0) || (j >= IMAGE_Y_SIZE_FINAL))    continue;
			
				pFrame1->MBoard.InspImg[IT_FINAL][ i + j * IMAGE_X_SIZE_FINAL ] =0;	
			}
		}
	
// 		for(int Run_i =  rAngleRect.top; Run_i < rAngleRect.bottom; Run_i++)
// 		{
// 			memset(pImg + (IMAGE_X_SIZE_FINAL*Run_i + rAngleRect.left), 0x00, rAngleRect.right-rAngleRect.left);
// 		}
	}
	CSegment	MyBlob;
	BOOL		bRetVal;
	BOOL		bPosErr;
	LPRECT		pHigher = NULL;
	DWORD		dwCount;

	/////////////////////////////////////////////////////////////////////////////////
	///////////////-- Blob Area Edit Test ::  260107 kms
	RECT rInspRect;
	rInspRect.left		= boxDraw.x1 - 20;
	rInspRect.top		= boxDraw.y1 - 20;
	rInspRect.right		= boxDraw.x2 + 20;
	rInspRect.bottom	= boxDraw.y2 + 20;

	/*
	bRetVal = MyBlob.Blob(pImg, IMAGE_X_SIZE1, IMAGE_Y_SIZE1-1, IMAGE_X_SIZE1, 0, theApp.MarkPkg.MarkPosDefThres, FALSE, 1, rInspect, 
									theApp.MarkPkg.MarkPosDefWidth, theApp.MarkPkg.MarkPosDefHeight, FALSE, 110, 1);
	*/

	bRetVal = MyBlob.Blob(pImg, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL-1, IMAGE_X_SIZE_FINAL, 0, theApp.MarkPkg.MarkPosDefThres, FALSE, 1, rInspRect, 
									theApp.MarkPkg.MarkPosDefWidth, theApp.MarkPkg.MarkPosDefHeight, FALSE, 110, 1);
	/////////////////////////////////////////////////////
				
	if( bRetVal == -1 )
	{
		if( pImg != NULL ) {
			free(pImg);
			pImg = NULL;
		}
		return FALSE;
	}

	bPosErr = FALSE;
	pHigher = MyBlob.Select(theApp.MarkPkg.MarkPosDefWidth, theApp.MarkPkg.MarkPosDefHeight, &dwCount, FALSE, SEG_HIGHER);

	for(int i = 0; i < (int)dwCount; i++)	
	{
		box boxDF;
		CRect cmpRect;
		cmpRect.left	= boxDF.x1 = pHigher[i].left;
		cmpRect.right	= boxDF.x2 = pHigher[i].right;
		cmpRect.top		= boxDF.y1 = pHigher[i].top;
		cmpRect.bottom	= boxDF.y2 = pHigher[i].bottom;

		if( theApp.MarkPkg.MatchBox.left - 2  <= cmpRect.left && theApp.MarkPkg.MatchBox.right + 2 >= cmpRect.right 
			&& theApp.MarkPkg.MatchBox.top - 2 <= cmpRect.top &&
			theApp.MarkPkg.MatchBox.bottom + 2 >= cmpRect.bottom )
		{
			bPosErr = TRUE;
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			pImgScrnView_FIN->BorderRect(boxDF, F_LIGHTRED);
		}
		else
		{
			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
			{
				if(pFrame1->nOperationLevel == PROGRAMMER)
					pImgScrnView_FIN->BorderRect(boxDF, F_LIGHTGRAY);
			}
		}
		
	}		

	if( pHigher != NULL ) {
		MyBlob.Delete(pHigher);
		pHigher = NULL;
	}

	if( pImg != NULL ) {
		free(pImg);
		pImg = NULL;
	}
	
	return bPosErr;
}

BOOL CMarkproc::Out_OCR_Insp(int sx, int sy, int ex, int ey)
{
//----------------------------------------------------------------Blob
	if( (sx < 1) || (sy < 1) || (ex < 1) || (ey < 1) )
		return FALSE;
	if( (sx > IMAGE_X_SIZE_FINAL-1) || (sy > IMAGE_Y_SIZE_FINAL-1) || (ex > IMAGE_X_SIZE_FINAL-1) || (ey > IMAGE_Y_SIZE_FINAL-1) )
		return FALSE;

	OBJINFO objinfo;
	OBJINFO objinfoTemp;

	memset(&objinfo, 0, sizeof(objinfo));
	memset(&objinfoTemp, 0, sizeof(objinfoTemp));

	BYTE* TempInspImg =new BYTE[IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL];

//	bWMflag = FALSE;

// 	char upOCR[11];
// 	char downOCR[7];
	CRect tmpRect(0,0,0,0);
	CRect disp_Rect(sx,sy,ex,ey);
	
	if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
		pImgScrnView_FIN->BorderRect(disp_Rect,F_LIGHTGREEN);

	memcpy(TempInspImg, pFrame1->MBoard.InspImg[IT_FINAL], IMAGE_X_SIZE_FINAL*IMAGE_Y_SIZE_FINAL);
	
	CEasyObject Obj;
	int ObjCnt = Obj.OCRRegionChain(TempInspImg, NULL, sx, sy, ex-sx, ey-sy, IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL, 0, &objinfo, FALSE);

	if(TempInspImg != NULL)
	{
		delete[] TempInspImg;
		TempInspImg =NULL;
	}

	CRect OCRrect[25];
	
	for(int k =0; k<25; k++)
	{
		OCRrect[k].left = 0;
		OCRrect[k].top = 0;
		OCRrect[k].right = 0;
		OCRrect[k].bottom = 0;
	}

	int OCRCnt = 0;

	for(int i=0, j=0; j<ObjCnt; j++)
	{
		if( pFrame1->nFontType == 2 ) // Use Small Font (Apple) 251119 :: kms
		{
			if( (objinfo.width[j] < 5) || (objinfo.height[j] < 15) )
			{
				continue;
			}
		}
		else
		{
			if( (objinfo.width[j] < 4) || (objinfo.height[j] < 25) )
			{
				continue;
			}
		}

		OCRrect[i].left = (LONG)(objinfo.cx[j] - (objinfo.width[j]/2));
		OCRrect[i].top = (LONG)(objinfo.cy[j] - (objinfo.height[j]/2));
		OCRrect[i].right = (LONG)(objinfo.cx[j] + (objinfo.width[j]/2));
		OCRrect[i].bottom = (LONG)(objinfo.cy[j] + (objinfo.height[j]/2));
		
		//if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE)
 	//		pImgScrnView_FIN->BorderRect(OCRrect[i], F_MAGENTA);

		OCRCnt++;
		i++;
	}

	int OCRLength = pFrame1->m_strMarkOCR.GetLength();
	
// 	if(pFrame1->TeachProc.bMarkOCRTeach == FALSE)
// 	{
		char *MarkString;
		MarkString = LPSTR(LPCTSTR(pFrame1->m_strMarkOCR));

		if( (MarkString[theApp.MarkPkg.nMarkLineOCRNum] == 'W' &&  MarkString[theApp.MarkPkg.nMarkLineOCRNum+1] == 'M') )
		{
			bWMflag = TRUE;
		}
		else if( (MarkString[theApp.MarkPkg.nMarkLineOCRNum] == 'W' &&  MarkString[theApp.MarkPkg.nMarkLineOCRNum+1] == 'R') )
		{
			bWRflag = TRUE;
		}
//--------------------------------------------------------------------------------Unit ID 자재의경우
		else if(  (MarkString[theApp.MarkPkg.nMarkLineOCRNum] == 'R') &&  (MarkString[theApp.MarkPkg.nMarkLineOCRNum+1] == 'W') &&  (MarkString[theApp.MarkPkg.nMarkLineOCRNum+2] == 'R') )
		{
			bRWRflag = TRUE;
		}
		else if( (MarkString[theApp.MarkPkg.nMarkLineOCRNum+1] == 'W' &&  MarkString[theApp.MarkPkg.nMarkLineOCRNum+2] == 'M') )
		{
			bWMflag2 = TRUE;
		}
		else if( (MarkString[theApp.MarkPkg.nMarkLineOCRNum+1] == 'W' &&  MarkString[theApp.MarkPkg.nMarkLineOCRNum+2] == 'R') )
		{
			bWRflag2 = TRUE;
		}

// 		else if(OCRCnt!=OCRLength)
// 		{
// 			CString str;
// 			str.Format("OCRCnt NG OCRNUM = %d", OCRCnt);
// 			pFrame1->WriteLog(str);
// 			return FALSE;
// 		}
//	}
	CRect inspRect;
//--------------------------------------------------------------------y값 정렬
	for(int i=0; i<OCRCnt; i++)
	{
		for(int j=i+1; j<OCRCnt; j++)
		{
			if( OCRrect[i].bottom > OCRrect[j].bottom)
			{
				tmpRect = OCRrect[j];
				OCRrect[j] = OCRrect[i];
				OCRrect[i] = tmpRect;
			}
		}
	}

	inspRect.top = OCRrect[0].top;
	inspRect.bottom = OCRrect[OCRCnt-1].bottom;

	ReadOCRString.Format("");

// //---------------------------------------------------------------------x값 정렬 
	CRect tmpRect2(0,0,0,0);
	for(int i=0; i<OCRCnt; i++)
	{
		for(int j=i+1; j<OCRCnt; j++)
		{
			if( OCRrect[i].left > OCRrect[j].left)
			{
				tmpRect2 = OCRrect[j];
				OCRrect[j] = OCRrect[i];
				OCRrect[i] = tmpRect2;
				
			}
		}
		
	}
	inspRect.left = OCRrect[0].left;
	inspRect.right = OCRrect[OCRCnt-1].right;

	//pImgScrnView_FIN->BorderRect(inspRect, F_LIGHTRED);
//----------------------------------------------------------------Teaching Rect 값설정
	if(pFrame1->TeachProc.bMarkOCRTeach == TRUE)
	{
		OCR_Teach_Rect.left  = inspRect.left-2;
		OCR_Teach_Rect.top  = inspRect.top-2;
		OCR_Teach_Rect.right  = inspRect.right+2;
		OCR_Teach_Rect.bottom = inspRect.bottom+2;

		if( theApp.MarkPkg.nMarkRotate == 90 )
		{
			int nWidth = OCR_Teach_Rect.Width();			
			int nHeight = OCR_Teach_Rect.Height();

			// Swap (UmEung)
			int nTemp = OCR_Teach_Rect.top;
			OCR_Teach_Rect.top = OCR_Teach_Rect.left;
			OCR_Teach_Rect.left = IMAGE_X_SIZE_FINAL-OCR_Teach_Rect.bottom;
			OCR_Teach_Rect.bottom = OCR_Teach_Rect.top+nWidth;		
			OCR_Teach_Rect.right = OCR_Teach_Rect.left+nHeight;
		}
		else if( theApp.MarkPkg.nMarkRotate == 180 )
		{
			int nWidth = OCR_Teach_Rect.Width();
			int nHeight = OCR_Teach_Rect.Height();

			int nNewLeft = IMAGE_X_SIZE_FINAL - OCR_Teach_Rect.right;
			int nNewTop = IMAGE_Y_SIZE_FINAL - OCR_Teach_Rect.bottom;

			// Swap 
			OCR_Teach_Rect.left = nNewLeft;
			OCR_Teach_Rect.top = nNewTop;
			OCR_Teach_Rect.right = nNewLeft + nWidth;
			OCR_Teach_Rect.bottom = nNewTop + nHeight;
		}
		else if( theApp.MarkPkg.nMarkRotate == 270 )
		{
			int nWidth = OCR_Teach_Rect.Width();
			int nHeight = OCR_Teach_Rect.Height();
			int nOriginalTop = OCR_Teach_Rect.top;
			int nOriginalRight = OCR_Teach_Rect.right;
			
			//Swap
			OCR_Teach_Rect.left = nOriginalTop;
			OCR_Teach_Rect.top = IMAGE_Y_SIZE_FINAL - nOriginalRight; 
			OCR_Teach_Rect.right = OCR_Teach_Rect.left + nHeight; 
			OCR_Teach_Rect.bottom = OCR_Teach_Rect.top + nWidth;  
		}
	}

//----------------------------------------------------------------
	char chBuf[25];
	memset(chBuf, 0x00, sizeof(chBuf));

	CRect RectOCR;
//----------------------------------------------------------- OCR Reading
		RectOCR.left = inspRect.left-4;
		RectOCR.top = inspRect.top-5;
		RectOCR.right = inspRect.right+4;
		RectOCR.bottom = inspRect.bottom+5;

		if( theApp.MarkPkg.nMarkRotate == 90 || theApp.MarkPkg.nMarkRotate == 270 )
		{
			if(RectOCR.left<=0 || RectOCR.top<=0 || RectOCR.right<=0 || RectOCR.bottom<=0 ||
				RectOCR.left>=IMAGE_Y_SIZE_FINAL || RectOCR.top>=IMAGE_X_SIZE_FINAL || RectOCR.right>=IMAGE_Y_SIZE_FINAL || RectOCR.bottom>=IMAGE_X_SIZE_FINAL)
				return FALSE;
		}
		else
		{
			if(RectOCR.left<=0 || RectOCR.top<=0 || RectOCR.right<=0 || RectOCR.bottom<=0 ||
				RectOCR.left>=IMAGE_X_SIZE_FINAL || RectOCR.top>=IMAGE_Y_SIZE_FINAL || RectOCR.right>=IMAGE_X_SIZE_FINAL || RectOCR.bottom>=IMAGE_Y_SIZE_FINAL)
				return FALSE;
		}

	COcr MarkOCR;
	if(!MarkOCR.InspMarkOCR(RectOCR, chBuf, OCRLength))
		return FALSE;
		
		//if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE)
		//pImgScrnView_FIN->TextOut( OCRrect[c].left, OCRrect[c].top-10, chBuf, F_LIGHTGREEN, F_LIGHTGREEN, 6);

// 	RectOCR.left = OCRrect[0].left-3;
// 	RectOCR.top = OCRrect[10].top-3;
// 	RectOCR.right = OCRrect[10].right+3;
// 	RectOCR.bottom = OCRrect[10].bottom+3;
// 	
// 	
// 		MarkOCR.InspMarkOCR(RectOCR, chBuf, 0);

	ReadOCRString = chBuf;
	
//--------------------------------------------------------------------------------------------------------	
	if(ReadOCRString == "")
	{
		AfxMessageBox("Please ReCheck MarkOCR Teaching !");
		return FALSE;
	}
	else
		return TRUE;
}
