#include "header.h"


// Check if point has already been included in the river path
bool pointUsed( unsigned int x, unsigned int y, list< Vector2D >& river )
{
	list< Vector2D >::iterator it;

	for( it = river.begin(); it != river.end(); it++ )
	{
		if( it->x == x && it->y == y )
			return true;
	}

	return false;
}


// Determine river path using lowest elevation, restricted by distance and angle from previous cell
void riverPath( unsigned int NUM_ROWS, unsigned int NUM_COLS, string RIVER_DIR, unsigned int RIVER_X,
				unsigned int RIVER_Y, unsigned int DX, unsigned int DY, double ANG_LIM, unsigned int N_REP,
				vector< vector< double > >& data, list< Vector2D >& river )
{
	unsigned int iPrev = RIVER_Y;
	unsigned int jPrev = RIVER_X;

	unsigned int iCur = iPrev;
	unsigned int jCur = jPrev;

	if( RIVER_DIR == "N" )
		iCur -= 1;
	else if( RIVER_DIR == "S" )
		iCur += 1;
	else if( RIVER_DIR == "E" )
		jCur += 1;
	else if( RIVER_DIR == "W" )
		jCur -= 1;
	else
	{
		cout << "\nERROR - INCORRECT 'RIVER_DIR' PARAMETER\n";
		exit(0);
	}

	Vector2D prev( jPrev, iPrev );
	Vector2D current( jCur, iCur );

	river.push_back( prev );
	river.push_back( current );

	// Loop
	for( unsigned int n = 0; n < N_REP; n++ )
	{
		Vector2D a = current - prev;

		int iMin = iCur - DY;
		int iMax = iCur + DY;

		if( iMin < 0 )
		{
			iMin = 0;
			iMax = DY;
		}

		if( iMax > NUM_ROWS )
		{
			iMin = NUM_ROWS - DY;
			iMax = NUM_ROWS;
		}

		int jMin = jCur - DX;
		int jMax = jCur + DX;

		if( jMin < 0 )
		{
			jMin = 0;
			jMax = DX;
		}

		if( jMax > NUM_COLS )
		{
			jMin = NUM_COLS - DX;
			jMax = NUM_COLS;
		}


		// Loop over cells within range and find min elev
		double minElev = 999999.0;
		unsigned int iNext;
		unsigned int jNext;

		for( unsigned int i = iMin; i < iMax; i++ )
		{
			for( unsigned int j = jMin; j < jMax; j++ )
			{
				if( !pointUsed(j, i, river) )
				{
					Vector2D next( j, i );
					Vector2D b = next - current;
					double angle = calcAngle( a, b );

					double h = data[i][j];

					if( angle <= ANG_LIM && h < minElev )
					{
						minElev = h;
						iNext = i;
						jNext = j;
					}
				}
			}
		}

		iPrev = iCur;
		jPrev = jCur;

		iCur = iNext;
		jCur = jNext;

		prev.set( jPrev, iPrev );
		current.set( jCur, iCur );

		river.push_back( current );
	}
}







	// OUTPUT CELLS WHICH HAVE HEIGHT GRADIENT GREATER THAN LIM

//	double lim = 1000.0;
//
//	for( unsigned int i = 1; i < NUM_ROWS-1; i++ )
//	{
//		unsigned int y = NORTHINGS + (NUM_ROWS-i)*2;
//
//		vector<Point> points;
//
//		for( unsigned int j = 1; j < NUM_COLS-1; j++ )
//		{
//			unsigned int x = EASTINGS + j*2;
//
//			double h = data[i][j];
//
//			double A = fabs( h - data[i][j-1] );
//			double B = fabs( h - data[i-1][j] );
//			double C = fabs( h - data[i][j+1] );
//			double D = fabs( h - data[i+1][j] );
//
//			if( A > lim || B > lim || C > lim || D > lim )
////			ofile4 << left << setw(4) << x << "\t" << setw(4) << y << "\t" << setw(4) << h / 1000.0 << "\n";
//			{
//				Point min;
//				min.x = x;
//				min.y = y;
//				min.z = h;
//				points.push_back( min );
//			}
//		}
//	}
