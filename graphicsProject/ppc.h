#pragma once
#include<string>
#include "v3.h"

class FrameBuffer;

class PPC {
public:
	V3 a, b, c, C;
	int w, h;
	float hfovr;
	PPC() {};
	PPC(float hfov, int _w, int _h);
	int Project(V3 P, V3& PP);

	V3 Right();
	V3 Down(); 
	V3 Forward();
	void RotateAroundAxisWorld(const V3& axis_world, float deg);
	void Pitch(float deg);
	void Yaw(float deg, const V3& worldUp = V3(0, 1, 0));
	void Roll(float deg);
	void translateCam(V3 movement);

	void zoom(float df);
	PPC Interpolate(PPC& other, float t);
	void SaveToTxt(std::string filename);
	void LoadFromTxt(std::string filename);
	void DrawWireframe(PPC& viewCam, FrameBuffer& fb, unsigned int color = 0xFFFFFFFF, float ray_scale = 0.25f);
};