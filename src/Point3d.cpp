#include "Point3d.h"

// Assignment operators
Point3d& Point3d::operator+=(const Point3d &rhs) {
	this->x += rhs.x;
	this->y += rhs.y;
	this->z += rhs.z;
	return *this;
}

Point3d& Point3d::operator-=(const Point3d &rhs) {
	this->x -= rhs.x;
	this->y -= rhs.y;
	this->z -= rhs.z;
	return *this;
}

Point3d& Point3d::operator*=(const Point3d &rhs) {
	*this = this->crossProduct(rhs);
	return *this;
}


// Binary operators
const Point3d Point3d::operator+(const Point3d &rhs) const {
	Point3d tmp = *this;
	tmp += rhs;
	return tmp;
}

const Point3d Point3d::operator-(const Point3d &rhs) const {
	Point3d tmp = *this;
	tmp -= rhs;
	return tmp;
}

const Point3d Point3d::operator*(const Point3d &rhs) const {
	Point3d tmp = *this;
	tmp *= rhs;
	return tmp;
}


// Accessors
bool Point3d::compareAsc(const Point3d &lhs, const Point3d &rhs) {
	if (lhs.x != rhs.x)
		return lhs.x < rhs.x;

	if (lhs.y != rhs.y)
		return lhs.y < rhs.y;

	return lhs.z < rhs.z;
}

bool Point3d::compareDesc(const Point3d &lhs, const Point3d &rhs) {
	if (lhs.x != rhs.x)
		return lhs.x > rhs.x;

	if (lhs.y != rhs.y)
		return lhs.y > rhs.y;

	return lhs.z > rhs.z;
}

double Point3d::dotProduct(const Point3d &rhs) const {
	double tmp;
	tmp = this->x*rhs.x + this->y*rhs.y + this->z*rhs.z;
	return tmp;
}

Point3d Point3d::crossProduct(const Point3d &rhs) const {
	Point3d tmp;
	tmp.x = this->y*rhs.z - this->z*rhs.y;
	tmp.y = this->z*rhs.x - this->x*rhs.z;
	tmp.z = this->x*rhs.y - this->y*rhs.x;
	return tmp;
}

inline const int Point3d::isLeft(const Point3d &rP0, const Point3d &rP1) const {
	return ((rP1.x - rP0.x) * (this->y - rP0.y) - (this->x - rP0.x) * (rP1.y - rP0.y));
}

const int Point3d::pointInPolygon(const unsigned int nVertices, const Point3d *pVertices) const {
	// See: http://geomalgorithms.com/a03-_inclusion.html

	// Initialise winding number
	int wn = 0;

	// Loop through all edges of the polygon
	for (unsigned int i = 0; i < nVertices; ++i) {
		if (pVertices[i].y <= this->y) {
			if (pVertices[i+1].y > this->y)
				if (this->isLeft(pVertices[i], pVertices[i+1]) > 0)
					++wn;
		} else {
			if (pVertices[i+1].y <= this->y)
				if (this->isLeft(pVertices[i], pVertices[i+1]) < 0)
					--wn;
		}
	}
	// Final winding number: 0 if outside, != 0 if inside
	return wn;
}
