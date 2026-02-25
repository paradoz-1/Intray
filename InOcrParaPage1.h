#if !defined(AFX_INOCRPARAPAGE1_H__66AD9B5D_955F_4982_93D8_4EBED336DD2B__INCLUDED_)
#define AFX_INOCRPARAPAGE1_H__66AD9B5D_955F_4982_93D8_4EBED336DD2B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InOcrParaPage1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInOcrParaPage1 dialog

class CInOcrParaPage1 : public CPropertyPage
{
	DECLARE_DYNCREATE(CInOcrParaPage1)

// Construction
public:
	CInOcrParaPage1();
	~CInOcrParaPage1();


// Dialog Data
	//{{AFX_DATA(CInOcrParaPage1)
	enum { IDD = IDD_INOCR_PARA_PAGE1 };
	CButton	m_LATOUTCTRL;
	CButton	m_ChkCtrl_Mark;
	CButton	m_ChkPin1InspCtl;
	CButton	m_ChkOcrInspCtl;
	int		m_nMaxCharHeight;
	int		m_nMaxCharWidth;
	int		m_nMinCharHeight;
	int		m_nMinCharWidth;
	int		m_Pin1AcceptRatio;
	int		m_OcrThres;
	int		m_OcrSpace;
	int		m_OcrLineNum;
	BOOL	m_ChkPin1Insp;
	BOOL	m_ChkOcrInsp;
	int		m_OcrShiftX;
	int		m_OcrShiftY;
	int		m_nOcrCharRatio;
	int		m_nOcrCharRatio2;
	BOOL	m_ChkInMark;
	int		m_InMarkOffset;
	int		m_InMarkRatio;
	BOOL	m_CHK_INLET_MARK;
	BOOL	m_bChkPreEdge;
	BOOL	m_bChkPreEmp; //171222 JW
	BOOL	m_bChkPreTrayAlign; //171224 JW
	int		m_nPreEdgePara1;
	int		m_nPreEdgePara10;
	int		m_nPreEdgePara2;
	int		m_nPreEdgePara3;
	int		m_nPreEdgePara4;
	int		m_nPreEdgePara5;
	int		m_nPreEdgePara6;
	int		m_nPreEdgePara7;
	int		m_nPreEdgePara8;
	int		m_nPreEdgePara9;
	int		m_nPreEmpCount;
	int		m_nPreEdgeRange;
	BOOL	m_bChkPartialTray;
	BOOL	m_bChkPreUnitID;
	int		m_nPreUnitOffset;
	int		m_nPreUnitRatio;
//	BOOL	m_bChkPreAutoTeach;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CInOcrParaPage1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CInOcrParaPage1)
	afx_msg void OnDeltaposSpinOcrCharRatio(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMinCharHeight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharWidth(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMinCharWidth(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnChkOcrInsp();
	afx_msg void OnChkPin1Insp();
	afx_msg void OnClickExit();
	afx_msg void OnClickSave();
	afx_msg void OnChangeMinCharWidth();
	afx_msg void OnChangeMinCharHeight();
	afx_msg void OnChangeMaxCharWidth();
	afx_msg void OnChangeMaxCharHeight();
	afx_msg void OnChangeEditOcrSpace();
	afx_msg void OnChangeEditOcrShiftX();
	afx_msg void OnChangeEditOcrShiftY();
	afx_msg void OnDeltaposSpinOcrCharRatio2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight3(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight4(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight5(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight6(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight7(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryPreEdgeSpin9(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryPreEdgeSpin10(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryPreEmpCountSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryPreEdgeRangeSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChkMarkExist();
	afx_msg void OnCheckLayout();
	afx_msg void OnChkInletMark();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INOCRPARAPAGE1_H__66AD9B5D_955F_4982_93D8_4EBED336DD2B__INCLUDED_)
