#pragma once
#include "Object.h"

class TitleBackground :
    public Object
{
public:
    TitleBackground();
	virtual ~TitleBackground() override;
    public:
    void Update() override;
	void Render(HDC _hdc) override;
private:
	class Texture* m_pTex;
};

