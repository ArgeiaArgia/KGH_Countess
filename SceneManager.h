#pragma once
//class Scene;
#include "Scene.h"

class SceneManager
{
	DECLARE_SINGLE(SceneManager);
public:
	void Init();
	void Update(); // LateUpdate;
	void FixedUpdate(float _fixedDT);
	void Render(HDC _hdc);	
	void Release();
	void internal_DelayedLoadScene();
public:
	void RequestDestroy(Object* obj)
	{
		if (m_curScene)
			m_curScene->RequestDestroy(obj);
	}
public:
	void RegisterScene(const wstring& _name, std::shared_ptr<Scene> _scene);
	void LoadScene(const wstring& _name);
public:
	const std::shared_ptr<Scene>& GetCurScene() const
	{
		return m_curScene;
	}
private:
	void internal_LoadScene(const wstring& _name);
private:
	// function가 뭔지 추가적 학습필요할 듯. 일단 일반적으로 정의한 함수 포인터에 람다가 안 들어감. 캡쳐 때문인가?
	std::function<void()> m_loadScenePtr = nullptr;
	// Scene* m_scene;
	std::shared_ptr<Scene> m_curScene;
	std::unordered_map<wstring, std::shared_ptr<Scene>> m_mapScenes;
};
