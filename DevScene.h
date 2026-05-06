#pragma once
#include "Scene.h"
#include "Enums.h"
class Canvas;

class DevScene : public Scene
{
public:
    // Scene을(를) 통해 상속됨
    void Init() override;
    void Update() override;
    void Render(HDC _hdc) override;

protected:
    void SpawnCardHolders();
    Canvas* createMainCanvas();
    void createSkillUI(Canvas* _canvas, int _num, int _cost, SkillType _skillType, const std::wstring& _skillName, std::function<bool()> _predicate);

private:
    Canvas* m_mainCanvas;
    Canvas* m_backgroundCanvas;

	bool m_initialized = false;
};