#if !defined(AFX_COMMONPARA_H__88B33115_9A5B_4722_B771_D7A5F7802FC7__INCLUDED_)
#define AFX_COMMONPARA_H__88B33115_9A5B_4722_B771_D7A5F7802FC7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CommonPara.h : header file
//
#include "LightControlDlg.h"
/////////////////////////////////////////////////////////////////////////////
// CCommonPara dialog

class CCommonPara : public CDialog
{
// Construction
public:
	CCommonPara(CWnd* pParent = NULL);   // standard constructor
    void AutoCalculateInspNum();

	
// Dialog Data
	//{{AFX_DATA(CCommonPara)
	enum { IDD = IDD_COMMON_PARA };
	CSliderCtrl	m_SldPreOffset[3];
	CSliderCtrl	m_SldPreGain[3];
	CSliderCtrl	m_SldFinalOffset[3];
	CSliderCtrl	m_SldFinalGain[3];
	int		m_InPkgPitchX;
	int		m_InPkgPitchY;
	int		m_InPkgRangeX;
	int		m_InPkgRangeY;
	int		m_OutPkgPitchX;
	int		m_OutPkgPitchY;
	int		m_OutPkgRangeX;
	int		m_OutPkgRangeY;
	int		m_ShutTray;
	int		m_TrayColNum;
	int		m_TrayRowNum;
	int		m_PkgCol;
	int		m_PkgRow;
	float	m_SldFinalGainVal[3];
	int		m_SldFinalOffsetVal[3];
	float	m_SldPreGainVal[3];
	int		m_SldPreOffsetVal[3];
	BOOL	m_DataAutomatic;
	int	m_boundary;
	CLightControlDlg* m_LightDlg;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCommonPara)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	void SetSBValueCamGainOffset(int nPart, BOOL bOffset, int nIdx, UINT nSBCode, UINT nPos);

	// Generated message map functions
	//{{AFX_MSG(CCommonPara)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnClickSave();
	afx_msg void OnChangeShutTray();
	afx_msg void OnChangeTraypkgCol();
	afx_msg void OnChangeTraypkgRow();
	afx_msg void OnChangeTrayColNum();
	afx_msg void OnChangeTrayRowNum();
	afx_msg void OnClickClose();
	afx_msg void OnChangeInPkgPitchX();
	afx_msg void OnChangeInPkgPitchY();
	afx_msg void OnChangeOutPkgPitchX();
	afx_msg void OnChangeInPkgRangeX();
	afx_msg void OnChangeInPkgRangeY();
	afx_msg void OnChangeOutPkgRangeX();
	afx_msg void OnChangeOutPkgRangeY();
	afx_msg void OnChangeOutPkgPitchY();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDeltaposTraypkgRowSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposTraypkgColSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposTrayColNumSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposTrayRowNumSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgColPitchSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgRowPitchSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgColPitchSpin2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgRowPitchSpin2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgColPitchSpin3(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgRowPitchSpin3(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgColPitchSpin4(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPkgRowPitchSpin4(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedLightVal();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMMONPARA_H__88B33115_9A5B_4722_B771_D7A5F7802FC7__INCLUDED_)
