// Ocr.cpp: implementation of the COcr class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "hits.h"
#include "Insp2.h"

#include "Ocr.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

COcr::COcr()
{
}


COcr::~COcr()
{
}

BOOL COcr::GetCharacter(IMG_INFO* pImgInfo, LPRECT pRect, char *pCharStd, int nCharNum, char *pBuf, int* pScore, int nBufSize, BOOL* pbMatch, CRect RectOuter)
{
	INFO_OCR InfoOCR[MAX_OCR_NUM];
	memset(InfoOCR, 0x00, sizeof(INFO_OCR)*MAX_OCR_NUM);

	char chStdChar[MAX_OCR_NUM];
	memset(chStdChar, 0x00, sizeof(chStdChar));

	if( nCharNum > 0 )
		memcpy(chStdChar, pCharStd, nCharNum);
	else
		return FALSE;

	int i;
	int j;
	BOOL bRetVal = TRUE;
	RECT OCRFindRect;
	RECT blobRect;

	OCRFindRect.left = 0;
	OCRFindRect.top = 0;
	OCRFindRect.right = 0;
	OCRFindRect.bottom = 0;

	if( theApp.MarkPkg.RotateImage == 90 )
	{
		blobRect.left	= pRect[0].left - 2;
		blobRect.right	= pRect[0].right +2;
		blobRect.top	= pRect[0].top - 2;
		blobRect.bottom	= pRect[theApp.MarkPkg.InspOcrNum - 1].bottom + 2;
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		blobRect.left	= pRect[theApp.MarkPkg.InspOcrNum - 1].left - 2;
		blobRect.right	= pRect[0].right +2;
		blobRect.top	= pRect[0].top - 2;
		blobRect.bottom	= pRect[0].bottom + 2;
	}
	else if ( theApp.MarkPkg.RotateImage == 270 )
	{
		blobRect.left	= pRect[0].left - 2;
		blobRect.right	= pRect[0].right +2;
		blobRect.top	= pRect[theApp.MarkPkg.InspOcrNum - 1].top - 2;
		blobRect.bottom	= pRect[0].bottom + 2;
	}
	else
	{
		blobRect.left	= pRect[0].left - 2;
		blobRect.right	= pRect[theApp.MarkPkg.InspOcrNum - 1].right +2;
		blobRect.top	= pRect[0].top - 2;
		blobRect.bottom	= pRect[0].bottom + 2;
	}

	if( blobRect.left <= 0 || blobRect.top <= 0 || blobRect.right <= 0 || blobRect.bottom <= 0 )
		return FALSE;

	EOCR eOcr;
	FontLoad( eOcr );
	ApplyParam( eOcr );

	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	EROIBW8 ROI(&Src, blobRect.left, blobRect.top, 
					(blobRect.right-blobRect.left), (blobRect.bottom-blobRect.top));		
	UINT32 un32Threshold = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);
	eOcr.SetThreshold(un32Threshold);

	int nRectWidth, nRectHeight;
	nRectWidth = blobRect.right-blobRect.left;
	nRectHeight = blobRect.bottom-blobRect.top;

	EImageBW8 RotateImg;
	if( theApp.MarkPkg.RotateImage == 90 )
	{
		RotateImg.SetSize(nRectHeight+10, nRectWidth+10);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, (nRectHeight+10)/2.0f, (nRectWidth+10)/2.0f, 1.000f, 1.000f, 90.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); //Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		RotateImg.SetSize(nRectWidth+10, nRectHeight+10);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, (nRectWidth+10)/2.0f, (nRectHeight+10)/2.0f, 1.000f, 1.000f, 180.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); //Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 270 )
	{
		RotateImg.SetSize(nRectHeight+10, nRectWidth+10);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, (nRectHeight+10)/2.0f, (nRectWidth+10)/2.0f, 1.000f, 1.000f, 270.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); //Check OK
	}


	BOOL bReFind = FALSE;
	for(i = 0; i < nCharNum; i++)
	{
		if( !pbMatch[i] ) //
		{
			 if( !ReFindCharacter(pImgInfo, pRect, pCharStd, nCharNum, un32Threshold, pbMatch, RectOuter, InfoOCR ) )
				 return FALSE;
			 bReFind = TRUE;
			 break;
		}
	}

	if( !bReFind ) {
		for(i = 0; i < nCharNum; i++) {
			InfoOCR[i].bMatch		= TRUE;
			InfoOCR[i].Rect		= pRect[i];
			InfoOCR[i].ptCenter.x = pRect[i].left + (pRect[i].right-pRect[i].left)/2;
			InfoOCR[i].ptCenter.y = pRect[i].top  + (pRect[i].bottom-pRect[i].top)/2;
		}		
	}
	for(i = 0; i < nCharNum; i++) //ocr machi
	{
		if( InfoOCR[i].bMatch )
			SetMask(pImgInfo, InfoOCR[i].Rect);		
	}
	RECT RectBlob;
	if( theApp.MarkPkg.RotateImage == 180 )
	{
		RectBlob.left	= InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.left	- 10;
		RectBlob.right	= InfoOCR[0].Rect.right	+ 10;
		RectBlob.top	= InfoOCR[0].Rect.top		- 15;
		RectBlob.bottom = InfoOCR[nCharNum - 1].Rect.bottom  + 15;
	}
	else if ( theApp.MarkPkg.RotateImage == 270 )
	{
		RectBlob.left	= InfoOCR[0].Rect.left	- 10;
		RectBlob.right	= InfoOCR[0].Rect.right	+ 10;
		RectBlob.top	= InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.top		- 15;
		RectBlob.bottom = InfoOCR[0].Rect.bottom  + 15;
	}
	else
	{
		RectBlob.left	= InfoOCR[0].Rect.left	- 10;
		RectBlob.right	= InfoOCR[theApp.MarkPkg.InspOcrNum - 1 ].Rect.right	+ 10;
		RectBlob.top	= InfoOCR[0].Rect.top		- 15;
		RectBlob.bottom = InfoOCR[nCharNum - 1].Rect.bottom  + 15;
	}

	if( RectBlob.right < RectBlob.left )
	{
		RectBlob.right = RectOuter.right;
	}

	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		pImgScrnView_PRE->BorderRect(RectBlob, F_YELLOW); 
	EROIBW8 ROIBlob(&Src, RectBlob.left, RectBlob.top, RectBlob.right-RectBlob.left, RectBlob.bottom-RectBlob.top);	

	if( !theApp.MarkPkg.RotateImage )
		eOcr.Recognize(&ROIBlob, theApp.MarkPkg.InspOcrNum, OCR_ALL_CLASSES, pBuf);
	else
		eOcr.Recognize(&RotateImg, theApp.MarkPkg.InspOcrNum, OCR_ALL_CLASSES, pBuf);	
	
	RECT rcOcrGroupOutter; // 이거 가지고 하는게 없는거 같은데 ?
	rcOcrGroupOutter = CRect(0,0,0,0);

	int nCntDebug = 0;
	int	  nErrorCnt = 0;
	int   nCharCnt;
	char  chErr[OCR_NUMBER];
	char  chChar[OCR_NUMBER];
	BOOL bFind = TRUE;
	int nThreshold = (int)(un32Threshold);
	if( strncmp(chStdChar, pBuf, nCharNum )) 
	{
		bFind = FALSE;
		for(i = (nThreshold-20); i < (nThreshold+20); i = i+2 )
		{
			eOcr.SetThreshold(i);
			memset(pBuf, 0x00, nBufSize);

			if(!theApp.MarkPkg.RotateImage)
				eOcr.Recognize(&ROIBlob, nCharNum, OCR_ALL_CLASSES, pBuf);
			else
				eOcr.Recognize(&RotateImg, nCharNum, OCR_ALL_CLASSES, pBuf);

			if( !strncmp(chStdChar, pBuf, nCharNum) )
			{

				memset(chErr,  0x00, sizeof(chErr));		
				sprintf_s(chErr, "%d", i);
				pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.bottom+10), chErr, F_LIGHTRED, F_LIGHTRED, 2);			

				memset(chChar, 0x00, sizeof(chChar));	
				sprintf_s(chChar, "%c", "S");	
				pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.bottom+15), chChar, F_LIGHTRED, F_LIGHTRED, 6);

				bFind = TRUE;
				break;
			}

		}
	}

	CRect rtReject;
	// 일치 하는 문자가 없을때 패스 조건을 건다. 
	if( !bFind ) 
	{
		nCharCnt = eOcr.GetNumChars();
		if( nCharCnt >= MAX_OCR_NUM )
			nCharCnt = MAX_OCR_NUM;

		CString StrpBuf;
		CString StrEpBuf;
		int nChWidth, nChHeight;

		for( int i = 0; i < nCharCnt; i ++ )
		{
			RectBlob.left	= InfoOCR[i].Rect.left	- 5;
			RectBlob.right	= InfoOCR[i].Rect.right	+ 5;
			RectBlob.top	= InfoOCR[i].Rect.top		- 5;
			RectBlob.bottom = InfoOCR[i].Rect.bottom  + 5;

			if( RectBlob.left <= 0 || RectBlob.top <= 0 || RectBlob.right <= 0 || RectBlob.bottom <= 0 )
				return FALSE;

			if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				pImgScrnView_PRE->BorderRect(RectBlob, F_YELLOW);

			pFrame1->MBoard.Insp2.AutoTeachRect = RectBlob;
			
			SetMask(pImgInfo, RectBlob );	

			EROIBW8 ROIBlob(&Src, RectBlob.left, RectBlob.top, RectBlob.right-RectBlob.left, RectBlob.bottom-RectBlob.top);	
			EImageBW8 RotateChImg;
			UINT32 un32Threshold = ImgAutoThreshold(&ROIBlob, IMG_MIN_RESIDUE_THRESHOLD);	
			eOcr.SetThreshold(un32Threshold);	

			if(theApp.MarkPkg.RotateImage == 90)
			{
				nChWidth = RectBlob.right-RectBlob.left;
				nChHeight = RectBlob.bottom-RectBlob.top;
				RotateChImg.SetSize(nChHeight+5, nChWidth+5);
				ImgScaleRotate(&ROIBlob, nChWidth/2.0f, nChHeight/2.0f, (nChHeight+5)/2.0f,(nChWidth+5)/2.0f , 1.000f, 1.000f, 90.000f, &RotateChImg, 0);
				eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);
			}
			else if( theApp.MarkPkg.RotateImage == 180 )
			{
				nChWidth = RectBlob.right-RectBlob.left;
				nChHeight = RectBlob.bottom-RectBlob.top;
				RotateChImg.SetSize(nChWidth+5, nChHeight+5);
				ImgScaleRotate(&ROIBlob, nChWidth/2.0f, nChHeight/2.0f, (nChWidth+5)/2.0f,(nChHeight+5)/2.0f , 1.000f, 1.000f, 180.000f, &RotateChImg, 0);
				eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);
			}
			else if( theApp.MarkPkg.RotateImage == 270 )
			{
				nChWidth = RectBlob.right-RectBlob.left;
				nChHeight = RectBlob.bottom-RectBlob.top;
				RotateChImg.SetSize(nChHeight+5, nChWidth+5);
				ImgScaleRotate(&ROIBlob, nChWidth/2.0f, nChHeight/2.0f, (nChHeight+5)/2.0f,(nChWidth+5)/2.0f , 1.000f, 1.000f, 270.000f, &RotateChImg, 0);
				eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);
			}
			else
				eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, &pBuf[i]);	
				
			//RotateChImg.Save(_T("D:\\RotateCheck.bmp")); //Check OK
			StrpBuf = chStdChar[i];
			StrEpBuf = &pBuf[i];
			nThreshold = (int)(un32Threshold);
			if( strncmp(StrpBuf, StrEpBuf, 1) )
			{
				for(j = (nThreshold-20); j < (nThreshold+20); j = j+2 )
				{
					eOcr.SetThreshold(j);
					memset(pBuf, 0x00, nBufSize);
					if(!theApp.MarkPkg.RotateImage)
						eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, &pBuf[i]);
					else
						eOcr.Recognize(&RotateChImg, 1, OCR_ALL_CLASSES, &pBuf[i]);

					StrpBuf = chStdChar[i];
					StrEpBuf = &pBuf[i];

					if( !strncmp(StrpBuf, StrEpBuf, 1) )
					{
						break;
					}
				}
			}
						
			rtReject.left =  InfoOCR[i].Rect.left - 1;
			rtReject.top =   InfoOCR[i].Rect.top - 1;
			rtReject.right = InfoOCR[i].Rect.right + 1;
			rtReject.bottom =InfoOCR[i].Rect.bottom + 1;

			if( theApp.MarkPkg.UseOCRSelectInsp[i] )
			{
				pImgScrnView_PRE->BorderRect(rtReject, F_BROWN);
				continue;
			}
			
			if( strncmp(StrpBuf, StrEpBuf, 1) )// red
			{				
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView_PRE->BorderRect(rtReject, F_RED);	// error 시에 박스 그림.....

				if( theApp.MarkPkg.RotateImage != 0 )
				{
					OCRFindRect.left	= pRect[i].left;
					OCRFindRect.right	= pRect[i].right;
					OCRFindRect.top		= pRect[i].top;
					OCRFindRect.bottom	= pRect[i].bottom;
				}
				else
				{
					OCRFindRect.left	= eOcr.CharGetTotalOrgX(0);
					OCRFindRect.right	= OCRFindRect.left + eOcr.CharGetWidth(0);
					OCRFindRect.top		= eOcr.CharGetTotalOrgY(0);
					OCRFindRect.bottom	= OCRFindRect.top + eOcr.CharGetHeight(0);
				}
				
				if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
				{
					memset(chChar, 0x00, sizeof(chChar));	
					sprintf_s(chChar, "%c", pBuf[i]);	
					if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					{
						if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
							pImgScrnView_PRE->TextOut( (short)OCRFindRect.left-15, (short)OCRFindRect.top+3, chChar, F_LIGHTRED, F_LIGHTRED, 6);
						else
							pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)OCRFindRect.top-15, chChar, F_LIGHTRED, F_LIGHTRED, 6);
					}
				}
				nErrorCnt++;
				
			}	
			else
			{
				if(theApp.MarkPkg.RotateImage != 0)
				{
					OCRFindRect.left	= pRect[i].left;
					OCRFindRect.right	= pRect[i].right;
					OCRFindRect.top		= pRect[i].top;
					OCRFindRect.bottom	= pRect[i].bottom;
				}
				else
				{
					OCRFindRect.left	= eOcr.CharGetTotalOrgX(0);
					OCRFindRect.right	= OCRFindRect.left + eOcr.CharGetWidth(0);
					OCRFindRect.top		= eOcr.CharGetTotalOrgY(0);
					OCRFindRect.bottom	= OCRFindRect.top + eOcr.CharGetHeight(0);
				}

				//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
				if( i == 0 )
					rcOcrGroupOutter = OCRFindRect;
				else
					MakeOcrGroupOutter(OCRFindRect, rcOcrGroupOutter);
				
				if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
				{
					memset(chChar, 0x00, sizeof(chChar));	
					sprintf_s(chChar, "%c", pBuf[i]);	
					if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					{
						if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
							pImgScrnView_PRE->TextOut( (short)OCRFindRect.left-15, (short)OCRFindRect.top+3, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
						else
							pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)OCRFindRect.top-15, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
					}
				}
			}
		}
		
		if( nErrorCnt == 0 )
			bRetVal = TRUE;
		else
			bRetVal = FALSE;
	}
	else
	{
		bRetVal = TRUE;
		nCharCnt = eOcr.GetNumChars();
		if( nCharCnt >= MAX_OCR_NUM )
			nCharCnt = MAX_OCR_NUM;
		for(i = 0; i < nCharCnt; i++) // OCR test
		{
			rtReject.left =  InfoOCR[i].Rect.left - 1;
			rtReject.top =   InfoOCR[i].Rect.top - 1;
			rtReject.right =  InfoOCR[i].Rect.right + 1;
			rtReject.bottom = InfoOCR[i].Rect.bottom + 1;

			if( theApp.MarkPkg.RotateImage != 0 )
			{
				OCRFindRect.left	= pRect[i].left ;
				OCRFindRect.right	= pRect[i].right ;
				OCRFindRect.top		= pRect[i].top ;
				OCRFindRect.bottom	= pRect[i].bottom ;
				/*
				// Rotate 90 
				OCRFindRect.left	= pRect[0].left + m_eOcr.CharGetOrgY(i)-10;
				OCRFindRect.right	= OCRFindRect.left + m_eOcr.CharGetHeight(i);
				OCRFindRect.top		= pRect[0].top + m_eOcr.CharGetOrgX(i)-10;
				OCRFindRect.bottom	= OCRFindRect.top + m_eOcr.CharGetWidth(i);
				*/
			}
			else
			{
				OCRFindRect.left	= eOcr.CharGetTotalOrgX(i);
				OCRFindRect.right	= OCRFindRect.left + eOcr.CharGetWidth(i);
				OCRFindRect.top		= eOcr.CharGetTotalOrgY(i);
				OCRFindRect.bottom	= OCRFindRect.top + eOcr.CharGetHeight(i);
			}

			//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
			if( i == 0 )
				rcOcrGroupOutter = OCRFindRect;
			else
				MakeOcrGroupOutter(OCRFindRect, rcOcrGroupOutter);

			if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
			{
				memset(chChar, 0x00, sizeof(chChar));	
				sprintf_s(chChar, "%c", pBuf[i]);
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
				{
					if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
						pImgScrnView_PRE->TextOut( (short)OCRFindRect.left-10, (short)OCRFindRect.top+2, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
					else
						pImgScrnView_PRE->TextOut( (short)OCRFindRect.left+2, (short)(OCRFindRect.top-10), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
				}
			}
			else
			{
 			}
		}
	}

	return bRetVal;
}


BOOL COcr::SetMask(IMG_INFO *pImgInfo, RECT RectMask)
{
	int i;
	RECT rMask;
	
	for(int mm = 0;mm<1;mm++)
	{
		rMask.left		= RectMask.left		 ;
		rMask.right		= RectMask.right	  ;
		rMask.top		= RectMask.top		 ;
		rMask.bottom	= RectMask.bottom	  ;
		///////////////////////////////////////////////////////////
		//마스크 RECT 에 쓰레기값 들어가서 비전종료되는 문제있음...
		///////////////////////////////////////////////////////////
		if(( rMask.left <= 0) || (rMask.left >= IMAGE_X_SIZE_PRE))    continue;
		if(( rMask.right <= 0) || (rMask.right >= IMAGE_X_SIZE_PRE))    continue;
		if(( rMask.top <= 0) || (rMask.top >= IMAGE_Y_SIZE_PRE))    continue;
		if(( rMask.bottom <= 0) || (rMask.bottom >= IMAGE_Y_SIZE_PRE))    continue;
		////////////////////////////////////////////////////////////
		for(i = rMask.left; i <= rMask.right; i++) {						// Top Side
			pImgScrnView_PRE->SetPixel((short)i, (short)rMask.top, F_LIGHTGREEN);	
			pImgInfo->pImgData[i+rMask.top*pImgInfo->ImgSizeX] = 0;
		}
		
		for(i = rMask.left; i <= rMask.right; i++) {						// Bottom Side
			pImgScrnView_PRE->SetPixel((short)i, (short)rMask.bottom, F_LIGHTGREEN);	
			pImgInfo->pImgData[i+rMask.bottom*pImgInfo->ImgSizeX] = 0;
		}
		
		for(i = rMask.top; i <= rMask.bottom; i++) {						// Left Side
			pImgScrnView_PRE->SetPixel((short)rMask.left, (short)i, F_LIGHTGREEN);
			pImgInfo->pImgData[rMask.left+i*pImgInfo->ImgSizeX] = 0;
		}
		
		for(i = rMask.top; i <= rMask.bottom; i++) {						// Left Side
			pImgScrnView_PRE->SetPixel((short)rMask.right, (short)i, F_LIGHTGREEN);
			pImgInfo->pImgData[rMask.right+i*pImgInfo->ImgSizeX] = 0;
		}
	}
	
	return TRUE;
}

BOOL COcr::FontLoad( EOCR& eOcr )
{
	switch( pFrame1->nFontType )
	{
	case 0:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix.ocr");
		break;
	case 1:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix_new.ocr");
		break;
	case 2:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix_Apple.ocr");
		break;
	default:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix.ocr");
		break;
	}

	return TRUE;
}

BOOL COcr::FontLoad_MarkOCR( EOCR& eOcr )
{
	switch( pFrame1->nFontType )
	{
	case 0:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR.ocr");
		break;
	case 1:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR_new.ocr");
		break;
	case 2:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Mark-OCR_Apple.ocr");
		break;
	default:
		eOcr.LoadFont("C:\\HitvWork\\OCRFONT\\Hynix.ocr");
		break;
	}

	return TRUE;
}

BOOL COcr::ApplyParam( EOCR& eOcr )
{
	eOcr.SetMinCharWidth(theApp.MarkPkg.nMinOCRCharWidth);
	eOcr.SetMaxCharWidth(theApp.MarkPkg.nMaxOCRCharWidth);
	eOcr.SetMinCharHeight(theApp.MarkPkg.nMinOCRCharHeight);
	eOcr.SetMaxCharHeight(theApp.MarkPkg.nMaxOCRCharHeight);
	eOcr.SetCharSpacing(theApp.MarkPkg.OcrSpace);
	eOcr.SetNoiseArea(20);  
	eOcr.SetCutLargeChars(FALSE);
	eOcr.SetRemoveBorder(FALSE);
	eOcr.SetSegmentationMode(OCR_REPASTE_OBJECTS);
	eOcr.SetTextColor(OCR_WHITE_ON_BLACK);
	eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftX);
	eOcr.SetShiftXTolerance(theApp.MarkPkg.OcrShiftY);
	eOcr.SetMatchingMode(OCR_MATCH_NORMALIZED);

	return TRUE;
}

BOOL COcr::ApplyParam_MarkOCR( EOCR& eOcr )
{
	eOcr.SetMinCharWidth(theApp.MarkPkg.nMarkOCRMinCharWidth);
	eOcr.SetMaxCharWidth(theApp.MarkPkg.nMarkOCRMaxCharWidth);
	eOcr.SetMinCharHeight(theApp.MarkPkg.nMarkOCRMinCharHeight);
	eOcr.SetMaxCharHeight(theApp.MarkPkg.nMarkOCRMaxCharHeight);
	eOcr.SetCharSpacing(theApp.MarkPkg.nMarkOCRCharSpacing);
	eOcr.SetNoiseArea(10);  
	eOcr.SetCutLargeChars(true);
	eOcr.SetRemoveBorder(true);
	eOcr.SetSegmentationMode(OCR_REPASTE_OBJECTS);
	eOcr.SetTextColor(OCR_WHITE_ON_BLACK);
	eOcr.SetShiftXTolerance(theApp.MarkPkg.nMarkOCRCharShiftX);
	eOcr.SetShiftXTolerance(theApp.MarkPkg.nMarkOCRCharShiftY);
	eOcr.SetMatchingMode(OCR_MATCH_NORMALIZED);

	return TRUE;
}


#include "Segment.h"
BOOL COcr::ReFindCharacter(IMG_INFO *pImgInfo, LPRECT pRect, char *pCharStd, int nCharNum, int nThreshold, BOOL* pbMatch, CRect RectOuter, INFO_OCR* InfoOCR)
{
	int		i;
	BOOL	bRetVal;
	int		nMatchCnt = 0;

	bRetVal = TRUE;
	memset(InfoOCR, 0x00, sizeof(INFO_OCR)*MAX_OCR_NUM);
	for(i = 0; i < nCharNum; i++) {
		if( pbMatch[i] ) {
			nMatchCnt++;
			InfoOCR[i].bMatch		= TRUE;
			InfoOCR[i].Rect		= pRect[i];
			InfoOCR[i].ptCenter.x = pRect[i].left + (pRect[i].right-pRect[i].left)/2;
			InfoOCR[i].ptCenter.y = pRect[i].top  + (pRect[i].bottom-pRect[i].top)/2;
		}
		else
			InfoOCR[i].bMatch = FALSE;
	}

	if( nMatchCnt >= 2 )	// Rearrange the Character Rectangle 
	{
		int	  nCnt = 0;
		int   nIndex1, nIndex2;
		POINT ptDist1, ptDist2;		
		for(i = 0; i < nCharNum; i++) {
			if( InfoOCR[i].bMatch	) {
				if( nCnt == 0 ) {
					nIndex1 = i;
					ptDist1 = InfoOCR[i].ptCenter;
				}
				else {
					nIndex2 = i;
					ptDist2 = InfoOCR[i].ptCenter;
					break;
				}				
				nCnt++;
			}			
		}

		int nDistW = (ptDist2.x-ptDist1.x)/(nIndex2-nIndex1);
		for(i = 0; i < nCharNum; i++) {
			if( !InfoOCR[i].bMatch ) {
				InfoOCR[i].bMatch		 = TRUE;
				InfoOCR[i].Rect.left   = InfoOCR[nIndex1].Rect.left   + nDistW*(i-nIndex1);
				InfoOCR[i].Rect.right  = InfoOCR[nIndex1].Rect.right  + nDistW*(i-nIndex1);
				InfoOCR[i].Rect.top	 = InfoOCR[nIndex1].Rect.top;
				InfoOCR[i].Rect.bottom = InfoOCR[nIndex1].Rect.bottom;						
			}
		}
	}
	else					// Blob
	{	
		int  nScore[OCR_NUMBER];
		char chBuf[OCR_NUMBER];
		memset(chBuf, 0x00, sizeof(chBuf));
		memset(nScore, 0x00, sizeof(nScore));

		if( FindCharRect(pImgInfo, pCharStd, OCR_NUMBER, chBuf, nScore, sizeof(chBuf), FALSE,1, RectOuter) )
			bRetVal = TRUE;
		else
			bRetVal = FALSE;		
	}


	return bRetVal;
}


BOOL COcr::FindCharRect(IMG_INFO *pImgInfo, char *pCharStd, int nCharNum, char* pBuf, int* pScore, int nBufSize, BOOL bAllFind,int InspDevNum, CRect RectOuter)
{
	INFO_OCR InfoOCR[MAX_OCR_NUM];
	memset(InfoOCR, 0x00, sizeof(INFO_OCR)*MAX_OCR_NUM);

	char chStdChar[MAX_OCR_NUM];
	memset(chStdChar, 0x00, sizeof(chStdChar));

	if( nCharNum > 0 )
		memcpy(chStdChar, pCharStd, nCharNum);
	else
		return FALSE;

	int		 i, j ;
	BOOL	 bRetVal;
	LPRECT	 pHigher;
	DWORD	 hcount;
	CSegment MyInspect;

	if( RectOuter.left <= 0 || RectOuter.top <= 0 || RectOuter.right <= 0 || RectOuter.bottom <= 0 ) 
		return FALSE;

	EOCR eOcr;
	FontLoad( eOcr );
	ApplyParam( eOcr );

	EImageBW8& Src = pFrame1->EFind.m_Image[1];
	EROIBW8 ROI(&Src, RectOuter.left, RectOuter.top, 
					 (RectOuter.right-RectOuter.left), (RectOuter.bottom-RectOuter.top));
	
	UINT32 un32Threshold = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);	
	eOcr.SetThreshold(un32Threshold);
//	pImgScrnView_PRE->BorderRect(m_RectOuter, F_BROWN);
	int nStdGV = (int)un32Threshold;
	int nDFSizeX = theApp.MarkPkg.nMinOCRCharWidth;
	int nDFSizeY = theApp.MarkPkg.nMinOCRCharHeight;	


	//dihans_131206 , 기존 Blob 루틴
	bRetVal = MyInspect.Blob(pImgInfo->pImgData, pImgInfo->ImgSizeX, pImgInfo->ImgSizeY, pImgInfo->ImgSizeX, 
		0, nStdGV+theApp.MarkPkg.InspOcrGV, 
		FALSE, 1, RectOuter, nDFSizeX, nDFSizeY, FALSE, 110, 1);

	if( bRetVal == -1 ) 
		return FALSE;
	
	pHigher = MyInspect.Select(nDFSizeX, nDFSizeY, &hcount, FALSE, SEG_HIGHER);

	int nRectWidth, nRectHeight;
	nRectWidth = RectOuter.right-RectOuter.left;
	nRectHeight = RectOuter.bottom-RectOuter.top;

	EImageBW8 RotateImg;
	RECT RectBlob;
	if(theApp.MarkPkg.RotateImage == 90)
	{
		RotateImg.SetSize(nRectHeight, nRectWidth);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, nRectHeight/2.0f, nRectWidth/2.0f, 1.000f, 1.000f, 90.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); // Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		RotateImg.SetSize(nRectWidth, nRectHeight);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, nRectWidth/2.0f, nRectHeight/2.0f, 1.000f, 1.000f, 180.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); // Check OK
	}
	else if( theApp.MarkPkg.RotateImage == 270 )
	{
		RotateImg.SetSize(nRectHeight, nRectWidth);
		ImgScaleRotate(&ROI, nRectWidth/2.0f, nRectHeight/2.0f, nRectHeight/2.0f, nRectWidth/2.0f, 1.000f, 1.000f, 270.000f, &RotateImg, 0);
		//RotateImg.Save(_T("d:\\check.bmp")); // Check OK
	}

	if( hcount <= 0 )
	{
		if( pHigher != NULL ) 
		{
			MyInspect.Delete(pHigher);
			pHigher = NULL;
		}
		return FALSE;
	}


	RECT rTmp;
	if( theApp.MarkPkg.RotateImage == 90 )
	{
		// Ver Char : Top Standard Sorting 
		for(i = 0; i < (int)hcount; i++) {
			for(j = i+1; j < (int)hcount; j++) {
				if( pHigher[i].top > pHigher[j].top) { 
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		// Hor Char : Right Standard Sorting
		for(i = 0; i < (int)hcount; i++) {
			for(j = i+1; j < (int)hcount; j++) {
				if(pHigher[i].right < pHigher[j].right) {
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}
	else if ( theApp.MarkPkg.RotateImage == 270 ) 
	{
		// Ver Char : Bottom Standard Sorting 
		for(i = 0; i < (int)hcount; i++) {
			for(j = i+1; j < (int)hcount; j++) {
				if( pHigher[i].bottom < pHigher[j].bottom) { 
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}
	else
	{
		// Hor Char : Left Standard Sorting 
		for(i = 0; i < (int)hcount; i++) {		
			for(j = i+1; j < (int)hcount; j++) {
				if( pHigher[i].left > pHigher[j].left) {
					rTmp = pHigher[j];
					pHigher[j] = pHigher[i];
					pHigher[i] = rTmp;
				}
			}
		}
	}

	// 프로그램 다운 현상 제거
	if( hcount >= MAX_OCR_NUM )
 		hcount = theApp.MarkPkg.InspOcrNum;

	for(i = 0; i < (int)hcount; i++)
	{
		InfoOCR[i].bMatch		= TRUE;
		InfoOCR[i].Rect			= pHigher[i];
		InfoOCR[i].ptCenter.x 	= pHigher[i].left + (pHigher[i].right-pHigher[i].left)/2;
		InfoOCR[i].ptCenter.y 	= pHigher[i].top  + (pHigher[i].bottom-pHigher[i].top)/2;	
		//pImgScrnView_PRE->BorderRect(pHigher[i].left, pHigher[i].top, pHigher[i].right, pHigher[i].bottom, F_YELLOW);
		if( bAllFind ) 
		{
			if( InfoOCR[i].bMatch )
				SetMask(pImgInfo, InfoOCR[i].Rect);
		}
	}

	if( pHigher != NULL ) 
	{
		MyInspect.Delete(pHigher);
		pHigher = NULL;
	}

	if( !bAllFind )
		return TRUE;	//dihans_131205 , 기존 리턴이 이상함.

	if( theApp.MarkPkg.RotateImage == 90 )
	{
		RectBlob.left	= InfoOCR[0].Rect.left	- 8;
		RectBlob.right	= InfoOCR[0].Rect.right	+ 8;
		RectBlob.top	= InfoOCR[0].Rect.top		- 12;
		RectBlob.bottom = InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.bottom  + 12;
	}
	else if( theApp.MarkPkg.RotateImage == 180 )
	{
		RectBlob.left	= InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.left	- 8;
		RectBlob.right	= InfoOCR[0].Rect.right	+ 8;
		RectBlob.top	= InfoOCR[0].Rect.top		- 12;
		RectBlob.bottom = InfoOCR[0].Rect.bottom  + 12;
	}
	else if( theApp.MarkPkg.RotateImage == 270 )
	{
		RectBlob.left	= InfoOCR[0].Rect.left	- 8;
		RectBlob.right	= InfoOCR[0].Rect.right	+ 8;
		RectBlob.top	= InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.top		- 12;
		RectBlob.bottom = InfoOCR[0].Rect.bottom	+ 12;
	}					  
	else
	{
		RectBlob.left	= InfoOCR[0].Rect.left	- 8;
		RectBlob.right	= InfoOCR[theApp.MarkPkg.InspOcrNum - 1].Rect.right	+ 8;
		RectBlob.top	= InfoOCR[0].Rect.top		- 12;
		RectBlob.bottom = InfoOCR[0].Rect.bottom  + 12;
	}
	
	//  khh   잘못 box 가 쳐질때  항상 캐릭터가 4개가 잡힌다고 생각하면 안된다. 
	if(RectBlob.right < RectBlob.left)
	{
		RectBlob.right = RectOuter.right;
	}

	if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
		pImgScrnView_PRE->BorderRect(RectBlob, F_YELLOW);

	int nErrorCnt = 0;
	int   nCharCnt;
	RECT  OCRFindRect;
//	char  chErr[OCR_NUMBER];
	char  chChar[OCR_NUMBER];
	CResultValue ResVal(1);		
	int m_Ocr_OK = 0;
	int nReInspeCnt = 0;
	int nThreshold ;

	EROIBW8 ROIBlob( &Src, RectOuter.left, RectOuter.top, RectOuter.right-RectOuter.left, RectOuter.bottom-RectOuter.top );

	if(!theApp.MarkPkg.RotateImage)
		eOcr.Recognize(&ROIBlob, hcount, OCR_ALL_CLASSES, pBuf);	
	else
		eOcr.Recognize(&RotateImg, hcount, OCR_ALL_CLASSES, pBuf);	
	

	RECT rcOcrGroupOutter;
	rcOcrGroupOutter = CRect(0,0,0,0);

	if( !strncmp( chStdChar, pBuf, nCharNum)) //문장 전체가 정상인 경우
	{
		bRetVal = TRUE;
		
		nCharCnt = eOcr.GetNumChars();
		if( nCharCnt >= theApp.MarkPkg.InspOcrNum )
			nCharCnt = theApp.MarkPkg.InspOcrNum;

		for(i = 0; i <  theApp.MarkPkg.InspOcrNum ; i++) 
		{
			if( theApp.MarkPkg.RotateImage != 0)
			{
				OCRFindRect.left	= InfoOCR[i].Rect.left;
				OCRFindRect.right	= InfoOCR[i].Rect.right;
				OCRFindRect.top		= InfoOCR[i].Rect.top;
				OCRFindRect.bottom	= InfoOCR[i].Rect.bottom;
			}
			else
			{
				OCRFindRect.left	= eOcr.CharGetTotalOrgX(i);
				OCRFindRect.right	= OCRFindRect.left + eOcr.CharGetWidth(i);
				OCRFindRect.top		= eOcr.CharGetTotalOrgY(i);
				OCRFindRect.bottom	= OCRFindRect.top + eOcr.CharGetHeight(i);
			}

			//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
			if( i == 0 )
				rcOcrGroupOutter = OCRFindRect;
			else
				MakeOcrGroupOutter(OCRFindRect, rcOcrGroupOutter);

			ResVal._lSave.Res		 = 1;
			ResVal._lSave.DevNum	 = InspDevNum;
			ResVal._lSave.Char[i]	 = pBuf[i];
			if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
				&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
			{
				memset(chChar, 0x00, sizeof(chChar));
				sprintf_s(chChar, "%c", pBuf[i]);
				if ( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
					pImgScrnView_PRE->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
				else
					pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
			}
		}
	}
	else
	{
		nCharCnt = eOcr.GetNumChars();
	//	if( nCharCnt == 0 ) return FALSE;
		if( nCharCnt >= MAX_OCR_NUM )
			nCharCnt = theApp.MarkPkg.InspOcrNum;

		CRect rtReject;
		CString StrpBuf;
		
		///// First Re-try :: ROI Extension 5 / Set Threshold +5
		for( int i = 0; i < theApp.MarkPkg.InspOcrNum; i++ )
		{
			RECT RectBlob;
			RectBlob.left	= InfoOCR[i].Rect.left-5; 
			RectBlob.right	= InfoOCR[i].Rect.right +5;
			RectBlob.top	= InfoOCR[i].Rect.top	-5;
			RectBlob.bottom = InfoOCR[i].Rect.bottom +5 ;
			
			if( RectBlob.left <= 0 || RectBlob.top <= 0 || RectBlob.right <= 0 || RectBlob.bottom <= 0 )
				continue; // return FALSE;

			if( theApp.MarkPkg.UseOCRSelectInsp[i] ) 
			{
				if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
					pImgScrnView_PRE->BorderRect(RectBlob, F_BROWN);
				continue;
			}

			int nRectBlobWidth  = RectBlob.right-RectBlob.left;
			int nRectBlobHeight = RectBlob.bottom-RectBlob.top;
			//
			EROIBW8 ROIBlob(&Src, RectBlob.left, RectBlob.top, nRectBlobWidth, nRectBlobHeight);	
			eOcr.SetThreshold(un32Threshold + 5);		

			EImageBW8 RotateRect;
			if( theApp.MarkPkg.RotateImage == 90 )
			{
				RotateRect.SetSize(nRectBlobHeight, nRectBlobWidth);
				ImgScaleRotate(&ROIBlob, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, nRectBlobHeight/2.0f, nRectBlobWidth/2.0f, 1.000f, 1.000f, 90.000f, &RotateRect, 0);
				//RotateRect.Save(_T("d:\\RectCheck.bmp")); // Check OK
			}
			else if( theApp.MarkPkg.RotateImage == 180 )
			{
				RotateRect.SetSize(nRectBlobWidth, nRectBlobHeight);
				ImgScaleRotate(&ROIBlob, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, 1.000f, 1.000f, 180.000f, &RotateRect, 0);
				//RotateRect.Save(_T("d:\\RectCheck.bmp")); // Check OK
			}
			else if( theApp.MarkPkg.RotateImage == 270 )
			{
				RotateRect.SetSize(nRectBlobHeight, nRectBlobWidth);
				ImgScaleRotate(&ROIBlob, nRectBlobWidth/2.0f, nRectBlobHeight/2.0f, nRectBlobHeight/2.0f, nRectBlobWidth/2.0f, 1.000f, 1.000f, 270.000f, &RotateRect, 0);
				//RotateRect.Save(_T("d:\\RectCheck.bmp")); // Check OK
			}

			if( !theApp.MarkPkg.RotateImage )
				eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, pBuf);	
			else
				eOcr.Recognize(&RotateRect, 1, OCR_ALL_CLASSES, pBuf);	
		
			StrpBuf = chStdChar[i];

			if( !strncmp(StrpBuf, pBuf, 1) )	//정상인 경우
			{
			
				if( theApp.MarkPkg.UseOCRSelectInsp[i] ) 
				{
					if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
						pImgScrnView_PRE->BorderRect(RectBlob, F_BROWN);	
					
					continue;
				}

				if(theApp.MarkPkg.RotateImage != 0)
				{
					OCRFindRect.left	= InfoOCR[i].Rect.left -5;
					OCRFindRect.right	= InfoOCR[i].Rect.right +5;
					OCRFindRect.top		= InfoOCR[i].Rect.top -5;
					OCRFindRect.bottom	= InfoOCR[i].Rect.bottom +5;
				}
				else
				{
					OCRFindRect.left	= eOcr.CharGetTotalOrgX(0);
					OCRFindRect.right	= OCRFindRect.left + eOcr.CharGetWidth(0);
					OCRFindRect.top		= eOcr.CharGetTotalOrgY(0);
					OCRFindRect.bottom	= OCRFindRect.top + eOcr.CharGetHeight(0);
				}

				//dihans_131206 , 각 부분에 m_rcOcrGroupOutter 영역 설정값 넣어줌.
				if( i == 0 )
					rcOcrGroupOutter = OCRFindRect;
				else
					MakeOcrGroupOutter(OCRFindRect, rcOcrGroupOutter);	
				
				if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
					&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
				{
					memset(chChar, 0x00, sizeof(chChar));	
					sprintf_s(chChar, "%c", pBuf[0]);	

					if( theApp.MarkPkg.RotateImage == 90 ||  theApp.MarkPkg.RotateImage == 270 )
						pImgScrnView_PRE->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
					else
						pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
				}
				
			}
			else
			{

				/////Seceond Re-try :: ROI Extension + 8 / Set Threshold + 8
				RectBlob.left	= InfoOCR[i].Rect.left  -8 ;
				RectBlob.top	= InfoOCR[i].Rect.top	  +8 ;
				RectBlob.right	= InfoOCR[i].Rect.right -8 ;
				RectBlob.bottom = InfoOCR[i].Rect.bottom +8;
				SetMask( pImgInfo, RectBlob );	
				{
					eOcr.SetThreshold(un32Threshold +8);	
					nThreshold = (int)(un32Threshold +8);

					if ( !theApp.MarkPkg.RotateImage )
						eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, pBuf);
					else
						eOcr.Recognize(&RotateRect, 1, OCR_ALL_CLASSES, pBuf);

					if( strncmp(StrpBuf, pBuf, 1) )
					{
						for(int k = (nThreshold-20); k < (nThreshold+20); k = k++ )
						{						
							eOcr.SetThreshold(k);
							memset(pBuf, 0x00, nBufSize);

							if ( !theApp.MarkPkg.RotateImage )
								eOcr.Recognize(&ROIBlob, 1, OCR_ALL_CLASSES, pBuf);
							else
								eOcr.Recognize(&RotateRect, 1, OCR_ALL_CLASSES, pBuf);

							if( !strncmp(StrpBuf, pBuf, 1) )
							{
								break;
							}
						}

					}

					if( !strncmp(StrpBuf, pBuf, 1) )	//정상인 경우
					{
						
						if( theApp.MarkPkg.UseOCRSelectInsp[i] )
						{
							pImgScrnView_PRE->BorderRect(RectBlob, F_BROWN);
							continue;
						}

						if( theApp.MarkPkg.RotateImage != 0 )
						{
							OCRFindRect.left	= InfoOCR[i].Rect.left -8;
							OCRFindRect.right	= InfoOCR[i].Rect.right +8;
							OCRFindRect.top		= InfoOCR[i].Rect.top -8;
							OCRFindRect.bottom	= InfoOCR[i].Rect.bottom +8;
						}
						else
						{
							OCRFindRect.left	= eOcr.CharGetTotalOrgX(0);
							OCRFindRect.right	= OCRFindRect.left + eOcr.CharGetWidth(0);
							OCRFindRect.top		= eOcr.CharGetTotalOrgY(0);
							OCRFindRect.bottom	= OCRFindRect.top + eOcr.CharGetHeight(0);
						}

						if( i == 0 )
							rcOcrGroupOutter = OCRFindRect;
						else
							MakeOcrGroupOutter(OCRFindRect, rcOcrGroupOutter);
						
						if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
							&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
						{
							memset(chChar, 0x00, sizeof(chChar));	
							sprintf_s(chChar, "%c", pBuf[0]);	
							if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270)
								pImgScrnView_PRE->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
							else
								pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTGREEN, F_LIGHTGREEN, 6);
						}
						
					}
					else
					{
						///// Exit Re-try :: Error Cnt ++
						nErrorCnt++;
						
						if( theApp.MarkPkg.UseOCRSelectInsp[i] ) 
						{
							if(pFrame1->AutoTeachDlg.m_bPreEdge == FALSE)
							pImgScrnView_PRE->BorderRect(RectBlob, F_BROWN);
							
							continue;
						}
						
						pImgScrnView_PRE->BorderRect(RectBlob, F_RED);

						if(theApp.MarkPkg.RotateImage != 0)
						{
							OCRFindRect.left	= InfoOCR[i].Rect.left -8;
							OCRFindRect.right	= InfoOCR[i].Rect.right +8;
							OCRFindRect.top		= InfoOCR[i].Rect.top -8;
							OCRFindRect.bottom	= InfoOCR[i].Rect.bottom +8;
						}
						else
						{
							OCRFindRect.left	= eOcr.CharGetTotalOrgX(0);
							OCRFindRect.right	= OCRFindRect.left + eOcr.CharGetWidth(0);
							OCRFindRect.top		= eOcr.CharGetTotalOrgY(0);
							OCRFindRect.bottom	= OCRFindRect.top + eOcr.CharGetHeight(0);
						}
						
						if( (OCRFindRect.left > 0 ) && (OCRFindRect.right < pImgInfo->ImgSizeX-1) 
							&& (OCRFindRect.top > 0 ) && (OCRFindRect.bottom < pImgInfo->ImgSizeY-30) )
						{
			
							memset(chChar, 0x00, sizeof(chChar));	
							sprintf_s(chChar, "%c", pBuf[0]);	

							if( theApp.MarkPkg.RotateImage == 90 || theApp.MarkPkg.RotateImage == 270 )
								pImgScrnView_PRE->TextOut( (short)OCRFindRect.left-20, (short)OCRFindRect.top, chChar, F_LIGHTRED, F_LIGHTRED, 6);
							else
								pImgScrnView_PRE->TextOut( (short)OCRFindRect.left, (short)(OCRFindRect.top-15), chChar, F_LIGHTRED, F_LIGHTRED, 6);
						}
						
					}
				}
			}
		}
	
		if( nErrorCnt == 0 )
			bRetVal = TRUE;
		else
			bRetVal = FALSE;
		
	}

	ResVal.SetData(1, ResVal._lSave);
	return bRetVal;
}

void COcr::MakeOcrGroupOutter(RECT rcRect, RECT& rcOcrGroupOutter)
{
	if( rcOcrGroupOutter.left > rcRect.left )
		rcOcrGroupOutter.left = rcRect.left;
	
	if( rcOcrGroupOutter.top > rcRect.top )
		rcOcrGroupOutter.top = rcRect.top;
	
	if( rcOcrGroupOutter.right < rcRect.right )
		rcOcrGroupOutter.right = rcRect.right;
	
	if( rcOcrGroupOutter.bottom < rcRect.bottom )
		rcOcrGroupOutter.bottom = rcRect.bottom;

}

BOOL COcr::InspMarkOCR(CRect RectOCR, char* pBuf, int n)
{
	EOCR eOcr;
	FontLoad_MarkOCR( eOcr );
	ApplyParam_MarkOCR( eOcr );

	EImageBW8& Src = pFrame1->EFind.m_Image[0];
	EImageBW8 ERotateImg;
	if( theApp.MarkPkg.nMarkRotate == 90 )
	{	
		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE_FINAL, IMAGE_X_SIZE_FINAL);
		ImgScaleRotate(&Src, IMAGE_X_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, 1.000f, 1.000f, 90.000f, &ERotateImg, 0);
	}
	else if( theApp.MarkPkg.nMarkRotate == 180 )
	{
		// Rotate
		ERotateImg.SetSize(IMAGE_X_SIZE_FINAL, IMAGE_Y_SIZE_FINAL);
		ImgScaleRotate(&Src, IMAGE_X_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_X_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, 1.000f, 1.000f, 180.000f, &ERotateImg, 0);
	}
	else if( theApp.MarkPkg.nMarkRotate == 270 )
	{
		// Rotate
		ERotateImg.SetSize(IMAGE_Y_SIZE_FINAL, IMAGE_X_SIZE_FINAL);
		ImgScaleRotate(&Src, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, IMAGE_Y_SIZE_FINAL/2.f, 1.000f, 1.000f, 270.000f, &ERotateImg, 0);
	}

	//ERotateImg.Save( _T("D:\\2.bmp" ) );
	//EROIBW8 ROI(&Src, RectOCR.left, RectOCR.top, RectOCR.Width(), RectOCR.Height());		
	EROIBW8 ROI;
	if( theApp.MarkPkg.nMarkRotate != 0 )
		ROI.Attach(&ERotateImg);
	else
		ROI.Attach(&Src);

	ROI.SetPlacement( RectOCR.left, RectOCR.top, RectOCR.Width(), RectOCR.Height() );
	UINT32 un32Threshold = ImgAutoThreshold(&ROI, IMG_MIN_RESIDUE_THRESHOLD);	
	eOcr.SetThreshold(un32Threshold);

	//char chartemp[n];

	// 	if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE)
	// 	pImgScrnView_FIN->BorderRect(RectOCR, F_YELLOW);

	//EROIBW8 ROIBlob(&Src, RectOCR.left, RectOCR.top, RectOCR.Width(), RectOCR.Height());	

	eOcr.Recognize(&ROI, n, OCR_ALL_CLASSES, pBuf);
	//pImgScrnView_FIN->TextOut( RectOCR.left, RectOCR.top+50, chartemp, F_LIGHTGREEN, F_LIGHTGREEN, 6);

	CRect CharRect[30];

	for(int i=0; i<n; i++)
	{
		CharRect[i].left = RectOCR.left + eOcr.CharGetOrgX(i);
		CharRect[i].top = RectOCR.top + eOcr.CharGetOrgY(i);
		CharRect[i].right = RectOCR.left + eOcr.CharGetOrgX(i) + (eOcr.CharGetWidth(i));
		CharRect[i].bottom = RectOCR.top + eOcr.CharGetOrgY(i) + (eOcr.CharGetHeight(i));

		if( theApp.MarkPkg.nMarkRotate == 90 )
		{
			int nWidth = CharRect[i].Width();			
			int nHeight = CharRect[i].Height();

			// Swap (UmEung)
			int nTemp = CharRect[i].top;
			CharRect[i].top = CharRect[i].left;
			CharRect[i].left = IMAGE_X_SIZE_FINAL-CharRect[i].bottom;
			CharRect[i].bottom = CharRect[i].top+nWidth;		
			CharRect[i].right = CharRect[i].left+nHeight;
		}
		else if( theApp.MarkPkg.nMarkRotate == 180 )
		{
			int nWidth = CharRect[i].Width();            
			int nHeight = CharRect[i].Height();

			//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
			// Swap
			CharRect[i].left = IMAGE_X_SIZE_FINAL - CharRect[i].right;
			CharRect[i].top = IMAGE_Y_SIZE_FINAL - CharRect[i].bottom;
			CharRect[i].bottom = CharRect[i].top + nHeight;     
			CharRect[i].right = CharRect[i].left + nWidth;   
		}
		else if( theApp.MarkPkg.nMarkRotate == 270 )
		{
			int nWidth = CharRect[i].Width();         
			int nHeight = CharRect[i].Height();

			//// bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
			// Swap
			int nTemp = CharRect[i].top; 
			CharRect[i].top = IMAGE_Y_SIZE_FINAL - CharRect[i].right; 
			CharRect[i].left = nTemp; 
			CharRect[i].bottom = CharRect[i].top + nWidth;   
			CharRect[i].right = CharRect[i].left + nHeight;
		}

		if( CharRect[i].left <= 0 || CharRect[i].left >= IMAGE_X_SIZE_FINAL || CharRect[i].right <= 0 || CharRect[i].top >= IMAGE_X_SIZE_FINAL
			|| CharRect[i].top <= 0 || CharRect[i].top >= IMAGE_Y_SIZE_FINAL || CharRect[i].bottom <= 0 || CharRect[i].bottom >= IMAGE_Y_SIZE_FINAL)
			return FALSE;

		if(pFrame1->AutoTeachDlg.m_bFinEdge == FALSE && pFrame1->AutoTeachDlg.m_bFinCrack == FALSE)
		{
			if( (pFrame1->MarkProc.bWMflag == TRUE) || (pFrame1->MarkProc.bWMflag2 == TRUE) ||
				(pFrame1->MarkProc.bWRflag == TRUE) || (pFrame1->MarkProc.bWRflag2 == TRUE) || (pFrame1->MarkProc.bRWRflag == TRUE))
			{
				if(theApp.MarkPkg.bChkMarkOCRDownChar == FALSE)
				{
					if( (i == theApp.MarkPkg.nMarkLineOCRNum) )
						continue;
				}
				if(theApp.MarkPkg.bChkMarkOCRDownChar == TRUE)
				{
					if( pFrame1->MarkProc.bRWRflag == TRUE )
					{
						if( (i == theApp.MarkPkg.nMarkLineOCRNum) )
							continue;
					}
					if( (i == theApp.MarkPkg.nMarkLineOCRNum+1) )
						continue;
				}
			}
			pImgScrnView_FIN->BorderRect(CharRect[i], F_YELLOW);
			pImgScrnView_FIN->TextOut((short)CharRect[i].left , (short)(CharRect[i].top - eOcr.CharGetHeight(i)/3), pBuf[i], F_LIGHTGREEN,F_LIGHTGREEN, 10);
			if( pFrame1->TeachProc.bMarkOCRTeach )
			{
				pFrame1->MarkProc.bWMflag  = FALSE;
				pFrame1->MarkProc.bWRflag  = FALSE;
				pFrame1->MarkProc.bWMflag2 = FALSE;
				pFrame1->MarkProc.bWRflag2 = FALSE;
				pFrame1->MarkProc.bRWRflag = FALSE;
			}
		}
	}

	return TRUE;
}