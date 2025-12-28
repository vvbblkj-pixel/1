#include "pch.h"
#include "Pyramid3D.h"

Pyramid3D::Pyramid3D(float base, float h)
    : baseSize(base), pyramidHeight(h)
{
    pointCount = 5;
    points = new POINT3[5];
    InitializePoints();
    
    EDGE4 faces_data[] = {
        {0, 1, 4, 4}, // base bottom left triangle
        {1, 2, 4, 4}, // base bottom right triangle
        {2, 3, 4, 4}, // back right triangle
        {3, 0, 4, 4}, // back left triangle
    };
    memcpy(faces, faces_data, sizeof(faces));
}

Pyramid3D::~Pyramid3D()
{
    if (points) delete[] points;
}

void Pyramid3D::InitializePoints()
{
    float s = baseSize / 2.0f;
    float h = pyramidHeight / 2.0f;
    
    POINT3 pts[] = {
        {-s, -s, -h},     // bottom left front
        {s, -s, -h},      // bottom right front
        {s, s, -h},       // bottom right back
        {-s, s, -h},      // bottom left back
        {0, 0, h},        // apex (top)
    };
    
    memcpy(points, pts, sizeof(pts));
}

void Pyramid3D::DrawShape(CDC* pDC)
{
    InitializePoints();
    
    rotation_z(currentAngle);
    rotation_y(currentAngle * 0.7f);
    translation(0.0f, 0.0f, posZ);
    project_xOy(POINT3{posX, posY, 0}, 500.0f);

    CPen* pPen = new CPen(PS_SOLID, 2, shapeColor);
    pDC->SelectObject(pPen);
    
    // Draw base
    pDC->MoveTo((int)points[0].x, (int)points[0].y);
    pDC->LineTo((int)points[1].x, (int)points[1].y);
    pDC->LineTo((int)points[2].x, (int)points[2].y);
    pDC->LineTo((int)points[3].x, (int)points[3].y);
    pDC->LineTo((int)points[0].x, (int)points[0].y);
    
    // Draw edges to apex
    for (int i = 0; i < 4; i++)
    {
        pDC->MoveTo((int)points[i].x, (int)points[i].y);
        pDC->LineTo((int)points[4].x, (int)points[4].y);
    }

    pPen->DeleteObject();
    delete pPen;
}
