#pragma once
#include <math.h>
#include <cmath>
#include <string>
#define _USE_MATH_DEFINES


// Color mode
struct RGB 
{
	unsigned char r, g, b;	// Data
};

struct HSV
{
	double h, s, v;	// Data
};

void hsv_to_rgb(const HSV& hsv, RGB& rgb)
{
	// Get HSV values
	double H = hsv.h;
	double S = hsv.s;
	double V = hsv.v;
	// Some shit
	double C = S * V;
	double X = C * (1 - abs(fmod(H / 60.0, 2) - 1));
	double m = V - C;
	double Rs, Gs, Bs;

	if (H >= 0 && H < 60) {
		Rs = C;
		Gs = X;
		Bs = 0;
	}
	else if (H >= 60 && H < 120) {
		Rs = X;
		Gs = C;
		Bs = 0;
	}
	else if (H >= 120 && H < 180) {
		Rs = 0;
		Gs = C;
		Bs = X;
	}
	else if (H >= 180 && H < 240) {
		Rs = 0;
		Gs = X;
		Bs = C;
	}
	else if (H >= 240 && H < 300) {
		Rs = X;
		Gs = 0;
		Bs = C;
	}
	else {
		Rs = C;
		Gs = 0;
		Bs = X;
	}
	// Update RGB pixel values
	rgb.r = (Rs + m) * 255;
	rgb.g = (Gs + m) * 255;
	rgb.b = (Bs + m) * 255;
}