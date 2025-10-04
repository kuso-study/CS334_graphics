#include "M33.h"
#include "v3.h"
#include<iostream>

using namespace std;

M33::M33(V3 row0, V3 row1, V3 row2) {

	rows[0] = row0;
	rows[1] = row1;
	rows[2] = row2;

}

M33::M33() {
}

M33 M33::Identity() {
	return M33(
		V3(1.0f, 0.0f, 0.0f),
		V3(0.0f, 1.0f, 0.0f),
		V3(0.0f, 0.0f, 1.0f)
		);
}

M33 M33::rotateX(float alpha) {
	float rad = alpha * 3.14159265358979323846f / 180.0f;
	float c = cos(rad);
	float s = sin(rad);
	rows[0] = V3(1.0f, 0.0f, 0.0f);
	rows[1] = V3(0.0f, c, -s);
	rows[2] = V3(0.0f, s, c);
	return M33(rows[0], rows[1], rows[2]);
}

M33 M33::rotateY(float alpha) {
	float rad = alpha * 3.14159265358979323846f / 180.0f;
	float c = cos(rad);
	float s = sin(rad);
	rows[0] = V3(c, 0.0f, s);
	rows[1] = V3(0.0f, 1.0f, 0.0f);
	rows[2] = V3(-s, 0.0f, c);
	return M33(rows[0], rows[1], rows[2]);
}

M33 M33::rotateZ(float alpha) {
	float rad = alpha * 3.14159265358979323846f / 180.0f;
	float c = cos(rad);
	float s = sin(rad);
	rows[0] = V3(c, -s, 0.0f);
	rows[1] = V3(s, c, 0.0f);
	rows[2] = V3(0.0f, 0.0f, 1.0f);
	return M33(rows[0], rows[1], rows[2]);
}

V3& M33::operator[](int i) {

	return rows[i];

}

V3 M33::GetColumn(int i) {

	V3 ret;
	M33& m = *this;
	ret[0] = m[0][i];
	ret[1] = m[1][i];
	ret[2] = m[2][i];
	return ret;

}

void M33::SetColumn(int i, V3 v) {
	for (int j = 0; j < 3; j++) {
		rows[j][i] = v[j];
	}
}

V3 M33::operator*(V3 v) {

	V3 ret;
	M33 &m = *this;
	ret[0] = m[0] * v;
	ret[1] = m[1] * v;
	ret[2] = m[2] * v;
	return ret;
}

M33 M33::operator*(M33 m1) {
	M33 ret;
	M33& m0 = *this;
	ret[0] = V3(m0[0] * m1.GetColumn(0), m0[0] * m1.GetColumn(1), m0[0] * m1.GetColumn(2));
	ret[1] = V3(m0[1] * m1.GetColumn(0), m0[1] * m1.GetColumn(1), m0[1] * m1.GetColumn(2));
	ret[2] = V3(m0[2] * m1.GetColumn(0), m0[2] * m1.GetColumn(1), m0[2] * m1.GetColumn(2));
	return ret;
}

std::ostream& operator<<(std::ostream& os, M33& m){
	for (int i = 0; i < 3; i++) {
		os << m.rows[i] << "\n";
	}
	return os;
}

std::istream& operator>>(std::istream& is, M33& m) {
	is >> m.rows[0] >> m.rows[1] >> m.rows[2];
	return is;
}

M33 M33 :: inverse() {
	M33 inversion;
	V3 r0 = rows[0];
	V3 r1 = rows[1];
	V3 r2 = rows[2];
	float det = r0 * (r1 ^ r2);
	V3 c0 = (r1 ^ r2) / det;
	V3 c1 = (r2 ^ r0) / det;
	V3 c2 = (r0 ^ r1) / det;
	inversion.SetColumn(0, c0);
	inversion.SetColumn(1, c1);
	inversion.SetColumn(2, c2);
	return inversion;
}

M33 M33::transpose() {
	M33 t;
	t.SetColumn(0, rows[0]);
	t.SetColumn(1, rows[1]);
	t.SetColumn(2, rows[2]);
	return t;
}

void M33::rotationAxisAngle(V3 axis, float deg) {
	V3 k = axis; k.normalize();
	float rad = deg * 3.1415926535f / 180.0f;
	float c = cosf(rad), s = sinf(rad), v = 1.0f - c;

	// k = (kx, ky, kz)
	float kx = k[0], ky = k[1], kz = k[2];

	rows[0][0] = kx * kx * v + c;     rows[0][1] = kx * ky * v - kz * s; rows[0][2] = kx * kz * v + ky * s;
	rows[1][0] = ky * kx * v + kz * s;  rows[1][1] = ky * ky * v + c;    rows[1][2] = ky * kz * v - kx * s;
	rows[2][0] = kz * kx * v - ky * s;  rows[2][1] = kz * ky * v + kx * s; rows[2][2] = kz * kz * v + c;
	return;
}