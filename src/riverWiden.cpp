#include "header.h"

// Check if point has already been included in the river path
bool pointUsed( Vector2D point, list< Vector2D >& river )
{
	list< Vector2D >::iterator it;

	for( it = river.begin(); it != river.end(); it++ )
	{
		if( it->x == point.x && it->y == point.y )
			return true;
	}

	return false;
}

// Increase the width of the river to 3 cells (6m)
void riverWiden(	double WATER_DEPTH, vector< vector< double > >& data, vector< vector< double > >& waterElev,
					list< Vector2D >& river )
{
	// Iterator for current point
	list< Vector2D >::iterator itCurr;

	// Iterator for previous point
	list< Vector2D >::iterator itPrev;

	// Loop over river path and widen river by 1 cell
	for( itCurr = river.begin(); itCurr != river.end(); itCurr++ )
	{
		// Update iterators
		if( itCurr == river.begin() )
			itCurr++;

		itPrev = itCurr;
		itPrev--;

		// Get previous and current point locations
		Vector2D prev( itPrev->x, itPrev->y );
		Vector2D curr( itCurr->x, itCurr->y );

		// Determine vector from previous to current point
		Vector2D a = curr - prev;

		// Calculate points perpendicular to previous point
		Vector2D perp1;
		Vector2D perp2;

		if( a.x == 0 && abs(a.y) == 1 )
		{
			perp1.set( prev.x-1, prev.y );
			perp2.set( prev.x+1, prev.y );
		}
		else if( abs(a.x) == 1 && a.y == 0 )
		{
			perp1.set( prev.x, prev.y-1 );
			perp2.set( prev.x, prev.y+1 );
		}

		// Add points to river (check points aren't already included in river)
		if( !pointUsed(perp1, river) )
		{
			// Add point to river
			river.insert( itPrev, perp1 );

			// Lower elevation in DEM
			data[perp1.y][perp1.x] = data[itPrev->y][itPrev->x];

			// Fill river with 1m of water
			waterElev[perp1.y][perp1.x] = data[perp1.y][perp1.x] + WATER_DEPTH;
		}

		if( !pointUsed(perp2, river) )
		{
			// Add point to river
			river.insert( itCurr, perp2 );

			// Lower elevation in DEM
			data[perp2.y][perp2.x] = data[itPrev->y][itPrev->x];

			// Fill river with 1m of water
			waterElev[perp2.y][perp2.x] = data[perp2.y][perp2.x] + WATER_DEPTH;
		}


		// Widen last river point
		list< Vector2D >::iterator itEnd = river.end();
		itEnd--;

		if( itCurr == itEnd )
		{
			// Get perpendicular points
			if( a.x == 0 && abs(a.y) == 1 )
			{
				perp1.set( curr.x-1, curr.y );
				perp2.set( curr.x+1, curr.y );
			}
			else if( abs(a.x) == 1 && a.y == 0 )
			{
				perp1.set( curr.x, curr.y-1 );
				perp2.set( curr.x, curr.y+1 );
			}

			// Add points to river (check points aren't already included in river)
			if( !pointUsed(perp1, river) )
			{
				// Add point to river
				river.insert( itCurr, perp1 );

				// Lower elevation in DEM
				data[perp1.y][perp1.x] = data[itCurr->y][itCurr->x];

				// Fill river with 1m of water
				waterElev[perp1.y][perp1.x] = data[perp1.y][perp1.x] + WATER_DEPTH;
			}

			if( !pointUsed(perp2, river) )
			{
				// Add point to river
				river.insert( itCurr, perp2 );

				// Lower elevation in DEM
				data[perp2.y][perp2.x] = data[itCurr->y][itCurr->x];

				// Fill river with 1m of water
				waterElev[perp2.y][perp2.x] = data[perp2.y][perp2.x] + WATER_DEPTH;
			}
		}
	}
}
