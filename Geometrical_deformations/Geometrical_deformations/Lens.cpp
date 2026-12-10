#include "Deformations.h"

// Tab "Lens distortion": barrel / pincushion correction around
// (lensCenterX, lensCenterY).
//
// Basic model (lensAdvanced == false): R' = alpha * R, where R is the distance
// from the center (normalize it, e.g. by half of the image diagonal, so the
// slider behaves the same for every image size). lensAlpha is -1..1 and 0 must
// mean "no correction".
// Advanced model (lensAdvanced == true): radial polynomial, e.g.
// R_src = R * (1 + k1 * R^2 + k2 * R^4).
//
// TODO: currently identity (no deformation).
bool LensInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy)
{
	(void)p; (void)w; (void)h;
	sx = x;
	sy = y;
	return true;
}
