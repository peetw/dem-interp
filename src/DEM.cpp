// System includes
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

// Local includes
#include "DEM.h"
#include "GlobalArgs.h"
#include "Point3d.h"
#include "alglib/interpolation.h"
#include "shapefil.h"

// Constructors
 DEM::DEM(const std::string filename)
 {
	// Check file type
	std::string ext = GetFileExt(filename);

	// Read in DEM from file
	if (ext == "asc") {
		ReadDemEsri(filename);
	} else if (ext == "csv") {
		ReadDemCsv(filename);
	} else {
		std::cout	<< "\nFiletype not supported. Please specify either:\n"
					<< "ESRI grid *.asc file\n"
					<< "XYZ *.csv file\n";
		exit(EXIT_FAILURE);
	}
}


// Mutators
void DEM::ReadDemEsri(const std::string filename)
{
	// Open file
	std::ifstream file(filename.c_str());

	// Check file
	if (!file.is_open()) {
		std::cout << "\nUnable to open input file " << filename << "\n";
		exit(EXIT_FAILURE);
	}

	// Read header
	std::string null;
	file	>> null >> mNumCols
			>> null >> mNumRows
			>> null >> mXllCorner
			>> null >> mYllCorner
			>> null >> mCellSize
			>> null >> mNoData;
	getline(file, null);

	// Check format
	if (mNumCols < 2 || mNumRows < 2) {
		std::cout << "\nIncorrect format for input file " << filename << "\n";
		exit(EXIT_FAILURE);
	}

	// Assign derived values
	mXLength = mNumCols * mCellSize;
	mYLength = mNumRows * mCellSize;
	mAngle = 90.f;

	// Find DEM vertices
	SetVertices();

	// Read elevations
	for (unsigned int i = 0; i < mNumRows; ++i) {
		// Get line
		std::string line;
		getline(file, line);
		std::istringstream iss(line);

		// Read in values from line
		for (unsigned int j = 0; j < mNumCols; ++j) {
			// Store point in vector
			Point3d point;
			point.x = mXllCorner + j*mCellSize;
			point.y = mYllCorner + (mNumRows-1-i)*mCellSize;
			iss >> point.z;
			mPoints.push_back(point);
		}
	}
}

void DEM::ReadDemCsv(const std::string filename)
{
	// Open file
	std::ifstream file(filename.c_str());

	// Check file
	if (!file.is_open()) {
		std::cout << "\nUnable to open input file " << filename << "\n";
		exit(EXIT_FAILURE);
	}

	// Read header
	std::string line;
	getline(file, line);

	// Read each line and assign data
	while (getline(file, line)) {
		std::istringstream iss(line);
		std::string cell;
		Point3d point;
		getline(iss, cell, ',');
		point.x = strtod(cell.c_str(), NULL);
		getline(iss, cell, ',');
		point.y = strtod(cell.c_str(), NULL);
		getline(iss, cell, ',');
		point.z = strtod(cell.c_str(), NULL);
	}

	// Find DEM vertices
	SetVertices();
}

void DEM::SetVertices()
{
	// Reset current vertices
	mVertices.clear();

	// Store DEM lower-left corner as first vertice
	Point3d point;
	point.x = mXllCorner;
	point.y = mYllCorner;
	mVertices.push_back(point);

	// Convert angle to radians
	const float ang_rad = mAngle * M_PI/180.f;

	// Determine remaining vertices, moving clockwise
	point.x = mXllCorner + mYLength*cos(M_PI/2.f + ang_rad);
	point.y = mYllCorner + mYLength*sin(M_PI/2.f - ang_rad);
	mVertices.push_back(point);

	point.x = mXllCorner + mXLength*cos(ang_rad) + mYLength*cos(M_PI/2.f + ang_rad);
	point.y = mYllCorner + mXLength*sin(ang_rad) + mYLength*sin(M_PI/2.f - ang_rad);
	mVertices.push_back(point);

	point.x = mXllCorner + mXLength*cos(ang_rad);
	point.y = mYllCorner + mXLength*sin(ang_rad);
	mVertices.push_back(point);

	// Close the polygon
	point.x = mXllCorner;
	point.y = mYllCorner;
	mVertices.push_back(point);
}

void DEM::SortAscByXYZ()
{
	std::sort(mPoints.begin(), mPoints.end(), Point3d::CompareAsc);
}

void DEM::SortDescByXYZ()
{
	std::sort(mPoints.begin(), mPoints.end(), Point3d::CompareDesc);
}

void DEM::ExpandVertices(const double bufferDist)
{
	// Actual distance to move and convert angle to radians
	const double dist = sqrt(2. * pow(bufferDist, 2.));
	const float ang_rad = (mAngle + 45.f) * M_PI/180.f;

	// Loop through each vertice and add buffer
	const unsigned int num_vertices = mVertices.size()-1;

	for (unsigned int i = 0; i < num_vertices; ++i) {
		mVertices[i].x += dist*cos(ang_rad + (2-i)*M_PI/2.f);
		mVertices[i].y += dist*sin(ang_rad + (2-i)*M_PI/2.f);
	}

	// Close shape
	mVertices[num_vertices].x = mVertices[0].x;
	mVertices[num_vertices].y = mVertices[0].y;
}

void DEM::CalcRbfModel(const alglib::rbfmodel& rModel)
{
	// Check if points are on cartesian grid
	if (fmodf(mAngle, 90.f) == 0.f) {
		// Get list of x co-ordinates
		alglib::real_1d_array x_vals;
		x_vals.setlength(mNumCols);
		for (unsigned int i = 0; i < mNumCols; ++i) {
			x_vals[i] = mXllCorner + i*mCellSize;
		}

		// Get list of y co-ordinates
		alglib::real_1d_array y_vals;
		y_vals.setlength(mNumRows);
		for (unsigned int i = 0; i < mNumRows; ++i) {
			y_vals[i] = mYllCorner + i*mCellSize;
		}

		// Use model to calculate new values at each grid point
		alglib::real_2d_array interp_values;
		alglib::rbfgridcalc2(rModel, x_vals, mNumCols, y_vals, mNumRows, interp_values);

		// Convert data back from alglib format to vector of points and store
		mPoints = Unserialise(interp_values);
	} else {
		// Convert angle to radians
		const float ang_rad = mAngle * M_PI/180.f;

		// Loop over each point and interpolate elevation
		for (unsigned int i = 0; i < mNumRows; ++i) {
			for (unsigned int j = 0; j < mNumCols; ++j) {
				// Calculate current position
				const double xPos = mXllCorner + i*mCellSize*cos(M_PI/2.f+ang_rad) + j*mCellSize*cos(ang_rad);
				const double yPos = mYllCorner + i*mCellSize*sin(M_PI/2.f-ang_rad) + j*mCellSize*sin(ang_rad);

				// Get elevation from RBF model
				const double elev = alglib::rbfcalc2(rModel, xPos, yPos);

				// Store point in vector
				Point3d point(xPos, yPos, elev);
				mPoints.push_back(point);
			}
		}
	}
}


// Accessors
const std::string DEM::GetSummary() const
{
	// Ouput DEM stats
	std::stringstream ss;
	ss	<< "ncols\t\t" << mNumCols
		<< "\nnrows\t\t" << mNumRows
		<< "\nxllcorner\t" << mXllCorner
		<< "\nyllcorner\t" << mYllCorner
		<< "\ncellsize\t" << mCellSize
		<< "\nNODATA_value\t" << mNoData << "\n";

	return ss.str();
}

const std::string DEM::GetFileExt(const std::string filename) const
{
    if (filename.find_last_of(".") != std::string::npos)
        return filename.substr(filename.find_last_of(".") + 1);
    return "";
}

const std::vector<Point3d> DEM::ExpandVertices(std::vector<Point3d>& rVertices, const double bufferDist) const
{
	// Actual distance to move and convert angle to radians
	const double dist = sqrt(2. * pow(bufferDist, 2.));
	const float ang_rad = (mAngle + 45.f) * M_PI/180.f;

	// Initialise expanded vertices container
	std::vector<Point3d> new_vertices;
	Point3d point;

	// Loop through each vertice and add buffer
	for (unsigned int i = 0; i < rVertices.size()-1; ++i) {
		point.x = rVertices[i].x + dist*cos(ang_rad + (2-i)*M_PI/2.f);
		point.y = rVertices[i].y + dist*sin(ang_rad + (2-i)*M_PI/2.f);
		new_vertices.push_back(point);
	}

	// Close shape and return
	point.x = rVertices[0].x;
	point.y = rVertices[0].y;
	new_vertices.push_back(point);
	return new_vertices;
}

const std::vector<Point3d> DEM::GetSearchPoints(const DEM& rSearchArea, const unsigned int numBuffCells) const
{
	// Get current DEM vertices
	std::vector<Point3d> vertices = rSearchArea.GetVertices();

	// Expand vertices to include buffer room
	const double bufferDist = numBuffCells * mCellSize;
	std::vector<Point3d> new_vertices = ExpandVertices(vertices, bufferDist);

	// Loop through DEM and select only those points within buffered area
	std::vector<Point3d> search_points;
	for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		if (it->IsPointInPolygon(new_vertices.size(), new_vertices.data())) {
			search_points.push_back(*it);
		}
	}

	return search_points;
}

const alglib::real_1d_array DEM::Serialise1D(const std::vector<Point3d>& rSearchPoints, const PointType1D pointType) const
{
	// Initialise string 'array'
	std::stringstream ss;
	ss << "[";

	// Format data in alglib style
	for (auto it = rSearchPoints.begin(); it != rSearchPoints.end(); ++it) {
		if (pointType == X) {
			ss << it->x << ",";
		} else if (pointType == Y) {
			ss << it->y << ",";
		} else if (pointType == Z) {
			ss << it->z << ",";
		}
	}

	// Close string 'array' and return
	std::string data = ss.str();
	data = data.substr(0, data.size()-1) + "]";
	alglib::real_1d_array array(data.c_str());
	return array;
}

const alglib::real_2d_array DEM::Serialise2D(const std::vector<Point3d>& rSearchPoints, const PointType2D pointType) const
{
	// Initialise string 'array'
	std::stringstream ss;
	ss << "[";

	// Format data in alglib style
	for (auto it = rSearchPoints.begin(); it != rSearchPoints.end(); ++it) {
		if (pointType == XX) {
			ss << "[" << it->x << "," << it->x << "],";
		} else if (pointType == XY) {
			ss << "[" << it->x << "," << it->y << "],";
		} else if (pointType == XZ) {
			ss << "[" << it->x << "," << it->z << "],";
		} else if (pointType == YX) {
			ss << "[" << it->y << "," << it->x << "],";
		} else if (pointType == YY) {
			ss << "[" << it->y << "," << it->y << "],";
		} else if (pointType == YZ) {
			ss << "[" << it->y << "," << it->z << "],";
		} else if (pointType == ZX) {
			ss << "[" << it->z << "," << it->x << "],";
		} else if (pointType == ZY) {
			ss << "[" << it->z << "," << it->y << "],";
		} else if (pointType == ZZ) {
			ss << "[" << it->z << "," << it->z << "],";
		} else if (pointType == XYZ) {
			ss << "[" << it->x << "," << it->y << "," << it->z << "],";
		}
	}

	// Close string 'array' and return
	std::string data = ss.str();
	data = data.substr(0, data.size()-1) + "]";
	alglib::real_2d_array array(data.c_str());
	return array;
}

const std::vector<Point3d> DEM::Unserialise(alglib::real_2d_array& rArray) const
{
	// Initialize
	std::vector<Point3d> points;
	Point3d point;

	// Convert from alglib format back into Point3d vector
	for (unsigned int i = 0; i < rArray.rows(); ++i) {
		for (unsigned int j = 0; j < rArray.cols(); ++j) {
			point.x = mXllCorner + j*mCellSize;
			point.y = mYllCorner + i*mCellSize;
			point.z = rArray[i][j];
			points.push_back(point);
		}
	}

	// Return
	return points;
}

const alglib::rbfmodel DEM::BuildRbfModel(const std::vector<Point3d>& rSearchPoints) const
{
	// Initialise 2D model with scalar point values
	alglib::rbfmodel model;
	alglib::rbfcreate(2, 1, model);

	// Convert xyz data to alglib format
	alglib::real_2d_array xyz = Serialise2D(rSearchPoints, XYZ);
	alglib::rbfsetpoints(model, xyz);

	// Set model type (QNN or ML)
	//alglib::rbfsetalgoqnn(model);
	alglib::rbfsetalgomultilayer(model, 5.0, 6);

	// Build and return model
	alglib::rbfreport report;
	alglib::rbfbuildmodel(model, report);
	return model;
}

const DEM DEM::Interp(const GlobalArgs& rGlobalArgs) const
{
	// Check that global args are within old DEM

	// Initialise new DEM
	DEM new_dem;

	// Store new params
	new_dem.mXllCorner = rGlobalArgs.XllCorner();
	new_dem.mYllCorner = rGlobalArgs.YllCorner();
	new_dem.mXLength = rGlobalArgs.XLength();
	new_dem.mYLength = rGlobalArgs.YLength();
	new_dem.mCellSize = rGlobalArgs.CellSize();
	new_dem.mNumCols = new_dem.mXLength / new_dem.mCellSize;
	new_dem.mNumRows = new_dem.mYLength / new_dem.mCellSize;
	new_dem.mAngle = rGlobalArgs.Angle();
	new_dem.mNoData = mNoData;

	// Find vertices of new DEM
	new_dem.SetVertices();

	// Get old DEM points within and around new DEM
	std::vector<Point3d> search_points = GetSearchPoints(new_dem, rGlobalArgs.NumBuffCells());

	// Create radial basis function model from old DEM
	const alglib::rbfmodel model = BuildRbfModel(search_points);

	// Use model to determine elevations in new DEM
	new_dem.CalcRbfModel(model);

	// Return new DEM
	return new_dem;
}

void DEM::OutputCsv(std::string filename) const
{
	// Open output file
	filename = "out/" + filename + ".csv";
	std::ofstream file(filename.c_str());

	// Write header
	file << "\"X\",\"Y\",\"Z\"\n";
	file.setf(std::ios::fixed,std::ios::floatfield);
	file.precision(2);

	// Output elevations
	for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		file	<< it->x << ","
				<< it->y << ","
				<< it->z << "\n";
	}
}

void DEM::OutputDivast(std::string filename) const
{
	// Open output file
	filename = "out/" + filename + ".dat";
	std::ofstream file(filename.c_str());

	// Output elevations
}

void DEM::OutputEsriGrid(std::string filename) const
{
	// Open output file
	filename = "out/" + filename + ".asc";
	std::ofstream file(filename.c_str());

	// Write header
	file << GetSummary();

	// Output elevations
	unsigned int col = 0;
	for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		file.width(5);
		file << std::left << it->z << "\t";
		col++;

		// Start new row
		if (col == mNumCols) {
			file << "\n";
			col = 0;
		}
	}
}

void DEM::OutputEsriShape(std::string filename) const
{
	// Open output shapefile
	filename = "out/" + filename + "_Extent";
	SHPHandle shp_handle = SHPCreate(filename.c_str(), SHPT_POLYGON);

	// Store DEM vertices in arrays
	const unsigned int num_vertices = mVertices.size();
	double x_vertices[num_vertices];
	double y_vertices[num_vertices];
	for (unsigned int i = 0; i < num_vertices; ++i) {
		x_vertices[i] = mVertices[i].x;
		y_vertices[i] = mVertices[i].y;
	}

	// Create shapefile object from DEM vertices
    SHPObject* p_shp_object = SHPCreateSimpleObject(SHPT_POLYGON, num_vertices, x_vertices, y_vertices, NULL);

	// Write shapefile object to file and clean up
	SHPWriteObject(shp_handle, -1, p_shp_object);
	SHPDestroyObject(p_shp_object);
	SHPClose(shp_handle);

	// Open output xbase file
	filename = filename + ".dbf";
	DBFHandle dbf_handle = DBFCreate(filename.c_str());

	// Add fields to xbase file
	const unsigned int field_width = 10;
	const unsigned int field_decimals = 0;
	DBFAddField(dbf_handle, "id", FTInteger, field_width, field_decimals);

	// Write NULL and clean up
	DBFWriteNULLAttribute(dbf_handle, 0, 0);
	DBFClose(dbf_handle);
}
