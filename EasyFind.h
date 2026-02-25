#if !defined(AFX_EASYFIND_H__3012180B_7935_454D_A5FF_EE9AB0D48AE5__INCLUDED_)
#define AFX_EASYFIND_H__3012180B_7935_454D_A5FF_EE9AB0D48AE5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EasyFind.h : header file
//

#include <afxmt.h>	//for CCriticalSection

#include "stdafx.h"
#include "Easy.h"
//
#include "EMatch.h"
#include "EFind.h"


#define RESULT_20	20
#define RESULT_50	50

/////////////////////////////////////////////////////////////////////////////
// CEasyFind window
class CEasyFind : public CWnd
{
// Construction
public:
	CEasyFind();
    EImageBW8 m_Image[IT_MAX];
    //////////////////////////////////////////////////////////////////////////
    EMatch m_Match[CN_MAX][RESULT_20];   
    double m_ResultX[CN_MAX][RESULT_20];
    double m_ResultY[CN_MAX][RESULT_20];
    double m_ResultScore[CN_MAX][RESULT_20];
	double m_ResultAngle[CN_MAX][RESULT_20];
	//////////////////////////////////////////////////////////////////////////

	EMatch m_NBMatch[RESULT_50];
    double m_NBResultX[RESULT_50];
    double m_NBResultY[RESULT_50];
    double m_NBResultScore[RESULT_50];
	double m_NBResultAngle[RESULT_50];

	//////////////////////////////////////////////////////////////////////////
	EFind***  m_Find;			// EasyFndFind object
//	EFind	m_Find[CN_MAX][2];


// Attributes
public:
	void MakeModelArray_Inlet(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize);
	void MakeModelArray_Outlet(int CamNo,int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize);
	void FindModelArray_Inlet(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle=4.5f);
	void FindModelArray_Outlet(int CamNo,int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize,float Angle=4.5f);
    void ImageTransfer(int Cam,int ImgSizeX,int ImgSizeY, BYTE *Img);
	void RestoreModels(char *model);
	void SaveModels(char *model);

// Operations
public:
    
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEasyFind)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL IsValidArea_Inlet(int nCamNo, short x1, short y1, short x2, short y2);
	BOOL IsValidArea_Outlet(int nCamNo, short x1, short y1, short x2, short y2);
	void NBFindModelArray(int ModelNo,short x1,short y1,short dx,short dy,int AliMaginX,int AliMaginY, int ImgXsize, int ImgYsize);
	void NBMakeModelArray(int ModelNo,short x,short y,short dx,short dy, int ImgXsize, int ImgYsize);
	void ReNameFile(const char* oldmodel, const char* newmodel);
	void Init();
	virtual ~CEasyFind();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEasyFind)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EASYFIND_H__3012180B_7935_454D_A5FF_EE9AB0D48AE5__INCLUDED_)
