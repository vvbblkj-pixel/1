#include "pch.h"
#include "Bresenham.h"

Bresenham::Bresenham(CDC* pDC): pDC(pDC)
{
}

void Bresenham::DrawLine(CPoint start, CPoint end, COLORREF color)
{
	const int dx = end.x - start.x;
	const int dy = end.y - start.y;

	if (dx == 0 || abs(dy / dx) > 1)
	{
		if (start.y > end.y)
		{
			// 交换两数
			start.y = start.y ^ end.y;
			end.y = start.y ^ end.y;
			start.y = start.y ^ end.y;
		}
        
		int x = start.x;
		int y = start.y;
		double K = dx ? 1.0 * dy / dx : 0;
		double e = -0.5;
        
		while (y <= end.y)
		{
			if (e >= 0)
			{
				x += K < 0 ? -1 : 1;
				e += fabs(K) - 1;
			} else
			{
				e += fabs(K);
			}
			
			y++;
			this->pDC->SetPixel(x, y, color);
			
		}
	} else
	{
		if (start.x > end.x)
		{
			// 交换两数
			start.x = start.x ^ end.x;
			end.x = start.x ^ end.x;
			start.x = start.x ^ end.x;
		}
        
		int x = start.x;
		int y = start.y;
		const double K =  1.0 * dy / dx;
		double e = -0.5;

		while (x <= end.x)
		{
			if (e >= 0)
			{
				y += K < 0 ? -1 : 1;
				e += fabs(K) - 1;
			} else
			{
				e += fabs(K);
			}

			x++;
			this->pDC->SetPixel(x, y, color);
		}   
	}
}
