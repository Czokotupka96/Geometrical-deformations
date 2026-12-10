#include "Deformations.h"

// Tab "2D": rotation around (rotCenterX, rotCenterY) by rotAngleDeg,
// plus horizontal/vertical skew (skewXDeg, skewYDeg).
//
// Hint: build the forward affine matrix M = T(c) * R(angle) * Skew(sx, sy) * T(-c)
// (skew: x' = x + tan(skewX) * y, y' = y + tan(skewY) * x), invert it once,
// and apply M^-1 to (x, y).
//
// TODO: currently identity (no deformation).
bool Rotation2DInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy)
{
	(void)p; (void)w; (void)h;
	sx = x;
	sy = y;
	return true;
}
