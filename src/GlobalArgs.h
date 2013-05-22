#ifndef GLOBALARGS_H_
#define GLOBALARGS_H_

#include <unistd.h>
#include <getopt.h>
#include <string>
#include <iostream>
#include <sstream>
#include <cstdlib>

#define PI 3.14159265

class GlobalArgs {
	std::string mInputFile;
	std::string mOutputFile;
	double mXllCorner;
	double mYllCorner;
	double mXLength;
	double mYLength;
	float mAngle;
	float mRes;
	float mPower;
public:
	// Constructors
	GlobalArgs() :
		mInputFile("/home/peet/Documents/Data/Wigborough/Data/WB_DTM.asc"),
		mOutputFile("WB_DTM_Interp"),
		mXllCorner(0.0),
		mYllCorner(0.0),
		mXLength(0.0),
		mYLength(0.0),
		mAngle(0.0f),
		mRes(0.0f),
		mPower(0.0f) {
	}

	// Mutators
	void setGlobalArgs(const int, char**);

	// Accessors
	std::string inputFile() const {return mInputFile;}
	std::string outputFile() const {return mOutputFile;}
	double xllCorner() const {return mXllCorner;}
	double yllCorner() const {return mYllCorner;}
	double xLength() const {return mXLength;}
	double yLength() const {return mYLength;}
	float angle() const {return mAngle;}
	float res() const {return mRes;}
	float power() const {return mPower;}

	// Operations
	void displayHelp(char**);
	std::string summary() const;
};

#endif /* GLOBALARGS_H_ */
