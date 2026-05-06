#include "pch.h"
#include "DefineValues.h"
#include "GameManager.h"
#include "TurnManager.h"
#include "CardManager.h"
#include "SkillManager.h"
#include "PlayerController.h"
#include "ResourceManager.h"

void GameManager::Init()
{
	GET_SINGLE(TurnManager)->Register1PTurnEvent(std::bind(&GameManager::SetCurrentAction, this, ActionType::TURN));
	GET_SINGLE(TurnManager)->Register2PTurnEvent(std::bind(&GameManager::SetCurrentAction, this, ActionType::TURN));
}

void GameManager::Progress()
{
	std::function<void()> turnEndCallback = nullptr;

	switch (m_currentAction)
	{
	case ActionType::TURN:
	{
		turnEndCallback = [this]()
			{
				bool p1 = GET_SINGLE(TurnManager)->turn;
				int turnCnt = GET_SINGLE(TurnManager)->GetTurnCount();
				GET_SINGLE(TurnManager)->NextTurn();
				GET_SINGLE(PlayerController)->endAct(turnCnt);
				GET_SINGLE(PlayerController)->endTurn(p1, turnCnt);
			};
		GET_SINGLE(CardManager)->UseSelectedCards();
	}
	break;
	case ActionType::HIDDEN_SKILL: {
		TurnType currentPlayer = GET_SINGLE(TurnManager)->turn ? TurnType::P1 : TurnType::P2;
		GET_SINGLE(SkillManager)->setHiddenSkill(currentPlayer, false);
	}
								 // break안 함.
	case ActionType::SKILL:
	{
		turnEndCallback = [this]()
			{
				int turnCnt = GET_SINGLE(TurnManager)->GetTurnCount();
				GET_SINGLE(PlayerController)->endAct(turnCnt);
				SetCurrentAction(ActionType::TURN);
				m_skill = nullptr;
			};
		m_skill();

		if (m_reductionSPFunc != nullptr) {
			m_reductionSPFunc();
			// 제거한 해도 의도대로 동작하겠으나 안전하게 제거
			m_reductionSPFunc = nullptr;
		}
		GET_SINGLE(ResourceManager)->Play(L"SkillUse");
	}
	break;
	}
	GET_SINGLE(CardManager)->SetCallbackOnAllCardsLoaded(turnEndCallback);
}

void GameManager::SetCurrentAction(ActionType _action)
{
	switch (_action)
	{
	case ActionType::TURN:
	{
		GET_SINGLE(CardManager)->SetMinMaxSelectableCards(2, 7);
		GET_SINGLE(CardManager)->SetPickFromSameHolder(true);
		GET_SINGLE(PlayerController)->setUI();
	}
	break;
	case ActionType::SKILL:
	case ActionType::HIDDEN_SKILL:
		break;
	case ActionType::END:
	default:
		break;
	}
	m_currentAction = _action;
}

void GameManager::SetSkill(SkillType _type, ActionType _acionType)
{
	HolderType currentPlayerHolder = GET_SINGLE(TurnManager)->turn ? HolderType::P1 : HolderType::P2;
	HolderType opponentPlayerHolder = GET_SINGLE(TurnManager)->turn ? HolderType::P2 : HolderType::P1;
	m_skill = std::bind(&SkillManager::InvokeTargetedSkill, GET_SINGLE(SkillManager), _type, currentPlayerHolder, opponentPlayerHolder);
	SetCurrentAction(_acionType);
	switch (_type)
	{
	case SkillType::INCREASE_NUMBER:
		SetCardSetting(1, 1, { currentPlayerHolder, HolderType::TARGET });
		GET_SINGLE(CardManager)->SetMinMaxSelectableNumber(0, MAX_CARD_NUMBER - 2);
		break;
	case SkillType::DECREASE_NUMBER:
		SetCardSetting(1, 1, { currentPlayerHolder, HolderType::TARGET });
		GET_SINGLE(CardManager)->SetMinMaxSelectableNumber(3, MAX_CARD_NUMBER);
		break;
	case SkillType::OPPONENT_DECREASE_NUMBER:
		Progress();
		break;
	case SkillType::USE_CARD:

		SetCardSetting(1, 1, { currentPlayerHolder, HolderType::TARGET });
		break;
	case SkillType::SWAP_WITH_TARGET:
		SetCardSetting(2, 2, { currentPlayerHolder, HolderType::TARGET });
		GET_SINGLE(CardManager)->SetCanUseAnyShape(true);
		GET_SINGLE(CardManager)->SetPickFromSameHolder(false);
		break;
	case SkillType::SWAP_WITH_OPPONENT:
		SetCardSetting(2, 2, { currentPlayerHolder, opponentPlayerHolder });
		GET_SINGLE(CardManager)->SetCanUseAnyShape(true);
		GET_SINGLE(CardManager)->SetPickFromSameHolder(false);
		break;
	case SkillType::TARGET_REROLL_ALL:
		GET_SINGLE(CardManager)->ReloadHolder(HolderType::TARGET);
		Progress();
		break;
	}
}

void GameManager::SetCardSetting(int _min, int _max, std::vector<HolderType> _activeHolders)
{
	GET_SINGLE(CardManager)->SetMinMaxSelectableCards(_min, _max);
	if (!_activeHolders.empty())
		GET_SINGLE(CardManager)->ActiveHolders(_activeHolders);
}

void GameManager::UseHiddenSkill()
{
	TurnType currentPlayer = GET_SINGLE(TurnManager)->turn ? TurnType::P1 : TurnType::P2;
	SkillType targetSkill = GET_SINGLE(SkillManager)->GetHiddenSkill(currentPlayer);

	if (targetSkill == SkillType::END)
		return;

	GET_SINGLE(PlayerController)->setUsedSkillUI(GET_SINGLE(SkillManager)->getSkillName(targetSkill));
	SetSkill(targetSkill, ActionType::HIDDEN_SKILL);
}
