#pragma once
#include "3DStructures.h"
#include <cmath>

class PolyDraw3D
{
public:
    PolyDraw3D(float a = 100.0f);
    void OnDraw(CDC* pDC);

private:
    POINT3 points[8];
    EDGE4 faces[6];
    float angle;

    void matrix_operation(float transform[4][4]);
    void rotation_z();
    void rotation_y();
    void rotation_x();
    void translation(float x, float y, float z);
    void project_xOy(POINT3 viewer, float screen_distance);
};
