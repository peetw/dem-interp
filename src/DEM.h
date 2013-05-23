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
#include "Point.h"
#include "Vertices.h"
#include "alglib/interpolation.h"
#include "shapefil.h"


class DEM {
	unsigned int mNumCols;
	unsigned int mNumRows;
	double mXllCorner;
	double mYllCorner;
	double mXLength;
	double mYLength;
	float mCellSize;
	float mNoData;
	float mAngle;
	std::vector<Point3d> mPoints;
public:
	// Constructors
	DEM() :
		mNumCols(0),
		mNumRows(0),
		mXllCorner(0.),
		mYllCorner(0.),
		mXLength(0.),
		mYLength(0.),
		mCellSize(0.f),
		mNoData(0.f),
		mAngle(90.f) {
	}

	DEM(const std::string filename) {
		this->readDEM(filename);
	}

	DEM(const unsigned int, const unsigned int, const double, const double, const float, const float);

	// Destructor
	//~DEM();

	// Mutators
	void readDEM(const std::string);
	void sortAscByXYZ();
	void sortDescByXYZ();
	void interp(const GlobalArgs&);

	// Accessors
	std::vector<Point3d> getSearchArea(const unsigned int);
	std::string summary() const;
	Vertices getVertices() const;
	void test();
	void outputCsv(std::string);
	void outputDivast(std::string);
	void outputEsriGrid(std::string);
	void outputEsriShape(std::string);
};

#endif /* DEM_H_ */
