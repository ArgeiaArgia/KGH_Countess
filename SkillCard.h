#pragma once
#include "Object.h"
#include "ISelectable.h"
class Texture;
class SkillChooseScene;
class SkillCard : public Object
{
public:
	SkillCard();
	~SkillCard() override;
	virtual void OnTweenEnded(int _id) override;
public:
	void Update() override;
	void Render(HDC _hdc) override;
public:
	void SetHideTweenID(int _id, bool _showAgain) 
	{
		m_hideTweenID = _id; 
		m_showAgain = _showAgain;
	}
	void InitializeSkill(SkillType _type);
	void InitializeScene(SkillChooseScene* _scene) { m_scene = _scene; }
protected:
	SkillType m_skillType;
	Texture* m_pTex;
	SkillChooseScene* m_scene;

	int m_hideTweenID;
	int m_showTweenID;

	bool m_showAgain;
};

