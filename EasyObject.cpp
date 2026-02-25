// EasyObject.cpp : implementation file
//

#include "stdafx.h"
#include "HITS.h"
#include "EasyObject.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEasyObject

CEasyObject::CEasyObject()
{
}

CEasyObject::~CEasyObject()
{
//	AfxMessageBox("CEasyGauge");
}

BEGIN_MESSAGE_MAP(CEasyObject, CWnd)
	//{{AFX_MSG_MAP(CEasyObject)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEasyObject message handlers
void CEasyObject::ImageTransfer(int camno, int ImgSizeX, int ImgSizeY, BYTE *Img)
{
//     m_Image[camno].SetSize(ImgSizeX,ImgSizeY);
	 m_Image[camno].SetImagePtr(ImgSizeX,ImgSizeY,Img,0);
}

void CEasyObject::FindObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{
    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	CRect rcDontCare(0,0,100,100);
    
//	if(sx-5<=0) sx=5; if(sy-5<=0) sy=5;
//	if(width+5>=ImgSizeX) width=ImgSizeX-10;
//	if(height+5>=ImgSizeY) height=ImgSizeY-10;
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	
	//if(width+5) 
    EROIBW8 ROI(&Src, sx, sy, width, height);
	//pImgScrnView_FIN->BorderRect(sx-5,sy-5,sx+width+5,sy+height+5,F_LIGHTGREEN);
	ECodedImage CodedImage;
	CodedImage.SetConnexity(OBJ_CONNEXITY_4);
	CodedImage.SetThreshold(thresh);		//dihans_140605 , add + 20
    CodedImage.BuildObjects(&ROI);

	Orgx = sx; Orgy=sy;
	//m_CodedImage.SelectObjectsUsingPosition(&ROI, OBJ_INSERT_IN);
	
	CodedImage.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);

 	CodedImage.SelectObjectsUsingFeature(OBJ_AREA, (INT32)1, (INT32)100000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= CodedImage.GetFirstObjPtr();
	int  a = CodedImage.GetNumSelectedObjects();
	int nObjNum = CodedImage.GetNumObjects();

	BOOL bSelected = FALSE;
	int nInc = 0;
	//for (INT32 n32Count= 0; n32Count < m_CodedImage.GetNumSelectedObjects(); n32Count++)
	for (INT32 n32Count= 0; n32Count <nObjNum; n32Count++)
	{ 
		if(n32Count>999) 
			return;

		//m_CodedImage.IsObjectSelected(n32Count,bSelected);
		//if( !bSelected )
		//{
		//	pObject= m_CodedImage.GetNextObjPtr(pObject);
		//	continue;
		//}

		CodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		CodedImage.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		CodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		CodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		objinfo->cx[nInc] =Orgx+cx;
		objinfo->cy[nInc] =Orgy+cy;
		objinfo->width[nInc] =objWidth;
		objinfo->height[nInc] =objHeight;
		nInc++;
		pObject= CodedImage.GetNextObjPtr(pObject);
/* 
		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
		x2 =x1 +objinfo->width[n32Count];
		y2 =y1 +objinfo->height[n32Count];

		pCam0dlg.BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
*/		
	}
    objinfo->Cnt = nInc;
}

int CEasyObject::RegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy)
{
	ImageTransfer(IT_FINAL, nImgSizeX,nImgSizeY,Img);
	FindObject(IT_FINAL, x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);
	
    return bdy->Cnt;
}

int CEasyObject::OCRRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy, BOOL Reinsp)
{
	ImageTransfer(IT_FINAL, nImgSizeX,nImgSizeY,Img);
	FindOCRObject(IT_FINAL, x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);

	return bdy->Cnt;
}

int CEasyObject::EmpRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy)
{
	bdy->Cnt = 0;
	ImageTransfer(IT_PRE, nImgSizeX,nImgSizeY,Img);
	FindEmpObject(IT_PRE, x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);

	return bdy->Cnt;
}

int CEasyObject::FinEmpRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy)
{
	bdy->Cnt = 0;
	ImageTransfer(IT_FINAL, nImgSizeX,nImgSizeY,Img);
	FindFinEmpObject(IT_FINAL, x,y,dx,dy,nImgSizeX,nImgSizeY,thresh, bdy);

	return bdy->Cnt;
}

void CEasyObject::FindObjectArea(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,int nMinWidth,int nMinHeight ,OBJINFO* objinfo)
{

    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	CRect rcDontCare(0,0,100,100);
    
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	
    EROIBW8 ROI(&Src, sx, sy, width, height);
	ECodedImage CodedImageArea;
	CodedImageArea.SetConnexity(OBJ_CONNEXITY_4);
	CodedImageArea.SetThreshold(thresh);
    CodedImageArea.BuildObjects(&ROI);

	Orgx = sx; Orgy=sy;
	
	CodedImageArea.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);

	CodedImageArea.SelectObjectsUsingFeature(OBJ_AREA, (INT32)20, (INT32)100000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= CodedImageArea.GetFirstObjPtr();
	int  a = CodedImageArea.GetNumSelectedObjects();
	int nObjNum = CodedImageArea.GetNumObjects();

	BOOL bSelected = FALSE;
	int nInc = 0;
	for (INT32 n32Count= 0; n32Count <nObjNum; n32Count++)
	{ 
		if(n32Count>999) 
			return;

		CodedImageArea.IsObjectSelected(n32Count,bSelected);
		if( !bSelected )
		{
			pObject= CodedImageArea.GetNextObjPtr(pObject);
			continue;
		}

		CodedImageArea.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		CodedImageArea.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		CodedImageArea.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		CodedImageArea.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		if( objWidth < nMinWidth || objHeight < nMinHeight )
			continue;

		objinfo->cx[nInc] =Orgx+cx;
		objinfo->cy[nInc] =Orgy+cy;
		objinfo->width[nInc] =objWidth;
		objinfo->height[nInc] =objHeight;
		nInc++;
		pObject= CodedImageArea.GetNextObjPtr(pObject);
/* 
		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
		x2 =x1 +objinfo->width[n32Count];
		y2 =y1 +objinfo->height[n32Count];

		pCam0dlg.BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
*/		
	}
    objinfo->Cnt = nInc;
}

int CEasyObject::RegionChainArea(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh,int nMinWidth,int nMinHeight, OBJINFO *bdy)
{
	ImageTransfer(IT_FINAL, nImgSizeX,nImgSizeY,Img);
	FindObjectArea(IT_FINAL, x,y,dx,dy,nImgSizeX,nImgSizeY,thresh,nMinWidth,nMinHeight,bdy);
	
    return bdy->Cnt;
}
void CEasyObject::FindCrackObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{
	objinfo->Cnt = 0;
    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	

    EROIBW8 ROI(&Src, sx, sy, width, height);

	ECodedImage CodedImage_Crack;
	CodedImage_Crack.SetConnexity(OBJ_CONNEXITY_4);
	CodedImage_Crack.SetWhiteClass(0);
	CodedImage_Crack.SetBlackClass(1);
	CodedImage_Crack.SetThreshold(thresh);
	CodedImage_Crack.BuildObjects(&ROI);

	int c = CodedImage_Crack.GetNumObjects();

	if( (c <= 0) || (c >= 500) )
		return;

	Orgx = sx; Orgy=sy;

	if( CodedImage_Crack.GetNumObjects() == 0 )
	{
		objinfo->Cnt = 0;
		return;
	}
	
	CodedImage_Crack.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);

	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= CodedImage_Crack.GetFirstObjPtr();
	int  a = CodedImage_Crack.GetNumSelectedObjects();
	INT32 n32Count = 0;
	for (n32Count= 0; n32Count < CodedImage_Crack.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
		CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		CodedImage_Crack.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =objWidth;
		objinfo->height[n32Count] =objHeight;
		pObject= CodedImage_Crack.GetNextObjPtr(pObject);
		
	}
    objinfo->Cnt = n32Count;
}

void CEasyObject::FindChipOutObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo, CRect ThresArea)
{
	
    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;
	
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;

    EROIBW8 ROI(&Src, sx, sy, width, height);

	CRect ThresRect;
	ThresRect = ThresArea;

	EROIBW8 ThresROI(&Src, ThresRect.left, ThresRect.top, ThresRect.Width(), ThresRect.Height());

	ECodedImage CodedImage_ChipOut;
	CodedImage_ChipOut.SetConnexity(OBJ_CONNEXITY_4);
	CodedImage_ChipOut.SetWhiteClass(0);
	CodedImage_ChipOut.SetBlackClass(1);

	UINT32 un32Threshold;
	un32Threshold =ImgAutoThreshold(&ThresROI, IMG_MIN_RESIDUE_THRESHOLD);
	un32Threshold += 30;
	if(un32Threshold > 255)
		un32Threshold = 255;
	//un32Threshold =ImgAutoThreshold(&ROI, IMG_MAX_ENTROPY_THRESHOLD);
	//un32Threshold = thresh;
	CodedImage_ChipOut.SetThreshold(un32Threshold);
    CodedImage_ChipOut.BuildObjects(&ROI);
	
	Orgx = sx; Orgy=sy;
	

	if( CodedImage_ChipOut.GetNumObjects() == 0 )
	{
		objinfo->Cnt = 0;
		return;
	}

	CodedImage_ChipOut.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= CodedImage_ChipOut.GetFirstObjPtr();
	int  a = CodedImage_ChipOut.GetNumSelectedObjects();
	INT32 n32Count= 0;
	for (n32Count= 0; n32Count < CodedImage_ChipOut.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
		CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		CodedImage_ChipOut.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		
		
		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =objWidth;
		objinfo->height[n32Count] =objHeight;
		pObject= CodedImage_ChipOut.GetNextObjPtr(pObject);

		//pImgScrnView_FIN->BorderRect(Orgx+cx-objWidth/2, Orgy+cy-objHeight/2, Orgx+cx+objWidth/2, Orgy+cy+objHeight/2, F_LIGHTGREEN);
		
	}
    objinfo->Cnt =n32Count;
}

void CEasyObject::FindOCRObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{

    EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	CRect rcDontCare(0,0,100,100);
    
//	if(sx-5<=0) sx=5; if(sy-5<=0) sy=5;
//	if(width+5>=ImgSizeX) width=ImgSizeX-10;
//	if(height+5>=ImgSizeY) height=ImgSizeY-10;
	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;
	

	EImageBW8 ERotateImg;
	if( theApp.MarkPkg.nMarkRotate == 90 )
	{
		// Swap (UmEung)
		int nTemp = sx;
		sx = sy;
		sy = IMAGE_X_SIZE_FINAL-nTemp-width;

		nTemp = width;
		width = height;
		height = nTemp;

		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE_FINAL, IMAGE_X_SIZE_FINAL);
		ImgScaleRotate(&Src, IMAGE_X_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, 1.000f, 1.000f, 90.000f, &ERotateImg, 0);
//		ERotateImg.Save( _T("D:\\1.bmp" ) );
	}
	else if( theApp.MarkPkg.nMarkRotate == 180)
	{
		//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
		// Swap
		sx = IMAGE_X_SIZE_FINAL - sx - width; 
		sy = IMAGE_Y_SIZE_FINAL - sy - height;

		// Rotate
		ERotateImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		ImgScaleRotate(&Src, IMAGE_X_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, 1.000f, 1.000f, 180.000f, &ERotateImg, 0);
//		ERotateImg.Save( _T("D:\\1.bmp" ) );
	}
	else if( theApp.MarkPkg.nMarkRotate == 270 )
	{
		//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
		// Swap
		int nTemp = sx;
		sx = IMAGE_Y_SIZE_FINAL - sy - height; 
		sy = nTemp; 

		nTemp = width;
		width = height; 
		height = nTemp; 
		
		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE_FINAL, IMAGE_X_SIZE_FINAL);
		ImgScaleRotate(&Src, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, 1.000f, 1.000f, 270.000f, &ERotateImg, 0);
//		ERotateImg.Save( _T("D:\\1.bmp" ) );
	}


	//if(width+5) 
	//    EROIBW8 ROI(&Src, sx, sy, width, height);
	EROIBW8 ROI;
	if( theApp.MarkPkg.nMarkRotate != 0 )
		ROI.Attach(&ERotateImg);
	else
		ROI.Attach(&Src);

	ROI.SetPlacement( sx, sy, width, height );

	//pImgScrnView_FIN->BorderRect(sx-5,sy-5,sx+width+5,sy+height+5,F_LIGHTGREEN);
	ECodedImage CodedImage_OCR;
	CodedImage_OCR.SetConnexity(OBJ_CONNEXITY_4);

	UINT32 un32Threshold;
	
	un32Threshold =ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);
	
// 	if(Reinsp == TRUE)
// 		un32Threshold -=5;

	CodedImage_OCR.SetThreshold(un32Threshold);
	CodedImage_OCR.BuildObjects(&ROI);

	

	Orgx = sx; Orgy=sy;
	//m_CodedImage.SelectObjectsUsingPosition(&ROI, OBJ_INSERT_IN);
	
	CodedImage_OCR.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, 
		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
// 	m_CodedImage.AnalyseObjects(OBJ_AREA, OBJ_GRAVITY_CENTER_X,OBJ_GRAVITY_CENTER_Y, 
// 		OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE);
    CodedImage_OCR.SelectObjectsUsingFeature(OBJ_AREA, (INT32)1, (INT32)100000, OBJ_REMOVE_OUT_OF_RANGE);
	
	EListItem* pObject;
    FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
	pObject= CodedImage_OCR.GetFirstObjPtr();
	int  a = CodedImage_OCR.GetNumSelectedObjects();


	
//	int x1=0;
//	int y1=0;
//	int x2=0;
//	int y2=0;
	INT32 n32Count= 0;
	for (n32Count= 0; n32Count < CodedImage_OCR.GetNumSelectedObjects(); n32Count++)
	{ 
		if(n32Count>999) return;
		
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_X,n32Count,cx);
// 		m_CodedImage.GetObjectFeature(OBJ_GRAVITY_CENTER_Y,n32Count,cy);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
// 		m_CodedImage.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);
		CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_CENTER_X,n32Count,cx);
		CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_CENTER_Y,n32Count,cy);
		CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_WIDTH,  n32Count,objWidth);
		CodedImage_OCR.GetObjectFeature(OBJ_LIMIT_HEIGHT,  n32Count,objHeight);

		objinfo->cx[n32Count] =Orgx+cx;
		objinfo->cy[n32Count] =Orgy+cy;
		objinfo->width[n32Count] =objWidth;
		objinfo->height[n32Count] =objHeight;
		pObject= CodedImage_OCR.GetNextObjPtr(pObject);
/* 
		x1 =objinfo->cx[n32Count]-objinfo->width[n32Count]/2.0;
		y1 =objinfo->cy[n32Count]-objinfo->height[n32Count]/2.0;
		x2 =x1 +objinfo->width[n32Count];
		y2 =y1 +objinfo->height[n32Count];

		pCam0dlg.BorderRect(x1,y1,x2,y2,F_LIGHTBLUE);
*/		
	}
    objinfo->Cnt =n32Count;
}

void CEasyObject::FindEmpObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{
	///////////////// -- Empty Pocket Inspection Blob Count Edit :: 251218 kms
	EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;

	EROIBW8 ROI(&Src, sx, sy, width, height);

	UINT32 un32Threshold; 
	un32Threshold = thresh;

	ECodedImage CodedImage_Emp;
	CodedImage_Emp.SetConnexity(OBJ_CONNEXITY_8);
	CodedImage_Emp.SetWhiteClass(1);
	CodedImage_Emp.SetBlackClass(0);
	CodedImage_Emp.SetThreshold(un32Threshold);
	CodedImage_Emp.BuildObjects(&ROI);

	int nObjNum = CodedImage_Emp.GetNumObjects();

	Orgx = sx; Orgy=sy; 

	if( nObjNum )
	{
		CodedImage_Emp.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE );
		CodedImage_Emp.SelectObjectsUsingFeature( OBJ_AREA, 30, 10000, OBJ_REMOVE_OUT_OF_RANGE );
		CodedImage_Emp.SelectObjectsUsingFeature( OBJ_LIMIT_WIDTH,  6.0f, 50.0f, OBJ_REMOVE_OUT_OF_RANGE );
		CodedImage_Emp.SelectObjectsUsingFeature( OBJ_LIMIT_HEIGHT, 6.0f, 50.0f, OBJ_REMOVE_OUT_OF_RANGE );
		nObjNum = CodedImage_Emp.GetNumSelectedObjects();
	}
	else 
	{
		return;
	}

	if( nObjNum )
	{
		EListItem* pObject;
		FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
		pObject= CodedImage_Emp.GetFirstObjPtr();

		if( pObject <= 0)
			return;

		INT32 n32Count = 0;
		for ( n32Count= 0; n32Count < nObjNum; n32Count++)
		{ 
			if(n32Count > 299) return;

			BOOL bSelect;
			CodedImage_Emp.IsObjectSelected(pObject, bSelect);

			if( !bSelect ) continue;

			CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_CENTER_X,	pObject, cx);
			CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_CENTER_Y,	pObject, cy);
			CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_WIDTH,		pObject, objWidth);
			CodedImage_Emp.GetObjectFeature(OBJ_LIMIT_HEIGHT,		pObject, objHeight);

			objinfo->cx[n32Count]		= Orgx+cx;
			objinfo->cy[n32Count]		= Orgy+cy;
			objinfo->width[n32Count]	= objWidth;
			objinfo->height[n32Count]	= objHeight;

			pObject= CodedImage_Emp.GetNextObjPtr(pObject);

			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
 				pImgScrnView_PRE->BorderRect( short(Orgx+cx-objWidth/2.), short(Orgy+cy-objHeight/2.), short(Orgx+cx+objWidth/2.), short(Orgy+cy+objHeight/2.),F_YELLOW); 
		}

		objinfo->Cnt =n32Count;
	}
}

void CEasyObject::FindFinEmpObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo)
{
	///////////////// -- Empty Pocket Inspection Blob Count Edit :: 251218 kms
	EImageBW8& Src = m_Image[camno];
	int Orgx,Orgy;

	if(sx<=1) sx=1; if(sy<=1) sy=1;
	if(sx+width >=ImgSizeX) width=ImgSizeX-sx-1;
	if(sy+height >=ImgSizeY) height=ImgSizeY-sx-1;

	EROIBW8 ROI(&Src, sx, sy, width, height);
	UINT32 un32Threshold;
	un32Threshold = thresh;

	ECodedImage CodedImage_FinEmp;

	CodedImage_FinEmp.SetConnexity(OBJ_CONNEXITY_8);
	CodedImage_FinEmp.SetWhiteClass(1);
	CodedImage_FinEmp.SetBlackClass(0);
	CodedImage_FinEmp.SetThreshold(un32Threshold);
	CodedImage_FinEmp.BuildObjects(&ROI);

	int nObjNum = CodedImage_FinEmp.GetNumObjects();

	Orgx = sx; Orgy=sy;

	if( nObjNum )
	{
		CodedImage_FinEmp.AnalyseObjects( OBJ_AREA, OBJ_LIMIT_CENTER_X,OBJ_LIMIT_CENTER_Y, OBJ_LIMIT_WIDTH, OBJ_LIMIT_HEIGHT, OBJ_ELLIPSE_ANGLE );
		CodedImage_FinEmp.SelectObjectsUsingFeature( OBJ_AREA, 30, 10000, OBJ_REMOVE_OUT_OF_RANGE );
		CodedImage_FinEmp.SelectObjectsUsingFeature( OBJ_LIMIT_WIDTH,  6.0f, 50.0f, OBJ_REMOVE_OUT_OF_RANGE );
		CodedImage_FinEmp.SelectObjectsUsingFeature( OBJ_LIMIT_HEIGHT, 6.0f, 50.0f, OBJ_REMOVE_OUT_OF_RANGE );
		nObjNum = CodedImage_FinEmp.GetNumSelectedObjects();
	}
	else
	{
		return;
	}

	if( nObjNum )
	{
		EListItem* pObject;
		FLOAT32 cx,cy; FLOAT32 objWidth,objHeight;
		pObject= CodedImage_FinEmp.GetFirstObjPtr();

		if( pObject <= 0 )
			return;

		INT32 n32Count= 0;
		for ( n32Count= 0; n32Count < nObjNum; n32Count++)
		{ 
			if(n32Count>299) return;

			CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_CENTER_X,	pObject,	cx);
			CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_CENTER_Y,	pObject,	cy);
			CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_WIDTH,		pObject,	objWidth);
			CodedImage_FinEmp.GetObjectFeature(OBJ_LIMIT_HEIGHT,		pObject,	objHeight);

			objinfo->cx[n32Count]		= Orgx+cx;
			objinfo->cy[n32Count]		= Orgy+cy;
			objinfo->width[n32Count]	= objWidth;
			objinfo->height[n32Count]	= objHeight;	

			pObject= CodedImage_FinEmp.GetNextObjPtr(pObject);

			if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
				pImgScrnView_FIN->BorderRect( short(Orgx+cx-objWidth/2.), short(Orgy+cy-objHeight/2.), short(Orgx+cx+objWidth/2.), short(Orgy+cy+objHeight/2.), F_YELLOW);
		}

		objinfo->Cnt =n32Count;
	}
}