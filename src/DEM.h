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

// 3d array of cartesian vectors, i.e. x, y, z points
struct Cartesian {
	float x;
	float y;
	float z;
	Cartesian() : x(0.0), y(0.0), z(0.0) {}
};

class DEM {
	unsigned int mNumCols;
	unsigned int mNumRows;
	float mXllCorner;
	float mYllCorner;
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

	// Mutators
	void readDEM(const std::string);

	// Accessors

	// Operations
	DEM interp(const GlobalArgs&);
	std::string summary() const;
	void outputCsv(std::string);
	void outputDivast(std::string);
	void outputEsri(std::string);
};

#endif /* DEM_H_ */
