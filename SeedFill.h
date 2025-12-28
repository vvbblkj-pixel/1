#pragma once
#include "Stack_node.h"

class SeedFill
{
public:
	SeedFill();
	Stack_node *Head, *Base, *Last;
	
	void PolygonFill(CDC *pDC, CPoint *p, int n, CPoint seed, COLORREF ec, COLORREF fc);
	void Push(CPoint point);
	Stack_node *Pop();

private:
	bool IsPointInPolygon(CPoint point, CPoint *p, int n);
};
