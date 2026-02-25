#if !defined(AFX_MARKEDGEPARA_H__9903FB86_265A_46DF_9051_1C9A2F293EAA__INCLUDED_)
#define AFX_MARKEDGEPARA_H__9903FB86_265A_46DF_9051_1C9A2F293EAA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MarkEdgePara.h : header file
//
#include "MarkOcrCharUnion.h"

/////////////////////////////////////////////////////////////////////////////
// CMarkEdgePara dialog

class CMarkEdgePara : public CDialog
{
// Construction
public:
	CMarkEdgePara(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMarkEdgePara)
	enum { IDD = IDD_MARK_EDGE_PARA };
	BOOL	m_bChkFinEdge;
	BOOL	m_bChkFinEmp;
	BOOL	m_bChkFinChipOut;
	BOOL	m_bChkFinCrack;
	BOOL	m_bChkMarkOCR;
	BOOL	m_bChkChipPass;
	int		m_nFinEmpThres;
	int		m_nFinEdgeVal;
	int		m_nFinEmpCount;
	int		m_nFinEdgeRange;
	int		m_nFinChipThres;
	int		m_nFinChipRatio;
	int		m_nFinChipWidth;
	int		m_nFinChipHeight;
	int		m_nFinChipMargin;
	int		m_nFinChipPass;
	int		m_nFinCrackThres;
	int		m_nFinCrackMinWidth;
	int		m_nFinCrackMinHeight;
	int		m_nMarkOCRMinWidth;
	int		m_nMarkOCRMinHeight;
	int		m_nMarkOCRMaxWidth;
	int		m_nMarkOCRMaxHeight;
	int		m_nMarkOCRCharSpacing;
	int		m_nMarkOCRCharShiftX;
	int		m_nMarkOCRCharShiftY;
	int		m_nMarkLineOCRNum;
	int		m_nMarkOCRPassNum;
	BOOL	m_bChkMarkOCRDownChar;
	double	m_dFinEdgeAngle;
	BOOL	m_bUseEndLineDiff;
	int		m_nEndLineDiff;
	int		m_nTeachLineNum;
	CMarkOcrCharUnion* m_OcrUnionDlg;
//	BOOL	m_bChkMarkAutoTeach;
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMarkEdgePara)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMarkEdgePara)
	virtual BOOL OnInitDialog();
	afx_msg void OnClickSave();
	afx_msg void OnClickClose();
	afx_msg void OnChkOutletEdge();
	afx_msg void OnChkOutletEmp();
	afx_msg void OnOutofmemoryFinEmpThresSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinEdgeValspin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinEmpCountSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinEdgeRangeSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinEdgeAngleSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinChipThresSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinChipRatioSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinChipWidthSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinChipHeightSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinChipMarginSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinChipPassSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinCrackThresSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinCrackMinWidthSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryFinCrackMinHeightSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRMinWidthSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRMinHeightSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRMaxWidthSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRMaxHeightSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRCharSpacingSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRCharShiftXSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRCharShiftYSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkLineOCRNumSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnOutofmemoryMarkOCRPassNumSpin(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnCharUnion();
	int m_ChkMarkRotate;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MARKEDGEPARA_H__9903FB86_265A_46DF_9051_1C9A2F293EAA__INCLUDED_)
