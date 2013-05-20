#include "header.h"

// Output river
void outputRiver(	unsigned int NUM_ROWS, unsigned int EASTINGS, unsigned int NORTHINGS,
					vector< vector< double > >& data, vector< Vector2D >& river )
{
	// Open output file
	ofstream ofile4;
	ofile4.open( "River/River.dat" );

	for( vector< Vector2D >::iterator it = river.begin(); it < river.end(); it++ )
	{
		unsigned int i = it->y;
		unsigned int j = it->x;

		unsigned int x = j*2 + EASTINGS;
		unsigned int y = (NUM_ROWS - i)*2 + NORTHINGS;

		double z = data[i][j];

		ofile4 << left << x << "\t" << y << "\t" << z << "\n\n";
	}

	ofile4.close();
}
