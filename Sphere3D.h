#pragma once
#include "Shape3D.h"

class Sphere3D : public Shape3D
{
public:
    Sphere3D(float radius = 80.0f, int segments = 12);
    ~Sphere3D();
    
protected:
    void InitializePoints() override;
    void DrawShape(CDC* pDC) override;
    
private:
    float radius;
    int segments;
    int rings;
};
