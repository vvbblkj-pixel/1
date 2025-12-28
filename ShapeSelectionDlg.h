#pragma once

// ShapeSelectionDlg 对话框

class CShapeSelectionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CShapeSelectionDlg)

public:
	CShapeSelectionDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CShapeSelectionDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
	CComboBox m_shapeCombo;
	int m_selectedShape;  // 0=Cuboid, 1=Pyramid, 2=Sphere
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
