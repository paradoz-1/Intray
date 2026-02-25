//{{AFX_INCLUDES()
#include "labelcontrol.h"
//}}AFX_INCLUDES
#if !defined(AFX_INOCRPARA_H__8F02B306_A5F5_45DC_B391_76C804A79AF5__INCLUDED_)
#define AFX_INOCRPARA_H__8F02B306_A5F5_45DC_B391_76C804A79AF5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InOcrPara.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInOcrPara dialog

class CInOcrPara : public CDialog
{
// Construction
public:
	CInOcrPara(CWnd* pParent = NULL);   // standard constructor

	BOOL m_chkOCRSelectIndex[15];

// Dialog Data
	//{{AFX_DATA(CInOcrPara)
	enum { IDD = IDD_INOCR_PARA };
	CSliderCtrl	m_InletOffsetSlider;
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
	BOOL	m_CHK_INLET_MARK;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInOcrPara)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CInOcrPara)
	afx_msg void OnClickSave();
	afx_msg void OnClickExit2();
	afx_msg void OnDeltaposSpinMinCharHeight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharWidth(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMinCharWidth(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnChkOcrInsp();
	afx_msg void OnChkPin1Insp();
	afx_msg void OnDeltaposSpinMaxCharHeight2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight3(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight4(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight5(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight6(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMaxCharHeight7(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INOCRPARA_H__8F02B306_A5F5_45DC_B391_76C804A79AF5__INCLUDED_)
