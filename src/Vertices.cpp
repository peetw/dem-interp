#include "Vertices.h"

// Constructor
Vertices::Vertices(const unsigned int nVertices) {
	// Allocate enough memory to hold each corner
	x = (double *) malloc(sizeof(double) * nVertices);
	y = (double *) malloc(sizeof(double) * nVertices);
}

// Destructor
Vertices::~Vertices() {
	// Free memory
	free(x);
	free(y);
}

// Expand vertices
void Vertices::expand(const double bufferDist, const float angle) {
	// Actual distance to move and convert angle to radians
	const double dist = sqrt(2. * pow(bufferDist, 2.));
	const float angRad = (angle + 45.f) * M_PI/180.f;

	// Loop through each vertice and add buffer
	for (unsigned int i = 0; i < 4; ++i) {
		x[i] += dist*cos(angRad + (2-i)*M_PI/2.f);
		y[i] += dist*sin(angRad + (2-i)*M_PI/2.f);
	}

	// Close shape
	x[4] = x[0];
	y[4] = y[0];
}
