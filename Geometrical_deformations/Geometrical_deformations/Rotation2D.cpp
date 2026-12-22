#include "Deformations.h"

#include <cmath>

// Tab "2D": rotation around (rotCenterX, rotCenterY) by rotAngleDeg,
// plus horizontal/vertical skew (skewXDeg, skewYDeg).
//
bool Rotation2DInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy)
{
	(void)w; (void)h;

	constexpr double PI = 3.14159265358979323846;
	const double a = p.rotAngleDeg * PI / 180.0;
	const double tx = std::tan(p.skewXDeg * PI / 180.0);
	const double ty = std::tan(p.skewYDeg * PI / 180.0);
	const double ca = std::cos(a), sa = std::sin(a);

	const double m00 = (1.0 + tx * ty) * ca - tx * sa;
	const double m01 = (1.0 + tx * ty) * sa + tx * ca;
	const double m10 = ty * ca - sa;
	const double m11 = ty * sa + ca;

	const double dx = x - p.rotCenterX;
	const double dy = y - p.rotCenterY;
	sx = p.rotCenterX + m11 * dx - m01 * dy;
	sy = p.rotCenterY - m10 * dx + m00 * dy;
	return true;
}
