//#if !defined(AFX_METEUR_H__A3F081D2_E86F_4BF5_8B11_3599130F9682__INCLUDED_)
//#define AFX_METEUR_H__A3F081D2_E86F_4BF5_8B11_3599130F9682__INCLUDED_

#ifndef _MATROX_H
#define _MATROX_H
#pragma warning (disable : 4995)

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Matrox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Matrox window
//#include <Domino.h>
#include "Gendif.h"

#include <EImage.h>
#include "Insp1.h"
#include "Insp2.h"

// MIL include
#include "mil.h"
//#include "mwinmil.h"
//#include "milsetup.h"
//#include "milerr.h"
//#include "IppImage.h"
//#include "Ipp.h"

//long MFTYPE DisplayErrorExt(long HookType, MIL_ID EventId, void MPTYPE *UserDataPtr);
#define HDIB unsigned char * 
class Matrox : public CWnd
{
// Construction
public:
	Matrox();

// Attributes
public:
	int m_Pre_EndTray_Check;
	int m_Fin_EndTray_Check;
	float Cam0Exposure;
	float Cam1Exposure;


	float Cam0Offset;
	float Cam0Gain;

	float Cam1Offset;
	float Cam1Gain;
    //float Cam0Gain;
	bool bNoBoard;
	bool bPreVisEvenGrab;
	bool bFinVisEvenGrab;
	int HorPreGrabNo,VerPreGrabNo;
	int HorFinGrabNo,VerFinGrabNo;

	CInsp1 Insp1;
    CInsp2 Insp2;

	BYTE* InspImg[IT_MAX];
	BYTE** StoreImg[IT_MAX];


    void FrameInit();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Matrox)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL MatroxBoardInitial();
	void Grab(int cam,int OperationMode);
	void Live(int cam);
	void InternalImageRead(int cam);
	BOOL ProcessofMatrox1(/*void* pBuffer*/);
    BOOL ProcessofMatrox2(/*void* pBuffer*/);
	void AllSystemGrab();
	void FreeBoardMemory();
    void ConvertImage(BYTE* OrgImg,int cam);

	HDIB    m_himage[3];	
    MIL_ID MilApplication;

    MIL_ID MilSystem1;
	MIL_ID MilDigitizer1;
	long NumberOfDigitizer1; 
	long DigSizeX1;		
	long DigSizeY1;		
	long SizeX1; 
	long SizeY1; 
	long Band1;	
	MIL_ID	MilImage1;
	int	m_width1;
	int m_height1;
	int m_band1;
	LPBITMAPINFOHEADER lpbi1;
	MIL_ID MilSystem2;
	MIL_ID MilDigitizer2;
	long NumberOfDigitizer2; 
	long DigSizeX2;		
	long DigSizeY2;		
	long SizeX2; 
	long SizeY2; 
	long Band2;	
	MIL_ID	MilImage2;
	int	m_width2;
	int m_height2;
	int m_band2;
	LPBITMAPINFOHEADER lpbi2;
	void Init();
	BITMAPINFO  *m_pBitmapInfo1;
	BITMAPINFO  *m_pBitmapInfo2;
	void BitmapInitial1();
	void BitmapInitial2();
	CPalette* SetPalette(CPalette* pPalette);
	void CreateDisplayPalette();
	CPalette* GetPalette();
	CPalette* m_pPalette;
	void VirtualMultiCallBack1();
	void VirtualMultiCallBack2();
	virtual ~Matrox();

	// Generated message map functions
protected:
	//{{AFX_MSG(Matrox)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_METEUR_H__A3F081D2_E86F_4BF5_8B11_3599130F9682__INCLUDED_)
