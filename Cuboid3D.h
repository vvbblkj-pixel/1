#pragma once
#include "Shape3D.h"

class Cuboid3D : public Shape3D
{
public:
    Cuboid3D(float width = 100.0f, float height = 100.0f, float depth = 100.0f);
    ~Cuboid3D();
    
protected:
    void InitializePoints() override;
    void DrawShape(CDC* pDC) override;
    
private:
    EDGE4 faces[6];
    float width;
    float height;
    float depth;
};
