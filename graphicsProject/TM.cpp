#include "TM.h"

#include <fstream>
#include <iostream>

using namespace std;

void TM::DrawPoints(unsigned int color, int psize, PPC *ppc, 
	FrameBuffer *fb) {

	for (int vi = 0; vi < vertsN; vi++) {
		fb->DrawPoint3D(verts[vi], ppc, psize, color);
	}

}

void TM::Translate(V3 tv) {

	for (int vi = 0; vi < vertsN; vi++) {
		verts[vi] = verts[vi] + tv;
	}

}


V3 TM::GetCenter() {

	V3 ret(0.0f, 0.0f, 0.0f);
	for (int vi = 0; vi < vertsN; vi++) {
		ret = ret + verts[vi];
	}
	return ret / (float) vertsN;

}

void TM::RotateAboutArbitraryAxis(V3 aO, V3 ad, float theta) {

	for (int vi = 0; vi < vertsN; vi++) {
		//verts[vi] = verts[vi].RotateThisPointAboutArbitraryAxis(aO, ad, theta);
		verts[vi] = verts[vi].rotate(aO, ad, theta);
	}

}

void TM::Position(V3 newCenter) {

	V3 oldCenter = GetCenter();
	Translate(newCenter - oldCenter);

}


// loading triangle mesh from a binary file, i.e., a .bin file from geometry folder
void TM::LoadBin(char* fname) {

	ifstream ifs(fname, ios::binary);
	if (ifs.fail()) {
		cerr << "INFO: cannot open file: " << fname << endl;
		return;
	}

	ifs.read((char*)&vertsN, sizeof(int));
	char yn;
	ifs.read(&yn, 1); // always xyz
	if (yn != 'y') {
		cerr << "INTERNAL ERROR: there should always be vertex xyz data" << endl;
		return;
	}
	if (verts)
		delete verts;
	verts = new V3[vertsN];

	ifs.read(&yn, 1); // cols 3 floats
	if (colors)
		delete colors;
	colors = 0;
	if (yn == 'y') {
		colors = new V3[vertsN];
	}

	ifs.read(&yn, 1); // normals 3 floats
	if (normals)
		delete[]normals;
	normals = 0;
	if (yn == 'y') {
		normals = new V3[vertsN];
	}

	ifs.read(&yn, 1); // texture coordinates 2 floats
	float* tcs = 0; // don't have texture coordinates for now
	if (tcs)
		delete[]tcs;
	tcs = 0;
	if (yn == 'y') {
		tcs = new float[vertsN * 2];
	}


	ifs.read((char*)verts, vertsN * 3 * sizeof(float)); // load verts

	if (colors) {
		ifs.read((char*)colors, vertsN * 3 * sizeof(float)); // load colors
	}

	if (normals)
		ifs.read((char*)normals, vertsN * 3 * sizeof(float)); // load normals

	if (tcs)
		ifs.read((char*)tcs, vertsN * 2 * sizeof(float)); // load texture coordinates

	ifs.read((char*)&trisN, sizeof(int));
	if (tris)
		delete tris;
	tris = new unsigned int[trisN * 3];
	ifs.read((char*)tris, trisN * 3 * sizeof(unsigned int)); // read tiangles

	ifs.close();

	cerr << "INFO: loaded " << vertsN << " verts, " << trisN << " tris from " << endl << "      " << fname << endl;
	cerr << "      xyz " << ((colors) ? "rgb " : "") << ((normals) ? "nxnynz " : "") << ((tcs) ? "tcstct " : "") << endl;

}

void TM::SetAsAxisAlignedBox() {
	// find min/max corner
	V3 vmin = V3{ FLT_MAX, FLT_MAX, FLT_MAX };
	V3 vmax = V3{ -FLT_MAX, -FLT_MAX, -FLT_MAX };

	for (int i = 0; i < vertsN; i++) {
		V3& v = verts[i];
		for (int j = 0; j < 3; j++) {
			if (v[j] < vmin[j]) vmin[j] = v[j];
			if (v[j] > vmax[j]) vmax[j] = v[j];
		}
	}

	
	vertsN = 8;
	verts = new V3[vertsN];

	verts[0] = V3(vmin[0], vmin[1], vmin[2]);
	verts[1] = V3(vmax[0], vmin[1], vmin[2]);
	verts[2] = V3(vmax[0], vmax[1], vmin[2]);
	verts[3] = V3(vmin[0], vmax[1], vmin[2]);
	verts[4] = V3(vmin[0], vmin[1], vmax[2]);
	verts[5] = V3(vmax[0], vmin[1], vmax[2]);
	verts[6] = V3(vmax[0], vmax[1], vmax[2]);
	verts[7] = V3(vmin[0], vmax[1], vmax[2]);

	trisN = 12;
	tris = new unsigned int[trisN * 3] {
			0, 1, 2, 0, 2, 3,
			4, 6, 5, 4, 7, 6,
			0, 5, 1, 0, 4, 5,
			3, 2, 6, 3, 6, 7,
			0, 3, 7, 0, 7, 4,
			1, 5, 6, 1, 6, 2
		};

	colors = new V3[vertsN];
	for (int i = 0; i < vertsN; i++) {
		colors[i] = V3(0.1, 0.1, 1);
	}
}

void TM::SetPosition(V3 center) {
	V3 c = GetCenter();
	V3 t = center - c;
	for (int i = 0; i < vertsN; i++) {
		verts[i] = verts[i] + t;
	}
}

void TM::SetScale(float scale) {
	V3 c = GetCenter();
	for (int i = 0; i < vertsN; i++) {
		verts[i] = c + (verts[i] - c) * scale;
	}
}

void TM::RenderWireFrame(PPC* ppc, FrameBuffer* fb) {
	for (int ti = 0; ti < trisN; ti++) {
		// get triangle vertices
		unsigned int* tri = &tris[ti * 3];
		V3 v0 = verts[tri[0]];
		V3 v1 = verts[tri[1]];
		V3 v2 = verts[tri[2]];
		
		// project triangle vertices
		V3 p0, p1, p2;
		if (!ppc->Project(v0, p0)) continue;
		if (!ppc->Project(v1, p1)) continue;
		if (!ppc->Project(v2, p2)) continue;

		// draw edges with color interpolation
		V3 c0 = (colors) ? colors[tri[0]] : V3(0,0,0);
		V3 c1 = (colors) ? colors[tri[1]] : V3(0, 0, 0);
		V3 c2 = (colors) ? colors[tri[2]] : V3(0, 0, 0);

		fb->drawLine3D_colorinterp(v0, v1, c0, c1, ppc);
		fb->drawLine3D_colorinterp(v1, v2, c1, c2, ppc);
		fb->drawLine3D_colorinterp(v2, v0, c2, c0, ppc);
	}
}

void TM::RenderWireFrame(unsigned int color, PPC* ppc, FrameBuffer* fb) {
	for (int ti = 0; ti < trisN; ti++) {
		// get triangle vertices
		unsigned int* tri = &tris[ti * 3];
		V3 v0 = verts[tri[0]];
		V3 v1 = verts[tri[1]];
		V3 v2 = verts[tri[2]];

		// project triangle vertices
		V3 p0, p1, p2;
		if (!ppc->Project(v0, p0)) continue;
		if (!ppc->Project(v1, p1)) continue;
		if (!ppc->Project(v2, p2)) continue;

		// draw edges with color interpolation
		V3 c0 = (colors) ? colors[tri[0]] : V3(0, 0, 0);
		V3 c1 = (colors) ? colors[tri[1]] : V3(0, 0, 0);
		V3 c2 = (colors) ? colors[tri[2]] : V3(0, 0, 0);

		fb->drawLine3D_colorinterp(v0, v1, c0, c1, ppc);
		fb->drawLine3D_colorinterp(v1, v2, c1, c2, ppc);
		fb->drawLine3D_colorinterp(v2, v0, c2, c0, ppc);
	}
}

void TM::VisualizeNormals(float nl, PPC* ppc, FrameBuffer* fb) {

	if (!normals)
		return;
	V3 x;
	for (int vi = 0; vi < vertsN; vi++) {
		x = normals[vi];
		x.normalize();
		fb->Draw3DSegment(colors[vi], V3(1.0f, 0.0f, 0.0f), ppc,
			verts[vi], verts[vi] + x * nl);
	}

}

void TM::LightD(V3 ld, float ka) {

	for (int vi = 0; vi < vertsN; vi++) {
		colors[vi] = V3(1.0f, 0.0f, 0.0f);
		colors[vi] = colors[vi].Light(normals[vi], ld, ka);
	}

}

void TM::LightP(V3 L, float ka) {

	for (int vi = 0; vi < vertsN; vi++) {
		colors[vi] = V3(1.0f, 0.0f, 0.0f);
		V3 ld = (L - verts[vi]);
		ld.normalize();
		colors[vi] = colors[vi].Light(normals[vi], ld, ka);
	}

}

void TM::LightP(V3 L, V3 V, float ka, float ks, float shininess) {	//Phong light version

	for (int vi = 0; vi < vertsN; vi++) {
		colors[vi] = V3(1.0f, 0.0f, 0.0f);
		V3 ld = (L - verts[vi]);
		V3 vd = (V - verts[vi]);
		ld.normalize();
		vd.normalize();
		colors[vi] = colors[vi].LightPhong(normals[vi], ld, vd, ka, ks, shininess);
	}

}


void TM::RenderFilled(PPC* ppc, FrameBuffer* fb) {
	for (int ti = 0; ti < trisN; ti++) {
		unsigned int* tri = &tris[ti * 3];
		V3 v0 = verts[tri[0]];
		V3 v1 = verts[tri[1]];
		V3 v2 = verts[tri[2]];

		V3 p0, p1, p2;
		if (!ppc->Project(v0, p0)) continue;
		if (!ppc->Project(v1, p1)) continue;
		if (!ppc->Project(v2, p2)) continue;

		V3 c0 = (colors) ? colors[tri[0]] : V3(1, 0, 0);
		V3 c1 = (colors) ? colors[tri[1]] : V3(0, 1, 0);
		V3 c2 = (colors) ? colors[tri[2]] : V3(0, 0, 1);

		fb->DrawFillTriangle(p0, p1, p2, c0, c1, c2); 
	}
}