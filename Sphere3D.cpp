#include "pch.h"
#include "Sphere3D.h"

Sphere3D::Sphere3D(float r, int segs)
    : radius(r), segments(segs), rings(segs / 2)
{
    pointCount = segments * rings + 2;
    points = new POINT3[pointCount];
    InitializePoints();
}

Sphere3D::~Sphere3D()
{
    if (points) delete[] points;
}

void Sphere3D::InitializePoints()
{
    int idx = 0;
    float pi = 3.14159265359f;
    
    // Top point
    points[idx++] = {0, 0, radius};
    
    // Middle rings
    for (int i = 1; i < rings; i++)
    {
        float phi = pi * i / rings;
        float r = radius * sin(phi);
        float z = radius * cos(phi);
        
        for (int j = 0; j < segments; j++)
        {
            float theta = 2 * pi * j / segments;
            points[idx].x = r * cos(theta);
            points[idx].y = r * sin(theta);
            points[idx].z = z;
            idx++;
        }
    }
    
    // Bottom point
    points[idx] = {0, 0, -radius};
}

void Sphere3D::DrawShape(CDC* pDC)
{
    InitializePoints();
    
    rotation_z(currentAngle);
    rotation_y(currentAngle * 0.7f);
    rotation_x(currentAngle * 0.5f);
    translation(0.0f, 0.0f, posZ);
    project_xOy(POINT3{posX, posY, 0}, 500.0f);

    CPen* pPen = new CPen(PS_SOLID, 1, shapeColor);
    pDC->SelectObject(pPen);
    
    // Draw horizontal rings
    for (int i = 1; i < rings; i++)
    {
        int startIdx = 1 + (i - 1) * segments;
        for (int j = 0; j < segments; j++)
        {
            int idx1 = startIdx + j;
            int idx2 = startIdx + (j + 1) % segments;
            
            pDC->MoveTo((int)points[idx1].x, (int)points[idx1].y);
            pDC->LineTo((int)points[idx2].x, (int)points[idx2].y);
        }
    }
    
    // Draw vertical meridians
    int topIdx = 0;
    int bottomIdx = pointCount - 1;
    int firstRingStart = 1;
    int lastRingStart = 1 + (rings - 2) * segments;
    
    for (int j = 0; j < segments; j++)
    {
        // Top to first ring
        pDC->MoveTo((int)points[topIdx].x, (int)points[topIdx].y);
        pDC->LineTo((int)points[firstRingStart + j].x, (int)points[firstRingStart + j].y);
        
        // Last ring to bottom
        pDC->MoveTo((int)points[lastRingStart + j].x, (int)points[lastRingStart + j].y);
        pDC->LineTo((int)points[bottomIdx].x, (int)points[bottomIdx].y);
        
        // Connect rings
        for (int i = 1; i < rings - 1; i++)
        {
            int idx1 = 1 + (i - 1) * segments + j;
            int idx2 = 1 + i * segments + j;
            
            pDC->MoveTo((int)points[idx1].x, (int)points[idx1].y);
            pDC->LineTo((int)points[idx2].x, (int)points[idx2].y);
        }
    }

    pPen->DeleteObject();
    delete pPen;
}
