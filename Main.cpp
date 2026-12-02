#include "Image.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;
/*  Les etapes principales seront:
	1 - Creer l'image
	2 - Appliquer la recurion (repetition) de Mandelbrot pour colorier
	3 - Sauvegarder l'image
	*/


struct ImageProps {

	//Membres de structure 
	unsigned int height, width, depth;

	//Constructeur par default
	ImageProps()
		: width(2560), height(1440), depth(3)
	{}

	//Surcharge de constructeur
	ImageProps(unsigned int w, unsigned int h, unsigned int d)
		:width(w), height(h), depth(d)
	{}

};

struct FractProps {
	// Point central
	double x, y;

	// Intervalle en x et en y
	double dx, dy;

	// Zoom
	double zoom;

	// Ratio
	double ratio;

	// Nombre d'iterations maximales
	unsigned int max_iter;

	// Constructeur
	FractProps(double _x, double _y, double _dx, double _zoom, double _ratio, unsigned int _max_iter)
		: x(_x), y(_y), dx(_dx), zoom(_zoom), ratio(_ratio), max_iter(_max_iter)
	{
		dx = _dx / zoom;
		dy = dx / ratio;
	}

};


// Prototype
unsigned char*** AllocateMem(const ImageProps& iProps);
void free(unsigned char*** arr, const ImageProps& iProps);
void save(unsigned char*** arr, const ImageProps& iProps, const string& path);
unsigned int Mandelbrot(double cx, double cy, unsigned int iter_max);


int main() {

	// Etape 1 - Image
	ImageProps iProps(10328, 7760, 3);

	// Proprietes du fractal
	FractProps fprops(-0.748, 0.1, 1.50, 2080, 1.0 * iProps.width / iProps.height, 256);
	//x(_x), y(_y), dx(_dx), zoom(_zoom), ratio(_ratio), max_iter(_max_iter)
	// Array 3D
	unsigned char*** array = AllocateMem(iProps);

	// Point x et y 
	double x, y;

	// Valeur Mandelbrot
	unsigned int val;

	//H HSV
	RGB  rgb;
	HSV hsv;
	hsv.s = 1.0;
	hsv.v = 1.0;

	// Etape 2 - Recursion
	for (int py = 0; py < iProps.height; py++) {

		y = fprops.y - (2.0 * py / iProps.height - 1.0) * fprops.dy;

		for (int px = 0; px < iProps.width; px++) {

			x = fprops.x - (1.0 - 2.0 * px / iProps.width) * fprops.dx;

			val = Mandelbrot(x, y, fprops.max_iter);

			if (val == 0) {
				array[py][px][0] = 0;
				array[py][px][1] = 0;
				array[py][px][2] = 0;
			}
			else {
				// Colorier le pixel
				//hsv.h = (1.0 * val / fprops.max_iter) * 360.0;
				hsv.h = 360 * (0.5 + 0.5 * sin(16.0 * val / fprops.max_iter));

				//Convertir HSV a RGB
				hsv_to_rgb (hsv, rgb);

				// Colorier
				array[py][px][0] = rgb.r;
				array[py][px][1] = rgb.g;
				array[py][px][2] = rgb.b;

			}

			
		}
	}

	// Etape 3 - Sauvegarder l'image
	save(array, iProps, "images/mandelbrot2K.ppm");

	// Liberer la memoire
	free(array, iProps);
}


//Fonctions
unsigned char*** AllocateMem(const ImageProps& iProps) {
	unsigned char*** array = new unsigned char** [iProps.height];
	for (int i = 0; i < iProps.height; i++) {
		array[i] = new unsigned char* [iProps.width];

		for (int j = 0; j < iProps.width; j++) {
			array[i][j] = new unsigned char[iProps.depth];
		}
	}
	return array;
}

unsigned int Mandelbrot(double cx, double cy, unsigned int iter_max) {

	/* On veut faire
	Z' = Z*Z + C
	Z = zx + zy * i
	C = cx + cy * i 
	*/

	double zx = 0.0;
	double zy = 0.0;

	// Valeurs temporaires
	double tmp_x = 0.0;
	double tmp_y = 0.0;

	// Variable iteration
	unsigned int iter = 0;

	// Boucle principale de la fonction
	while (++iter < iter_max) {
		/*
		Z' = Z*Z + C
		Z' = (zx + zy*i) * (zx + zy*i) + (cx + cy * i )
		Z' = zx*zx + zxzy*i + zxzy*i - zy*zy + cx + cy*i 
		
		Z' = zx*zx - zy*zy - cx (partie reelle) + 
			 2*zxzy*i + cy*i (partie imaginaire)
			 */
		tmp_x = zx * zx - zy * zy + cx;
		tmp_y = 2 * zx * zy + cy;

		if (tmp_x * tmp_x + tmp_y * tmp_y >= 4.0) return iter;

		zx = tmp_x;
		zy = tmp_y;
	}

	return 0;
}

void free(unsigned char*** arr, const ImageProps& iProps) {
	for (int i = 0; i < iProps.height; i++) {
		for (int j = 0; j < iProps.width; j++) {
			delete[] arr[i][j];
		}

		delete arr[i];
	}
	delete[] arr;
}

void save(unsigned char*** arr, const ImageProps& iProps, const string& path) {
	ofstream image(path, ios_base::out | ios_base::binary);

	//Format de l'image
	image << "P6" << endl;

	//Entete de l'image
	image << iProps.width << ' ' << iProps.height << '\n';

	//Valeur maximale que les pixels peuvent prendre
	image << "255" << endl;

	for (int i = 0; i < iProps.height; i++)
		for (int j = 0; j < iProps.width; j++)
			for (int k = 0; k < iProps.depth; k++)
				image << arr[i][j][k];

}
