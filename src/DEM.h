#ifndef DEM_H_
#define DEM_H_

#include <cstdlib>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

#include "GlobalArgs.h"
#include "shapefil.h"

// Cartesian vectors, i.e. x, y, z points
struct Point3d {
	double x;
	double y;
	double z;
	Point3d() : x(0.), y(0.), z(0.) {}
	Point3d(const double a, const double b, const double c) {x = a; y = b; z = c;}
	bool compareAscXYZ(const Point3d&, const Point3d&);
	bool compareDescXYZ(const Point3d&, const Point3d&);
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
	std::vector<Point3d> mPoints;
public:
	// Constructors
	DEM() :
		mNumCols(0),
		mNumRows(0),
		mXllCorner(0),
		mYllCorner(0),
		mCellSize(0.f),
		mNoData(0.f) {
	}

	DEM(const std::string filename) {
		this->readDEM(filename);
	}

	DEM(const unsigned int, const unsigned int, const double, const double, const float, const float);

	// Mutators
	void readDEM(const std::string);
	void sortAscByXYZ();
	void sortDescByXYZ();

	// Accessors

	// Operations
	std::string summary() const;
	Vertices getVertices(const unsigned int) const;
	DEM interp(const GlobalArgs&);
	void outputCsv(std::string);
	void outputDivast(std::string);
	void outputEsriGrid(std::string);
	void outputEsriShape(std::string);
};

#endif /* DEM_H_ */
