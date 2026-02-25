// Ocr.h: interface for the COcr class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OCR_H__D6B480A1_5BAA_47E1_8508_0613B85944E2__INCLUDED_)
#define AFX_OCR_H__D6B480A1_5BAA_47E1_8508_0613B85944E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EOCR.h"

#define		MAX_OCR_NUM		10

class COcr : public CObject  
{
public:
	void MakeOcrGroupOutter(RECT rcRect, RECT& rcOcrGroupOutter);
	BOOL FindCharRect(IMG_INFO* pImgInfo, char *pCharStd, int nCharNum, char* pBuf, int* pScore, int nBufSize, BOOL bAllFind,int InspDevNum, CRect RectOuter);

	typedef struct _INFO_OCR {
		BOOL	bMatch;
		RECT	Rect;		
		POINT	ptCenter;
	}INFO_OCR;


	//dihans_131206 , 검사한 ocr 영역의 외곽 사각형

	BOOL FontLoad( EOCR& eOcr );
	BOOL FontLoad_MarkOCR( EOCR& eOcr );
	BOOL ApplyParam( EOCR& eOcr );
	BOOL ApplyParam_MarkOCR( EOCR& eOcr );

	BOOL GetCharacter(IMG_INFO* pImgInfo, LPRECT pRect, char *pCharStd, int nCharNum, char* pBuf, int* pScore, int nBufSize, BOOL* pbMatch, CRect RectOuter);
	BOOL ReFindCharacter(IMG_INFO* pImgInfo, LPRECT pRect, char *pCharStd, int nCharNum, int nThreshold, BOOL* pbMatch, CRect RectOuter, INFO_OCR* InfoOCR);
	
	BOOL SetMask(IMG_INFO* pImgInfo, RECT RectMask);
	BOOL InspMarkOCR(CRect RectOCR, char* pBuf, int n);
	

	COcr();
	virtual ~COcr();

};

#endif // !defined(AFX_OCR_H__D6B480A1_5BAA_47E1_8508_0613B85944E2__INCLUDED_)
