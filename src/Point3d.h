#ifndef POINT_H_
#define POINT_H_

// Cartesian vectors, i.e. x, y, z points
struct Point3d {
	// Member variables
	double x;
	double y;
	double z;

	// Constructors
	Point3d() : x(0.), y(0.), z(0.) {}
	Point3d(const double a, const double b, const double c) {x = a; y = b; z = c;}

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
	static bool compareAsc(const Point3d&, const Point3d&);
	static bool compareDesc(const Point3d&, const Point3d&);
	double dotProduct(const Point3d&) const;
	Point3d crossProduct(const Point3d&) const;
	inline const int isLeft(const Point3d&, const Point3d&) const;
	const int pointInPolygon(const unsigned int, const Point3d*) const;
};

#endif /* POINT_H_ */
