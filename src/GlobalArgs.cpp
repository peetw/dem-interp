#include "GlobalArgs.h"


void GlobalArgs::displayHelp(char *argv[])
{
	std::cout	<< "\nUsage: " << argv[0] << " [OPTIONS]\n\n"
				<< "OPTIONS:\n"
				<< "  -i, --input=\n\tGIS file in ESRI grid format\n"
				<< "  -o, --output=\n\tOutput file (without extension)\n"
				<< "  -x, --x-ll=\n\tLower-left corner of new DEM\n"
				<< "  -y, --y-ll=\n\tLower-left corner of new DEM\n"
				<< "  -l, --x-length=\n\tLength of new DEM in m\n"
				<< "  -w, --y-width=\n\tWidth of new DEM in m\n"
				<< "  -a, --angle=\n\tRotation angle of new DEM\n"
				<< "  -d, --density=\n\tDensity of new DEM in m\n"
				<< "  -p, --power=\n\tPower to use in IDW interpolation\n"
				<< "  -h, --help\n\tDisplay this message\n\n\n";
	exit(EXIT_SUCCESS);
}

void GlobalArgs::setGlobalArgs(const int argc, char *argv[]) {
	// Command line options
	const struct option longOpts[] = {
		{"help",     no_argument,       NULL, 'h'},
		{"input",    required_argument, NULL, 'i'},
		{"output",   required_argument, NULL, 'o'},
		{"x-ll",     required_argument, NULL, 'x'},
		{"y-ll",     required_argument, NULL, 'y'},
		{"x-length", required_argument, NULL, 'l'},
		{"y-width",  required_argument, NULL, 'w'},
		{"angle",    required_argument, NULL, 'a'},
		{"density",  required_argument, NULL, 'd'},
		{"power",    required_argument, NULL, 'p'},
		{0,0,0,0},
	};

	// Control params
	int opt = 0;
	int long_index = 0;
	const char *p_opt_string = "i:o:x:y:l:w:a:d:p:h?";

	// Process the arguments with getopt_long(), then populate globalArgs
	opt = getopt_long( argc, argv, p_opt_string, longOpts, &long_index );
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
				mYWidth = atof(optarg);
				break;
			case 'a':
				mAngle = atof(optarg);
				break;
			case 'd':
				mDensity = atof(optarg);
				break;
			case 'p':
				mPower = atof(optarg);
				break;
			case 'h':	// Fall-through is intentional
			case '?':
				displayHelp(argv);
				break;
		}
		opt = getopt_long(argc, argv, p_opt_string, longOpts, &long_index);
	}

	// Check that all required arguments have been supplied
	bool args_bad = false;

	if (mXLength == 0.0f || mYWidth == 0.0f || mDensity == 0.0f || mPower == 0.0f)
		args_bad = true;

	if (args_bad)
		displayHelp(argv);
}

std::string GlobalArgs::summary() const {
	// Ouput summary of command line options
	std::stringstream ss;
	ss	<< "xllcorner\t" << mXllCorner
		<< "\nyllcorner\t" << mYllCorner
		<< "\nlength\t\t" << mXLength << " m"
		<< "\nwidth\t\t" << mYWidth << " m"
		<< "\nangle\t\t" << mAngle << " deg"
		<< "\ndensity\t\t" << mDensity
		<< "\nnumpoints\t" << (mXLength*mYWidth)/(mDensity*mDensity) << "\n";

	std::string summary = ss.str();
	return summary;
}
