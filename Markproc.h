#if !defined(AFX_MARKPROC_H__AF6F82E3_A805_11D3_A285_C9A415C691D5__INCLUDED_)
#define AFX_MARKPROC_H__AF6F82E3_A805_11D3_A285_C9A415C691D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Markproc1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMarkproc window
#include "EImage.h"
//#include "ipl.h"
#include "cv.h"


#define MAXSUBBOX 50    // Final Auto Teach Blob Count Overflow : 200->50; :: 250409 kms  Memory Overfolw로 죽는 현상 발생하여 수정 
#define NB_MAX_RECO_CHARS  256    // OCR Max Nb of Characters that can be recognised


class CMarkproc : public CWnd
{
	//dihans_131109 , comp_less_left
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
	CMarkproc();

    int ErrorNo[100][100];
	float EVal[100][100];
    int BrokenSize,ContGv,OverPrintSize,ScratchSize,XmarkSize;
//	unsigned char* ScratchImage;
	unsigned char* ExtraImage;
	unsigned char* CvImage;
	unsigned char* CvImage_NB;
	unsigned char* m_pTempBuf;
	unsigned char* NBBrokenImage;
 	unsigned char* NBExtraImage;   
    BYTE Gradient;
    box ResultBox[MAXPKGNO*MAXPKGNO];
	box CBox[MAXSUBBOX];
	short CharBoxNbr;
	short sboxno[12];
	bool m_AutoTeaching;
	box CharTempBox[MAXSUBBOX];
	BOOL GetMarkOutLine(box b, box *outb, BYTE Th);//표면의 최외곽 라인 찾음 -Teaching 시 
	bool InspMark(int HorGrabNo, int VerGrabNo);
    bool FindAlign(short pno,int Col,int Row);
	bool FindAlignAutoTeach(short pno,int Col,int Row);
    void GetGradient(box b,BYTE* Gradient);
    void SetMask(int pno, box ISBox, bool Teach=true);
	void ConfirmBoxRegion(box* b);
	CString m_strResultDesc;

	IplImage *plImage1;
	IplImage *plImage2;
    IplImage *plImage1_NB;
	IplImage *plImage2_NB;
  
	int nPkgTh;
	int m_nAutoThreshold;

	//ocr

	int  InspOcr(int x,int y,int dx,int dy); //?
    void RotateImage(int uno,BYTE* dstImg,box b,float degree,float pcx,float pcy);
    bool EdgeCheckBroken(BYTE *pImg,box b,short Th, int NBtype,int diff_x = 0,int diff_y = 0);
	bool EdgeCheckOverPrint(BYTE *pImg,box b,short Th, int NBtype,int diff_x = 0,int diff_y= 0);

	short SubBoxCorr2(BYTE uno,box ab);
	double Measure_degree2( double  x1, double  y1, double  x2, double  y2);
	int CharPatternMatching( int x1,int y1,int dx,int dy,int adx,int ady);
	int NBCharPatternMatching( int x1,int y1,int dx,int dy,int adx,int ady,int diff_x,int diff_y);


	BYTE FindPatternLearning(int pno,int x1,int y1,int x2,int y2,BYTE *Image,box * rTb);
	void FindUnitRealPosition(int boxIndex);

	bool EdgeCheckScratch(int no, box b,short Th);
	bool ChkRunMarkAngle( int pno, box Surb, int nThreshold );
	
	BYTE FindAutoThreshold(int pno,box b);
	int GetAutoThreshold( int pno,int x,int y,int dx,int dy);

	bool IsInserBox(short cno, OBJINFO ObjInfo);

	bool CharSegmentationproc(short pno,box b,BYTE Threshold);

	bool EdgeCheck(box b,BYTE Th);
	bool SubBoxRegister(short uno,short cno,BYTE Th);
    void GetGradient(box b,BYTE* HighTh,BYTE* LowTh,BYTE* Gradient);

	bool IsInCharBox(short uno,short x,short y);
	BYTE IsSmallBox(box b,unsigned char th);
	bool MakeRealSubBox(short uno,box b,short no);

	bool MakeMatchReference(short u_no,short no,int px,int py,short dx,short dy);

	BOOL Out_OCR_Insp(int sx, int sy, int dx, int dy); //MarkOCR 검사함수
	BOOL bMarkOCR; //Mark OCR 검사 flag
	CString ReadOCRString;
	int OCRInspCnt;
	BOOL bOCRNotRead;

	CRect OCR_Teach_Rect;
	BOOL bWMflag;
	BOOL bWRflag;
	BOOL bWMflag2;
	BOOL bWRflag2;
	BOOL bRWRflag;

	BOOL bFinEmpInsp;

	double dMarkTeachAngle;

	BOOL bTeaching;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMarkproc)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL IS_Position(int pno, box ISBox, box MaskBox/*, int nThreshold*/);
    void ErrMsgDisplay(int HorGrabNo, int VerGrabNo);
	void Init();
	virtual ~CMarkproc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMarkproc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MARKPROC_H__AF6F82E3_A805_11D3_A285_C9A415C691D5__INCLUDED_)
