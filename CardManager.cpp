#include "pch.h"
#include "DefineValues.h"
#include "CardManager.h"
#include "TurnManager.h"
#include "CardHolder.h"
#include "CardDeck.h"

void CardManager::Init()
{
	m_turn1PEventID = GET_SINGLE(TurnManager)->Register1PTurnEvent(
		std::bind(&CardManager::TurnChanged, this, TurnType::P1));
	m_turn2PEventID = GET_SINGLE(TurnManager)->Register2PTurnEvent(
		std::bind(&CardManager::TurnChanged, this, TurnType::P2));

	Reset();
}

void CardManager::Reset()
{
	m_loading = 0;
	m_loaded = 0;

	m_selectedCards.clear();

	for (auto& ch : m_cardHolders)
	{
		ch.second->ClearCards();
	}
}

void CardManager::Release()
{
	m_cardHolders.clear();
	m_selectedCards.clear();

	while (!m_remainingHolders.empty())
		m_remainingHolders.pop();

	m_refillHolders.clear();

	GET_SINGLE(TurnManager)->Remove1PTurnEvent(m_turn1PEventID);
	GET_SINGLE(TurnManager)->Remove2PTurnEvent(m_turn2PEventID);
}

void CardManager::ReloadAllHolders()
{
	for (auto& ch : m_cardHolders)
	{
		ReloadHolder(ch.first);
	}
	if (m_selecting == 0)
	{
		m_refillHolders.clear();
		for (auto& ch : m_cardHolders)
		{
			int cardCount = ch.second->GetMaxCardCount();
			for (int i = 0; i < cardCount; i++)
			{
				m_refillHolders.push_back({ ch.first, -1 });
			}
		}
	}
}

void CardManager::ReloadHolder(HolderType _targetHolder)
{
	if (m_isSelecting || m_isMoving)
		return;
	auto it = m_cardHolders.find(_targetHolder);
	CardHolder* holder = it->second;
	m_selecting += holder->GetCardCount();
	m_isSelecting = m_selecting > 0;
	if (m_isSelecting)
	{
		for (auto ch : m_cardHolders)
		{
			ch.second->SetActiveAllCardsWithoutTween(false);
		}
	}
	holder->SelectAllCards();
}

void CardManager::AddCardsToRemainingHolders()
{
	if (m_remainingHolders.empty())
		return;

	auto [holderType, cardIdx] = m_remainingHolders.top();
	m_remainingHolders.pop();

	DrawCardOrMarkRemaining(holderType, cardIdx);
}

void CardManager::TurnChanged(TurnType _type)
{
	HolderType activeType = _type == TurnType::P1 ? HolderType::P1 : HolderType::P2;
	m_canUseAnyShape = false;
	m_canPickFromSameHolder = true;

	for (auto& ch : m_cardHolders)
	{
		ch.second->SetTargetActive((ch.first == activeType) || (ch.first == HolderType::TARGET));
	}
}

void CardManager::ActiveHoldersForCurrentTurn()
{
	TurnType currentTurn = GET_SINGLE(TurnManager)->turn ? TurnType::P1 : TurnType::P2;
	HolderType activeType = currentTurn == TurnType::P1 ? HolderType::P1 : HolderType::P2;
	for (auto& ch : m_cardHolders)
	{
		ch.second->SetTargetActive((ch.first == activeType) || (ch.first == HolderType::TARGET));
	}
}

void CardManager::ActiveHolders(std::vector<HolderType> _activeHolders)
{
	for (auto& ch : m_cardHolders)
	{
		bool isActive = std::find(_activeHolders.begin(), _activeHolders.end(), ch.first) != _activeHolders.end();
		ch.second->SetTargetActive(isActive);
		ch.second->SetToTargetActive();
	}
}

void CardManager::UseSelectedCards()
{
	if (m_selectedCards.size() < m_minSelectableCards ||
		m_selectedCards.size() > m_maxSelectableCards ||
		m_isMoving)
		return;

	UseNextSelectedCard();
	for (auto ch : m_cardHolders)
	{
		ch.second->SetActiveAllCardsWithoutTween(false);
	}
}

void CardManager::SetCardDeck(CardDeck* _newDeck)
{
	m_cardDeck = _newDeck;
	if (m_cardDeck) {
		m_cardDeck->ReloadCards(false);
		m_cardDeck->addStartCards();
	}
}

void CardManager::DrawCardOrMarkRemaining(HolderType _holderType, int _cardIdx)
{
	if (!m_cardDeck)
		return;

	auto it = m_cardHolders.find(_holderType);

	CardHolder* holder = it->second;
	auto newCard = GetCardsFromDeck(_holderType, _cardIdx);

	if (newCard)
	{
		++m_loading;
		holder->AddCard(newCard, _cardIdx);
	}
	else
	{
		m_remainingHolders.push({ _holderType, _cardIdx });
	}
}

Card* CardManager::GetCardsFromDeck(HolderType _holderType, int _idx)
{
	if (_holderType != HolderType::TARGET || _idx < 0) return m_cardDeck->PopCard();

	CardHolder* previewHolder = m_cardHolders[HolderType::PREVIEW];
	Card* card = previewHolder->RemoveCardFromHolder(_idx);
	DrawCardOrMarkRemaining(HolderType::PREVIEW, _idx);
	return card;
}

void CardManager::RefillCardHolders()
{
	if (!m_cardDeck)
	{
		m_refillHolders.clear();
		return;
	}

	if (!m_initialized) m_initialized = true;

	for (auto& [holderIdx, cardIdx] : m_refillHolders)
	{
		DrawCardOrMarkRemaining(holderIdx, cardIdx);
	}

	m_refillHolders.clear();
}

void CardManager::ResetLoadingState()
{
	m_loaded = 0;
	m_loading = 0;

}


void CardManager::Loaded()
{
	++m_loaded;
	if (m_loaded < m_loading)
		return;

	m_isMoving = false;
	ResetLoadingState();

	if (m_onAllCardsLoaded)
	{
		m_onAllCardsLoaded();
		m_onAllCardsLoaded = nullptr;
	}

	for (auto& [holderIdx, holder] : m_cardHolders)
	{
		holder->SetToTargetActive();
	}
}

const std::vector<tCardData>& CardManager::GetSelectedCards()
{
	static std::vector<tCardData> selectedCardDatas;
	selectedCardDatas.clear();
	for (auto card : m_selectedCards)
	{
		CardHolder* holder = m_cardHolders[card.first];
		auto data = holder->GetCardDataAt(card.second);
		selectedCardDatas.push_back(data);
	}
	return selectedCardDatas;
}

void CardManager::AddSelectedCard(HolderType _type, int _idx)
{
	m_selectedCards.push_back({ _type, _idx });
	const tCardData data = m_cardHolders[_type]->GetCardDataAt(_idx);
	if (m_selectedCards.size() >= m_maxSelectableCards)
	{
		for (auto ch : m_cardHolders)
		{
			ch.second->SetInactiveUnselectedCards();
		}
	}
	else if (!m_canUseAnyShape)
	{
		for (auto ch : m_cardHolders)
		{
			ch.second->SetTargetShape(data.Shape);
			m_currentType = data.Shape;
		}
	}
	if (m_selecting > 0) {
		++m_selected;
		if (m_selected >= m_selecting)
		{
			m_selecting = 0;
			m_selected = 0;
			m_isSelecting = false;
			UseNextSelectedCard();
		}
	}
	else if (!m_canPickFromSameHolder)
	{
		for (auto ch : m_cardHolders)
		{
			if (ch.first == _type)
				ch.second->SetInactiveUnselectedCards();
		}
	}
}

void CardManager::RemoveSelectedCard(Card* _card)
{
	auto iter = std::find_if(m_selectedCards.begin(), m_selectedCards.end(),
		[&](const CardIndexInfo& info)
		{
			auto itHolder = m_cardHolders.find(info.first);
			if (itHolder == m_cardHolders.end())
				return false;
			CardHolder* holder = itHolder->second;
			return holder->GetCardIndex(_card) == info.second;
		});

	if (iter != m_selectedCards.end())
		m_selectedCards.erase(iter);

	if (m_selectedCards.empty())
	{
		for (auto ch : m_cardHolders)
		{
			ch.second->SetTargetShape(CardShapeType::END);
			m_currentType = CardShapeType::END;
		}
	}
	else if (m_selectedCards.size() <= m_maxSelectableCards)
	{
		for (auto ch : m_cardHolders)
		{
			ch.second->SetTargetShape(m_currentType);
		}
	}
}

void CardManager::SwapSelectedCard()
{
	if (m_selectedCards.size() != 2)
		return;
	auto rightCard = m_selectedCards[0];
	auto leftCard = m_selectedCards[1];
	CardHolder* rightHolder = m_cardHolders[rightCard.first];
	CardHolder* leftHolder = m_cardHolders[leftCard.first];

	auto rightCardPtr = rightHolder->RemoveCardFromHolder(rightCard.second);
	auto leftCardPtr = leftHolder->RemoveCardFromHolder(leftCard.second);

	m_isMoving = true;

	m_loading = 2;
	rightHolder->AddCard(leftCardPtr, rightCard.second);
	leftHolder->AddCard(rightCardPtr, leftCard.second);

	m_selectedCards.clear();
}

void CardManager::AddNumberToSelectedCards(int _num)
{
	for (auto& cardInfo : m_selectedCards)
	{
		//m_loading++;
		//CardHolder* holder = m_cardHolders[cardInfo.first];
		//holder->AddCardNumber(cardInfo.second, _num);
		AddNumberToCardInHolder(cardInfo.first, cardInfo.second, _num);
	}
}

bool CardManager::AddNumberToCardInHolder(HolderType _type, int _idx, int _num)
{
	if (m_isMoving) return true;
	CardHolder* holder = m_cardHolders[_type];
	m_isMoving = holder->AddCardNumber(_idx, _num);
	if (m_isMoving)
		m_loading++;
	return m_isMoving;
}

void CardManager::SetCanUseAnyShape(bool _canUse)
{
	m_canUseAnyShape = _canUse;

	if (_canUse)
		for (auto ch : m_cardHolders)
		{
			//if (!_canUse)
			//	ch.second->SetTargetShape(m_currentType);
			//else
			//	ch.second->SetTargetShape(CardShapeType::END);
			ch.second->SetTargetShape(CardShapeType::END);
		}
}

void CardManager::SetMinMaxSelectableNumber(int _min, int _max)
{
	for (auto ch : m_cardHolders)
	{
		ch.second->SetMinMaxCardNumber(_min, _max);
	}
}

int CardManager::GetHolderNumSum(HolderType _type) { return m_cardHolders[_type]->GetSum(); }

void CardManager::UseNextSelectedCard()
{
	if (m_selectedCards.empty())
	{
		RefillCardHolders();
		return;
	}
	m_isMoving = true;

	auto it = m_selectedCards.begin();
	CardIndexInfo info = *it;
	m_selectedCards.erase(it);

	CardHolder* holder = m_cardHolders[info.first];
	holder->RemoveCard(info.second);
	m_refillHolders.push_back(info);
}
