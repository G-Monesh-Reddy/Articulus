#ifndef ARTICULUS_CIRCLE_FITTER_H
#define ARTICULUS_CIRCLE_FITTER_H
#include <utility>
#include <string>
#include <vector>

struct FittedCircle {
    double x, y, radius;
};

class CircleFitter {
public:
    // Algebraic least-squares fit for x^2 + y^2 + A*x + B*y + C = 0.
    static bool fit(const std::vector<std::pair<double,double> >& points,
                    FittedCircle& circle, std::string& error);
};
#endif
