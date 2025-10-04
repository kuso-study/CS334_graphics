#include "ppc.h"
#include "M33.h"
#include<string>
#include<fstream>
#include"scene.h"
#include"framebuffer.h"
PPC::PPC(float hfov, int _w, int _h) {

	w = _w;
	h = _h;
	C = V3(0.0f, 0.0f, 0.0f);
	a = V3(1.0f, 0.0f, 0.0f);
	b = V3(0.0f, -1.0f, 0.0f);
	hfovr = hfov *3.1415926f / 180.0f;
	c = V3(-(float)w / 2.0f, (float)h / 2.0f, 
		-(float)w / (2.0f*tan(hfovr / 2.0f)));

}

int PPC::Project(V3 P, V3& PP) {

	int ret = 1;

	M33 M; 
	M.SetColumn(0, a);
	M.SetColumn(1, b);
	M.SetColumn(2, c);

	V3 q = M.inverse()*(P - C);

	if (q[2] <= 0.0f)
		return 0;

	PP[0] = q[0] / q[2];
	PP[1] = q[1] / q[2];
	PP[2] = 1.0f / q[2];

	return ret;

}


V3 PPC::Right() {
	V3 na = a;
	na.normalize();
	return  na;
}
V3 PPC::Down() { 
	V3 nb = b;
	nb.normalize();
	return  nb;
}
V3 PPC::Forward() { 
	V3 f = a ^ b;
	f.normalize();
	return f; 
}

void PPC::RotateAroundAxisWorld(const V3& axis_world, float deg) {
	M33 R;
	R.rotationAxisAngle(axis_world, deg);
	a = R * a;
	b = R * b;
	c = R * c;
}

void PPC::Pitch(float deg) {
	RotateAroundAxisWorld(Right(), deg);
}

void PPC::Yaw(float deg, const V3& worldUp) {
	RotateAroundAxisWorld(worldUp, deg);
}

void PPC::Roll(float deg) {
	RotateAroundAxisWorld(Forward(), deg);
}

void PPC::translateCam(V3 movement) {
	C = C + movement;
}

void PPC::zoom(float df) {		// df>0 zoom in		df<0 zoom out
	float f = (w / 2) / tan(hfovr / 2);
	f = f + df;
	hfovr = 2 * atan((w / 2.0f) / f);
	c = V3(-(float)w / 2.0f, (float)h / 2.0f,
		-(float)w / (2.0f * tan(hfovr / 2.0f)));
}

PPC PPC::Interpolate(PPC& other, float t) {
	PPC mid = *this;
	mid.C = C * (1.0f - t) + other.C * t;
	mid.a = a * (1.0f - t) + other.a * t;
	mid.b = b * (1.0f - t) + other.b * t;
	mid.c = c * (1.0f - t) + other.c * t;
	mid.hfovr = hfovr * (1.0f - t) + other.hfovr * t;
	return mid;
}

void PPC::SaveToTxt(std::string filename) {
	std::ofstream ofs(filename);
	if (!ofs) {
		std::cerr << "Can't Open the File to Write In " << filename << std::endl;
		return;
	}

	ofs << w << ' ' << h << '\n';
	ofs << hfovr << '\n';
	ofs << C << '\n';
	ofs << a << '\n';
	ofs << b << '\n';
	ofs << c << '\n';
}

void PPC::LoadFromTxt(std::string filename) {
	std::ifstream ifs(filename);
	if (!ifs) {
		std::cerr << "Can't Open the File to Load" << filename << std::endl;
	}
	ifs >> w >> h;
	ifs >> hfovr;
	ifs >> C;
	ifs >> a;
	ifs >> b;
	ifs >> c;

	if (!ifs) {
		std::cerr << "Error: File" << filename << "format invalid"<<std::endl;
	}
}


void PPC::DrawWireframe(PPC& viewCam, FrameBuffer& fb, unsigned int color, float ray_scale){
	// 4 vertices
	V3 TL = C + c;
	V3 TR = TL + a * (w - 1);
	V3 BL = TL + b * (h - 1);
	V3 BR = TL + a * (w - 1) + b * (h - 1);
	V3 CC = C;

	// project to view camera
	V3 pTL, pTR, pBL, pBR, pC;
	if (!viewCam.Project(TL, pTL)) return;
	if (!viewCam.Project(TR, pTR)) return;
	if (!viewCam.Project(BL, pBL)) return;
	if (!viewCam.Project(BR, pBR)) return;
	if (!viewCam.Project(CC, pC)) return;

	auto draw = [&](const V3& P0, const V3& P1) {
		V3 s0, s1;
		if (!viewCam.Project(P0, s0)) return;
		if (!viewCam.Project(P1, s1)) return;
		fb.drawLine((int)(s0[0] + 0.5f), (int)(s0[1] + 0.5f),
			(int)(s1[0] + 0.5f), (int)(s1[1] + 0.5f), color);
		};

	// draw the lines of the view plane
	draw(TL, TR);
	draw(TR, BR);
	draw(BR, BL);
	draw(BL, TL);

	// C to view plane
	draw(CC, TL);
	draw(CC, TR);
	draw(CC, BL);
	draw(CC, BR);

}
