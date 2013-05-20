#include "header.h"


// Check if point is within polygon
// See: http://www.ecse.rpi.edu/Homepages/wrf/Research/Short_Notes/pnpoly.html
bool pnpoly( unsigned int nvert, float *vertx, float *verty, float testx, float testy )
{
  int i, j;
  bool c = false;

  for( i = 0, j = nvert-1; i < nvert; j = i++ )
  {
	if( ((verty[i]>testy) != (verty[j]>testy)) &&
		(testx < (vertx[j]-vertx[i]) * (testy-verty[i]) / (verty[j]-verty[i]) + vertx[i]) )
	{
	   c = !c;
	}
  }

  return c;
}



// Read tree zones and properties from file and add them to the MacTVD input file
void addTrees(	unsigned int NUM_ROWS, unsigned int NUM_COLS, unsigned int EASTINGS, unsigned int NORTHINGS,
				vector< Vector2D >& river )
{
	// Initialize variables
	char state, relFlag;
	unsigned int polyX, polyY, numVertices = 0;
	float density, wetMass, vol;
	vector< Vector2D > polygons;
	vector< Vector2D > trees;
	vector< unsigned int > polyVertCount;
	vector< float > treeDensity;
	vector< char > treeState;
	vector< char > relType;
	vector< float > treeWetMass;
	vector< float > treeVolume;
	vector< unsigned int > numTreesInPoly;

	// Open input file
	ifstream file;
	file.open("treeZones.dat");

	// Ignore file header
	string str;
	for( unsigned int i = 0; i < 3; i++ )
		getline(file,str);

	// Read in tree zone polygons from file (each polygon is separated by a blank line)
	while( getline(file,str) )
	{
		// Check for end of current polygon
		if( str == "" && numVertices != 0 )
		{
			// Store number of corners and reset count (ignore count from mass / vol line)
			polyVertCount.push_back( numVertices-1 );
			numVertices = 0;
		}
		else if( str != "" && numVertices == 0 )
		{
			// Parse line for average wet mass and volume of the trees
			stringstream ss;
			ss << str;
			ss >> density >> state >> relFlag >> wetMass >> vol;

			treeDensity.push_back( density );
			treeState.push_back( state );
			relType.push_back( relFlag );
			treeWetMass.push_back( wetMass );
			treeVolume.push_back( vol );

			numVertices++;
		}
		else if( str != "" && numVertices != 0 )
		{
			// Parse line for x and y co-ordinates
			stringstream ss;
			ss << str;
			ss >> polyX >> polyY;

			// Add corner to polygon
			Vector2D vertex( polyX, polyY );
			polygons.push_back( vertex );

			// Update number of corners for current polgon
			numVertices++;
		}
	}

	// Close polygon input file
	file.close();


	// Loop over each polygon to determine which cells are forrested
	const unsigned int NUM_POLYGONS = polyVertCount.size();
	unsigned int offset = 0, MAX_TREES = 0;

	for( unsigned int numPoly = 0; numPoly < NUM_POLYGONS; numPoly++ )
	{
		// Get number of corners for current polygon
		const unsigned int NUM_VERT = polyVertCount[numPoly];

		// Get bounding box and arrays for x and y co-ords of current polygon
		int xMin, xMax, yMin, yMax;
		float xVert[NUM_VERT], yVert[NUM_VERT];

		for( unsigned int i = offset; i < offset+NUM_VERT; i++ )
		{
			// Bounding box
			if( i == offset )
			{
				xMin = polygons[i].x;
				xMax = polygons[i].x;

				yMin = polygons[i].y;
				yMax = polygons[i].y;
			}
			else
			{
				xMin = min( polygons[i].x, xMin );
				xMax = max( polygons[i].x, xMax );

				yMin = min( polygons[i].y, yMin );
				yMax = max( polygons[i].y, yMax );
			}

			// X and Y co-ord arrays
			xVert[i-offset] = polygons[i].x;
			yVert[i-offset] = polygons[i].y;
		}

		// Add small buffer to bounding box
		xMin = max( 0, xMin-1 );
		xMax = min( int(NUM_COLS), xMax+1 );
		yMin = max( 0, yMin-1 );
		yMax = min( int(NUM_ROWS), yMax+1 );


		// Loop over cells within the bounding box
		unsigned int numTrees = 0;

		for( unsigned int y = yMin; y <= yMax; y++ )
		{
			for( unsigned int x = xMin; x <= xMax; x++ )
			{
				// Check if current point lies within the polygon
				const bool INSIDE = pnpoly( NUM_VERT, xVert, yVert, x, y );

				// Add cell to list of forrested cells
				if( INSIDE )
				{
					Vector2D tree( x, y );
					trees.push_back( tree );

					numTrees += 1;
				}
			}
		}

		// Update number of trees within current polygon and maximum number of trees
		numTreesInPoly.push_back( numTrees );

		MAX_TREES = max( numTrees, MAX_TREES );

		// Update offset to next polygon co-ordinates
		offset += NUM_VERT;
	}


	// Loop over forrested cells and remove those on west side of the river
	for( unsigned int i = 0; i < trees.size(); i++ )
	{
		// Get co-ordinates
		unsigned int x = trees[i].x;
		unsigned int y = trees[i].y;

		// Determine which side of the river the point lies
		int xMin = 999999;

		for( unsigned int j = 0; j < river.size(); j++ )
		{
			if( river[j].y == y )
				xMin = min( river[j].x, xMin );
		}

		// Remove points west of the river
		if( x < xMin )
		{
			trees[i].x = 0;
			trees[i].y = 0;
		}
	}

	// Output forrested zones for plotting
	ofstream ofile;
	ofile.open("trees.dat");

	for( unsigned int i = 0; i < trees.size(); i++ )
	{
		if( trees[i].x != 0 || trees[i].y != 0 )
		{
			unsigned int x = trees[i].x*2 + EASTINGS;
			unsigned int y = (NUM_ROWS - trees[i].y)*2 + NORTHINGS;

			ofile << left << x << "\t" << y << "\n\n";
		}
	}

	// Close file
	ofile.close();



	// Output forrested zones for MacTVD
	ofstream ofile2;
	ofile2.open("BH_trees.dat");

	ofile2 << "HEADER (VEGETATED CELLS AND PROPERTIES)\n";
	ofile2 << NUM_POLYGONS << "\n";

	offset = 0;

	for( unsigned int numPoly = 0; numPoly < NUM_POLYGONS; numPoly++ )
	{
		// Get number of trees for current polygon
		const unsigned int NUM_TREES = numTreesInPoly[numPoly];

		// Get tree properties
		density = treeDensity[numPoly];
		state = treeState[numPoly];
		relFlag = relType[numPoly];
		wetMass = treeWetMass[numPoly];
		vol = treeVolume[numPoly];

		ofile2 << NUM_TREES << "\n";
		ofile2 << density << " " << state << " " << relFlag << " " << wetMass << " " << vol << "\n";

		for( unsigned int i = offset; i < offset+NUM_TREES; i++ )
		{
			ofile2 << trees[i].x << " " << trees[i].y << "\n";
		}

		// Update offset
		offset += NUM_TREES;
	}

	// Close file
	ofile2.close();
}




//	// Display input data to make sure it is read properly
//	unsigned int offset = 0;
//
//	for( unsigned int numPoly = 0; numPoly < polyVertCount.size(); numPoly++ )
//	{
//		// Get number of corners for current polygon
//		const unsigned int NUM_VERT = polyVertCount[numPoly];
//
//		cout << " NUM_VERT: " << NUM_VERT << " West mass: " << treeWetMass[numPoly] << " Vol: " << treeVolume[numPoly] << "\n";
//
//		for( unsigned int i = offset; i < offset+NUM_VERT; i++ )
//		{
//			cout << "X: " << polygons[i].x << " Y: " << polygons[i].y << "\n";
//		}
//
//		offset += NUM_VERT;
//	}
