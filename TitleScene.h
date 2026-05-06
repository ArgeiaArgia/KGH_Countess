#pragma once
#include "Scene.h"
class TitleScene : public Scene
{
public:
	TitleScene();
	void Init() override;
	void Update() override;
	void Render(HDC _hdc) override;
};

