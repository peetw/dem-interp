#ifndef DEM_H_
#define DEM_H_

// Forward declarations
class GlobalArgs;

// System includes
#include <string>
#include <vector>

// Local includes
#include "Point3d.h"
#include "alglib/interpolation.h"

// Class declaration
class DEM {
public:
	// Enums
	enum PointType1D {X, Y, Z};
	enum PointType2D {XX, XY, XZ, YX, YY, YZ, ZX, ZY, ZZ, XYZ};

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
		mAngle(90.f),
		mPoints(),
		mVertices() {
	}
	DEM(const std::string filename);

	// Destructors
	//~DEM();

	// Mutators
	void ReadDemEsri(const std::string);
	void ReadDemCsv(const std::string);
	void SetVertices();
	void SortAscByXYZ();
	void SortDescByXYZ();
	void ExpandVertices(const double);
	void CalcRbfModel(const alglib::rbfmodel&);

	// Accessors
	const std::string GetSummary() const;
	const std::string GetFileExt(const std::string) const;
	const std::vector<Point3d> GetVertices() const {return mVertices;}
	const std::vector<Point3d> ExpandVertices(std::vector<Point3d>&, const double) const;
	const std::vector<Point3d> GetSearchPoints(const DEM&, const unsigned int) const;
	const alglib::real_1d_array Serialise1D(const std::vector<Point3d>&, const PointType1D) const;
	const alglib::real_2d_array Serialise2D(const std::vector<Point3d>&, const PointType2D) const;
	const std::vector<Point3d> Unserialise(alglib::real_2d_array&) const;
	const alglib::rbfmodel BuildRbfModel(const std::vector<Point3d>&) const;
	const DEM Interp(const GlobalArgs&) const;
	void OutputCsv(std::string) const;
	void OutputDivast(std::string) const;
	void OutputEsriGrid(std::string) const;
	void OutputEsriShape(std::string) const;
private:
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
};

#endif /* DEM_H_ */
