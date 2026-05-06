#pragma once
class SkillManager
{
	DECLARE_SINGLE(SkillManager);
public:
	void Init();
	void InvokeTargetedSkill(SkillType _type, HolderType _playerHolder, HolderType _opponentHolder);
	SkillType GetHiddenSkill(TurnType _player);
	void setHiddenSkill(TurnType _player, bool _canUsed);
	void AddHidenSkill(TurnType _player, SkillType _skill);
	std::wstring getSkillName(SkillType _skillType);
	void setSkillName(SkillType _skillType, std::wstring _skillName);
protected:
	void AddNumberSkill(int value);
	void OpponentDecreaseNumberSkill(HolderType _target);
	void UseCardSkill();
	void Swap();
	void TargetRerollAllSkill();
protected:
	std::unordered_map<TurnType, SkillType> m_hiddenSkill;
	std::unordered_map<TurnType, bool> m_canUseSkill;
	std::unordered_map<SkillType, std::wstring> m_skillNameMap;
};