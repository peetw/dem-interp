#include "header.h"

// Find missing points
void interpMissing( unsigned int NUM_ROWS, unsigned int NUM_COLS, vector< vector< double > >& data )
{
	for( unsigned int i = 0; i < NUM_ROWS; i++ )
		for( unsigned int j = 0; j < NUM_COLS; j++ )
		{
			if( data[i][j] == -9999 && i > 0 && j > 0 )
			{
				if( data[i][j-1] != -9999 )
				{
					float xVal1 = data[i][j-1];
					float yVal1 = data[i-1][j];

					float xVal2 = 0.0, yVal2 = 0.0;

					unsigned int xDistance = 0, yDistance = 0;

					// Find next actual value in x direction
					for( unsigned int x = 1; x < NUM_COLS - j; x++ )
					{
						if( data[i][j+x] != -9999 )
						{
							xVal2 = data[i][j+x];
							xDistance = x;

							x = NUM_COLS;
						}
					}
					// Find next actual value in y direction
					for( unsigned int y = 1; y < NUM_ROWS - i; y++ )
					{
						if( data[i+y][j] != -9999 )
						{
							yVal2 = data[i+y][j];
							yDistance = y;

							y = NUM_ROWS;
						}
					}

					// Interpolate
					float xVal = 0.0;

					if( xVal2 == 0.0 || xDistance == 0 )
					{
						xVal = xVal1;
						xDistance = 1;
					}
					else
					{
						xVal = ( 1.0/xDistance ) * ( xVal1 + (xVal2-xVal1)/(1+xDistance) );
					}

					float yVal = 0.0;

					if( yVal2 == 0.0 || yDistance == 0 )
					{
						yVal = yVal1;
						yDistance = 1;
					}
					else
					{
						yVal = ( 1.0/yDistance ) * ( yVal1 + (yVal2-yVal1)/(1+yDistance) );
					}

					data[i][j] = ( xVal + yVal ) / ( 1.0/xDistance + 1.0/yDistance );
				}
			}
		}
}
