
// DrawingSystemDlg.h: 头文件
//

#pragma once

#include "Bresenham.h"
#include "Wu.h"
#include "Bresenham_Circle.h"
#include "EdgePolyFill.h"
#include "SeedFill.h"
#include "CohenSu.h"
#include "3DPolyDraw.h"
#include "Cuboid3D.h"

enum DrawingMode
{
	PointMode,
	LineMode,
	EllipseMode,
	RectangleMode,
	OwnerDrawingMode,
	TextMode,
	ImageMode,
	BresenhamLineMode,
	WuLineMode,
	BresenhamCircleMode,
	PolygonFillMode,
	ClippingMode,
	Trans3DMode,
	Cuboid3DMode
};

// CDrawingSystemDlg 对话框
class CDrawingSystemDlg : public CDialogEx
{
// 构造
public:
	CDrawingSystemDlg(CWnd* pParent = nullptr);	// 标准构造函数
	virtual ~CDrawingSystemDlg();	// 析构函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DRAWINGSYSTEM_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

	COLORREF LineColor;
	COLORREF ShapeColor;
	
	bool LineType;	//false:实线	true：虚线
	bool isfilled;	//false:无填充	true:有填充
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3DColor();
	int LineWidth;
	afx_msg void OnEnChangeEdit1();
	int m_LineType;
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	CComboBox m_fill;
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);

	CPoint DownPoint;	//鼠标左键按下时候的点
	CPoint UpPoint;	//鼠标左键松开时候的点
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	int Mode;
	void DrawLine();
	void DrawEllipse();
	void DrawBresenhamLine();
	void DrawWuLine();
	void DrawBresenhamCircle();
	void DrawPolygonFill();
	void DrawClipping();
	void Draw3DTransformation();
	void DrawCuboid3D();
	void Draw3DShape(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CComboBox m_Mode;
	afx_msg void OnCbnSelchangeCombo2();

	void DrawRectangle();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	bool startdrawing;
	CPoint lastpoint;
	CString m_text;
	
	// Polygon filling support
	CPoint polygonPoints[50];
	int polygonPointCount;
	bool isDrawingPolygon;
	CPoint seedPoint;
	bool isSelectingSeed;
	
	// Clipping support
	CRect clippingWindow;
	bool isSettingClippingWindow;
	bool isDrawingClippingLine;
	CPoint clippingLineStart;
	
	// 3D shapes support
	Cuboid3D* cuboid3D;
	COLORREF shape3DColor;
	bool isRotatingCuboid;
	CPoint lastRotatePoint;
	float cuboidYaw;
	float cuboidPitch;
	
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButton6();
};
