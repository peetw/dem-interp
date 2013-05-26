// System includes
#include <unistd.h>
#include <getopt.h>
#include <cstdlib>
#include <string>
#include <iostream>
#include <sstream>

// Local includes
#include "GlobalArgs.h"

// Constructors
GlobalArgs::GlobalArgs(const int argc, char** argv)
{
	SetGlobalArgs(argc, argv);
}

// Mutators
void GlobalArgs::SetGlobalArgs(const int argc, char** argv)
{
	// Command line options
	const struct option long_opts[] = {
		{"help",      no_argument,       NULL, 'h'},
		{"input",     required_argument, NULL, 'i'},
		{"output",    required_argument, NULL, 'o'},
		{"x-ll",      required_argument, NULL, 'x'},
		{"y-ll",      required_argument, NULL, 'y'},
		{"x-length",  required_argument, NULL, 'l'},
		{"y-length",  required_argument, NULL, 'w'},
		{"angle",     required_argument, NULL, 'a'},
		{"res",       required_argument, NULL, 'r'},
		{"buffcells", required_argument, NULL, 'n'},
		{0,0,0,0}
	};

	// Control params
	int opt = 0;
	int long_index = 0;
	const char* p_opt_string = "i:o:x:y:l:w:a:r:n:h?";

	// Process the arguments with getopt_long(), then populate globalArgs
	opt = getopt_long( argc, argv, p_opt_string, long_opts, &long_index );
	while (opt != -1) {
		switch (opt) {
			case 'i':
				mInputFile = std::string(optarg);
				break;
			case 'o':
				mOutputFile = std::string(optarg);
				break;
			case 'x':
				mXllCorner = atof(optarg);
				break;
			case 'y':
				mYllCorner = atof(optarg);
				break;
			case 'l':
				mXLength = atof(optarg);
				break;
			case 'w':
				mYLength = atof(optarg);
				break;
			case 'a':
				mAngle = atof(optarg);
				break;
			case 'r':
				mCellSize = atof(optarg);
				break;
			case 'n':
				mNumBuffCells = atoi(optarg);
				break;
			case 'h':	// Fall-through is intentional
			case '?':
				DisplayHelp(argv);
				break;
		}
		opt = getopt_long(argc, argv, p_opt_string, long_opts, &long_index);
	}

	// Check that all required arguments have been supplied
	if (IsBadArgs())
		DisplayHelp(argv);
}


// Accessors
void GlobalArgs::DisplayHelp(char** argv) const
{
	std::cout	<< "\nUsage: " << argv[0] << " [OPTIONS]\n\n"
				<< "OPTIONS:\n"
				<< "  -i, --input=\n\tGIS file in ESRI grid format\n"
				<< "  -o, --output=\n\tOutput file (without extension)\n"
				<< "  -x, --x-ll=\n\tLower-left corner of new DEM\n"
				<< "  -y, --y-ll=\n\tLower-left corner of new DEM\n"
				<< "  -l, --x-length=\n\tLength of new DEM in m\n"
				<< "  -w, --y-length=\n\tWidth of new DEM in m\n"
				<< "  -a, --angle=\n\tRotation angle of new DEM\n"
				<< "  -r, --resolution=\n\tGrid size of new DEM in m\n"
				<< "  -n, --buffcells=\n\tNumber of buffer cells to use\n"
				<< "  -h, --help\n\tDisplay this message\n\n\n";
	exit(EXIT_FAILURE);
}

const bool GlobalArgs::IsBadArgs() const
{
	// Check DEM length and interpolation coefficients
	if (mXLength == 0. || mYLength == 0. || mCellSize == 0.f)
		return true;

	return false;
}

const std::string GlobalArgs::Summary() const
{
	// Ouput summary of command line options
	std::stringstream ss;
	ss	<< "xllcorner\t" << mXllCorner
		<< "\nyllcorner\t" << mYllCorner
		<< "\nangle\t\t" << mAngle << " deg"
		<< "\nlength\t\t" << mXLength << " m"
		<< "\nwidth\t\t" << mYLength << " m"
		<< "\nresolution\t" << mCellSize << " m"
		<< "\nbuffercells\t" << mNumBuffCells << "\n";

	return ss.str();
}
