#ifndef ARTICULUS_PROBLEM1_MYCANVAS_H
#define ARTICULUS_PROBLEM1_MYCANVAS_H
#include "Canvas.h"
#include "../Common/GridModel.h"
#include <vector>

class MyCanvas : public Canvas {
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
private:
    void ensureGrid();
    void rasterizeCircle();
    GridModel grid_;
    GLuint gridWidth_, gridHeight_;
    bool dragging_, hasCircle_;
    double centerX_, centerY_, radius_, innerRadius_, outerRadius_;
};
#endif
