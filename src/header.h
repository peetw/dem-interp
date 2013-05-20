#ifndef _HEADER_H_
#define _HEADER_H_

#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <list>
#include <math.h>

using namespace std;

#define PI 3.14159265


// STRUCTURES

struct Point3D{
	unsigned int x;
	unsigned int y;
	double z;
	Point3D() {};
	Point3D( unsigned int a, unsigned int b, double c )
	{
		x = a;
		y = b;
		z = c;
	}
	void set( unsigned int, unsigned int, double );
};

inline void Point3D::set( unsigned int a, unsigned int b, double c )
{
	x = a;
	y = b;
	z = c;
}


struct Vector2D{
	int x;
	int y;
	Vector2D() {};
	Vector2D( int, int );
	void set( int, int );
	Vector2D perpendicular( const Vector2D & );
};

// Constructor
inline Vector2D::Vector2D( int a, int b )
{
	x = a;
	y = b;
}

// Set vector components
inline void Vector2D::set( int a, int b )
{
	x = a;
	y = b;
}

// Calculate perpendicular vector
inline Vector2D Vector2D::perpendicular( const Vector2D & U )
{
	return Vector2D( U.x, -U.y );
}

// Calculate the angle in degrees between two vectors
inline double calcAngle( const Vector2D & U, const Vector2D & V )
{
	double magU = sqrt( U.x*U.x + U.y*U.y );
	double magV = sqrt( V.x*V.x + V.y*V.y );

	double dot = U.x*V.x + U.y*V.y;

	double val = dot / (magU*magV);

	double ang = acos( val ) * 180.0 / PI;

	return ang;
}

// Overload '-' for Vector2D struct
inline Vector2D operator-( const Vector2D & U, const Vector2D & V )
{
	Vector2D tmp;

	tmp.x = U.x - V.x;
	tmp.y = U.y - V.y;

	return tmp;
}


// DECLARATIONS

void minMaxElev( unsigned int, unsigned int, vector< vector< double > >& );

void interpMissing( unsigned int, unsigned int, vector< vector< double > >& );

void riverPath( unsigned int, unsigned int, string, unsigned int, unsigned int, unsigned int, unsigned int,
				double, unsigned int, vector< vector< double > >&, list< Vector2D >& );

void riverConnect( unsigned int, unsigned int, string, list< Vector2D >& );

void riverCreate( bool, double, vector< vector< double > >&, vector< vector< double > >&, list< Vector2D >& );

void riverWiden( double, vector< vector< double > >&, vector< vector< double > >&, list< Vector2D >& );

void outputRiver( unsigned int, unsigned int, unsigned int, vector< vector< double > >&, vector< Vector2D >& );

void outputGnuplot( char*, unsigned int, unsigned int, unsigned int, unsigned int, vector< vector< double > >& );

void outputTVD( unsigned int, unsigned int, float, float, vector< vector< double > >&,
				vector< vector< double > >& );

void outputSection( vector< vector< double > >&, vector< vector< double > >& );

void addTrees( unsigned int, unsigned int, unsigned int, unsigned int, vector< Vector2D >& );


#endif // _HEADER_H_
