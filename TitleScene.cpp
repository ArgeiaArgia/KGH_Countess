#include "pch.h"
#include "TitleScene.h"
#include "TitleBackground.h"
#include "StartBtn.h"
#include "ExitBtn.h"
#include "ResourceManager.h"
#include "Card.h"
#include "DefineValues.h"
#include "TitleIcon.h"
#include "Canvas.h"
#include "FadeObject.h"

TitleScene::TitleScene()
{
	GET_SINGLE(ResourceManager)->Play(L"TitleTheme");

}

void TitleScene::Init()
{
	FadeObject* fade = Spawn<FadeObject>(Layer::FADE, { 0, 360 }, { 10, 720 });
	Canvas* mainCanvas = Spawn<Canvas>(Layer::UI, { 0,0 }, { 0,0 });

	TitleBackground* titleBackground = Spawn<TitleBackground>(Layer::BACKGROUND, { 0.f, 0.f }, { 1280.f, 720.f });

	StartBtn* startBtn = mainCanvas->CreateUI<StartBtn>("start_btn", {WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + 100.f}, {200.f, 50.f});
	startBtn->setUseRect(false);
	startBtn->SetFadeObject(fade, L"SkillScene");

	StartBtn* tutorialBtn = mainCanvas->CreateUI<StartBtn>("tutorial_btn", {WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + 200.f}, {200.f, 50.f});
	tutorialBtn->setUseRect(false);
	tutorialBtn->SetText(L"Æ©Åä¸®¾ó");
	tutorialBtn->SetFadeObject(fade, L"TutorialScene");

	ExitBtn* exitBtn = mainCanvas->CreateUI<ExitBtn>("exit_btn", {WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + 300.f}, {200.f, 50.f});
	exitBtn->setUseRect(false);

	TitleIcon* icon = Spawn<TitleIcon>(Layer::UI, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - 130.f }, { 608.f, 238.f });

	fade->startFade(false, { [&]()
		{
			
		} });
	
}

void TitleScene::Update()
{
	Scene::Update();

}

void TitleScene::Render(HDC _hdc)
{
	
	Scene::Render(_hdc);
}
