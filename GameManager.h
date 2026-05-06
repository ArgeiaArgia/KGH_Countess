#pragma once
class GameManager
{
	DECLARE_SINGLE(GameManager);
public:
	void Init();
	void Progress();
public:
	void SetCurrentAction(ActionType _action);
	void SetSkill(SkillType _type, ActionType _acionType = ActionType::SKILL);
	ActionType GetCurrentAction() const { return m_currentAction; }
	void SetCardSetting(int _min, int _max, std::vector<HolderType> _activeHolders);
	void setReductionSPFunc(std::function<void()> _func) { m_reductionSPFunc = _func; }
	void UseHiddenSkill();
protected:
	ActionType m_currentAction = ActionType::TURN;
	std::function<void()> m_skill = nullptr;
	std::function<void()> m_reductionSPFunc = nullptr;
};