#include "header.h"

// Output data for plotting in gnuplot
void outputGnuplot( char* FILE_NAME, unsigned int NUM_ROWS, unsigned int NUM_COLS,
					unsigned int EASTINGS, unsigned int NORTHINGS, vector < vector < double > >& data )
{
	string sFilename = FILE_NAME;
	sFilename.replace( sFilename.end()-4, sFilename.end()+4, "_Processed.dat" );

	ofstream ofile1;
	ofile1.open( sFilename.c_str() );
	ofile1.precision(5);

	ofile1 << "# EASTINGS (m), NORTHINGS (m), Elevation (m)\n";

	for( int i = NUM_ROWS-1; i >= 0; i-- )
	{
		unsigned int y = NORTHINGS + (NUM_ROWS-1-i)*2;

		for( unsigned int j = 0; j < NUM_COLS; j++ )
		{
			unsigned int x = EASTINGS + j*2;

			double h = data[i][j];

			ofile1 << left << setw(4) << x << "\t" << setw(4) << y << "\t" << setw(4) << h << "\n";
		}
		ofile1 << "\n";
	}
	ofile1.close();
}
