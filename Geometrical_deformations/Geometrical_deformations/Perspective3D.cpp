#include "Deformations.h"

#include <cmath>

// Tab "3D": rotation of the photographed plane around an axis lying in the
// image plane (X axis, Y axis, or any direction (vx, vy, vz) for the extended
// version), seen by a camera with focal length focalMm from `distance`.
//
namespace
{
	constexpr double PI = 3.14159265358979323846;
	constexpr double PIXELS_PER_MM = 10.0;

	void AxisAngleToMatrix(double ax, double ay, double az, double a, double R[3][3])
	{
		const double c = std::cos(a), s = std::sin(a), t = 1.0 - c;
		R[0][0] = t * ax * ax + c;      R[0][1] = t * ax * ay - s * az; R[0][2] = t * ax * az + s * ay;
		R[1][0] = t * ax * ay + s * az; R[1][1] = t * ay * ay + c;      R[1][2] = t * ay * az - s * ax;
		R[2][0] = t * ax * az - s * ay; R[2][1] = t * ay * az + s * ax; R[2][2] = t * az * az + c;
	}

	bool Invert3x3(const double m[3][3], double inv[3][3])
	{
		const double c00 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
		const double c01 = m[1][2] * m[2][0] - m[1][0] * m[2][2];
		const double c02 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
		const double det = m[0][0] * c00 + m[0][1] * c01 + m[0][2] * c02;
		if (std::abs(det) < 1e-12)
			return false;
		const double d = 1.0 / det;
		inv[0][0] = c00 * d;
		inv[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * d;
		inv[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * d;
		inv[1][0] = c01 * d;
		inv[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * d;
		inv[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * d;
		inv[2][0] = c02 * d;
		inv[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * d;
		inv[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * d;
		return true;
	}
}

bool Perspective3DInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy)
{
	double ax = 1.0, ay = 0.0, az = 0.0;
	double angle = p.angle3DDeg * PI / 180.0;
	if (p.axis == DeformParams::Axis::Y)
	{
		ax = 0.0; ay = 1.0;
	}
	else if (p.axis == DeformParams::Axis::Custom)
	{
		const double len = std::sqrt(p.vx * p.vx + p.vy * p.vy + p.vz * p.vz);
		if (len < 1e-12)
		{
			angle = 0.0;
		}
		else
		{
			ax = p.vx / len; ay = p.vy / len; az = p.vz / len;
		}
	}
	double R[3][3];
	AxisAngleToMatrix(ax, ay, az, angle, R);

	const double f = p.focalMm * PIXELS_PER_MM;
	const double d = p.distance;
	const double cx = (w - 1) / 2.0, cy = (h - 1) / 2.0;

	const double M[3][3] = {
		{ R[0][0], R[0][1], 0.0 },
		{ R[1][0], R[1][1], 0.0 },
		{ R[2][0], R[2][1], d   },
	};
	double Mi[3][3];
	if (!Invert3x3(M, Mi))
		return false;

	const double kx = (x - cx) / f;
	const double ky = (y - cy) / f;
	const double hu = Mi[0][0] * kx + Mi[0][1] * ky + Mi[0][2];
	const double hv = Mi[1][0] * kx + Mi[1][1] * ky + Mi[1][2];
	const double hw = Mi[2][0] * kx + Mi[2][1] * ky + Mi[2][2];

	if (hw <= 0.0)
		return false;

	sx = cx + hu / hw;
	sy = cy + hv / hw;
	return true;
}
