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

	// Read elevations
	for (unsigned int i = 0; i < mNumRows; i++) {
		// Get line
		std::string line;
		getline(inpFile, line);
		std::istringstream iss(line);

		// Read in values from line
		for (unsigned int j = 0; j < mNumCols; j++) {
			// Store point in vector
			Point3d point;
			point.x = mXllCorner + j*mCellSize;
			point.y = mYllCorner + (mNumRows-1-i)*mCellSize;
			iss >> point.z;
			mPoints.push_back(point);
		}
	}
}

bool compareAscXYZ(const Point3d &lhs, const Point3d &rhs) {
	if (lhs.x != rhs.x)
		return lhs.x < rhs.x;

	if (lhs.y != rhs.y)
		return lhs.y < rhs.y;

	return lhs.z < rhs.z;
}

bool compareDescXYZ(const Point3d &lhs, const Point3d &rhs) {
	if (lhs.x != rhs.x)
		return lhs.x > rhs.x;

	if (lhs.y != rhs.y)
		return lhs.y > rhs.y;

	return lhs.z > rhs.z;
}

void DEM::sortAscByXYZ() {
	std::sort(mPoints.begin(), mPoints.end(), compareAscXYZ);
}

void DEM::sortDescByXYZ() {
	std::sort(mPoints.begin(), mPoints.end(), compareDescXYZ);
}

DEM DEM::interp(const GlobalArgs &rGlobalArgs) {
	// Calculate new DEM params
	const float noData = this->mNoData;
	const float angRad = rGlobalArgs.angle() * PI/180.;
	const float cellSize = rGlobalArgs.res();
	const double xllCorner = rGlobalArgs.xllCorner();
	const double yllCorner = rGlobalArgs.yllCorner();
	const unsigned int numCols = rGlobalArgs.xLength() / cellSize;
	const unsigned int numRows = rGlobalArgs.yLength() / cellSize;

	// Initialise new DEM
	DEM interp(numCols, numRows, xllCorner, yllCorner, cellSize, noData);

	// Loop over each point and interpolate elevation
	for (unsigned int i = 0; i < numRows; i++) {
		for (unsigned int j = 0; j < numCols; j++) {
			// Calculate current position
			const double xPos = xllCorner + i*cellSize*cos(PI/2.+angRad) + j*cellSize*cos(angRad);
			const double yPos = yllCorner + i*cellSize*sin(PI/2.-angRad) + j*cellSize*sin(angRad);

			// Initialise IDW variables
			//double weightTotal = 0.;
			//double weight = 0.;
			double elev = 0.;

			//// Loop over search area
			//for (unsigned int iSearch = 0; iSearch < this->mNumRows; iSearch++) {
				//for (unsigned int jSearch = 0; jSearch < this->mNumCols; jSearch++) {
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
			interp.mPoints.push_back(point);
		}
	}

	// Return new DEM
	return interp;
}

Vertices DEM::getVertices(const unsigned int nVertices) const {
	// Initialise vertices container with DEM lower-left corner
	Vertices vertices(nVertices);
	vertices.x[0] = mXllCorner;
	vertices.y[0] = mYllCorner;

	// Initialise min / max positions
	double xMin = mXllCorner;
	double xMax = mXllCorner;
	double yMax = mYllCorner;

	for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		// Get current position
		double xPos = it->x;
		double yPos = it->y;

		// Determine corners
		if (xPos < xMin) {
			xMin = xPos;
			vertices.x[1] = xPos;
			vertices.y[1] = yPos;
		}
		if (yPos > yMax) {
			yMax = yPos;
			vertices.x[2] = xPos;
			vertices.y[2] = yPos;
		}
		if (xPos > xMax) {
			xMax = xPos;
			vertices.x[3] = xPos;
			vertices.y[3] = yPos;
		}
	}

	// Close the polygon and return
	vertices.x[4] = mXllCorner;
	vertices.y[4] = mYllCorner;
	return vertices;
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
	const unsigned int nVertices = 5;
	const Vertices vertices = this->getVertices(nVertices);
    SHPObject *pSHPObj = SHPCreateSimpleObject(SHPT_POLYGON, nVertices, vertices.x, vertices.y, NULL);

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
