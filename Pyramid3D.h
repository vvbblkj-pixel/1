#pragma once
#include "Shape3D.h"

class Pyramid3D : public Shape3D
{
public:
    Pyramid3D(float baseSize = 100.0f, float height = 100.0f);
    ~Pyramid3D();
    
protected:
    void InitializePoints() override;
    void DrawShape(CDC* pDC) override;
    
private:
    float baseSize;
    float pyramidHeight;
    EDGE4 faces[4];
};
