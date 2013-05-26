// System includes
#include <iostream>

// Local includes
#include "GlobalArgs.h"
#include "DEM.h"

// TODO: Add exception handling for bad input
// TODO: Make r and numLayer args
// TODO: Run prog through valgrind

// Main program
int main(int argc, char *argv[]) {
	// Initialize class for command line options
	GlobalArgs global_args(argc, argv);

	// Read in DEM from file
	std::cout << "\nReading DEM from:\n" << global_args.InputFilename() << "\n\n";
	DEM dem(global_args.InputFilename());
	dem.OutputCsv("WB_DTM");

	// Display DEM statistics
	std::cout << "Original DEM statistics:\n" << dem.GetSummary();

	// Interpolate new DEM
	std::cout << "\nInterpolating new DEM with:\n" << global_args.Summary() << "\n";
	DEM interp = dem.Interp(global_args);

	// Display new DEM statistics
	std::cout << "New DEM statistics:\n" << interp.GetSummary();

	// Sort new DEM
	std::cout << "\nSorting new DEM by XYZ (ascending)\n";
	interp.SortAscByXYZ();

	// Output interpolated DEM to csv file
	std::cout << "\nOutputting interpolated DEM points to:\nout/" << global_args.OutputFilename() << ".csv\n";
	interp.OutputCsv(global_args.OutputFilename());

	// Output interpolated DEM to ESRI shape file
	std::cout << "\nOutputting interpolated DEM shapefile to:\nout/" << global_args.OutputFilename() << "_Extent.shp\n\n";
	interp.OutputEsriShape(global_args.OutputFilename());

	return 0;
}
