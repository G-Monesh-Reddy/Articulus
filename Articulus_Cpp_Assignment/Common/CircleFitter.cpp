#include "CircleFitter.h"
#include <cmath>
#include <limits>

bool CircleFitter::fit(const std::vector<std::pair<double,double> >& points,
                       FittedCircle& circle, std::string& error) {
    if (points.size() < 3) { error = "Select at least three points."; return false; }

    // Build normal equations: (X^T X) [A B C]^T = X^T z, z=-(x^2+y^2).
    double m[3][4] = {{0}};
    double minX = points[0].first, maxX = minX;
    double minY = points[0].second, maxY = minY;
    for (std::size_t i = 0; i < points.size(); ++i) {
        const double x = points[i].first, y = points[i].second;
        const double z = -(x*x + y*y);
        const double row[3] = {x, y, 1.0};
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) m[r][c] += row[r] * row[c];
            m[r][3] += row[r] * z;
        }
        if (x < minX) minX = x;
        if (x > maxX) maxX = x;
        if (y < minY) minY = y;
        if (y > maxY) maxY = y;
    }
    const double scale = (maxX-minX)*(maxX-minX) + (maxY-minY)*(maxY-minY);
    if (scale < 1e-12) { error = "Selected points are coincident or too close together."; return false; }

    // Gaussian elimination with partial pivoting.
    for (int col = 0; col < 3; ++col) {
        int pivot = col;
        for (int r = col + 1; r < 3; ++r)
            if (std::fabs(m[r][col]) > std::fabs(m[pivot][col])) pivot = r;
        double rowScale = 0.0;
        for (int c = col; c < 3; ++c) if (std::fabs(m[pivot][c]) > rowScale) rowScale = std::fabs(m[pivot][c]);
        if (std::fabs(m[pivot][col]) <= 1e-12 * (rowScale + 1.0)) {
            error = "The selected points are collinear or numerically unstable."; return false;
        }
        if (pivot != col) for (int c = col; c < 4; ++c) {
            const double t = m[col][c]; m[col][c] = m[pivot][c]; m[pivot][c] = t;
        }
        for (int r = col + 1; r < 3; ++r) {
            const double factor = m[r][col] / m[col][col];
            for (int c = col; c < 4; ++c) m[r][c] -= factor * m[col][c];
        }
    }
    double q[3] = {0,0,0};
    for (int r = 2; r >= 0; --r) {
        double value = m[r][3];
        for (int c = r + 1; c < 3; ++c) value -= m[r][c] * q[c];
        q[r] = value / m[r][r];
    }
    const double a = -q[0] * 0.5, b = -q[1] * 0.5;
    const double radius2 = a*a + b*b - q[2];
    if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(radius2) || radius2 <= 1e-10) {
        error = "The fitted circle is invalid (non-positive radius or non-finite result)."; return false;
    }
    circle.x = a; circle.y = b; circle.radius = std::sqrt(radius2);
    error.clear();
    return true;
}
