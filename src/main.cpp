// System includes
#include <exception>
#include <iostream>

// Third party includes

// Project includes
#include "DEM.h"
#include "GlobalArgs.h"

// Main program
int main(int argc, char *argv[]) {
	// Catch any run-time exceptions
	try {
		// Parse command line options
		GlobalArgs global_args(argc, argv);

		// Read in DEM from file
		DEM dem(global_args);

		// Interpolate new DEM using specified options
		DEM interp = dem.Interp(global_args);

		// Sort new DEM by X co-ordinates
		interp.SortAscByXYZ();

		// Output interpolated DEM to csv file
		interp.OutputCsv(global_args);

		// Output interpolated DEM to DIVAST X/Y files
		interp.OutputDivast(global_args);

		// Output interpolated DEM to ESRI shape file
		interp.OutputEsriShape(global_args);
	} catch (std::exception& e) {
		std::cout << "\n\nERROR:\t" << e.what() << "\n\n";
	}
	return 0;
}
