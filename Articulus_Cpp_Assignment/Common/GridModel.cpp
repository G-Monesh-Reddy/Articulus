#include "GridModel.h"
#include <cmath>

GridModel::GridModel() : spacingX_(0.0), spacingY_(0.0) {}

void GridModel::generate(double width, double height) {
    points_.clear();
    const double margin = 28.0;
    const double usableW = width > 2.0 * margin ? width - 2.0 * margin : width;
    const double usableH = height > 2.0 * margin ? height - 2.0 * margin : height;
    spacingX_ = usableW / 19.0;
    spacingY_ = usableH / 19.0;
    for (int row = 0; row < 20; ++row) {
        for (int col = 0; col < 20; ++col) {
            GridPoint p;
            p.x = (width - usableW) * 0.5 + col * spacingX_;
            p.y = (height - usableH) * 0.5 + row * spacingY_;
            p.row = row; p.column = col; p.selected = false;
            points_.push_back(p);
        }
    }
}

void GridModel::clearSelection() {
    for (std::size_t i = 0; i < points_.size(); ++i) points_[i].selected = false;
}

int GridModel::nearestPoint(double x, double y, double maxDistance) const {
    int best = -1;
    double bestD2 = maxDistance * maxDistance;
    for (std::size_t i = 0; i < points_.size(); ++i) {
        const double dx = points_[i].x - x, dy = points_[i].y - y;
        const double d2 = dx * dx + dy * dy;
        if (d2 <= bestD2) { bestD2 = d2; best = static_cast<int>(i); }
    }
    return best;
}

void GridModel::toggle(int index) {
    if (index >= 0 && index < static_cast<int>(points_.size()))
        points_[static_cast<std::size_t>(index)].selected = !points_[static_cast<std::size_t>(index)].selected;
}

std::vector<std::pair<double,double> > GridModel::selectedCoordinates() const {
    std::vector<std::pair<double,double> > result;
    for (std::size_t i = 0; i < points_.size(); ++i)
        if (points_[i].selected) result.push_back(std::make_pair(points_[i].x, points_[i].y));
    return result;
}
