#include "pch.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Object.h"
#include "TitleScene.h"
#include "SkillChooseScene.h"
#include "TutorialScene.h"
#include "GameResultScene.h"

// debug only
#ifdef _DEBUG
#include "TestUIScene.h"
#endif

void SceneManager::Init() {
    m_curScene = nullptr;

    // 씬 등록
    RegisterScene(L"DevScene", std::make_shared<DevScene>());
    RegisterScene(L"TitleScene", std::make_shared<TitleScene>());
    RegisterScene(L"TutorialScene", std::make_shared<TutorialScene>());
    RegisterScene(L"SkillScene", std::make_shared<SkillChooseScene>());
    RegisterScene(L"GameResultScene", std::make_shared<GameResultScene>());
    RegisterScene(L"SkillChooseScene", std::make_shared<SkillChooseScene>());
#ifdef _DEBUG
    RegisterScene(L"TestUIScene", std::make_shared<TestUIScene>());
#endif

    // 첫 씬 지정
    LoadScene(L"TitleScene");
    GET_SINGLE(SceneManager)->internal_DelayedLoadScene();
}
void SceneManager::Update() {
    if (m_curScene == nullptr)
        return;
    m_curScene->Update();
    m_curScene->LateUpdate();
}

void SceneManager::FixedUpdate(float _fixedDT) {
    if (m_curScene == nullptr)
        return;
    m_curScene->FixedUpdate(_fixedDT);
}

void SceneManager::Render(HDC _hdc) {
    if (m_curScene == nullptr)
        return;
    m_curScene->Render(_hdc);
}

void SceneManager::Release() {
    m_curScene = nullptr;
    m_mapScenes.clear();
}

void SceneManager::internal_DelayedLoadScene() {
    if (m_loadScenePtr == nullptr)
        return;

    m_loadScenePtr();
    m_loadScenePtr = nullptr;
}

void SceneManager::RegisterScene(const wstring& _name, std::shared_ptr<Scene> _scene) {
    if (_name.empty() || _scene == nullptr)
        return;
    m_mapScenes.insert(m_mapScenes.end(), { _name, _scene });
}

void SceneManager::LoadScene(const wstring& _name) {
    // _name이 사라질 수도.
    m_loadScenePtr = [this, _name] () { internal_LoadScene(_name); };
}

void SceneManager::internal_LoadScene(const wstring& _name) {
    // 2번째 load 일시 change 역할
    if (m_curScene != nullptr) {
        m_curScene->Release();
        m_curScene = nullptr;
    }
    auto iter = m_mapScenes.find(_name);
    if (iter != m_mapScenes.end()) {
        m_curScene = iter->second;
        m_curScene->Init();
    }
}
