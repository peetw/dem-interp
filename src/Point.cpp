#include "Point.h"

// Compare 2 points by their x then y then z values
bool Point3d::compareAscXYZ(const Point3d &lhs, const Point3d &rhs) {
	if (lhs.x != rhs.x)
		return lhs.x < rhs.x;

	if (lhs.y != rhs.y)
		return lhs.y < rhs.y;

	return lhs.z < rhs.z;
}

// Compare 2 points by their x then y then z values
bool Point3d::compareDescXYZ(const Point3d &lhs, const Point3d &rhs) {
	if (lhs.x != rhs.x)
		return lhs.x > rhs.x;

	if (lhs.y != rhs.y)
		return lhs.y > rhs.y;

	return lhs.z > rhs.z;
}
