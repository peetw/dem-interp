#ifndef DEM_H_
#define DEM_H_

#include <cstdlib>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>

#include "GlobalArgs.h"
#include "shapefil.h"

// 3d array of cartesian vectors, i.e. x, y, z points
struct Cartesian {
	double x;
	double y;
	double z;
	Cartesian() : x(0.0), y(0.0), z(0.0) {}
};

struct Vertices {
	double *x;
	double *y;
	double *z;
	Vertices(const unsigned int nVertices) {
		x = (double *) malloc(sizeof(double) * nVertices);
		y = (double *) malloc(sizeof(double) * nVertices);
		z = (double *) malloc(sizeof(double) * nVertices);
	}
	~Vertices() {
		free(x);
		free(y);
		free(z);
	}
};

class DEM {
	unsigned int mNumCols;
	unsigned int mNumRows;
	double mXllCorner;
	double mYllCorner;
	float mCellSize;
	float mNoData;
	std::vector< std::vector<Cartesian> > mPoints;
public:
	// Constructors
	DEM() :
		mNumCols(0),
		mNumRows(0),
		mXllCorner(0),
		mYllCorner(0),
		mCellSize(0.0f),
		mNoData(0.0f) {
	}

	DEM(const std::string filename) {
		this->readDEM(filename);
	}

	DEM(const unsigned int, const unsigned int, const double, const double, const float, const float);

	// Mutators
	void readDEM(const std::string);

	// Accessors

	// Operations
	DEM interp(const GlobalArgs&);
	Vertices getVertices(const unsigned int);
	std::string summary() const;
	void outputCsv(std::string);
	void outputDivast(std::string);
	void outputEsriGrid(std::string);
	void outputEsriShape(std::string);
};

#endif /* DEM_H_ */
