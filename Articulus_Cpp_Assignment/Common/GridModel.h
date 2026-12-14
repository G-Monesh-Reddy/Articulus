#ifndef ARTICULUS_GRID_MODEL_H
#define ARTICULUS_GRID_MODEL_H
#include <vector>
#include <utility>
#include <utility>

struct GridPoint {
    double x, y;
    int row, column;
    bool selected;
};

class GridModel {
public:
    GridModel();
    void generate(double width, double height);
    void clearSelection();
    int nearestPoint(double x, double y, double maxDistance) const;
    void toggle(int index);
    const std::vector<GridPoint>& points() const { return points_; }
    std::vector<GridPoint>& points() { return points_; }
    std::vector<std::pair<double,double> > selectedCoordinates() const;
    double spacingX() const { return spacingX_; }
    double spacingY() const { return spacingY_; }
private:
    std::vector<GridPoint> points_;
    double spacingX_, spacingY_;
};
#endif
