#if !defined(AFX_INSP1_H__0ED53E38_980F_441A_9CDC_29B423252CB6__INCLUDED_)
#define AFX_INSP1_H__0ED53E38_980F_441A_9CDC_29B423252CB6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Insp1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsp1 window
class CInsp1 : public CWnd
{
// Construction
public:
	CInsp1();

// Attributes
public:
	BOOL m_Out_TestMode;
    bool RestoreTest;

    void _OutletManualInsp();

	bool bChkAutoTeachFinish;
    int ResData[20][50];

	int	m_CntOut;

	int Out_ch_left;
	int Out_ch_right;
	int Out_ch_top;
	int Out_ch_bottom;

	CRect Out_ch_Rect;
	CRect Out_ch_Rect_Res[50][10];
	
	//Edge point Display (마킹화면에서 Edge좌표 디스플레이)
	POINT Edge1;
	POINT Edge2;
	POINT Edge3;
	POINT Edge4;
	POINT Edge5;
	POINT Edge6;
	POINT Edge7;
	POINT Edge8;
	
	POINT Re_Edge1[50][10];
	POINT Re_Edge2[50][10];
	POINT Re_Edge3[50][10];
	POINT Re_Edge4[50][10];
	POINT Re_Edge5[50][10];
	POINT Re_Edge6[50][10];
	POINT Re_Edge7[50][10];
	POINT Re_Edge8[50][10];

	int Out_Edge_left[50][10];
	int Out_Edge_right[50][10];
	int Out_Edge_top[50][10];
	int Out_Edge_bottom[50][10];

	int ResShutNum;
	int ShutNum; //Edge데이터 저장시

	int GrabNo;

	POINT LeftTop;
	POINT RightTop;
	POINT LeftBottom;
	POINT RightBottom;

	double dChipAngle;
	double dTeachChipAngle;
	double dTeachMarkAngle;

	BOOL bWithOutGrab;

	int OperationMode;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInsp1)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL m_AutoPopup;

	void DataWrite();

	void SignalClear();
	void _OutletAutoInsp(int HorGrabNo,int VerGrabNo);
	int GetOperationMode();
	void SetOperationMode(int mode);
	
	BOOL InspFinEdge(int ni,int nj,int nRangeX,int nRangeY);
	int Out_EdgeBoxInsp(CRect box, int type, int Range, int Thres);
	BOOL Out_EmptyPocketInspection(int col, int row);

	void AngleEq(float *a, float *b, int n1, int m1, int n2, int m2); //20180226 Crack검사 관련
	BOOL InspFinChipOut(CRect AlignRect);
	BOOL Out_FindChipOut(CRect AlignRect);
	BOOL inspFinCrack(CRect AlignRect);
	BOOL CheckDarkValue(CRect AlignRect);

	void Init();
	virtual ~CInsp1();

	// Generated message map functions
protected:
	//{{AFX_MSG(CInsp1)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSP1_H__0ED53E38_980F_441A_9CDC_29B423252CB6__INCLUDED_)
