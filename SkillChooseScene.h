#pragma once
#include "Scene.h"
class Canvas;
class SkillCard;
class SkillChooseScene : public Scene
{
public:
	void Init() override;
	void Update() override;
public:
	void SelectedSkill(SkillType _type);
	void NextPlayerTurn();
protected:
	Canvas* CreateMainCanvas();
protected:
	Canvas* m_mainCanvas;
	Canvas* m_backgroundCanvas;
	TurnType m_currentPlayer;

	bool m_canSelect = true;
	vector<SkillCard*> m_skillCards;
};

