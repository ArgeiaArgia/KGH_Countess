#include "pch.h"
#include "SkillChooseScene.h"
#include "InputManager.h"
#include "TweenManager.h"
#include "SkillManager.h"
#include "FadeObject.h"
#include "UIHeaders.h"
#include "SkillCard.h"
#include "SceneManager.h"

void SkillChooseScene::Init()
{
	GET_SINGLE(ResourceManager)->Stop(SOUND_CHANNEL::BGM);

	GET_SINGLE(ResourceManager)->Play(L"GameTheme");
	m_currentPlayer = TurnType::P1;

	SkillCard* skillCard1 = Spawn<SkillCard>(Layer::CARD, { WINDOW_WIDTH / 2 - 220, WINDOW_HEIGHT - 260 }, { 239, 322 });
	skillCard1->InitializeSkill(SkillType::TARGET_REROLL_ALL);
	skillCard1->InitializeScene(this);
	m_skillCards.push_back(skillCard1);

	SkillCard* skillCard2 = Spawn<SkillCard>(Layer::CARD, { WINDOW_WIDTH / 2 + 220, WINDOW_HEIGHT - 260 }, { 239, 322 });
	skillCard2->InitializeSkill(SkillType::SWAP_WITH_OPPONENT);
	skillCard2->InitializeScene(this);
	m_skillCards.push_back(skillCard2);


	FadeObject* fade = Spawn<FadeObject>(Layer::FADE, { 0, WINDOW_HEIGHT / 2 }, { 10, WINDOW_HEIGHT });

	fade->startFade(false, { [&]()
		{
		} });

	m_mainCanvas = CreateMainCanvas();
	m_backgroundCanvas = Spawn<Canvas>(Layer::BACKGROUND, { 0,0 }, { 0,0 });
	ImageUI* background = m_backgroundCanvas->CreateUI<ImageUI>("SkillBackground", { WINDOW_WIDTH / 2 , WINDOW_HEIGHT / 2 }, { WINDOW_WIDTH , WINDOW_HEIGHT });
	background->setImage(TEXT("SkillBackground"));
}
void SkillChooseScene::Update()
{
	Scene::Update();
	if (!m_canSelect) return;

	if(GET_KEYDOWN(KEY_TYPE::NUM_1))
		SelectedSkill(SkillType::TARGET_REROLL_ALL);
	if (GET_KEYDOWN(KEY_TYPE::NUM_2))
		SelectedSkill(SkillType::SWAP_WITH_OPPONENT);
}
void SkillChooseScene::SelectedSkill(SkillType _type)
{
	m_canSelect = false;
	GET_SINGLE(SkillManager)->AddHidenSkill(m_currentPlayer, _type);

	for(SkillCard* card : m_skillCards)
	{
		int hideID = GET_SINGLE(TweenManager)->ScaleTween(card, card->GetScale(), Vec2(0.f, 0.f), 0.3f, EasingType::EASE_IN_BACK);
		card->SetHideTweenID(hideID, m_currentPlayer == TurnType::P1);
	}
}
void SkillChooseScene::NextPlayerTurn()
{
	if (m_canSelect) return;

	if (m_currentPlayer == TurnType::P1)
	{
		m_currentPlayer = TurnType::P2;
		TextUI* txt;
		if (m_mainCanvas->getUI<TextUI>("player", txt)) {
			txt->setText(L"현재 플레이어 : P2");
		}
	}
	else
	{
		// 씬 전환
		FadeObject* fade = Spawn<FadeObject>(Layer::FADE, { 0, WINDOW_HEIGHT / 2 }, { 10, WINDOW_HEIGHT });
		fade->startFade(true, { [&]()
			{
				GET_SINGLE(SceneManager)->LoadScene(L"DevScene");
			} });
		return;
	}
	m_canSelect = true;
}
Canvas* SkillChooseScene::CreateMainCanvas()
{
	Canvas* mainCanvas = Spawn<Canvas>(Layer::UI, { 0,0 }, { 0,0 });

	TextUI* text1 = mainCanvas->CreateUI<TextUI>("text1", {WINDOW_WIDTH/2, 100}, {100, 100}, 1);
	text1 ->setFont(48, DEFAULT_FONT_NAME);
	text1->setColor(GAME_WHITE);
	text1 ->setText(L"숫자키 1과 2를 눌러 히든 스킬을 고르세요!");
	text1->setFormat(DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);

	TextUI* text2 = mainCanvas->CreateUI<TextUI>("text2", { WINDOW_WIDTH / 2, 155 }, { 100, 100 }, 1);
	text2->setFont(24, DEFAULT_FONT_NAME);
	text2->setColor(GAME_WHITE);
	text2->setText(L"히든 스킬은 플레이 중 한 번밖에 사용할 수 없습니다.");
	text2->setFormat(DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);

	TextUI* playerText = mainCanvas->CreateUI<TextUI>("player", { WINDOW_WIDTH / 2, 200}, { 100, 100 }, 1);
	playerText->setFont(36, DEFAULT_FONT_NAME);
	playerText->setColor(GAME_WHITE);
	playerText->setText(L"현재 플레이어 : P1");
	playerText->setFormat(DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);

	return mainCanvas;
}