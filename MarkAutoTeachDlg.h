//{{AFX_INCLUDES()
#include "labelcontrol.h"
//}}AFX_INCLUDES
#if !defined(AFX_MARKAUTOTEACHDLG_H__3D819416_71E0_4B58_AB85_1FEA03C77412__INCLUDED_)
#define AFX_MARKAUTOTEACHDLG_H__3D819416_71E0_4B58_AB85_1FEA03C77412__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MarkAutoTeachDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMarkAutoTeachDlg dialog

class CMarkAutoTeachDlg : public CDialog
{
// Construction
public:
	CMarkAutoTeachDlg(CWnd* pParent = NULL);   // standard constructor
	void SetCheck(bool bIsChk);
	void SetCheckPreAuto(bool bIsChk);		//dihans_130324 , add , pre-ocr 티칭 함수
	void SetCheckFinalAuto(bool bIsChk);
// Dialog Data
	//{{AFX_DATA(CMarkAutoTeachDlg)
	enum { IDD = IDD_MARK_AUTO_TEACH };
	CButton	C_ChkPreAutoTeach;
	CButton	m_FinalThres;
	CButton	m_PreThres;
	CButton	m_LAYOUT_CTRL;
	CButton m_PreTeach;
	CButton m_PreTest;
	CButton m_FinTeach;
	CButton m_FinTest;
	CStatic	m_Chk_Product;
	CStatic	m_Chk_Device;
	CButton	C_ChkAutoTeach;
	BOOL	m_ChkAutoTeach;
	CLabelControl	m_Label;
	BOOL	m_ChkFinNoGrab;
	BOOL	m_ChkPreNoGrab;
	BOOL	m_LAYOUT;
	BOOL	m_ChkPreAutoTeach;
	BOOL	m_bPreEdge;	//Edge 화면전환
	BOOL	m_bFinEdge;	//Edge 화면전환
	BOOL	m_bFinCrack; //Crack 화면전환
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMarkAutoTeachDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMarkAutoTeachDlg)
	afx_msg void OnDestroy();
	virtual BOOL OnInitDialog();
	afx_msg void OnChkAutoTeach();
	afx_msg void OnClickLabel1();
	afx_msg void OnClickPreTeach();
	afx_msg void OnClickPreTest();
	afx_msg void OnClickFinalTeach();
	afx_msg void OnClickFinalTest();
	afx_msg void OnChkPreNograb();
	afx_msg void OnChkFinNograb();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDelRej(LPDISPATCH Cancel, LPDISPATCH Data, float X, float Y, long DragState, LPDISPATCH Effect, short Shift);
	afx_msg void OnRej();
	afx_msg void OnChkInletMark();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnCheckLayout();
	afx_msg void OnChkPrethres();
	afx_msg void OnChkFinalthres();
	afx_msg void OnChkPreAutoTeach();
	afx_msg void OnButtonTestFunc();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheckPreEdge();
	afx_msg void OnBnClickedCheckFinEdge();
	afx_msg void OnBnClickedCheckFinCrack();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MARKAUTOTEACHDLG_H__3D819416_71E0_4B58_AB85_1FEA03C77412__INCLUDED_)
