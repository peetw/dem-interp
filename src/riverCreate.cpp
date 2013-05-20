#include "header.h"

void riverCreate(	bool mainRiver, double WATER_DEPTH, vector< vector< double > >& data, vector< vector< double > >& waterElev,
					list< Vector2D >& river )
{
	// Create variables
	unsigned int DX = 2;
	double riverLen = 0.0;
	double bedOffset = 3.0;

	// Iterator for current point
	list< Vector2D >::iterator itCurr;

	// Loop over river path and get total travelled distance
	for( itCurr = river.begin(); itCurr != river.end(); itCurr++ )
	{
		// Update iterator
		if( itCurr == river.begin() )
			itCurr++;

		// Iterator for previous point
		list< Vector2D >::iterator itPrev = itCurr;
		itPrev--;

		// Get previous and current point locations
		Vector2D prev( itPrev->x, itPrev->y );
		Vector2D curr( itCurr->x, itCurr->y );

		// Determine vector from previous to current point
		Vector2D a = curr - prev;

		// If points are adjacent; increase river length
		if( (a.x == 0 && abs(a.y) == 1) || (abs(a.x) == 1 && a.y == 0) )
		{
			riverLen += DX;
		}
		else
		{
			cout << "\nERROR - POINTS NOT ADJACENT\n\n";
			exit(0);
		}
	}

	// Iterators for first and last points
	list< Vector2D >::iterator itStart = river.begin();
	list< Vector2D >::iterator itEnd = river.end();
	itEnd--;

	// Calculate river slope using first and last point
	unsigned int iStart = itStart->y;
	unsigned int jStart = itStart->x;

	unsigned int iEnd = itEnd->y;
	unsigned int jEnd = itEnd->x;

	double hStart = data[iStart][jStart];
	double hEnd;

	if( mainRiver )
		hEnd = data[iEnd][jEnd];
	else
		hEnd = data[iEnd][jEnd] + bedOffset;

	double slope = (hStart - hEnd) / riverLen;

	// Lower height of starting point to bed height
	data[iStart][jStart] -= bedOffset;

	// Fill starting point with 1m of water
	waterElev[iStart][jStart] = data[iStart][jStart] + WATER_DEPTH;

	// Loop over points and lower bed height
	for( itCurr = river.begin(); itCurr != river.end(); itCurr++ )
	{
		// Update iterator
		if( itCurr == river.begin() )
			itCurr++;

		// Iterator for previous point
		list< Vector2D >::iterator itPrev = itCurr;
		itPrev--;

		// Calculate new height based on bed slope
		unsigned int iCurr = itCurr->y;
		unsigned int jCurr = itCurr->x;

		unsigned int iPrev = itPrev->y;
		unsigned int jPrev = itPrev->x;

		data[iCurr][jCurr] = data[iPrev][jPrev] - DX*slope;

		// Fill river with preset amount of water
		waterElev[iCurr][jCurr] = data[iCurr][jCurr] + WATER_DEPTH;
	}
}
