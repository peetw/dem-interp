#ifndef GLOBALARGS_H_
#define GLOBALARGS_H_

// Forward declarations

// System includes
#include <string>

// Local includes

// Class declaration
class GlobalArgs {
public:
	// Constructors
	GlobalArgs() :
		mInputFile(""),
		mOutputFile(""),
		mXllCorner(0.),
		mYllCorner(0.),
		mXLength(0.),
		mYLength(0.),
		mAngle(90.f),
		mCellSize(0.f),
		mNumBuffCells(0) {
	}
	GlobalArgs(const int, char**);

	// Mutators
	void SetGlobalArgs(const int, char**);

	// Accessors
	void DisplayHelp(char**) const;
	const bool IsBadArgs() const;
	const std::string Summary() const;
	const std::string InputFilename() const {return mInputFile;}
	const std::string OutputFilename() const {return mOutputFile;}
	const double XllCorner() const {return mXllCorner;}
	const double YllCorner() const {return mYllCorner;}
	const double XLength() const {return mXLength;}
	const double YLength() const {return mYLength;}
	const float Angle() const {return mAngle;}
	const float CellSize() const {return mCellSize;}
	const unsigned int NumBuffCells() const {return mNumBuffCells;}
private:
	std::string mInputFile;
	std::string mOutputFile;
	double mXllCorner;
	double mYllCorner;
	double mXLength;
	double mYLength;
	float mAngle;
	float mCellSize;
	unsigned int mNumBuffCells;
};

#endif /* GLOBALARGS_H_ */
