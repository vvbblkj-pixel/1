#include "pch.h"
#include "SeedFill.h"

SeedFill::SeedFill()
{
	Head = Last = NULL;
}

void SeedFill::Push(CPoint point)
{
	Base = new Stack_node;
	Base->PixelPoint = point;
	Base->Next = NULL;

	if (Head == NULL)
	{
		Last = Head = Base;	
	} else
	{
		Last->Next = Base;
		Last = Base;
	}
}

Stack_node* SeedFill::Pop()
{
	Stack_node *t;
	Base = Head;

	if (Base->Next == NULL)
	{
		Head = NULL;
		return Base;
	}

	while (Base->Next != NULL)
	{
		Base = Base->Next;

		if (Base->Next == Last)
		{
			Base->Next = NULL;
			t = Last;
			Last = Base;
			return t;
		}
	}

	return NULL;
}

bool SeedFill::IsPointInPolygon(CPoint point, CPoint *p, int n)
{
	int intersections = 0;
	for (int i = 0; i < n; i++)
	{
		int j = (i + 1) % n;
		if (((p[i].y > point.y) != (p[j].y > point.y)) &&
			(point.x < (p[j].x - p[i].x) * (point.y - p[i].y) / (p[j].y - p[i].y) + p[i].x))
		{
			intersections++;
		}
	}
	return intersections % 2 == 1;
}

void SeedFill::PolygonFill(CDC* pDC, CPoint* p, int n, CPoint seed, COLORREF ec, COLORREF fc)
{
	CPen pen(PS_SOLID, 1, ec);
	pDC->SelectObject(&pen);
	
	for (int i = 1; i < n; i++)
	{
		pDC->MoveTo(p[i - 1].x, p[i - 1].y);
		pDC->LineTo(p[i].x, p[i].y);
	}

	pen.DeleteObject();

	if (!IsPointInPolygon(seed, p, n))
	{
		return;
	}

	this->Push(seed);

	Stack_node* element;
	while ((element = this->Pop()) != NULL)
	{
		CPoint point = element->PixelPoint;

		if (pDC->GetPixel(point) == fc)
			break;
		
		pDC->SetPixel(point, fc);

		CPoint neighbor_points[] = {
			CPoint(point.x - 1, point.y),
			CPoint(point.x, point.y - 1),
			CPoint(point.x, point.y + 1),
			CPoint(point.x + 1, point.y)
		};

		for each (CPoint i in neighbor_points)
		{
			if (pDC->GetPixel(i) != ec && pDC->GetPixel(i) != fc && IsPointInPolygon(i, p, n))
				this->Push(i);
		}
	}
}
