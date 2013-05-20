#include "header.h"

// Loop over river points and fill in missing points until river is continuous
void riverConnect(	unsigned int NUM_ROWS, unsigned int NUM_COLS, string RIVER_DIR, list< Vector2D >& river )
{
	// Limit for perpendicular distance from point to line
	const unsigned int DX = 2;
	const double DIST_LIM = DX / 2.0;

	// Iterator for current point
	list< Vector2D >::iterator itCurr;

	// Loop over all points that define the river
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

		// If vector is diagonal (45 deg); use vector from prev-1 to prev to determine new previous point
		if( abs(a.x) == abs(a.y) )
		{
			unsigned int newPrevX = prev.x;
			unsigned int newPrevY = prev.y;

			// If first vector is diagonal; use intial river direction
			if( itCurr == river.begin()++ )
			{
				if( RIVER_DIR == "N" )
					newPrevY = prev.y - 1;
				else if( RIVER_DIR == "S" )
					newPrevY = prev.y + 1;
				else if( RIVER_DIR == "E" )
					newPrevX = prev.x + 1;
				else if( RIVER_DIR == "W" )
					newPrevX = prev.x - 1;
			}
			else
			{
				// Iterator for point two points before current point (i.e. prev-1)
				list< Vector2D >::iterator itPrePrev = itPrev;
				itPrePrev--;

				// Get prePrev location
				Vector2D prePrev( itPrePrev->x, itPrePrev->y );

				// Determine vector from prePrev to previous point
				Vector2D b = prev - prePrev;

				// Determine where to add new point
				if( abs(b.x) > abs(b.y) )
				{
					newPrevX = prev.x + (b.x / abs(b.x));
				}
				else
				{
					newPrevY = prev.y + (b.y / abs(b.y));
				}
			}

			// Add new point to the river
			Vector2D newPrev( newPrevX, newPrevY );
			river.insert( itCurr, newPrev );

			// Update iterators so that itPrev points to the new previous point
			itPrev = itCurr;
			itPrev--;

			// Update previous point with new previous point
			prev.set( itPrev->x, itPrev->y );

			// Update vector from previous to current point
			a = curr - prev;
		}

		// Check whether current and previous points are already adjacent
		if( (a.x == 0 && abs(a.y) == 1) || (abs(a.x) == 1 && a.y == 0) )
		{
			// Points are adjacent and can be skipped
		}
		else
		{
			// Determine which direction to search in first
			char searchDir;

			if( abs(a.x) > abs(a.y) )
				searchDir = 'x';
			else
				searchDir = 'y';

			// Determine whether to search left or right
			int horizDir;

			if( a.x > 0 )
				horizDir = 1;
			else
				horizDir = -1;

			// Determine whether to search up or down
			int vertDir;

			if( a.y > 0 )
				vertDir = 1;
			else
				vertDir = -1;

			// Work out which cells lie underneath the line that connects the current and previous points
			Vector2D prevFixed( itPrev->x, itPrev->y );		// x1
			bool finished = false;

			while( !finished )
			{
				// Search in horizontal direction
				if( searchDir == 'x' )
				{
					// Get next point
					unsigned int pointX = prev.x + horizDir;
					unsigned int pointY = prev.y;

					Vector2D point( pointX, pointY );		// x0
					Vector2D b = prevFixed - point;			// x1 - x0

					// Calculate perpendicular distance from point to line
					double perpDist = abs( a.x*b.y - a.y*b.x ) / sqrt( a.x*a.x + a.y*a.y );		// http://tinyurl.com/6jv2h3

					// If point is current point; search is complete
					if( point.x == curr.x && point.y == curr.y )
					{
						finished = true;
					}
					// If point lies under the line; include in river
					else if( perpDist <= DIST_LIM )
					{
						// Add point to the river
						river.insert( itCurr, point );

						// Update iterators
						itPrev = itCurr;
						itPrev--;

						// Update previous point
						prev.set( itPrev->x, itPrev->y );
					}
					// If point is not under the line; search in vertical direction
					else
					{
						searchDir = 'y';
					}
				}
				else
				{
					// Get next point
					unsigned int pointX = prev.x;
					unsigned int pointY = prev.y + vertDir;

					Vector2D point( pointX, pointY );		// x0
					Vector2D b = prevFixed - point;			// x1 - x0

					// Calculate perpendicular distance from point to line
					double perpDist = abs( a.x*b.y - a.y*b.x ) / sqrt( a.x*a.x + a.y*a.y );		// http://tinyurl.com/6jv2h3

					// If point is current point; search is complete
					if( point.x == curr.x && point.y == curr.y )
					{
						finished = true;
					}
					// If point lies under the line; include in river
					else if( perpDist <= DIST_LIM )
					{
						// Add point to the river
						river.insert( itCurr, point );

						// Update iterators
						itPrev = itCurr;
						itPrev--;

						// Update previous point
						prev.set( itPrev->x, itPrev->y );
					}
					// If point is not under the line; search in horizontal direction
					else
					{
						searchDir = 'x';
					}
				}
			}
		}
	}
}
