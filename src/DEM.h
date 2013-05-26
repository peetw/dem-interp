#ifndef DEM_h
#define DEM_h

// System includes
#include <string>
#include <vector>

// Local includes
#include "Point3d.h"
#include "alglib/interpolation.h"

// Forward declarations
class GlobalArgs;

// Class declaration
class DEM {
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
		mAngle(0.f),
		mPoints(),
		mVertices() {}
	DEM(const GlobalArgs& rGlobalArgs);

	// Destructors
	//~DEM();

	// Mutators
	void SortAscByXYZ();
	void SortDescByXYZ();

	// Accessors
	const std::string GetSummary() const;
	const DEM Interp(const GlobalArgs& rGlobalArgs) const;
	void OutputCsv(const GlobalArgs& rGlobalArgs) const;
	void OutputDivast(const GlobalArgs& rGlobalArgs) const;
	void OutputEsriGrid(const GlobalArgs& rGlobalArgs) const;
	void OutputEsriShape(const GlobalArgs& rGlobalArgs) const;
private:
	// Member variables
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

	// Enums
	enum PointType1D {X, Y, Z};
	enum PointType2D {XX, XY, XZ, YX, YY, YZ, ZX, ZY, ZZ, XYZ};

	// Mutators
	void ReadDemEsri(const std::string filename);
	void ReadDemCsv(const std::string filename);
	void SetVertices();
	void CalcRbfModel(const alglib::rbfmodel&);

	// Accessors
	const std::vector<Point3d> GetVertices() const {return mVertices;}
	const std::vector<Point3d> ExpandVertices(std::vector<Point3d>& rVertices, const double bufferDist) const;
	const std::vector<Point3d> GetSearchPoints(const DEM& rSearchArea, const unsigned int numBuffCells) const;
	const alglib::real_1d_array Serialise1D(const std::vector<Point3d>& rSearchPoints, const PointType1D pointType) const;
	const alglib::real_2d_array Serialise2D(const std::vector<Point3d>& rSearchPoints, const PointType2D pointType) const;
	const std::vector<Point3d> Unserialise(alglib::real_2d_array& rArray) const;
	const alglib::rbfmodel BuildRbfModel(const std::vector<Point3d>& rSearchPoints, const bool useQNN, const float rBase, const unsigned int numLayers) const;
};

#endif /* DEM_h */
