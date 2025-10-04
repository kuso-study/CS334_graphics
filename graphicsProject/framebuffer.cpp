#include <GL/glew.h>
#include "framebuffer.h"
#include "math.h"
#include "scene.h"

#include <tiffio.h>

using namespace std;

#include <iostream>
#include <fstream>
#include <strstream>
#include<algorithm>


FrameBuffer::FrameBuffer(int u0, int v0, int _w, int _h, PPC* cam) : 
	Fl_Gl_Window(u0, v0, _w, _h, 0) {

	w = _w;
	h = _h;
	pix = new unsigned int[w*h];
	ppc = cam;
	zb = new float[w * h];
}

void FrameBuffer::draw() {

	glDrawPixels(w, h, GL_RGBA, GL_UNSIGNED_BYTE, pix);

}

int FrameBuffer::handle(int event) {

	switch (event)
	{
	case FL_KEYDOWN: {
		KeyboardHandle();
		return 1;
	}
	case FL_MOVE: {
		int u = Fl::event_x();
		int v = Fl::event_y();
		if (u < 0 || u > w - 1 || v < 0 || v > h - 1)
			return 0;
		cerr << u << " " << v << "         \r";
		return 1;
	}
	default:
		return 0;
	}
	return 0;
}

void FrameBuffer::KeyboardHandle() {
	Set(0xFFFFFFFF);
	int key = Fl::event_key();
	switch (key) {
	case 'a': case 'A': case FL_Left: {
		ppc->translateCam(V3(-10, 0, 0));
		cerr << "INFO: pressed left arrow key";
		break;
	}
	case 'd': case 'D': case FL_Right: {
		ppc->translateCam(V3(10, 0, 0));
		cerr << "INFO: pressed right arrow key";
		break;
	}
	case 'w': case 'W': case FL_Up: {
		ppc->translateCam(V3(0, 0, -10));
		cerr << "INFO: pressed up arrow key";
		break;
	}
	case 's': case 'S':case FL_Down: {
		ppc->translateCam(V3(0, 0, 10));
		cerr << "INFO: pressed down arrow key";
	break;
	}
	case '1': {
		ppc->translateCam(V3(0, 10, 0));
		cerr << "INFO: pressed 1 key";
		break;
	}
	case '2': {
		ppc->translateCam(V3(0, -10, 0));
		cerr << "INFO: pressed 2 key";
		break;
	}
	case 'q': case 'Q': {
		ppc->Roll(10.0f);
		cerr << "INFO: pressed Q key";
		break;
	}
	case 'e': case 'E': {
		ppc->Roll(-10.0f);
		cerr << "INFO: pressed E key";
		break;
	}
	case 'z': case 'Z': {
		ppc->Pitch(10.0f);
		cerr << "INFO: pressed Z key";
		break;
	}
	case 'c': case 'C': {
		ppc->Pitch(-10.0f);
		cerr << "INFO: pressed C key";
		break;
	}
	case 'r': case 'R': {
		ppc->Yaw(10.0f);
		cerr << "INFO: pressed R key";
		break;
	}
	case 'f': case 'F': {
		ppc->Yaw(-10.0f);
		cerr << "INFO: pressed F key";
		break;
	}
	case '=': {
		ppc->zoom(-10.0f);
		cerr << "INFO: pressed + key";
		break;
	}
	case '-': {
		ppc->zoom(10.0f);
		cerr << "INFO: pressed - key";
		break;
	}
					
	default:
		cerr << "INFO: do not understand keypress" << endl;
		return;
	}
	scene->Render();
}

// load a tiff image to pixel buffer
void FrameBuffer::LoadTiff(char* fname) {
	TIFF* in = TIFFOpen(fname, "r");
	if (in == NULL) {
		cerr << fname << " could not be opened" << endl;
		return;
	}

	int width, height;
	TIFFGetField(in, TIFFTAG_IMAGEWIDTH, &width);
	TIFFGetField(in, TIFFTAG_IMAGELENGTH, &height);
	if (w != width || h != height) {
		w = width;
		h = height;
		delete[] pix;
		pix = new unsigned int[w*h];
		size(w, h);
		glFlush();
		glFlush();
	}

	if (TIFFReadRGBAImage(in, w, h, pix, 0) == 0) {
		cerr << "failed to load " << fname << endl;
	}

	TIFFClose(in);
}

// save as tiff image
void FrameBuffer::SaveAsTiff(char *fname) {

	TIFF* out = TIFFOpen(fname, "w");

	if (out == NULL) {
		cerr << fname << " could not be opened" << endl;
		return;
	}

	TIFFSetField(out, TIFFTAG_IMAGEWIDTH, w);
	TIFFSetField(out, TIFFTAG_IMAGELENGTH, h);
	TIFFSetField(out, TIFFTAG_SAMPLESPERPIXEL, 4);
	TIFFSetField(out, TIFFTAG_BITSPERSAMPLE, 8);
	TIFFSetField(out, TIFFTAG_ORIENTATION, ORIENTATION_TOPLEFT);
	TIFFSetField(out, TIFFTAG_PLANARCONFIG, PLANARCONFIG_CONTIG);
	TIFFSetField(out, TIFFTAG_PHOTOMETRIC, PHOTOMETRIC_RGB);

	for (uint32 row = 0; row < (unsigned int)h; row++) {
		TIFFWriteScanline(out, &pix[(h - row - 1) * w], row);
	}

	TIFFClose(out);
}



void FrameBuffer::Set(unsigned int color) {

	for (int uv = 0; uv < w*h; uv++)
		pix[uv] = color;

}


void FrameBuffer::SetSafe(int u, int v,
	unsigned int color) {

	if (u < 0 || u > w - 1 || v < 0 || v > h - 1)
		return;

	Set(u, v, color);

}

void FrameBuffer::Set(int u, int v, unsigned int color) {

	pix[(h - 1 - v)*w + u] = color;

}


void FrameBuffer::SetChecker(int cw, unsigned int col0,
	unsigned int col1) {

	for (int v = 0; v < h; v++) {
		for (int u = 0; u < w; u++) {
			int cu, cv;
			cu = u / cw;
			cv = v / cw;
			if ((cu+cv)%2)
				Set(u, v, col0);
			else
				Set(u, v, col1);
		}
	}


}


void FrameBuffer::DrawPoint2D(V3 P, int psize, unsigned int color) {


	int up = (int)P[0];
	int vp = (int)P[1];

	for (int v = vp - psize / 2; v < vp + psize / 2; v++) {
		for (int u = up - psize / 2; u < up + psize / 2; u++) {
			SetSafe(u, v, color);
		}
	}
}

void FrameBuffer::DrawPoint3D(V3 P, PPC* ppc, int psize,
	unsigned int color) {

	V3 Pp;
	if (!ppc->Project(P, Pp))
		return;

	// z-buffer check
	if (IsFarther((int)Pp[0], (int)Pp[1], Pp[2]))
		return;

	DrawPoint2D(Pp, psize, color);

}

void FrameBuffer::Draw3DSegment(unsigned int color, PPC* ppc,
	V3 V0, V3 V1) {

	V3 pV0, pV1;
	if (!ppc->Project(V0, pV0))
		return;
	if (!ppc->Project(V1, pV1))
		return;
	Draw2DSegment(color, pV0, pV1);
}

void FrameBuffer::Draw3DSegment(V3 C0, V3 C1, PPC* ppc,
	V3 V0, V3 V1) {

	V3 pV0, pV1;
	if (!ppc->Project(V0, pV0))
		return;
	if (!ppc->Project(V1, pV1))
		return;
	Draw2DSegment(C0, C1, pV0, pV1);
}


void FrameBuffer::Draw2DSegment(unsigned int color, V3 pV0, V3 pV1) {

	V3 v2d0 = pV0;
	V3 v2d1 = pV1;
	v2d0[2] = 0.0f;
	v2d1[2] = 0.0f;
	int pixn = (int)((v2d0 - v2d1).length() + 2);
	for (int si = 0; si < pixn; si++) {
		V3 currP = pV0 + (pV1 - pV0) * (float)si / (float)(pixn - 1);
		SetSafe((int)currP[0], (int)currP[1], color);
	}

}

int FrameBuffer::IsFarther(int u, int v, float z) {

	if (u < 0 || v < 0 || u > w - 1 || v > h - 1)
		return 1;
	float currz = GetZB(u, v);
	return (z < currz);

}

void FrameBuffer::Draw2DSegment(V3 C0, V3 C1, V3 pV0, V3 pV1) {

	V3 v2d0 = pV0;
	V3 v2d1 = pV1;
	v2d0[2] = 0.0f;
	v2d1[2] = 0.0f;
	int pixn = (int)((v2d0 - v2d1).length() + 2);
	for (int si = 0; si < pixn; si++) {
		V3 currP = pV0 + (pV1 - pV0) * (float)si / (float)(pixn - 1);
		V3 currC = C0 + (C1 - C0) * (float)si / (float)(pixn - 1);
		unsigned int color = currC.GetColor();
		int u = (int)currP[0];
		int v = (int)currP[1];
		if (IsFarther(u, v, currP[2]))
			continue;
		SetSafe(u, v, color);
		SetSafeZB(u, v, currP[2]);
	}

}


// Rectangle
void FrameBuffer::drawRectangle(int x, int y, int w, int h) {
	for (int si = 0; si < h; si++) {
		for (int sj = 0; sj < w; sj++) {
			SetSafe(x + sj, y + si, 0xFF000000);
		}
	}
}

// Circle
void FrameBuffer::drawCircle(int xc, int yc, int r) {
	int x = 0, y = r;
	int d = 3 - 2 * r;
	drawSymmetric(xc, yc, x, y);
	while (y >= x) {
		if (d > 0) {
			y--;
			d = d + 4 * (x - y) + 10;
		}
		else {
			d = d + 4 * x + 6;
		}
		x++;

		drawSymmetric(xc, yc, x, y);
	}
}

void FrameBuffer::drawSymmetric(int xc, int yc, int x, int y) {
	SetSafe(xc + x, yc + y, 0xFF000000);
	SetSafe(xc + x, yc - y, 0xFF000000);
	SetSafe(xc - x, yc + y, 0xFF000000);
	SetSafe(xc - x, yc - y, 0xFF000000);
	SetSafe(xc + y, yc + x, 0xFF000000);
	SetSafe(xc + y, yc - x, 0xFF000000);
	SetSafe(xc - y, yc + x, 0xFF000000);
	SetSafe(xc - y, yc - x, 0xFF000000);
}

// Line
void FrameBuffer::drawLine(int x1, int y1, int x2, int y2, unsigned int color = 0xFF000000) {
	bool steep = abs(y1 - y2) > abs(x1 - x2);
	if (steep) {
		swap(x1, y1);
		swap(x2, y2);
	}
	if (x1 > x2) {
		swap(x1, x2);
		swap(y1, y2);
	}

	int dx = x2 - x1;
	int dy = abs(y2 - y1);
	int err = dx >> 1;
	int y = y1;
	int ystep = (y1 < y2) ? 1 : -1;

	for (int x = x1; x <= x2; ++x) {
		if (steep) {
			SetSafe(y, x, color);
		}
		else {
			SetSafe(x, y, color);
		}
		err -= dy;
		if (err < 0) {
			y += ystep;
			err += dx;
		}
	}
}

void FrameBuffer::drawLine3D(V3 P1, V3 P2, PPC* ppc, unsigned int color = 0xFF000000) {
	V3 PP1, PP2;
	if (!ppc->Project(P1, PP1)) return;
	if (!ppc->Project(P2, PP2)) return;
	drawLine((int)(PP1[0] + 0.5f), (int)(PP1[1] + 0.5f), (int)(PP2[0] + 0.5f), (int)(PP2[1] + 0.5f), color);
}

void FrameBuffer::drawLine3D_colorinterp(V3 P1, V3 P2, V3 C1, V3 C2, PPC* ppc) {
	V3 PP1, PP2;
	if (!ppc->Project(P1, PP1)) return;
	if (!ppc->Project(P2, PP2)) return;
	bool steep = abs((int)PP1[1] - (int)PP2[1]) > abs((int)PP1[0] - (int)PP2[0]);
	if (steep) {
		swap(PP1[0], PP1[1]);
		swap(PP2[0], PP2[1]);
	}
	if (PP1[0] > PP2[0]) {
		swap(PP1, PP2);
		swap(C1, C2);
	}
	int x1 = (int)(PP1[0] + 0.5f);
	int y1 = (int)(PP1[1] + 0.5f);
	int x2 = (int)(PP2[0] + 0.5f);
	int y2 = (int)(PP2[1] + 0.5f);
	int dx = x2 - x1;
	int dy = abs(y2 - y1);
	int err = dx >> 1;
	int y = y1;
	int ystep = (y1 < y2) ? 1 : -1;
	for (int x = x1; x <= x2; ++x) {
		float t = (dx == 0) ? 0.0f : (float)(x - x1) / (float)dx;
		V3 C = C1 * (1.0f - t) + C2 * t;
		unsigned int color =
			((unsigned int)(C[0] * 255.0f) << 16) +
			((unsigned int)(C[1] * 255.0f) << 8) +
			((unsigned int)(C[2] * 255.0f)) +
			(0xFF000000);
		if (steep) {
			SetSafe(y, x, color);
		}
		else {
			SetSafe(x, y, color);
		}
		err -= dy;
		if (err < 0) {
			y += ystep;
			err += dx;
		}
	}
}

// Triangle
void FrameBuffer::drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
	drawLine(x1, y1, x2, y2);
	drawLine(x2, y2, x3, y3);
	drawLine(x3, y3, x1, y1);
}

// Name the first three letters of Qiankuan
void FrameBuffer::drawName(int x, int y) {
	// draw Q
	drawCircle(x - 200, y, 50);
	drawLine(x - 200, y, x - 160, y + 50);
	// draw I
	drawRectangle(x - 15, y - 50, 30, 100);
	// draw A
	drawTriangle(x + 150, y, x + 250, y, x + 200, y - 50);
	drawLine(x + 150, y, x + 150, y + 50);
	drawLine(x + 250, y, x + 250, y + 50);
}


void FrameBuffer::SetZB(float z0) {

	for (int uv = 0; uv < w * h; uv++)
		zb[uv] = z0;

}

void FrameBuffer::SetZB(int u, int v, float z) {

	zb[(h - 1 - v) * w + u] = z;

}

void FrameBuffer::SetSafeZB(int u, int v, float z) {

	if (u < 0 || u > w - 1 || v < 0 || v > h - 1)
		return;

	SetZB(u, v, z);

}


unsigned int FrameBuffer::Get(int u, int v) {

	return pix[(h - 1 - v) * w + u];

}

float FrameBuffer::GetZB(int u, int v) {

	return zb[(h - 1 - v) * w + u];

}

void FrameBuffer::DrawFillTriangle(V3 p0, V3 p1, V3 p2, V3 c0, V3 c1, V3 c2) {
	// 1. bounding box
    int minX = (int)std::floor(std::min({ p0[0], p1[0], p2[0] }));
    int maxX = (int)std::ceil (std::max({ p0[0], p1[0], p2[0] }));
    int minY = (int)std::floor(std::min({ p0[1], p1[1], p2[1] }));
    int maxY = (int)std::ceil (std::max({ p0[1], p1[1], p2[1] }));

    minX = std::max(minX, 0);
    minY = std::max(minY, 0);
    maxX = std::min(maxX, w - 1);
    maxY = std::min(maxY, h - 1);

	// 2. denomination for barycentric coordinates
    float denom = ( (p1[1] - p2[1]) * (p0[0] - p2[0]) +
                    (p2[0] - p1[0]) * (p0[1] - p2[1]) );
    if (fabs(denom) < 1e-6f) return;

	// 3.rasterization
    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            float alpha = ((p1[1] - p2[1]) * (x - p2[0]) + (p2[0] - p1[0]) * (y - p2[1])) / denom;
            float beta  = ((p2[1] - p0[1]) * (x - p2[0]) + (p0[0] - p2[0]) * (y - p2[1])) / denom;
            float gamma = 1.0f - alpha - beta;

            if (alpha >= 0 && beta >= 0 && gamma >= 0) {
                // 4. interpolate 1/z
                float invz = alpha * p0[2] + beta * p1[2] + gamma * p2[2];

				// 5. Z-buffer test
				int y_flipped = h - 1 - y;
                int idx = y_flipped * w + x;
                if (invz > zb[idx]) {
                    zb[idx] = invz;

					// 6. color interpolation
                    V3 color = c0 * alpha + c1 * beta + c2 * gamma;
                    unsigned int col = color.GetColor();
                    pix[idx] = col;
                }
            }
        }
    }
}