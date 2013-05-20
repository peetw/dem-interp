#include "GlobalArgs.h"
#include "DEM.h"

int main(int argc, char *argv[]) {
	// Initialize class for command line options
	GlobalArgs global_args;

	// Parse command line options
	global_args.setGlobalArgs(argc, argv);

	// Read in DEM from file
	std::cout << "\nReading DEM from:\n" << global_args.inputFile() << "\n\n";
	DEM dem(global_args.inputFile());

	// Output DEM statistics
	std::cout << "DEM statistics:\n" << dem.summary();

	// Interpolate new DEM
	std::cout << "\nInterpolating new DEM with:\n" << global_args.summary() << "\n";
	DEM interp = dem.interp(global_args);

	// Output interpolated DEM
	std::cout << "Outputting interpolated DEM to:\nout/" << global_args.outputFile() << "\n\n";
	interp.outputCsv(global_args.outputFile());

	return 0;
}
