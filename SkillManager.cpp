#include "pch.h"
#include "SkillManager.h"
#include "CardManager.h"
#include "GameManager.h"
#include "DefineValues.h"

void SkillManager::Init() {
    setSkillName(SkillType::INCREASE_NUMBER, TEXT("선택한 카드 1장 숫자 1 증가"));
    setSkillName(SkillType::DECREASE_NUMBER, TEXT("선택한 카드 1장 숫자 1 감소"));
    setSkillName(SkillType::OPPONENT_DECREASE_NUMBER, TEXT("상대 랜덤 카드 숫자 1 감소"));
    setSkillName(SkillType::USE_CARD, TEXT("선택한 카드 1장 사용"));
    setSkillName(SkillType::SWAP_WITH_TARGET, TEXT("선택한 필드 카드와 자신 카드 1장 변경"));
    setSkillName(SkillType::SWAP_WITH_OPPONENT, TEXT("선택한 상대 카드와 자신의 카드 1장 변경"));
    setSkillName(SkillType::TARGET_REROLL_ALL, TEXT("공유 필드 전체 리롤"));
}

void SkillManager::InvokeTargetedSkill(SkillType _type, HolderType _playerHolder, HolderType _opponentHolder) {
    GET_SINGLE(CardManager)->ActiveHoldersForCurrentTurn();
    switch (_type) {
        case SkillType::INCREASE_NUMBER:
            AddNumberSkill(SKILL_INCREASE_VALUE);
            break;
        case SkillType::DECREASE_NUMBER:
            AddNumberSkill(-SKILL_INCREASE_VALUE);
            break;
        case SkillType::OPPONENT_DECREASE_NUMBER:
            OpponentDecreaseNumberSkill(_opponentHolder);
            break;
        case SkillType::USE_CARD:
            UseCardSkill();
            break;
        case SkillType::SWAP_WITH_TARGET:
        case SkillType::SWAP_WITH_OPPONENT:
            Swap();
            break;
        case SkillType::TARGET_REROLL_ALL:
            TargetRerollAllSkill();
            break;
        default:
            break;
    }
}

SkillType SkillManager::GetHiddenSkill(TurnType _player) {
    if (m_canUseSkill[_player])
        return m_hiddenSkill[_player];
    else
        return SkillType::END;
}

void SkillManager::setHiddenSkill(TurnType _player, bool _canUsed) {
    m_canUseSkill[_player] = _canUsed;
}

void SkillManager::AddHidenSkill(TurnType _player, SkillType _skill) {
    m_hiddenSkill[_player] = _skill;
    m_canUseSkill[_player] = true;
}

std::wstring SkillManager::getSkillName(SkillType _skillType) {
    auto it = m_skillNameMap.find(_skillType);

    if (it == m_skillNameMap.end())
        return L"NULL";

    return it->second;
}

void SkillManager::setSkillName(SkillType _skillType, std::wstring _skillName) {
    m_skillNameMap[_skillType] = _skillName;
}

void SkillManager::AddNumberSkill(int value) {
    GET_SINGLE(CardManager)->AddNumberToSelectedCards(value);
}

void SkillManager::OpponentDecreaseNumberSkill(HolderType _target) {
    if (GET_SINGLE(CardManager)->GetHolderNumSum(_target) <= 3) {
        GET_SINGLE(GameManager)->SetCurrentAction(ActionType::TURN);
        return;
    }
    srand((unsigned int)time(nullptr));
    bool isSuccess = false;
    while (!isSuccess) {
        int randomIdx = rand() % 3;
        isSuccess = GET_SINGLE(CardManager)->AddNumberToCardInHolder(_target, randomIdx, -1);
    }
}

void SkillManager::UseCardSkill() {
    GET_SINGLE(CardManager)->UseSelectedCards();
}

void SkillManager::Swap() {
    GET_SINGLE(CardManager)->SwapSelectedCard();
    GET_SINGLE(CardManager)->SetCanUseAnyShape(false);

}

void SkillManager::TargetRerollAllSkill() {
    //cout << "Reroll All Target Cards" << endl;
    //GET_SINGLE(CardManager)->UseSelectedCards();
}
