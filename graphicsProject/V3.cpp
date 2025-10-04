#include "v3.h"
#include<iosfwd>
#include <iostream>
#include <cmath>
#include"M33.h"
#include<algorithm>
// constructor
// uninitialized vector

// from 3 floats
V3::V3(float x, float y, float z) {

	xyz[0] = x;
	xyz[1] = y;
	xyz[2] = z;

}

V3::V3() {
}


// operator
// R/W access with square brackets operator
float& V3::operator[](int i) {

	return xyz[i];

}
// Stream I/O using << and >>
std::ostream& operator<<(std::ostream& os, V3& v) {
	os << v.xyz[0] << " " << v.xyz[1] << " " << v.xyz[2]<<std::endl;
	return os;
}

std::istream& operator>>(std::istream& is, V3& v) {
	is >> v.xyz[0]>>v.xyz[1] >> v.xyz[2];
	return is;
}
//length
float V3::length(){
	return std::sqrt(xyz[0] * xyz[0] + xyz[1] * xyz[1] + xyz[2] * xyz[2]);
}

void V3::normalize() {
	float l = length();
	xyz[0] /= l;
	xyz[1] /= l;
	xyz[2] /= l;
}

float V3::operator*(V3 v1) {
	V3& v0 = (*this);
	float sum = 0;
	for (int i = 0; i < 3; i++) {
		sum += v0[i] * v1[i];
	}
	return sum;
}

V3 V3::operator^(V3 v1) {
	V3 ret;
	V3& v0 = (*this);
	for (int i = 0; i < 3; i++) {
		ret[i] = v0[(i + 1) % 3] * v1[(i + 2) % 3] - v0[(i+2)%3]*v1[(i+1)%3];
	}
	return ret;
}

V3 V3::operator* (float k) {
	return V3(k * xyz[0], k * xyz[1], k * xyz[2]);
}

V3 operator* (float k, V3& v) {
	return V3(k * v.xyz[0], k * v.xyz[1], k * v.xyz[2]);
}

V3 V3::operator/(float k) {
	return V3(xyz[0] / k, xyz[1] / k, xyz[2] / k);
}

V3 V3::operator+(V3 v1) {
	V3 ret;
	V3 &v0 = (*this);
	for (int i = 0; i < 3; i++) {
		ret[i] = v0[i] + v1[i];
	}

	return ret;

}

V3 V3::operator-(V3 v1) {
	V3 ret;
	V3& v0 = (*this);
	for (int i = 0; i < 3; i++) {
		ret[i] = v0[i] - v1[i];
	}

	return ret;

}

V3 V3::rotate(V3 Oa, V3 a, float d) {
	V3 axis = a;
	axis.normalize();

	float angleRad = d * 3.1415926535f / 180.0f;
	float cosA = cos(angleRad);
	float sinA = sin(angleRad);

	// Step 1: translate point so axis passes through origin
	V3 P = *this - Oa;

	// Step 2: apply Rodrigues¡¯ formula
	V3 term1 = P * cosA;                // scalar * vector
	V3 term2 = (axis ^ P) * sinA;       // cross product, ^ must be overloaded
	V3 term3 = axis * ((axis * P) * (1.0f - cosA)); // dot via operator*, then scale

	V3 rotated = term1 + term2 + term3;

	// Step 3: translate back
	return rotated + Oa;
}

V3 V3::rotateDirection(V3 axisDir, float d) {
	return this->rotate(V3(0, 0, 0), axisDir, d);
}

V3 V3::RotateThisPointAboutArbitraryAxis(V3 Oa, V3 ad, float theta) {


	// 1. Buuild lcs
	V3 lcsO = Oa;
	M33 lcs;
	lcs[1] = ad; // placing arbitrary axis ad as second or "y" axis 
	// of the local coordinate system lcs
	V3 aux; // auxiliary axis used to build lcs
	if (fabsf(ad[0]) < fabsf(ad[1])) {
		// arbitrary axis is less like x than like y
		aux = V3(1.0f, 0.0f, 0.0f); // use x axis since less like ad
	}
	else {
		aux = V3(0.0f, 1.0f, 0.0f); // use y since moore dissimilar to ad than x
	}
	lcs[0] = (aux ^ ad); // now lcs has both its x and y set
	lcs[0].normalize();
	lcs[2] = lcs[0] ^ lcs[1]; // z is always x cross y (for a right handed coordinate system)

	// 2. Transform point to lcs
	V3& P = *this;
	V3 P1 = lcs * (P - Oa);

	// 3. Rotate P1 in lcs about y, that's where we put the arbitrary axis
	M33 R; R.rotateY(theta);
	V3 P2 = R * P1;

	// 4. Go back to world CS
	V3 ret = lcs.inverse() * P2 + Oa;

	return ret;

}

unsigned int V3::GetColor() {

	// x is in [0 1] (red)
	// y is in [0 1] (green)
	// z is in [0 1] (blue)

	V3& v = *this;
	unsigned char rgb[3];
	for (int ci = 0; ci < 3; ci++) {
		float tmp = v[ci];
		tmp = (tmp < 0.0f) ? 0.0f : tmp;
		tmp = (tmp > 1.0f) ? 1.0f : tmp;
		rgb[ci] = (unsigned char)(tmp * 255.0f + 0.5f);
	}

	unsigned int ret = 0xFF000000 + rgb[2] * 256 * 256 +
		rgb[1] * 256 + rgb[0];
	return ret;

}

void V3::SetColor(unsigned int color) {

	V3& v = *this;
	v[0] = (float)((unsigned char*)&color)[0] / 255.0f;
	v[1] = (float)((unsigned char*)&color)[1] / 255.0f;
	v[2] = (float)((unsigned char*)&color)[2] / 255.0f;

}



V3 V3::Light(V3 n, V3 ld, float ka) {

	V3& S = *this;
	float kd = n * ld;
	kd = (kd < 0.0f) ? 0.0f : kd;
	V3 ret = S * (ka + (1.0f - ka) * kd);
	return ret;
}

V3 V3::LightPhong(V3 n, V3 ld, V3 vd, float ka, float ks, float shininess = 1.0f) {
	V3& S = *this;
	V3 lc = V3(1.0f, 1.0f, 1.0f); // light color: white
	V3 h = (ld + vd); h.normalize();
	float kd = n * ld;
	if (kd < 0.0f) {
		return S * ka; // only ambient
	}
	float spec = pow(std::max(0.0f, n * h), shininess);
	V3 ret = S * (ka + (1.0f - ka) * kd) + lc * ks * spec;
	return ret;
}

V3 V3::Reflect(V3 l) {

	V3& n = *this;
	V3 ln = n * (n * l);
	V3 lt = l - ln;
	V3 ret = ln - lt;
	return ret;

}