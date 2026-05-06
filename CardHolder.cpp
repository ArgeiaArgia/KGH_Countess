#include "pch.h"
#include "DefineValues.h"
#include "SceneManager.h"
#include "CardHolder.h"
#include "TweenManager.h"
#include "Card.h"
#include "ResourceManager.h"

#undef min
#undef max

CardHolder::CardHolder() : m_cardTransitionDuration(0.5f)
, m_targetActive(true), m_targetPosY(0.f), m_holderType(HolderType::P1)
, m_maxCardCount(0)
{

}

CardHolder::~CardHolder()
{
}

#pragma region From Object

void CardHolder::Update()
{
}

void CardHolder::LateUpdate() {
}

void CardHolder::Render(HDC _hdc)
{
	//GDISelector pen(_hdc, PenType::GREEN);
	//GDISelector brush(_hdc, BrushType::HOLLOW);
	//Vec2 pos = GetPos();
	//Vec2 size = GetOriginSize();
	//RECT_RENDER(_hdc, pos.x, pos.y, size.x, size.y);
}

#pragma endregion

void CardHolder::AddCard(Card* _card, int _cardIdx = -1)
{
	GET_SINGLE(ResourceManager)->Play(L"CardDraw");

	_card->SetTargetActive(m_targetActive);
	int spacing = m_holderType == HolderType::TARGET ? TARGET_SPACING_X : PLAYER_SPACING;
	int cardWidth = CARD_WIDTH * (m_holderType == HolderType::PREVIEW ? PREVIEW_MULTIPLIER : 1);
	int cardCnt = (m_holderType == HolderType::P1 || m_holderType == HolderType::P2) ? 3 : 4;
	float startX = GetPos().x - spacing * (cardCnt / 2.f - .5f) - cardWidth * (cardCnt / 2.f - .5f);
	if (_cardIdx == -1)
	{
		m_cards.push_back(_card);
		_cardIdx = static_cast<int>(m_cards.size()) - 1;
	}
	else
	{
		m_cards[_cardIdx] = _card;
	}

	Vec2 targetPos = { startX + (cardWidth + spacing) * _cardIdx, GetPos().y };
	GET_SINGLE(TweenManager)->MoveTween(_card, _card->GetPos(), targetPos, m_cardTransitionDuration, EasingType::EASE_OUT_QUAD);
	_card->SetOriginalPos(targetPos);
	_card->SetPreview(m_holderType == HolderType::PREVIEW);
	_card->SetHolder(m_holderType);
	_card->SetIdx(_cardIdx);
	_card->FromDeck(m_cardTransitionDuration);
	GET_SINGLE(SceneManager)->GetCurScene()->SendLayerBack(_card, Layer::CARD);
	
}

void CardHolder::RemoveCard(int _idx)
{
	GET_SINGLE(ResourceManager)->Play(L"CardUse");

	if (_idx < 0 || _idx >= static_cast<int>(m_cards.size()))
		return;
	Card* card = m_cards[_idx];
	card->Remove();
	m_cards[_idx] = nullptr;
}

void CardHolder::SetInactiveUnselectedCards()
{
	if (!m_targetActive) return;
	for (auto& card : m_cards)
	{
		if (card == nullptr) continue;
		if (!card->IsSelected())
		{
			card->SetTweenActive(false);
		}
	}
}

void CardHolder::SetTargetShape(CardShapeType _shape)
{
	if (!m_targetActive) return;
	for (auto& card : m_cards)
	{
		if (_shape == CardShapeType::END)
		{
			card->SetTweenActive(true);
			continue;
		}

		if (card == nullptr) continue;
		if (card->GetCardData().Shape == _shape)
		{
			card->SetTweenActive(true);
		}
		else
		{
			card->SetTweenActive(false);
			card->Deselect();
		}
	}
}

void CardHolder::SetMinMaxCardNumber(int _min, int _max)
{
	if (!m_targetActive) return;
	for (auto& card : m_cards)
	{
		if (card == nullptr) continue;
		int number = card->GetCardData().Number;
		if (number >= _min && number <= _max)
		{
			card->SetTweenActive(true);
		}
		else
		{
			card->SetTweenActive(false);
			card->Deselect();
		}
	}
}

int CardHolder::GetSum()
{
	int sum = 0;
	for (auto& card : m_cards)
	{
		if (card == nullptr) continue;
		sum += card->GetCardData().Number;
	}
	return sum;
}

const tCardData CardHolder::GetCardDataAt(int _idx)
{
	return m_cards[_idx]->GetCardData();
}

void CardHolder::SetActiveAllCards(bool _active, bool _withTween = true, bool _deselect = true)
{
	for (auto& card : m_cards)
	{
		//if (card->IsUsing()) continue;
		if (card == nullptr) continue;
		if (card->IsMoving())
		{
			card->SetTargetActive(_active);
			continue;
		}
		card->SetTweenActive(_active, _withTween);
		if (_deselect)
			card->Deselect(_withTween);
	}
}

bool CardHolder::AddCardNumber(int _idx, int _newNumber)
{
	if (_idx < 0 || _idx >= static_cast<int>(m_cards.size()))
		return false;
	Card* card = m_cards[_idx];
	tCardData data = card->GetCardData();
	if (data.Number + (_newNumber) > MAX_CARD_NUMBER || data.Number + (_newNumber) < 1)
		return false;
	data.Number = std::max(1,std::min(MAX_CARD_NUMBER, data.Number + _newNumber));
	card->SetTweenActive(false, false);
	card->SetTargetActive(m_targetActive);
	card->SetCardData(data);
	card->Flip();
	return true;
}

void CardHolder::ClearCards()
{
	for (size_t i = 0; i < m_cards.size(); i++)
	{
		RemoveCard(i);
	}
}

int CardHolder::SelectAllCards()
{
	int selectedCount = 0;
	for (auto& card : m_cards)
	{
		if (card->IsUsing()) continue;
		card->OnSelect();
		++selectedCount;
	}
	return selectedCount;
}
