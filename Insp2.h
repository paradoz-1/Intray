#if !defined(AFX_INSP2_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)
#define AFX_INSP2_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Insp2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsp2 window
#include "Gendif.h"

#include "gendif.h"
#include "EOCR.h"
#include "Commondef.h"

#include "Ocr.h"

//dihans
#include <list>


#define MIN_IN_PKG_RANGE_X 7
#define MIN_IN_PKG_RANGE_Y 7

#define CHAR_CODE_NONE	0
#define CHAR_CODE_UPPER	1
#define CHAR_CODE_DIGIT	2

typedef struct BLOB_OBJECT
{
	float x,y;
	float width,height;
	int nArea;
	int nIndex;
}BLOB_OBJECT;

typedef std::vector<BLOB_OBJECT>   BLOB_ARRAY;

///////////////////////////////////


class CInsp2 : public CWnd
{
	class comp_less_left
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.x < objEnd.x;
		}
	};
	//dihans_131109 , comp_less_top
	class comp_less_top
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.y < objEnd.y;
		}
	};
	//Add, 251013 :: kms
	class comp_less_right
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.x > objEnd.x; 
		}
	};
	//dihans_131109 , comp_less_bottom
	class comp_less_bottom
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.y > objEnd.y;
		}
	};
	// Construction
public:
	CInsp2();
	
	// Attributes
public:
	BYTE InspRealImg[IMAGE_X_SIZE_PRE*IMAGE_X_SIZE_PRE];
	BYTE InspRealImg_Edge[IMAGE_X_SIZE_PRE*IMAGE_Y_SIZE_PRE];
	int InspDevNum;
	bool RestoreTest;
	
	char m_szOCRRecoText[256];	// OCR String for Recognition Results 
	CRect m_rtOcrFindChar[256];
    int ResData[20][50];

	int	m_CntIn;
	
	int OperationMode;
	// Operations
public:
	
	int GetOperationMode();
	void SetOperationMode(int mode);
	void Init();
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInsp2)
	//}}AFX_VIRTUAL
	
	// Implementation
public:
	int GetCharCode(char chBuff);
	void MakeOcrGroupOutter(CRect rcRect);
	void SetOcrAreaTrack(int nX,int nY,int nWidth,int nHeight);
	//dihans_131109 , Insp2 pre-auto teach 관련추가 함수
	BOOL SetPreOcrAutoTeach(CRect rcRect,CRect& rcReturn);
	LONG FindBlobObject(EImageBW8& eImgBlob,BYTE thresh,BLOB_ARRAY& ptArray,int nType,int nSizeX,int nSizeY,int nArea);  //dihans_130406 , for blob
	BLOB_ARRAY m_arBlob;	//dihans_130406 , blob 결과 저장
	void SetOcrRefImage(CRect rcRect);		//dihans_130328 , ocr auto teach 후 메인창의 ocr ref image에 업데이트.
	BOOL InletAutoTeach( int sx, int sy, int dx, int dy);
	BOOL SetPreOcrAutoTeach2(CRect rcRect);
	
	BOOL m_TestMode;
	bool InspInMark(int ni,int nj,int nRangeX,int nRangeY);
	
	void DataWrite();
	bool _InletAutoInsp(int HorGrabNo, int VerGrabNo); 
	void _InletManualInsp();
	bool InspId(int x,int y,int dx,int dy);

	bool InspOcr(int Isteach,int x,int y,int dx,int dy);
	BOOL InspOcrTJ(int Isteach, IMG_INFO* pImgInfo, int x, int y, int dx, int dy);
	BYTE GetOcrThreshold(int x,int y,int dx,int dy);
	void ApplyOcrParams( EOCR& eOcr );
	void SignalClear();
    void AutoRunProc(int HorGrabNo,int VerGrabNo);
	virtual ~CInsp2();

	//추가된것들
	int m_nPreEdgeNgNum;
	BOOL InspPreEdge(int ni,int nj,int nRangeX,int nRangeY);
	BOOL InspUnitID(int ni,int nj,int nRangeX,int nRangeY);
	BOOL EmptyPocketInspection(int col, int row);
	int EdgeBoxInsp(CRect box, int type, int Range, int nThres);

	//edge data para
	int ch_left;
	int ch_top;
	int ch_right;
	int ch_bottom;
	
	CRect In_EdgeRect; //Edge Rect 저장

	//edge data restore array 20180110 JW
	int Edge_left[50][10];
	int Edge_top[50][10];
	int Edge_right[50][10];
	int Edge_bottom[50][10];

	CRect In_EdgeRect_Res[50][10]; //Edge Rect 저장 (RestoreTest용)
	//

	int GrabNo;
	int ResShutNum;

	BOOL bEmpChk;
	int nEmpCount;
	BOOL bPreEmpInsp;
	BOOL bJobStart;
	int PreShutNum;
	CRect AutoTeachRect;	//매칭 실패시 사용할 AutoTeach Box 
	BOOL bWithOutGrab;

	BOOL FontLoad( EOCR& eOCr );

	//Generated message map functions
protected:
	//{{AFX_MSG(CInsp2)
	// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSP2_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)
