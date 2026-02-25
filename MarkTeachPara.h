#if !defined(AFX_MARKTEACHPARA_H__A28C8122_52B6_4846_9337_31B6E1CFE638__INCLUDED_)
#define AFX_MARKTEACHPARA_H__A28C8122_52B6_4846_9337_31B6E1CFE638__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MarkTeachPara.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMarkTeachPara dialog

class CMarkTeachPara : public CDialog
{
// Construction
public:
	CMarkTeachPara(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMarkTeachPara)
	enum { IDD = IDD_MARK_TEACH_PARA };
// 	int		m_nMarkTeachDistLeft;
// 	int		m_nMarkTeachDistTop;
// 	int		m_nMarkTeachDistRight;
// 	int		m_nMarkTeachDistBottom;
	int		m_nRunMarkDistLeft;
	int		m_nRunMarkDistTop;
	int		m_nRunMarkDistRight;
	int		m_nRunMarkDistBottom;
//Mark Auto Teach Para 20180917 JW
	int		m_nMarkTeachDistLeft;
	int		m_nMarkTeachDistTop;
	int		m_nMarkTeachDistRight;
	int		m_nMarkTeachDistBottom;
//Mark Mask Box 20190508 JW
	int		m_nMaskBoxDistLeft;
	int		m_nMaskBoxDistTop;
	int		m_nMaskBoxDistRight;
	int		m_nMaskBoxDistBottom;
//Mark Empty Box 20191216
	int		m_nMarkEmpDistLeft;
	int		m_nMarkEmpDistTop;
	int		m_nMarkEmpDistRight;
	int		m_nMarkEmpDistBottom;
//Inlet Mark Insp Area Para
	int		m_nPreMarkDistLeft;
	int		m_nPreMarkDistTop;
	int		m_nPreMarkDistRight;
	int		m_nPreMarkDistBottom;
//Inlet Unit ID Check Area Para
	int		m_nPreUnitIDDistLeft;
	int		m_nPreUnitIDDistTop;
	int		m_nPreUnitIDDistRight;
	int		m_nPreUnitIDDistBottom;
//Inlet Empty Box 20191216
	int		m_nPreEmpDistLeft;
	int		m_nPreEmpDistTop;
	int		m_nPreEmpDistRight;
	int		m_nPreEmpDistBottom;


		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMarkTeachPara)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMarkTeachPara)
	virtual BOOL OnInitDialog();
	afx_msg void OnClickSave();
	afx_msg void OnClickClose();
	afx_msg void OnDispMaskBox();
	afx_msg void OnDispMarkInsp();
	afx_msg void OnDispRunMarkBox();
	afx_msg void OnDispPreMarkInsp();
	afx_msg void OnDispUnitIdCheck();
	afx_msg void OnDispMarkEmp();
	afx_msg void OnDispPreEmp();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MARKTEACHPARA_H__A28C8122_52B6_4846_9337_31B6E1CFE638__INCLUDED_)
