#pragma once

// 简单的形状选择对话框
class CShapeSelectDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CShapeSelectDialog)

public:
	CShapeSelectDialog(int currentChoice = 1);
	virtual ~CShapeSelectDialog();

	enum { IDD = IDD_DRAWINGSYSTEM_DIALOG };  // 复用现有对话框ID

	int m_selectedShape;  // 1=长方体, 2=三角锥, 3=球体

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	
	afx_msg void OnBnClickedButtonCuboid();
	afx_msg void OnBnClickedButtonPyramid();
	afx_msg void OnBnClickedButtonSphere();

	DECLARE_MESSAGE_MAP()

private:
	int m_currentChoice;
};

