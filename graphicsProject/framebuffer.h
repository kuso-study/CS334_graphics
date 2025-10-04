#pragma once

#include <FL/Fl.H>
#include <FL/Fl_Gl_Window.H>
#include <GL/glut.h>
#include"ppc.h"
#include "v3.h"

class PPC;
class FrameBuffer : public Fl_Gl_Window {
public:
	unsigned int *pix;
	int w, h;
	float* zb; // z-buffer
	PPC* ppc;
	FrameBuffer(int u0, int v0, int _w, int _h, PPC* cam);
	void draw();
	int handle(int guievent);
	void LoadTiff(char* fname);
	void SaveAsTiff(char* fname);
	void KeyboardHandle();

	void Set(unsigned int color);
	void SetSafe(int u, int v, unsigned int color);
	void Set(int u, int v, unsigned int color);
	void SetChecker(int cw, unsigned int col0, unsigned int col1);
	void DrawPoint2D(V3 p, int psize, unsigned int color);
	void DrawPoint3D(V3 P, PPC* ppc, int psize, unsigned int color);
	void drawRectangle(int x, int y, int w, int h);
	void drawCircle(int xc, int yc, int r);
	void drawSymmetric(int xc, int yc, int x, int y);
	void drawLine(int x1, int y1, int x2, int y2, unsigned int color);
	void drawLine3D(V3 P1, V3 P2, PPC* ppc, unsigned int color);
	void drawLine3D_colorinterp(V3 P1, V3 P2, V3 C1, V3 C2, PPC* ppc);
	void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3);
	void drawName(int x, int y);

	void SetZB(float z);
	unsigned int Get(int u, int v);
	float GetZB(int u, int v);
	void FrameBuffer::Draw3DSegment(unsigned int color, PPC* ppc,
		V3 V0, V3 V1);
	void FrameBuffer::Draw3DSegment(V3 C0, V3 C1, PPC* ppc,
		V3 V0, V3 V1);
	int IsFarther(int u, int v, float z);
	void FrameBuffer::SetSafeZB(int u, int v, float z);
	void FrameBuffer::SetZB(int u, int v, float z);
	void FrameBuffer::Draw2DSegment(unsigned int color, V3 pV0, V3 pV1);
	void FrameBuffer::Draw2DSegment(V3 C0, V3 C1, V3 pV0, V3 pV1);
	void DrawFillTriangle(V3 p0, V3 p1, V3 p2, V3 c0, V3 c1, V3 c2);
};