#ifndef ARTICULUS_PROBLEM2_MYCANVAS_H
#define ARTICULUS_PROBLEM2_MYCANVAS_H
#include "Canvas.h"
#include "../Common/GridModel.h"
#include "../Common/CircleFitter.h"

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
    GridModel grid_;
    GLuint gridWidth_, gridHeight_;
    bool hasFit_;
    FittedCircle circle_;
};
#endif
