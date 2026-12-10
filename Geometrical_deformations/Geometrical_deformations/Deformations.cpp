#include "Deformations.h"

#include <algorithm>

namespace
{
	// Bilinear sample at (x, y). Returns false when the point lies outside the image.
	bool SampleBilinear(const unsigned char* rgb, const unsigned char* alpha, int w, int h,
	                    double x, double y, unsigned char* outRgb, unsigned char* outAlpha)
	{
		if (x < -0.5 || y < -0.5 || x > w - 0.5 || y > h - 0.5)
			return false;

		x = std::clamp(x, 0.0, w - 1.0);
		y = std::clamp(y, 0.0, h - 1.0);
		const int x0 = static_cast<int>(x);
		const int y0 = static_cast<int>(y);
		const int x1 = std::min(x0 + 1, w - 1);
		const int y1 = std::min(y0 + 1, h - 1);
		const double fx = x - x0;
		const double fy = y - y0;

		const size_t i00 = static_cast<size_t>(y0) * w + x0;
		const size_t i10 = static_cast<size_t>(y0) * w + x1;
		const size_t i01 = static_cast<size_t>(y1) * w + x0;
		const size_t i11 = static_cast<size_t>(y1) * w + x1;

		auto lerp2 = [fx, fy](double a, double b, double c, double d) {
			return (a * (1.0 - fx) + b * fx) * (1.0 - fy) + (c * (1.0 - fx) + d * fx) * fy;
		};

		for (int c = 0; c < 3; ++c)
		{
			const double v = lerp2(rgb[i00 * 3 + c], rgb[i10 * 3 + c], rgb[i01 * 3 + c], rgb[i11 * 3 + c]);
			outRgb[c] = static_cast<unsigned char>(v + 0.5);
		}
		if (alpha && outAlpha)
			*outAlpha = static_cast<unsigned char>(lerp2(alpha[i00], alpha[i10], alpha[i01], alpha[i11]) + 0.5);
		return true;
	}
}

wxImage ApplyDeformations(const wxImage& src, const DeformParams& p)
{
	if (!src.IsOk())
		return wxImage();

	const int w = src.GetWidth();
	const int h = src.GetHeight();
	wxImage out(w, h, false);

	const bool hasAlpha = src.HasAlpha();
	if (hasAlpha)
		out.InitAlpha();

	const unsigned char* srcRgb = src.GetData();
	const unsigned char* srcAlpha = hasAlpha ? src.GetAlpha() : nullptr;
	unsigned char* dstRgb = out.GetData();
	unsigned char* dstAlpha = hasAlpha ? out.GetAlpha() : nullptr;

	for (int y = 0; y < h; ++y)
	{
		for (int x = 0; x < w; ++x)
		{
			const size_t idx = static_cast<size_t>(y) * w + x;

			double sx = x, sy = y;
			const bool ok = Rotation2DInverse(p, w, h, sx, sy, sx, sy)
			             && Perspective3DInverse(p, w, h, sx, sy, sx, sy)
			             && LensInverse(p, w, h, sx, sy, sx, sy)
			             && SampleBilinear(srcRgb, srcAlpha, w, h, sx, sy, dstRgb + idx * 3,
			                               dstAlpha ? dstAlpha + idx : nullptr);
			if (!ok)
			{
				dstRgb[idx * 3 + 0] = dstRgb[idx * 3 + 1] = dstRgb[idx * 3 + 2] = 0;
				if (dstAlpha)
					dstAlpha[idx] = 0;
			}
		}
	}
	return out;
}
