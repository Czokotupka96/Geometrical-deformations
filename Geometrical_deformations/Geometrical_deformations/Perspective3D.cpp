#include "Deformations.h"

// Tab "3D": rotation of the photographed plane around an axis lying in the
// image plane (X axis, Y axis, or any direction (vx, vy, vz) for the extended
// version), seen by a camera with focal length focalMm from `distance`.
//
// Hint: treat the image as a plane at z = distance in front of a pinhole
// camera, rotate it around the axis through the image center, project back
// with the focal length -> this is a homography H (3x3). For the inverse
// mapping, apply H^-1 to (x, y, 1) and divide by the third coordinate;
// return false when that coordinate is <= 0 (point behind the camera).
//
// TODO: currently identity (no deformation).
bool Perspective3DInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy)
{
	(void)p; (void)w; (void)h;
	sx = x;
	sy = y;
	return true;
}
