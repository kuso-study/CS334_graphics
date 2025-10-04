#pragma once
#include "gui.h"
#include "framebuffer.h"
#include "TM.h"
class PPC;

class Scene {
public:
	GUI *gui;
	FrameBuffer *fb;
	TM tm;
	int tmsN;
	TM* tms;
	PPC* ppc;
	V3 L;	// light position
	V3 V;	// view position
	float ka = 0.04f;
	float ks = 0.02f;
	float shininess = 10.0f;
	bool lighted = false;
	Scene();
	void DBG();
	void Scene::NewButton();
	void Scene::Render();
	void Scene::LightOn();
	void Scene::LightRender();
	void XP();
	void XM();
	void YP();
	void YM();
	void ZP();
	void ZM();
};

extern Scene *scene;