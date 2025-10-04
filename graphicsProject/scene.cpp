#include "GL/glew.h"
#include<vector>
#include "scene.h"
#include "v3.h"
#include "m33.h"
#include "ppc.h"
#include"TM.h"
Scene *scene;


#include <iostream>
#include <fstream>
#include <strstream>
#include<algorithm>

using namespace std;

Scene::Scene() {

	int u0 = 20;
	int v0 = 40;
	int h = 400;
	int w = 600;
	// create camera
	float hfov = 60.0f;
	ppc = new PPC(hfov, w,h);
	fb = new FrameBuffer(u0, v0, w, h, ppc);
	fb->position(u0, v0);
	fb->label("SW Framebuffer");
	fb->show();
	fb->redraw();

	gui = new GUI();
	gui->show();
	gui->uiw->position(u0, v0 + fb->h + v0);

	tmsN = 1;
	tms = new TM[tmsN];
	tms[0].LoadBin("geometry/teapot1K.bin");
	//tms[0].LoadBin("geometry/teapot57K.bin");
	tms[0].Position(V3(0.0f, 0.0f, -150.0f));

	Render();
	L = tms[0].GetCenter() + V3(0.0f, 0.0f, 30.0f);
	V = ppc->C;
}

void Scene::Render() {

	// clear framebuffer
	fb->Set(0xFFFFFFFF);
	fb->SetZB(0.0f); // 1/w = 0.0f means infinitely far away

	for (int tmi = 0; tmi < tmsN; tmi++) {
		tms[tmi].RenderFilled(ppc, fb);
	}
	fb->redraw();
	Fl::check();
}


void Scene::DBG() {
	cerr << endl;
	// SM2: fixed parameters and object, moving point light
	{
		V3 ld(0.0f, 0.0f, 1.0f);
		/*float ka = 0.04f;
		float ks = 0.02f;
		float shininess = 0.01f;*/
		V3 teapotCenter = tms[0].GetCenter();
		//V3 L = teapotCenter + V3(0.0f, 0.0f, 30.0f);
		//V3 V = ppc->C;
		for (int fi = 0; fi < 360; fi++) {
			fb->Set(0xFFFFFFFF);
			fb->SetZB(0.0f);
			tms[0].LightP(L, V, ka, ks, shininess);
			Render();
			fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
			fb->redraw();
			Fl::check();
			L = L.RotateThisPointAboutArbitraryAxis(teapotCenter,
				V3(0.0f, 1.0f, 0.0f),
				1.0f);
			//			L = L + V3(0.0f, 0.0f, -.1f);
		}
		return;
		tms[0].VisualizeNormals(9.0f, ppc, fb);
		fb->redraw();
		return;
	}


	{	
		cerr << endl;
		cerr << "INFO: pressed DBG button on GUI" << endl;
	}
}

void Scene::LightOn() {
	if (!lighted) {
		lighted = true;
		fb->Set(0xFFFFFFFF);
		fb->SetZB(0.0f);
		tms[0].LightP(L, V, ka, ks, shininess);
		Render();
		fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
		fb->redraw();
	}
	else {
		lighted = false;
		tms[0].LoadBin("geometry/teapot1K.bin");
		tms[0].Position(V3(0.0f, 0.0f, -150.0f));
		Render();
		fb->redraw();
	}
	
}

void Scene::LightRender() {
	fb->Set(0xFFFFFFFF);
	tms[0].LightP(L, V, ka, ks, shininess);
	Render();
	fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
	fb->redraw();
}

void Scene::XP() {
		cerr << endl;
		cerr << "INFO: pressed XP button on GUI" << endl;
		L = L + V3(10.0f, 0.0f, 0.0f);
		tms[0].LightP(L, V, ka, ks, shininess);
		Render();
		fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
		fb->redraw();
}

void Scene::XM() {
		cerr << endl;
		cerr << "INFO: pressed XM button on GUI" << endl;
		L = L + V3(-10.0f, 0.0f, 0.0f);
		tms[0].LightP(L, V, ka, ks, shininess);
		Render();
		fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
		fb->redraw();
}

void Scene::YP() {
		cerr << endl;
		cerr << "INFO: pressed YP button on GUI" << endl;
		L = L + V3(0.0f, 10.0f, 0.0f);
		tms[0].LightP(L, V, ka, ks, shininess);
		Render();
		fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
		fb->redraw();
}

void Scene::YM() {
		cerr << endl;
		cerr << "INFO: pressed YM button on GUI" << endl;
		L = L + V3(0.0f, -10.0f, 0.0f);
		tms[0].LightP(L, V, ka, ks, shininess);
		Render();
		fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
		fb->redraw();
}

void Scene::ZP() {
		cerr << endl;
		cerr << "INFO: pressed ZP button on GUI" << endl;
		L = L + V3(0.0f, 0.0f, 10.0f);
		tms[0].LightP(L, V, ka, ks, shininess);
		Render();
		fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
		fb->redraw();
}

void Scene::ZM() {
		cerr << endl;
		cerr << "INFO: pressed ZM button on GUI" << endl;
		L = L + V3(0.0f, 0.0f, -10.0f);
		tms[0].LightP(L, V, ka, ks, shininess);
		Render();
		fb->DrawPoint3D(L, ppc, 13, 0xFF00FFFF);
		fb->redraw();
}



void Scene::NewButton() {
	cerr << "INFO: pressed New button on GUI" << endl;
}

//void Scene::Render(PPC* ppc) {
//	fb->Set(0xFFFFFFFF);
//	tm.RenderWireFrame(ppc, fb);
//	fb->redraw();
//	Fl::check();
//}
