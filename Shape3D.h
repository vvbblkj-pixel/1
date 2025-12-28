#pragma once
#include "3DStructures.h"
#include <cmath>

class Shape3D
{
public:
    Shape3D();
    virtual ~Shape3D() = default;
    
    virtual void OnDraw(CDC* pDC, COLORREF color);
    
    void SetRotationAngles(float angleX, float angleY, float angleZ);
    void SetPosition(float x, float y, float z);
    void SetColor(COLORREF color) { shapeColor = color; }
    
    void Update();
    
protected:
    POINT3* points;
    int pointCount;
    COLORREF shapeColor;
    
    float rotationX;
    float rotationY;
    float rotationZ;
    
    float posX;
    float posY;
    float posZ;
    
    float currentAngle;
    
    virtual void InitializePoints() = 0;
    virtual void DrawShape(CDC* pDC) = 0;
    
    void matrix_operation(float transform[4][4]);
    void rotation_z(float angle);
    void rotation_y(float angle);
    void rotation_x(float angle);
    void translation(float x, float y, float z);
    void project_xOy(POINT3 viewer, float screen_distance);
};
