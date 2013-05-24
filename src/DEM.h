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
#include "Point3d.h"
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
	std::vector<Point3d> mVertices;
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
	DEM(const std::string filename);

	// Destructors
	//~DEM();

	// Mutators
	void readDemEsri(const std::string);
	void readDemCsv(const std::string);
	void setVertices();
	void sortAscByXYZ();
	void sortDescByXYZ();
	void expandVertices(const double, const float);
	void interp(const GlobalArgs&);

	// Accessors
	const std::string getSummary() const;
	const std::string getFileExt(const std::string) const;
	const std::vector<Point3d> getVertices() const {return mVertices;}
	const std::vector<Point3d> getSearchArea(const unsigned int) const;
	void test() const;
	void outputCsv(std::string) const;
	void outputDivast(std::string) const;
	void outputEsriGrid(std::string) const;
	void outputEsriShape(std::string) const;
};

#endif /* DEM_H_ */
