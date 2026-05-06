#pragma once
#include "Object.h"
class TitleIcon :
    public Object
{
public:
    TitleIcon();
	virtual ~TitleIcon() override;
public:
    void Update() override;
    void Render(HDC _hdc) override;
    void OnTweenEnded(int _id) override;
private:
	class Texture* m_pTex;
};

