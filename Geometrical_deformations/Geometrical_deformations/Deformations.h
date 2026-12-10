#pragma once

#include <wx/image.h>

// ---------------------------------------------------------------------------
// Shared interface between the GUI and the deformation modules.
//
// Every deformation is written as an INVERSE MAPPING: given a pixel position
// (x, y) in the OUTPUT image, it returns the position (sx, sy) in its INPUT
// image that the pixel should be taken from. The pipeline chains the mappings
// and samples the source image only once (bilinear interpolation), so quality
// does not degrade when several corrections are combined.
//
// All coordinates are in pixels of the image (w x h).
//
// Chain (from output pixel back to source pixel):
//     output -> Rotation2DInverse -> Perspective3DInverse -> LensInverse -> source
// i.e. the correction applied "first" to the photo is the lens correction,
// then the 3D one, and the 2D rotation/skew is applied last.
//
// A mapping returns false when the output pixel has no source (e.g. behind
// the camera); such pixels are left black/transparent. Points that map
// outside the image are handled by the sampler, no need to check for them.
// ---------------------------------------------------------------------------

struct DeformParams
{
	// ---- Tab "2D" (Rotation2D.cpp) ----
	double rotAngleDeg = 0.0;   // rotation in the image plane, degrees
	double rotCenterX = 0.0;    // rotation center, pixels
	double rotCenterY = 0.0;
	double skewXDeg = 0.0;      // horizontal skew angle, degrees (-89..89)
	double skewYDeg = 0.0;      // vertical skew angle, degrees (-89..89)

	// ---- Tab "3D" (Perspective3D.cpp) ----
	enum class Axis { X = 0, Y = 1, Custom = 2 };  // order matches the radio box
	Axis axis = Axis::X;
	double vx = 0.0, vy = 0.0, vz = 0.0;  // axis direction when axis == Custom
	double angle3DDeg = 0.0;              // rotation angle around that axis, degrees
	double focalMm = 50.0;                // camera focal length, mm
	double distance = 500.0;              // camera-object distance

	// ---- Tab "Lens distortion" (Lens.cpp) ----
	bool lensAdvanced = false;  // false: R' = alpha * R model, true: k1/k2 model
	double lensAlpha = 0.0;     // slider value / 100, i.e. -1..1; 0 = no correction
	double lensCenterX = 0.0;   // center of distortion, pixels
	double lensCenterY = 0.0;
	double k1 = 0.0, k2 = 0.0;  // advanced model coefficients
};

// Inverse mappings, one per module. w, h = image size.
bool Rotation2DInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy);
bool Perspective3DInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy);
bool LensInverse(const DeformParams& p, int w, int h, double x, double y, double& sx, double& sy);

// Runs the whole chain. Output has the size of `src`.
wxImage ApplyDeformations(const wxImage& src, const DeformParams& p);
