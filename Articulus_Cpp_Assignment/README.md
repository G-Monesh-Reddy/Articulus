# Articulus – C++ Software Engineer Assignment

This submission contains two independently runnable OpenGL/GLUT applications implementing the two mandatory tasks. The original GLUT-based Canvas framework is retained and extended with mouse-motion forwarding.

## Contents

- `Problem1_CircleRasterization/` – drag a circle; rasterize its circumference onto the 20×20 point grid; show the original, inner and outer circles.
- `Problem2_BestFitCircle/` – select/deselect grid points; press **G** to fit a least-squares circle; press **C** to clear.
- `Common/` – shared 20×20 grid model and least-squares circle fitter.
- Each problem folder contains its own Visual Studio solution/project and the GLUT header/library/runtime supplied with the starter archive.

## Requirements and build

- Windows with Visual Studio 2013 (v120 toolset) or a compatible Visual Studio installation that supports the project toolset.
- Win32/x86 configuration, matching the supplied `glut32.lib` and `glut32.dll`.
- OpenGL and GLU system libraries (linked as `opengl32.lib` and `glu32.lib`).

Open either `Problem1_CircleRasterization/Assignment.sln` or `Problem2_BestFitCircle/Assignment.sln`, select **Debug | Win32** or **Release | Win32**, and build/run. Keep `glut32.dll` beside the generated executable (or on the Windows DLL search path). The project files include the shared sources through relative paths, so keep the folder structure intact.

> The development environment available while preparing this archive did not include Windows, Visual Studio, or the legacy Win32 GLUT runtime. The Windows GUI executables therefore could not be built or interactively smoke-tested here. The mathematical modules were separately compiled and tested with a native C++ compiler; perform a clean build on the target Windows/Visual Studio setup before submission.

## Problem 1 controls

- Hold the left mouse button, drag to set the radius, then release.
- The mouse-down location is the exact circle center; the radius is the Euclidean distance to the release location.
- A new drag clears the previous result.
- **R** clears the current result; **Esc** exits.

### Rasterization strategy

Each of the 400 grid points is tested against the ideal circumference. A point is selected when its absolute radial error `abs(distance(center, point) - radius)` is no greater than 0.58 times the average grid spacing. This tolerance is documented and scales with the grid. If no point meets the tolerance, the nearest point is selected only when its radial error is within 1.5 grid spacings. The inner and outer radii are the minimum and maximum center-to-selected-point distances, respectively, using the original mouse-defined center. An empty selection is handled without taking a minimum/maximum of an empty set.

## Problem 2 controls

- Left-click near a grid point to toggle it between gray and blue.
- Press **G** to calculate and display the best-fit circle.
- Press **C** to clear all selections and the fitted circle.
- **Esc** exits.

### Circle-fitting method

The fitter solves `x² + y² + A*x + B*y + C = 0` by forming the 3×3 normal equations for all selected points and solving them with Gaussian elimination and partial pivoting. It recovers center `(-A/2, -B/2)` and radius `sqrt((A²+B²)/4 - C)`. It rejects fewer than three points, coincident/near-coincident data, singular or numerically unstable systems, non-finite results, and non-positive radius squared. The fitting code is independent of OpenGL rendering.

## Testing notes

The following checks are recommended on Windows:

1. Launch both solutions and verify exactly 400 gray points.
2. Problem 1: drag small/large circles, drag near canvas edges, start a second circle, press R, and verify no crash for a zero-radius drag.
3. Problem 2: toggle points on/off; fit points sampled from a circle; try 0, 1, 2 and collinear selections; press C after a successful fit; refit after changing selections.
4. Resize each window and verify the grid is regenerated and remains evenly spaced.
5. Perform a clean build from the extracted final folder with the matching Win32 GLUT runtime.

## Implementation notes

- Canvas coordinates use a top-left origin; GLUT mouse coordinates are passed through in that convention.
- `Canvas` now forwards `glutMotionFunc` events to the virtual `onMouseMotion` handler.
- The circle drawing helper accepts a floating-point radius to preserve drag and fit precision.
- No additional third-party libraries are used. The supplied GLUT dependency and system OpenGL/GLU libraries are used.
