#ifndef Point3d_h
#define Point3d_h

// System includes
#include <cstddef>

// Third party includes

// Project includes

// Forward declarations

// Struct declaration
struct Point3d {
	// Member variables
	double x;
	double y;
	double z;

	// Constructors
	Point3d() :
		x(0.),
		y(0.),
		z(0.) {}
	Point3d(const double a, const double b, const double c) :
		x(a),
		y(b),
		z(c) {}

	// Destructors

	// Compound assignment operators
	Point3d& operator+=(const Point3d&);
	Point3d& operator-=(const Point3d&);
	Point3d& operator*=(const Point3d&);

	// Binary operators
	const Point3d operator+(const Point3d&) const;
	const Point3d operator-(const Point3d&) const;
	const Point3d operator*(const Point3d&) const;

	// Mutators

	// Accessors
	static bool CompareAsc(const Point3d&, const Point3d&);
	static bool CompareDesc(const Point3d&, const Point3d&);
	const double DotProduct(const Point3d&) const;
	const Point3d CrossProduct(const Point3d&) const;
	inline const int IsLeftOfLine(const Point3d&, const Point3d&) const;
	const int IsPointInPolygon(const std::size_t numVertices, const Point3d* const pVertices) const;
};

#endif /* Point3d_h */
