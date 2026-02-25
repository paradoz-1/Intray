#if !defined(AFX_INOCRPARAPAGE2_H__85F2E47C_ED78_48EC_9D97_E42C0BF5357E__INCLUDED_)
#define AFX_INOCRPARAPAGE2_H__85F2E47C_ED78_48EC_9D97_E42C0BF5357E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InOcrParaPage2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInOcrParaPage2 dialog

class CInOcrParaPage2 : public CPropertyPage
{
	DECLARE_DYNCREATE(CInOcrParaPage2)

// Construction
public:
	CInOcrParaPage2();
	~CInOcrParaPage2();

// Dialog Data
	//{{AFX_DATA(CInOcrParaPage2)
	enum { IDD = IDD_INOCR_PARA_PAGE2 };
	CString	m_ManualOcrChar;
	int		m_InspOcrNum;
	int		m_OcrManual;
	int		m_InspOcrGV;
	BOOL	m_bChkNonInspOcr1;
	BOOL	m_bChkNonInspOcr2;
	BOOL	m_bChkNonInspOcr3;
	BOOL	m_bChkNonInspOcr4;
	BOOL	m_bChkNonInspOcr5;
	BOOL	m_bChkNonInspOcr6;
	BOOL	m_bChkNonInspOcr7;
	BOOL	m_bChkNonInspOcr8;
	BOOL	m_bChkNonInspOcr9;
	BOOL	m_bChkNonInspOcr10;
	int		m_chkRotateImage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CInOcrParaPage2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CInOcrParaPage2)
	afx_msg void OnClickSave();
	afx_msg void OnClickExit2();
	virtual BOOL OnInitDialog();
	afx_msg void OnOcrManual();
	afx_msg void OnOcrManual1();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INOCRPARAPAGE2_H__85F2E47C_ED78_48EC_9D97_E42C0BF5357E__INCLUDED_)
