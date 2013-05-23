#ifndef VERTICES_H_
#define VERTICES_H_

#include <cstdlib>
#include <cmath>

// Struct to hold arrays of polygon corner co-ordinates
struct Vertices {
	double *x;
	double *y;
	Vertices() : x(NULL), y(NULL) {}
	Vertices(const unsigned int);
	~Vertices();
	void expand(const double, const float);
};

#endif /* VERTICES_H_ */
