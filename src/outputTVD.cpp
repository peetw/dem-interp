#include "header.h"

// Output data in TVD format
void outputTVD( unsigned int NUM_ROWS, unsigned int NUM_COLS, float N_CHAN, float N_FLOOD,
				vector< vector< double > >& data, vector< vector< double > >& water )
{
	ofstream ofile1, ofile2;
	ofile1.open( "TVD/BH_Initial_Values.dat" );
	ofile2.open( "TVD/BH_Domain.dat" );

	ofile1 << "HEADER (INITIAL VALUES): I, J, bedElev, E, QX, QY, VCHZ, QM\n";
	ofile2 << "HEADER (DOMAIN DESCRIP)\n";

	ofile1.precision(5);

	unsigned int iBnd = 1640; 		// y dir (TDV-1)
	unsigned int jBnd = 493;		// x dir (TVD-1)

	for( unsigned int i = 0; i < NUM_ROWS; i++ )
	{
		for( unsigned int j = 0; j < NUM_COLS; j++ )
		{
			// Initial values
			double bedElev = data[i][j];

			if( bedElev < 0.0 )
				bedElev = 0.0;

			double waterElev = water[i][j];

			// Set height and elevation values at the boundary to be the same as the adjacent inner cell
			if( i == 0 && j != 0 && j != NUM_COLS-1 )
			{
				bedElev = data[i+1][j];
				waterElev = water[i+1][j];
			}
			else if( i == NUM_ROWS-1 && j != 0 && j != NUM_COLS-1 )
			{
				bedElev = data[i-1][j];
				waterElev = water[i-1][j];
			}
			else if( j == 0 && i != 0 && i != NUM_ROWS-1 )
			{
				bedElev = data[i][j+1];
				waterElev = water[i][j+1];
			}
			else if( j == NUM_COLS-1 && i != 0 && i != NUM_ROWS-1 )
			{
				bedElev = data[i][j-1];
				waterElev = water[i][j-1];
			}

			double depth = waterElev - bedElev;

			// Output values, dependent on whether cell is in river or not
			if( depth > 0.0  )
			{
				ofile1	<< left << setw(5) << j+1 << setw(5) << i+1
						<< setw(8) << -bedElev << setw(7) << waterElev
						<< " 0.0 0.0 " << N_CHAN  << " 0.0\n";
			}
			else
			{
				ofile1	<< left << setw(5) << j+1 << setw(5) << i+1
						<< setw(8) << -bedElev << setw(7) << waterElev
						<< " 0.0 0.0 " << N_FLOOD << " 0.0\n";
			}


			// Domain description
			unsigned int iwet = 1;

			if( i == 0 || i == NUM_ROWS-1 || j == 0 || j == NUM_COLS-1 || bedElev == 0.0  || ((i >= iBnd && i <= iBnd+1) && (j >= jBnd-1 && j <= jBnd+1)) )
				iwet = 0;

			ofile2 << iwet;
		}
		ofile2 << "\n";
	}

	// Close output files
	ofile1.close();
	ofile2.close();
}
