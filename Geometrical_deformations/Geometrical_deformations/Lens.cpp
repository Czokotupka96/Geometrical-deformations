#include "Deformations.h"

#include <cmath>

// Tab "Lens distortion": barrel / pincushion correction around
// (lensCenterX, lensCenterY).
//
bool LensInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy)
{
	const double dx = x - p.lensCenterX;
	const double dy = y - p.lensCenterY;
	const double halfDiag = 0.5 * std::sqrt(double(w) * w + double(h) * h);
	const double r2 = (dx * dx + dy * dy) / (halfDiag * halfDiag);

	const double scale = p.lensAdvanced
		? 1.0 + p.k1 * r2 + p.k2 * r2 * r2
		: 1.0 + p.lensAlpha * r2;

	if (scale <= 0.0)
		return false;

	sx = p.lensCenterX + dx * scale;
	sy = p.lensCenterY + dy * scale;
	return true;
}
