#include "header.h"

// Output a selected area of the domain in TVD format
void outputSection( vector< vector< double > >& data, vector< vector< double > >& water )
{
	ofstream ofile1, ofile2;
	ofile1.open("TVD/BH_Section_Initvals.dat");
	ofile2.open("TVD/BH_Section_Domain.dat");

	ofile1 << "HEADER (INITIAL VALUES): I, J, bedElev, E, QX, QY, VCHZ, QM\n";
	ofile2 << "HEADER (DOMAIN DESCRIP)\n";

	ofile1.precision(5);

	unsigned int iStart = 1624;
	unsigned int iEnd = 1649;

	unsigned int jStart = 479;
	unsigned int jEnd = 499;

	unsigned int iBnd = 16;
	unsigned int jBnd = 14;

	for( unsigned int i = iStart; i <= iEnd; i++ )
	{
		for( unsigned int j = jStart; j <= jEnd; j++ )
		{
			// Initial values
			double bedElev = data[i][j];
			double waterElev = water[i][j];

			// Set height and elevation values at the boundary to be the same as the adjacent inner cell
			if( i == iStart && j != jStart && j != jEnd )
			{
				bedElev = data[i+1][j];
				waterElev = water[i+1][j];
			}
			else if( i == iEnd && j != jStart && j != jEnd )
			{
				bedElev = data[i-1][j];
				waterElev = water[i-1][j];
			}
			else if( j == jStart && i != iStart && i != iEnd )
			{
				bedElev = data[i][j+1];
				waterElev = water[i][j+1];
			}
			else if( j == jEnd && i != iStart && i != iEnd )
			{
				bedElev = data[i][j-1];
				waterElev = water[i][j-1];
			}

			// Output values, dependent on whether cell is in river or not
			double depth = waterElev - bedElev;

			if( depth > 0.0  )
			{
				ofile1 << left << setw(5) << (j-jStart)+1 << setw(5) << (i-iStart)+1 << setw(8) << -bedElev << setw(7) << waterElev << " 0.0 0.0 0.03 0.0\n";
			}
			else
			{
				ofile1 << left << setw(5) << (j-jStart)+1 << setw(5) << (i-iStart)+1 << setw(8) << -bedElev << setw(7) << waterElev << " 0.0 0.0 0.15 0.0\n";
			}


			// Domain description
			unsigned int iwet = 1;

			if( i == iStart || i == iEnd || j == jStart || j == jEnd || ((i == iStart+iBnd || i == iStart+iBnd+1) && j == jStart+jBnd) )
				iwet = 0;

			ofile2 << iwet;
		}
		ofile2 << "\n";
	}

	ofile1.close();
	ofile2.close();
}
