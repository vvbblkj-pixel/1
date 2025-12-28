#include "pch.h"
#include "Shape3D.h"

Shape3D::Shape3D()
    : pointCount(0)
    , shapeColor(RGB(0, 0, 255))
    , rotationX(0.0f)
    , rotationY(0.0f)
    , rotationZ(0.0f)
    , posX(300.0f)
    , posY(200.0f)
    , posZ(0.0f)
    , currentAngle(0.0f)
{
    points = nullptr;
}

void Shape3D::OnDraw(CDC* pDC, COLORREF color)
{
    shapeColor = color;
    
    DrawShape(pDC);
}

void Shape3D::SetRotationAngles(float angleX, float angleY, float angleZ)
{
    rotationX = angleX;
    rotationY = angleY;
    rotationZ = angleZ;
}

void Shape3D::SetPosition(float x, float y, float z)
{
    posX = x;
    posY = y;
    posZ = z;
}

void Shape3D::Update()
{
    currentAngle += 0.05f;
}

void Shape3D::matrix_operation(float transform[4][4])
{
    POINT3 pt[8];

    for (int i = 0; i < pointCount; i++)
    {
        pt[i].x = points[i].x * transform[0][0]
                + points[i].y * transform[1][0]
                + points[i].z * transform[2][0]
                + points[i].c * transform[3][0];

        pt[i].y = points[i].x * transform[0][1]
                + points[i].y * transform[1][1]
                + points[i].z * transform[2][1]
                + points[i].c * transform[3][1];

        pt[i].z = points[i].x * transform[0][2]
                + points[i].y * transform[1][2]
                + points[i].z * transform[2][2]
                + points[i].c * transform[3][2];

        pt[i].c = points[i].x * transform[0][3]
                + points[i].y * transform[1][3]
                + points[i].z * transform[2][3]
                + points[i].c * transform[3][3];

        pt[i].x /= pt[i].c;
        pt[i].y /= pt[i].c;
        pt[i].z /= pt[i].c;
        pt[i].c = 1.0f;
    }

    memcpy(points, pt, sizeof(POINT3) * pointCount);
}

void Shape3D::rotation_z(float angle)
{
    float angle_sin = sin(angle);
    float angle_cos = cos(angle);
    
    float matrix[4][4] = {
        {angle_cos, angle_sin, 0, 0},
        {-angle_sin, angle_cos, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };

    matrix_operation(matrix);
}

void Shape3D::rotation_y(float angle)
{
    float angle_sin = sin(angle);
    float angle_cos = cos(angle);
    
    float matrix[4][4] = {
        {angle_cos, 0, -angle_sin, 0},
        {0, 1, 0, 0},
        {angle_sin, 0, angle_cos, 0},
        {0, 0, 0, 1}
    };

    matrix_operation(matrix);
}

void Shape3D::rotation_x(float angle)
{
    float angle_sin = sin(angle);
    float angle_cos = cos(angle);
    
    float matrix[4][4] = {
        {1, 0, 0, 0},
        {0, angle_cos, angle_sin, 0},
        {0, -angle_sin, angle_cos, 0},
        {0, 0, 0, 1}
    };

    matrix_operation(matrix);
}

void Shape3D::translation(float x, float y, float z)
{
    float matrix[4][4] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {x, y, z, 1}
    };

    matrix_operation(matrix);
}

void Shape3D::project_xOy(POINT3 viewer, float screen_distance)
{
    // Perspective projection onto xOy plane.
    // viewer.x / viewer.y are used as screen center offset.
    // screen_distance is the focal length.
    for (int i = 0; i < pointCount; i++)
    {
        const float z = points[i].z + screen_distance;
        const float denom = (z <= 1.0f) ? 1.0f : z;
        points[i].x = viewer.x + points[i].x * screen_distance / denom;
        points[i].y = viewer.y + points[i].y * screen_distance / denom;
    }
}
