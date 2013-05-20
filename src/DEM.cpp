#include "DEM.h"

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

	// Allocate point array
	mPoints = std::vector< std::vector<Cartesian> >(mNumRows, std::vector<Cartesian>(mNumCols));

	// Read elevations
	for (unsigned int i = 0; i < mNumRows; i++) {
		// Get line
		std::string line;
		getline(inpFile, line);
		std::istringstream iss(line);

		// Read in values from line
		for (unsigned int j = 0; j < mNumCols; j++) {
			// Store point in vector
			mPoints[i][j].x = mXllCorner + j*mCellSize;
			mPoints[i][j].y = mYllCorner + (mNumRows-1-i)*mCellSize;
			iss >> mPoints[i][j].z;
		}
	}
}

DEM DEM::interp(const GlobalArgs &rGlobalArgs) {
	// Determine corner points (moving clockwise from lower-left corner)
	float length = rGlobalArgs.xLength();
	float width = rGlobalArgs.yWidth();
	float angle = rGlobalArgs.angle();

	float xA = rGlobalArgs.xllCorner();
	float yA = rGlobalArgs.yllCorner();

	float xB = xA - width*sin(angle);
	float yB = yA + width*cos(angle);

	float xC = xB + length*cos(angle);
	float yC = yB + length*sin(angle);

	float xD = xA + length*cos(angle);
	float yD = yA + length*sin(angle);

	DEM interp;

	return interp;
}

std::string DEM::summary() const {
	// Ouput DEM stats
	std::stringstream ss;
	ss	<< "ncols\t\t" << mNumCols
		<< "\nnrows\t\t" << mNumCols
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

	// Output elevations
	for (unsigned int i = 0; i < mNumRows; i++) {
		for (unsigned int j = 0; j < mNumCols; j++) {
			outFile	<< mPoints[i][j].x << ","
					<< mPoints[i][j].y << ","
					<< mPoints[i][j].z << "\n";
		}
	}
}

void DEM::outputDivast(std::string filename) {
	// Open output file
	filename = "out/" + filename + ".dat";
	std::ofstream outFile(filename.c_str());

	// Output elevations
}

void DEM::outputEsri(std::string filename) {
	// Open output file
	filename = "out/" + filename + ".asc";
	std::ofstream outFile(filename.c_str());

	// Write header
	outFile << this->summary();

	// Output elevations
	for (unsigned int i = 0; i < mNumRows; i++) {
		for (unsigned int j = 0; j < mNumCols; j++) {
			outFile.width(5);
			outFile << std::left << mPoints[i][j].z << "\t";
		}
		outFile << "\n";
	}
}
