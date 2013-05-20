#ifndef GLOBALARGS_H_
#define GLOBALARGS_H_

#include <unistd.h>
#include <getopt.h>
#include <string>
#include <iostream>
#include <sstream>
#include <cstdlib>

class GlobalArgs {
	std::string mInputFile;
	std::string mOutputFile;
	float mXllCorner;
	float mYllCorner;
	float mXLength;
	float mYWidth;
	float mAngle;
	float mDensity;
	float mPower;
public:
	// Constructors
	GlobalArgs() :
		mInputFile("/home/peet/Documents/Data/Wigborough/Data/WB_DTM.asc"),
		mOutputFile("WB_DTM_Interp"),
		mXllCorner(0.0f),
		mYllCorner(0.0f),
		mXLength(0.0f),
		mYWidth(0.0f),
		mAngle(0.0f),
		mDensity(0.0f),
		mPower(0.0f) {
	}

	// Mutators
	void setGlobalArgs(const int, char**);

	// Accessors
	std::string inputFile() const {return mInputFile;}
	std::string outputFile() const {return mOutputFile;}
	float xllCorner() const {return mXllCorner;}
	float yllCorner() const {return mYllCorner;}
	float xLength() const {return mXLength;}
	float yWidth() const {return mYWidth;}
	float angle() const {return mAngle;}
	float density() const {return mDensity;}
	float power() const {return mPower;}

	// Operations
	void displayHelp(char**);
	std::string summary() const;
};

#endif /* GLOBALARGS_H_ */
