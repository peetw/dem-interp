#include "DEM.h"

DEM::DEM(	const unsigned int numCols, const unsigned int numRows,
			const double xllCorner, const double yllCorner, const float cellSize,
			const float noData) {
	// Assign parameters
	mNumCols = numCols;
	mNumRows = numRows;
	mXllCorner = xllCorner;
	mYllCorner = yllCorner;
	mCellSize = cellSize;
	mNoData = noData;
}

void DEM::readDEM(const std::string filename) {
	// Open file
	std::ifstream inpFile(filename.c_str());

	// Check file
	if (!inpFile.is_open()) {
		std::cout << "\nUnable to open input file " << filename << "\n";
		exit(EXIT_FAILURE);
	}

	// Read header
	std::string null;
	inpFile	>> null >> mNumCols
			>> null >> mNumRows
			>> null >> mXllCorner
			>> null >> mYllCorner
			>> null >> mCellSize
			>> null >> mNoData;
	getline(inpFile, null);

	// Check format
	if (mNumCols < 2 || mNumRows < 2) {
		std::cout << "\nIncorrect format for input file " << filename << "\n";
		exit(EXIT_FAILURE);
	}

	// Assign derived values
	mXLength = mNumCols * mCellSize;
	mYLength = mNumRows * mCellSize;
	mAngle = 90.f;

	// Read elevations
	for (unsigned int i = 0; i < mNumRows; ++i) {
		// Get line
		std::string line;
		getline(inpFile, line);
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

void DEM::sortAscByXYZ() {
	std::sort(mPoints.begin(), mPoints.end(), Point3d::compareAscXYZ);
}

void DEM::sortDescByXYZ() {
	std::sort(mPoints.begin(), mPoints.end(), Point3d::compareDescXYZ);
}

void DEM::interp(const GlobalArgs &rGlobalArgs) {
	// Store new params
	mXllCorner = rGlobalArgs.xllCorner();
	mYllCorner = rGlobalArgs.yllCorner();
	mXLength = rGlobalArgs.xLength();
	mYLength = rGlobalArgs.yLength();
	mCellSize = rGlobalArgs.res();
	mNumCols = mXLength / mCellSize;
	mNumRows = mYLength / mCellSize;
	mAngle = rGlobalArgs.angle();

	// Convert angle to radians and intialise new DEM
	const float angRad = mAngle * M_PI/180.f;
	std::vector<Point3d> points;

	// Loop over each point and interpolate elevation
	for (unsigned int i = 0; i < mNumRows; ++i) {
		for (unsigned int j = 0; j < mNumCols; ++j) {
			// Calculate current position
			const double xPos = mXllCorner + i*mCellSize*cos(M_PI/2.f+angRad) + j*mCellSize*cos(angRad);
			const double yPos = mYllCorner + i*mCellSize*sin(M_PI/2.f-angRad) + j*mCellSize*sin(angRad);

			// Initialise IDW variables
			//double weightTotal = 0.;
			//double weight = 0.;
			double elev = 0.;

			//// Loop over search area
			//for (unsigned int iSearch = 0; iSearch < this->mNumRows; ++iSearch) {
				//for (unsigned int jSearch = 0; jSearch < this->mNumCols; ++jSearch) {
					//// Get known point position and distance
					//const double xPosTmp = this->mPoints[iSearch][jSearch].x;
					//const double yPosTmp = this->mPoints[iSearch][jSearch].y;
					//const double elevTmp = this->mPoints[iSearch][jSearch].z;
					//const double distance = sqrt(pow((xPos-xPosTmp),2.) + pow((yPos-yPosTmp),2.));

					//// Update weights and elevation
					//weight = 1. / pow(distance,rGlobalArgs.power());
					//weightTotal += weight;
					//elev += weight * elevTmp;
				//}
			//}

			//// Calculate final elevation
			//elev /= weightTotal;

			// Store point in vector
			Point3d point(xPos, yPos, elev);
			points.push_back(point);
		}
	}

	// Replace old DEM with interpolated values
	mPoints = points;
}

void DEM::test() {
	alglib::rbfmodel model;
	alglib::rbfcreate(2, 1, model);
	alglib::real_2d_array xy = "[[-1,0,2],[1,0,3]]";
	alglib::rbfsetpoints(model, xy);
	//alglib::rbfsetalgoqnn(model);
	alglib::rbfsetalgomultilayer(model, 5.0, 6, 1.0e-3);
	alglib::rbfreport report;
	alglib::rbfbuildmodel(model, report);
	double v = rbfcalc2(model, 0.0, 0.0);
    printf("%.2f\n", double(v));
}

Vertices DEM::getVertices() const {
	// Initialise vertices container with DEM lower-left corner
	Vertices vertices(5);
	vertices.x[0] = mXllCorner;
	vertices.y[0] = mYllCorner;

	// Convert angle to radians
	const float angRad = mAngle * M_PI/180.f;

	// Determine remaining vertices, moving clockwise
	vertices.x[1] = mXllCorner + mYLength*cos(M_PI/2.f+angRad);
	vertices.y[1] = mYllCorner + mYLength*sin(M_PI/2.f-angRad);

	vertices.x[2] = mXllCorner + mYLength*cos(M_PI/2.f+angRad) + mXLength*cos(angRad);
	vertices.y[2] = mYllCorner + mYLength*sin(M_PI/2.f-angRad) + mXLength*sin(angRad);

	vertices.x[3] = mXllCorner + mXLength*cos(angRad);
	vertices.y[3] = mYllCorner + mXLength*sin(angRad);

	// Close the polygon and return
	vertices.x[4] = mXllCorner;
	vertices.y[4] = mYllCorner;
	return vertices;
}

bool pointInPoly(const Vertices &rVertices, const Point3d &rPoint) {
	bool inPoly = false;

	return inPoly;
}

std::vector<Point3d> DEM::getSearchArea(const unsigned int nBufferCells) {
	// Get current DEM vertices
	Vertices vertices = this->getVertices();

	// Expand vertices to include buffer room
	const double bufferDist = nBufferCells * mCellSize;
	vertices.expand(bufferDist, mAngle);

	// Loop through original DEM and select only those points within buffered area
	std::vector<Point3d> searchArea;
	for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		if (pointInPoly(vertices, *it)) {
			searchArea.push_back(*it);
		}
	}

	return searchArea;
}


std::string DEM::summary() const {
	// Ouput DEM stats
	std::stringstream ss;
	ss	<< "ncols\t\t" << mNumCols
		<< "\nnrows\t\t" << mNumRows
		<< "\nxllcorner\t" << mXllCorner
		<< "\nyllcorner\t" << mYllCorner
		<< "\ncellsize\t" << mCellSize
		<< "\nNODATA_value\t" << mNoData << "\n";

	std::string stats = ss.str();
	return stats;
}

void DEM::outputCsv(std::string filename) {
	// Open output file
	filename = "out/" + filename + ".csv";
	std::ofstream outFile(filename.c_str());

	// Write header
	outFile << "\"X\",\"Y\",\"Z\"\n";
	outFile.setf(std::ios::fixed,std::ios::floatfield);
	outFile.precision(2);

	// Output elevations
	for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		outFile	<< it->x << ","
				<< it->y << ","
				<< it->z << "\n";
	}
}

void DEM::outputDivast(std::string filename) {
	// Open output file
	filename = "out/" + filename + ".dat";
	std::ofstream outFile(filename.c_str());

	// Output elevations
}

void DEM::outputEsriGrid(std::string filename) {
	// Open output file
	filename = "out/" + filename + ".asc";
	std::ofstream outFile(filename.c_str());

	// Write header
	outFile << this->summary();

	// Output elevations
	unsigned int col = 0;
	for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		outFile.width(5);
		outFile << std::left << it->z << "\t";
		col++;

		// Start new row
		if (col == mNumCols) {
			outFile << "\n";
			col = 0;
		}
	}
}

void DEM::outputEsriShape(std::string filename) {
	// Open output shapefile
	filename = "out/" + filename + "_Extent";
	SHPHandle hSHP = SHPCreate(filename.c_str(), SHPT_POLYGON);

	// Create shapefile object from DEM vertices
	Vertices vertices = this->getVertices();
	//vertices.expand(50.0, mAngle);
    SHPObject *pSHPObj = SHPCreateSimpleObject(SHPT_POLYGON, 5, vertices.x, vertices.y, NULL);

	// Write shapefile object to file and clean up
	SHPWriteObject(hSHP, -1, pSHPObj);
	SHPDestroyObject(pSHPObj);
	SHPClose(hSHP);

	// Open output xbase file
	filename = filename + ".dbf";
	DBFHandle hDBF = DBFCreate(filename.c_str());

	// Add fields to xbase file
	const unsigned int fieldWidth = 10;
	const unsigned int fieldDecimals = 0;
	DBFAddField(hDBF, "id", FTInteger, fieldWidth, fieldDecimals);

	// Write NULL and clean up
	DBFWriteNULLAttribute(hDBF, 0, 0);
	DBFClose(hDBF);
}
