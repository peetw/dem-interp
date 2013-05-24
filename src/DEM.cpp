#include "DEM.h"

// Constructors
 DEM::DEM(const std::string filename) {
	// Check file type
	std::string ext = this->getFileExt(filename);

	// Read in DEM from file
	if (ext == "asc") {
		this->readDemEsri(filename);
	} else if (ext == "csv") {
		this->readDemCsv(filename);
	} else {
		std::cout	<< "\nFiletype not supported. Please specify either:\n"
					<< "ESRI grid *.asc file\n"
					<< "XYZ *.csv file\n";
		exit(EXIT_FAILURE);
	}
}

// Mutators
void DEM::readDemEsri(const std::string filename) {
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

	// Find DEM vertices
	this->setVertices();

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

void DEM::readDemCsv(const std::string filename) {
	// Open file
	std::ifstream inpFile(filename.c_str());

	// Check file
	if (!inpFile.is_open()) {
		std::cout << "\nUnable to open input file " << filename << "\n";
		exit(EXIT_FAILURE);
	}

	// Read header
	std::string line;
	getline(inpFile, line);

	// Read each line and assign data
	while (getline(inpFile, line)) {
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
	this->setVertices();
}

void DEM::setVertices() {
	// Initialise vertices container with DEM lower-left corner
	std::vector<Point3d> vertices;
	Point3d point;
	point.x = mXllCorner;
	point.y = mYllCorner;
	vertices.push_back(point);

	// Convert angle to radians
	const float angRad = mAngle * M_PI/180.f;

	// Determine remaining vertices, moving clockwise
	point.x = mXllCorner + mYLength*cos(M_PI/2.f + angRad);
	point.y = mYllCorner + mYLength*sin(M_PI/2.f - angRad);
	vertices.push_back(point);

	point.x = mXllCorner + mXLength*cos(angRad) + mYLength*cos(M_PI/2.f + angRad);
	point.y = mYllCorner + mXLength*sin(angRad) + mYLength*sin(M_PI/2.f - angRad);
	vertices.push_back(point);

	point.x = mXllCorner + mXLength*cos(angRad);
	point.y = mYllCorner + mXLength*sin(angRad);
	vertices.push_back(point);

	// Close the polygon and return
	point.x = mXllCorner;
	point.y = mYllCorner;
	vertices.push_back(point);
	mVertices = vertices;
}

void DEM::sortAscByXYZ() {
	std::sort(mPoints.begin(), mPoints.end(), Point3d::compareAsc);
}

void DEM::sortDescByXYZ() {
	std::sort(mPoints.begin(), mPoints.end(), Point3d::compareDesc);
}

void DEM::expandVertices(const double bufferDist, const float angle) {
	// Actual distance to move and convert angle to radians
	const double dist = sqrt(2. * pow(bufferDist, 2.));
	const float angRad = (angle + 45.f) * M_PI/180.f;

	// Loop through each vertice and add buffer
	for (unsigned int i = 0; i < 4; ++i) {
		mVertices[i].x += dist*cos(angRad + (2-i)*M_PI/2.f);
		mVertices[i].y += dist*sin(angRad + (2-i)*M_PI/2.f);
	}

	// Close shape
	mVertices[4].x = mVertices[0].x;
	mVertices[4].y = mVertices[0].y;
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

	// Update vertices
	this->setVertices();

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


// Accessors
const std::string DEM::getSummary() const {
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

const std::string DEM::getFileExt(const std::string filename) const {
    if (filename.find_last_of(".") != std::string::npos)
        return filename.substr(filename.find_last_of(".") + 1);
    return "";
}

void DEM::test() const {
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

//const std::vector<Point3d> DEM::getSearchArea(const unsigned int nBufferCells) const {
	//// Get current DEM vertices
	//std::vector<Point3d> vertices = this->getVertices();
	//const unsigned int nVertices = mVertices.size();

	//// Expand vertices to include buffer room
	//const double bufferDist = nBufferCells * mCellSize;
	//this->expandVertices(bufferDist, mAngle);

	//// Loop through original DEM and select only those points within buffered area
	//std::vector<Point3d> searchArea;
	//for (auto it = mPoints.begin(); it != mPoints.end(); ++it) {
		//if (it->pointInPolygon(nVertices, vertices)) {
			//searchArea.push_back(*it);
		//}
	//}

	//return searchArea;
//}

void DEM::outputCsv(std::string filename) const {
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

void DEM::outputDivast(std::string filename) const {
	// Open output file
	filename = "out/" + filename + ".dat";
	std::ofstream outFile(filename.c_str());

	// Output elevations
}

void DEM::outputEsriGrid(std::string filename) const {
	// Open output file
	filename = "out/" + filename + ".asc";
	std::ofstream outFile(filename.c_str());

	// Write header
	outFile << this->getSummary();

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

void DEM::outputEsriShape(std::string filename) const {
	// Open output shapefile
	filename = "out/" + filename + "_Extent";
	SHPHandle hSHP = SHPCreate(filename.c_str(), SHPT_POLYGON);

	// Store DEM vertices in arrays
	const unsigned int nVertices = mVertices.size();
	double xVertices[nVertices];
	double yVertices[nVertices];
	for (unsigned int i = 0; i < nVertices; ++i) {
		xVertices[i] = mVertices[i].x;
		yVertices[i] = mVertices[i].y;
	}

	// Create shapefile object from DEM vertices
    SHPObject *pSHPObj = SHPCreateSimpleObject(SHPT_POLYGON, nVertices, xVertices, yVertices, NULL);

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
