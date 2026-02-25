#if !defined(AFX_EASYOBJECT_H__D4BA5B0E_0103_41C3_8E9C_117B4A8B2A2D__INCLUDED_)
#define AFX_EASYOBJECT_H__D4BA5B0E_0103_41C3_8E9C_117B4A8B2A2D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EasyObject.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEasyObject window
#include "EObject.h"
class CEasyObject : public CWnd
{
	// Construction
public:
	CEasyObject();
    
	// Attributes
public:
	EImageBW8 m_Image[5];

	// Operations
public:
	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEasyObject)
	//}}AFX_VIRTUAL
	
	// Implementation
public:
	int RegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy);
	void FindObject(int camno, int sx,int sy,int width,int height,int ImgSizeX,int ImgSizeY,BYTE thresh ,OBJINFO* objinfo);
	int OCRRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy, BOOL Reinsp);
	int EmpRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy);
	int FinEmpRegionChain(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, OBJINFO *bdy);
	void ImageTransfer(int camno, int ImgSizeX,int ImgSizeY, BYTE *Img);
	
	int RegionChainArea(BYTE *Img, BYTE *TempImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh,int nMinWidth,int nMinHeight, OBJINFO *bdy);
	void FindObjectArea(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,int nMinWidth,int nMinHeight ,OBJINFO* objinfo);
	void FindCrackObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo);
	void FindChipOutObject(int camno, int sx, int sy, int width, int height,int ImgSizeX,int ImgSizeY,BYTE thresh,OBJINFO* objinfo, CRect ThresArea);
	void FindOCRObject(int camno, int sx,int sy,int width,int height,int ImgSizeX,int ImgSizeY,BYTE thresh ,OBJINFO* objinfo);
	void FindEmpObject(int camno, int sx,int sy,int width,int height,int ImgSizeX,int ImgSizeY,BYTE thresh ,OBJINFO* objinfo);
	void FindFinEmpObject(int camno, int sx,int sy,int width,int height,int ImgSizeX,int ImgSizeY,BYTE thresh ,OBJINFO* objinfo);
	virtual ~CEasyObject();
	
	// Generated message map functions
protected:
	//{{AFX_MSG(CEasyObject)
	// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EASYOBJECT_H__D4BA5B0E_0103_41C3_8E9C_117B4A8B2A2D__INCLUDED_)
