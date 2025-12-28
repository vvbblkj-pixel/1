#include "pch.h"
#include "Cuboid3D.h"

Cuboid3D::Cuboid3D(float w, float h, float d)
    : width(w), height(h), depth(d)
{
    pointCount = 8;
    points = new POINT3[8];
    InitializePoints();
    
    EDGE4 faces_data[] = {
        {4, 5, 6, 7}, // front
        {0, 3, 2, 1}, // back
        {0, 4, 7, 3}, // left
        {1, 2, 6, 5}, // right
        {2, 3, 7, 6}, // top
        {0, 1, 5, 4}, // bottom
    };
    memcpy(faces, faces_data, sizeof(faces));
}

Cuboid3D::~Cuboid3D()
{
    if (points) delete[] points;
}

void Cuboid3D::InitializePoints()
{
    float w = width / 2.0f;
    float h = height / 2.0f;
    float d = depth / 2.0f;
    
    POINT3 pts[] = {
        {-w, -h, -d},
        {w, -h, -d},
        {w, h, -d},
        {-w, h, -d},
        {-w, -h, d},
        {w, -h, d},
        {w, h, d},
        {-w, h, d},
    };
    
    memcpy(points, pts, sizeof(pts));
}

void Cuboid3D::DrawShape(CDC* pDC)
{
    InitializePoints();

    rotation_z(rotationZ);
    rotation_y(rotationY);
    rotation_x(rotationX);
    translation(0.0f, 0.0f, posZ);
    project_xOy(POINT3{posX, posY, 0}, 500.0f);

    CPen* pPen = new CPen(PS_SOLID, 2, shapeColor);
    pDC->SelectObject(pPen);
    
    for (int i = 0; i < 6; i++)
    {
        pDC->MoveTo((int)points[faces[i].e[0]].x, (int)points[faces[i].e[0]].y);
        pDC->LineTo((int)points[faces[i].e[1]].x, (int)points[faces[i].e[1]].y);
        pDC->LineTo((int)points[faces[i].e[2]].x, (int)points[faces[i].e[2]].y);
        pDC->LineTo((int)points[faces[i].e[3]].x, (int)points[faces[i].e[3]].y);
        pDC->LineTo((int)points[faces[i].e[0]].x, (int)points[faces[i].e[0]].y);
    }

    pPen->DeleteObject();
    delete pPen;
}
