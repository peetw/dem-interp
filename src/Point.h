#ifndef POINT_H_
#define POINT_H_

// Cartesian vectors, i.e. x, y, z points
struct Point3d {
	double x;
	double y;
	double z;
	Point3d() : x(0.), y(0.), z(0.) {}
	Point3d(const double a, const double b, const double c) {x = a; y = b; z = c;}
	static bool compareAscXYZ(const Point3d&, const Point3d&);
	static bool compareDescXYZ(const Point3d&, const Point3d&);
};

#endif /* POINT_H_ */
