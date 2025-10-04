#pragma once
#include<iosfwd>

class V3 {
public:
	float xyz[3];
	V3(float x, float y, float z);
	V3();
	friend std::ostream& operator<<(std::ostream& os, V3& v);
	friend std::istream& operator>>(std::istream& is, V3& v);
	float length();
	void normalize();
	float operator*(V3 v1);
	V3 operator*(float k);
	friend V3 operator*(float k, V3& v);
	V3 operator/(float k);
	V3 operator^(V3 v1);
	V3 operator+(V3 v1);
	V3 operator-(V3 v1);
	V3 rotate(V3 Oa, V3 a, float d);
	V3 rotateDirection(V3 axisDir, float d);
	V3 RotateThisPointAboutArbitraryAxis(V3 Oa, V3 ad, float theta);
	float& operator[](int i);

	unsigned int GetColor();
	void SetColor(unsigned int color);
	// light "this" color based on normal and light direction and ka
	V3 Light(V3 n, V3 ld, float ka);
	V3 LightPhong(V3 n, V3 ld, V3 vd, float ka, float ks, float shininess);
	V3 Reflect(V3 l);
};