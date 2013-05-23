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

	// Display DEM statistics
	std::cout << "Original DEM statistics:\n" << dem.summary();

	// Interpolate new DEM
	std::cout << "\nInterpolating new DEM with:\n" << global_args.summary() << "\n";
	DEM interp = dem.interp(global_args);

	// Display new DEM statistics
	std::cout << "New DEM statistics:\n" << interp.summary();

	// Sort new DEM
	std::cout << "\nSorting new DEM by XYZ (ascending)\n";
	interp.sortAscByXYZ();

	// Output interpolated DEM to csv file
	std::cout << "\nOutputting interpolated DEM points to:\nout/" << global_args.outputFile() << ".csv\n";
	interp.outputCsv(global_args.outputFile());

	// Output interpolated DEM to ESRI shp file
	std::cout << "\nOutputting interpolated DEM shapefile to:\nout/" << global_args.outputFile() << "_Extent.shp\n\n";
	interp.outputEsriShape(global_args.outputFile());

	return 0;
}
