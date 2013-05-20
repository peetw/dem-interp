#include "header.h"

// Find lowest and highest elevations
void minMaxElev( unsigned int NUM_ROWS, unsigned int NUM_COLS, vector < vector < double > >& data )
{
	unsigned int minX = 0, minY = 0;
	unsigned int maxX = 0, maxY = 0;
	double minElev = 9999.0, maxElev = 0.0;

	for( unsigned int i = 0; i < NUM_ROWS; i++ )
		for( unsigned int j = 0; j < NUM_COLS; j++ )
		{
			double h = data[i][j];

//			if( h > 1000.0 )
//			{
//				h = h / 1000.0;
//			}

			if( h > 0.0 && h < minElev )
			{
				minElev = h;
				minX = i;
				minY = j;
			}

			if( h > 0.0 && h > maxElev )
			{
				maxElev = h;
				maxX = i;
				maxY = j;
			}
		}

	cout << "Min Elevation (m): " << minElev << " i: " << minX << " j: " << minY << "\n";
	cout << "Max Elevation (m): " << maxElev << " i: " << maxX << " j: " << maxY << "\n\n";
}
