#pragma once

#include "v3.h"
#include<iosfwd>
#include<iostream>


class M33 {
public:
	V3 rows[3];
	M33(V3 row0, V3 row1, V3 row2);
	M33();
	M33 Identity();
	M33 rotateX(float alpha);
	M33 rotateY(float alpha);
	M33 rotateZ(float alpha);
	friend std::ostream& operator<<(std::ostream& os, M33& m);
	friend std::istream& operator>>(std::istream& os, M33& m);
	V3& operator[](int i);
	V3 GetColumn(int i);
	void SetColumn(int i, V3 v);
	V3 operator*(V3 v);
	M33 operator*(M33 m);
	M33 inverse();
	M33 transpose();
	void rotationAxisAngle(V3 axis, float def);
};