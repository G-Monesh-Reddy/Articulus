#include "MyCanvas.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

MyCanvas::MyCanvas() : gridWidth_(0), gridHeight_(0), dragging_(false), hasCircle_(false),
    centerX_(0), centerY_(0), radius_(0), innerRadius_(0), outerRadius_(0) {}
MyCanvas::~MyCanvas() {}

void MyCanvas::ensureGrid() {
    if (gridWidth_ != _width || gridHeight_ != _height) {
        gridWidth_ = _width; gridHeight_ = _height;
        grid_.generate(_width, _height);
    }
}

void MyCanvas::display() {
    ensureGrid(); clear();
    const std::vector<GridPoint>& points = grid_.points();
    for (std::size_t i = 0; i < points.size(); ++i) {
        if (points[i].selected) glPointSize(9.0f); else glPointSize(6.0f);
        drawPoint(static_cast<GLint>(points[i].x), static_cast<GLint>(points[i].y),
                  points[i].selected ? 25 : 145, points[i].selected ? 90 : 145,
                  points[i].selected ? 230 : 145);
    }
    if (dragging_ || hasCircle_) {
        glLineWidth(3.0f);
        drawCircle(static_cast<GLint>(centerX_), static_cast<GLint>(centerY_),
                   static_cast<GLfloat>(radius_), 25, 90, 230);
        glLineWidth(1.2f);
        if (hasCircle_) {
            drawCircle(static_cast<GLint>(centerX_), static_cast<GLint>(centerY_),
                       static_cast<GLfloat>(innerRadius_), 210, 45, 45);
            drawCircle(static_cast<GLint>(centerX_), static_cast<GLint>(centerY_),
                       static_cast<GLfloat>(outerRadius_), 210, 45, 45);
        }
        glLineWidth(1.3f);
    }
    glPointSize(10.0f); swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            ensureGrid();
            grid_.clearSelection();
            hasCircle_ = false; dragging_ = true;
            centerX_ = x; centerY_ = y; radius_ = 0.0;
        } else if (state == GLUT_UP && dragging_) {
            dragging_ = false;
            const double dx = x - centerX_, dy = y - centerY_;
            radius_ = std::sqrt(dx*dx + dy*dy);
            rasterizeCircle();
            hasCircle_ = true;
        }
        refresh();
    }
}

void MyCanvas::onMouseMotion(int x, int y) {
    if (!dragging_) return;
    const double dx = x - centerX_, dy = y - centerY_;
    radius_ = std::sqrt(dx*dx + dy*dy);
    refresh();
}

void MyCanvas::rasterizeCircle() {
    grid_.clearSelection();
    const std::vector<GridPoint>& points = grid_.points();
    const double spacing = (grid_.spacingX() + grid_.spacingY()) * 0.5;
    const double tolerance = spacing * 0.58;
    std::vector<double> distances(points.size(), 0.0);
    for (std::size_t i = 0; i < points.size(); ++i) {
        const double dx = points[i].x - centerX_, dy = points[i].y - centerY_;
        distances[i] = std::sqrt(dx*dx + dy*dy);
        if (std::fabs(distances[i] - radius_) <= tolerance) grid_.points()[i].selected = true;
    }
    // If the radial tolerance selected nothing (e.g. a very small circle), choose
    // the closest grid point to the circumference when it is reasonably close.
    bool any = false;
    for (std::size_t i = 0; i < grid_.points().size(); ++i) if (grid_.points()[i].selected) { any = true; break; }
    if (!any && !points.empty()) {
        int best = -1; double bestError = 1e100;
        for (std::size_t i = 0; i < points.size(); ++i) {
            const double e = std::fabs(distances[i] - radius_);
            if (e < bestError) { bestError = e; best = static_cast<int>(i); }
        }
        if (best >= 0 && bestError <= spacing * 1.5) grid_.points()[static_cast<std::size_t>(best)].selected = true;
    }
    innerRadius_ = 0.0; outerRadius_ = 0.0; bool first = true;
    for (std::size_t i = 0; i < grid_.points().size(); ++i) if (grid_.points()[i].selected) {
        const double d = distances[i];
        if (first) { innerRadius_ = outerRadius_ = d; first = false; }
        else { if (d < innerRadius_) innerRadius_ = d; if (d > outerRadius_) outerRadius_ = d; }
    }
    if (first) innerRadius_ = outerRadius_ = 0.0;
}

void MyCanvas::onKeyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
    if (key == 'r' || key == 'R') { dragging_ = false; hasCircle_ = false; grid_.clearSelection(); }
    refresh();
}
