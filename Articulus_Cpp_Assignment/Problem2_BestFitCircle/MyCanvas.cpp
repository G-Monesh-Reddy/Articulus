#include "MyCanvas.h"
#include <cstdlib>
#include <iostream>

MyCanvas::MyCanvas() : gridWidth_(0), gridHeight_(0), hasFit_(false) {
    circle_.x = circle_.y = circle_.radius = 0.0;
}
MyCanvas::~MyCanvas() {}

void MyCanvas::ensureGrid() {
    if (gridWidth_ != _width || gridHeight_ != _height) {
        gridWidth_ = _width; gridHeight_ = _height;
        grid_.generate(_width, _height);
        hasFit_ = false;
    }
}

void MyCanvas::display() {
    ensureGrid(); clear();
    const std::vector<GridPoint>& points = grid_.points();
    for (std::size_t i = 0; i < points.size(); ++i) {
        glPointSize(points[i].selected ? 9.0f : 6.0f);
        drawPoint(static_cast<GLint>(points[i].x), static_cast<GLint>(points[i].y),
                  points[i].selected ? 25 : 145, points[i].selected ? 90 : 145,
                  points[i].selected ? 230 : 145);
    }
    if (hasFit_) {
        glLineWidth(2.8f);
        drawCircle(static_cast<GLint>(circle_.x), static_cast<GLint>(circle_.y),
                   static_cast<GLfloat>(circle_.radius), 210, 45, 45);
        glLineWidth(1.3f);
    }
    glPointSize(10.0f); swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        ensureGrid();
        const double threshold = 0.48 * (grid_.spacingX() + grid_.spacingY()) * 0.5;
        const int index = grid_.nearestPoint(x, y, threshold);
        if (index >= 0) { grid_.toggle(index); hasFit_ = false; }
        else std::cout << "Click closer to a grid point to select it.\n";
        refresh();
    }
}

void MyCanvas::onMouseMotion(int, int) {}

void MyCanvas::onKeyboard(unsigned char key, int, int) {
    if (key == 27) { std::exit(0); }
    if (key == 'c' || key == 'C') {
        grid_.clearSelection(); hasFit_ = false;
        std::cout << "Grid selection and fitted circle cleared.\n";
    } else if (key == 'g' || key == 'G') {
        const std::vector<std::pair<double,double> > selected = grid_.selectedCoordinates();
        std::string error;
        if (CircleFitter::fit(selected, circle_, error)) {
            hasFit_ = true;
            std::cout << "Best-fit circle: center=(" << circle_.x << ", " << circle_.y
                      << "), radius=" << circle_.radius << "\n";
        } else {
            hasFit_ = false;
            std::cout << "Cannot fit circle: " << error << "\n";
        }
    }
    refresh();
}
