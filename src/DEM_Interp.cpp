#include "header.h"

int main( int argc, char *argv[] )
{
	// Get arguments from command line
	char *FILE_NAME;
	string SITE;
	string RIVER_DIR;
	unsigned int EASTINGS, NORTHINGS, RIVER_X, RIVER_Y, DX, DY, N_REP;
	float N_CHAN, N_FLOOD;
	double ANG_LIM;

	if( argc == 14 )
	{
		FILE_NAME = argv[1];
		SITE = string( argv[2] );
		EASTINGS = atoi( argv[3] );
		NORTHINGS = atoi( argv[4] );
		N_CHAN = atof( argv[5] );
		N_FLOOD = atof( argv[6] );
		RIVER_X = atoi( argv[7] );
		RIVER_Y = atoi( argv[8] );
		DX = atoi( argv[9] );
		DY = atoi( argv[10] );
		ANG_LIM = atof( argv[11] );
		N_REP = atoi( argv[12] );
		RIVER_DIR = string( argv[13] );
	}
	else if( argc == 7 )
	{
		FILE_NAME = argv[1];
		SITE = string( argv[2] );
		EASTINGS = atoi( argv[3] );
		NORTHINGS = atoi( argv[4] );
		N_CHAN = atof( argv[5] );
		N_FLOOD = atof( argv[6] );
	}
	else
	{
		cout	<< "\nINCORRECT SYNTAX\n\nUsage (2 possible):\n"
				<< argv[0]
				<< " <FILE_NAME> <SITE> <EASTINGS> <NORTHINGS> <NCHAN> <NFLOOD>\n\n"
				<< argv[0]
				<< " <FILE_NAME> <SITE> <EASTINGS> <NORTHINGS> <NCHAN> <NFLOOD> <RIVER_X> <RIVER_Y> <DX> <DY> <ANG_LIM> <N_REP> <RIVER_DIR [N,E,S,W]>\n\n";
		return 0;
	}


	// Open inputfile
	ifstream inputFile;
	inputFile.open( FILE_NAME );

	if ( !inputFile.is_open() )
	{
	      cout << "\nERROR - COULD NOT OPEN FILE: " << FILE_NAME << "\n\n";
	      return 0;
	}


	// Read in data
	vector< vector< double > > data;
	string line;
	while ( getline(inputFile, line) )
	{
		vector < double > values;
		double val;
		istringstream iss(line);
		while (iss >> val)
		{
			values.push_back(val);
		}
		data.push_back(values);
	}
	inputFile.close();

	// Get DEM dimensions
	unsigned int NUM_ROWS = data.size();
	unsigned int NUM_COLS = data[0].size();

	cout << "\nNo. rows:    " << NUM_ROWS << "\n";
	cout << "No. columns: " << NUM_COLS << "\n\n";


	// Find lowest and highest elevations
//	minMaxElev( NUM_ROWS, NUM_COLS, data );


	// Interpolate missing LiDAR data
	interpMissing( NUM_ROWS, NUM_COLS, data );


	// Initialise water elevation data with bed elevation
	vector< vector< double > > waterElev = data;


	// Prest water depth in river (m)
	const double WATER_DEPTH = 1.0;

	// Determine Bower Hinton river path
	if( SITE == "BH" && argc == 7 )
	{
		// Main river; pics 1-5
		list< Vector2D > river1;

		riverPath( NUM_ROWS, NUM_COLS, "N", 493, 1640, 13, 12, 85, 196, data, river1 );
		riverPath( NUM_ROWS, NUM_COLS, "N", 297, 744, 5, 30, 45, 17, data, river1 );
		riverPath( NUM_ROWS, NUM_COLS, "W", 250, 665, 15, 15, 85, 19, data, river1 );
		riverPath( NUM_ROWS, NUM_COLS, "N", 113, 591, 5, 20, 45, 10, data, river1 );
		riverPath( NUM_ROWS, NUM_COLS, "N", 143, 450, 10, 13, 85, 75, data, river1 );

		riverConnect( NUM_ROWS, NUM_COLS, "N", river1 );

//		// Tributary; pic 6
//		list< Vector2D > river2;
//		riverPath( NUM_ROWS, NUM_COLS, "W", 999, 550, 10, 10, 85, 156, data, river2 );
//
//		// Add connection to main river
//		Vector2D connection( 230, 89 );
//		river2.insert( river2.end(), connection );
//
//		riverConnect( NUM_ROWS, NUM_COLS, "W", river2 );
//
//		// Tributary; pic 7
//		list< Vector2D > river3;
//		riverPath( NUM_ROWS, NUM_COLS, "W", 999, 90, 15, 10, 85, 75, data, river3 );
//
//		riverConnect( NUM_ROWS, NUM_COLS, "W", river3 );
//
//		// Insert river into DEM
		riverCreate( true, WATER_DEPTH, data, waterElev, river1 );
//		riverCreate( false, WATER_DEPTH, data, waterElev, river2 );
//		riverCreate( false, WATER_DEPTH, data, waterElev, river3 );
//
//		// Widen rivers
		riverWiden( WATER_DEPTH, data, waterElev, river1 );
//		riverWiden( WATER_DEPTH, data, waterElev, river2 );
//		riverWiden( WATER_DEPTH, data, waterElev, river3 );

		// Merge separate river sections together
		vector< Vector2D > riverComplete;

//		riverComplete.reserve( river1.size() + river2.size() + river3.size() );
		riverComplete.insert( riverComplete.end(), river1.begin(), river1.end() );
//		riverComplete.insert( riverComplete.end(), river2.begin(), river2.end() );
//		riverComplete.insert( riverComplete.end(), river3.begin(), river3.end() );

		// Output river data
		outputRiver( NUM_ROWS, EASTINGS, NORTHINGS, data, riverComplete );

		// Output DEM data
		outputGnuplot( FILE_NAME, NUM_ROWS, NUM_COLS, EASTINGS, NORTHINGS, data );

		// Output data in TVD format
		outputTVD( NUM_ROWS, NUM_COLS, N_CHAN, N_FLOOD, data, waterElev );

		// Output a section of the domain
//		outputSection( data, waterElev );

		// Output forrested areas
		addTrees( NUM_ROWS, NUM_COLS, EASTINGS, NORTHINGS, riverComplete );
	}
	else if( SITE == "BH" )
	{
		// Determine river path
		list< Vector2D > riverList;
		riverPath( NUM_ROWS, NUM_COLS, RIVER_DIR, RIVER_X, RIVER_Y, DX, DY, ANG_LIM, N_REP, data, riverList );

		// Output for plotting
		vector< Vector2D > riverVec;
		riverVec.reserve( riverList.size() );
		riverVec.insert( riverVec.begin(), riverList.begin(), riverList.end() );

		outputRiver( NUM_ROWS, EASTINGS, NORTHINGS, data, riverVec );
	}
	// Determine Wigborough river path
	else if( SITE == "WB" )
	{

	}
	else
	{
		cout << "\nERROR - Site not recognised\n\n";
	}

	return 0;
}
