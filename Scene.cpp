#include "pch.h"
#include "Scene.h"
#include "Object.h"
Scene::Scene()
{
}

Scene::~Scene()
{
	Release();
}

void Scene::Update()
{
	// obj update
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
			if(!obj->GetIsDead())
				obj->Update();
	}
}

void Scene::LateUpdate()
{
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
			if (!obj->GetIsDead())
				obj->LateUpdate();
	}
}

void Scene::FixedUpdate(float _fixedDT)
{
}

void Scene::Render(HDC _hdc)
{
	// obj render
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
			if (!obj->GetIsDead())
				obj->Render(_hdc);
	}
}

void Scene::Release()
{
	//FlushEvent();
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& vec = m_vecObj[i];
		for (auto* obj : vec)
			SAFE_DELETE(obj);
		vec.clear();
	}

	// 혹시 남아있는 지연생성 대상이 있으면 삭제(안전장치)
	// 남아 있을 수가 없을 거 같은데
	for (auto& s : m_spawnObject)
	{
		if (s.obj != nullptr)
			SAFE_DELETE(s.obj);
	}
	m_spawnObject.clear();

	// 이거도 비슷하게 굳이
	m_killObject.clear();
}

void Scene::FlushEvent()
{
	// 생성: 지연생성 큐를 실제 레이어로 옮김
	for (SpawnObject& s : m_spawnObject) {
		if (s.obj != nullptr) {
			AddObject(s.obj, s.type);
		}
	}
	m_spawnObject.clear();

	// 삭제
	for (Object* obj : m_killObject)
	{
		if (obj != nullptr)
		{
			RemoveObject(obj);
			SAFE_DELETE(obj);
		}
	}
	m_killObject.clear();
}

void Scene::RequestDestroy(Object* obj)
{
	if (obj == nullptr)
		return;
	if (!obj->GetIsDead())
	{
		obj->SetDead();
		m_killObject.push_back(obj);
	}
}

void Scene::RemoveObject(Object* _obj)
{
	for (UINT i = 0; i < (UINT)Layer::END; ++i)
	{
		auto& v = m_vecObj[i];
		v.erase(std::remove(v.begin(), v.end(), _obj), v.end());
	}
}


void Scene::RequestSpawn(Object* obj, Layer _type)
{
	if (obj == nullptr)
		return;
	// 지연생성 큐에 추가 (FlushEvent에서 실제 추가됨)
	m_spawnObject.push_back({ obj, _type });
	// AddObject(obj, _type);
}