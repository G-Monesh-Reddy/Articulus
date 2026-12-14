# Algorithm notes

## Shared grid

`GridModel` generates 20 rows × 20 columns (400 points) within a centered margin. Each point stores pixel coordinates, row/column indices and a selection flag. Nearest-point selection uses a linear scan and a maximum click distance based on grid spacing.

## Problem 1 – circle rasterization

1. Mouse-down stores the unsnapped center and starts dragging.
2. Mouse-motion updates the radius with `sqrt(dx*dx + dy*dy)`.
3. Mouse-up finalizes the radius and tests every grid point using radial error `abs(d-r)`.
4. Points within a spacing-relative tolerance are selected. A nearest-point fallback prevents a visually empty result for a small circle when a grid point is still reasonably close.
5. The original circle is blue; selected grid points are blue; inner/outer bounds are red. Bound radii are min/max selected-point distances from the original center.

The rasterization pass is O(400), and the bound calculation is O(400) in the current single-pass implementation.

## Problem 2 – least-squares circle

For each selected `(x,y)`, set `z=-(x*x+y*y)` and use row vector `[x,y,1]`. Accumulate the normal system `(XᵀX)q=Xᵀz`, where `q=[A,B,C]ᵀ`. Solve the fixed 3×3 augmented matrix with partial-pivot Gaussian elimination. Recover `a=-A/2`, `b=-B/2`, and `r=sqrt(a*a+b*b-C)`. Accumulation is O(n); the 3×3 solve is constant time. Singular/unstable systems and invalid radii are rejected.

## Limitations

The selected radial tolerance is a documented implementation choice because the assignment does not prescribe one. Algebraic least squares minimizes algebraic residuals, not exact geometric radial distances; it is a simple dependency-free fit suitable for this assignment. The Windows GUI build and interactive rendering should be verified on the target Visual Studio/GLUT installation.
