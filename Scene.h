#pragma once
//#include "Object.h"
#include "Vec2.h"
class Object;
struct SpawnObject
{
	Object* obj;
	Layer type;
};

class Scene
{
public:
	Scene();
	virtual ~Scene();
public:
	virtual void Init() abstract;
	virtual void Update();
	virtual void LateUpdate();
	virtual void FixedUpdate(float _fixedDT);
	virtual void Render(HDC _hdc);
	virtual void Release();
public:
	const vector<Object*>& GetLayerObjects(Layer _type) const
	{
		return m_vecObj[(UINT)_type];
	}

public:
	void SendLayerBack(Object* _obj, Layer _type)
	{
		auto& vec = m_vecObj[(UINT)_type];
		auto iter = std::find(vec.begin(), vec.end(), _obj);
		if (iter != vec.end())
		{
			vec.erase(iter);
			vec.push_back(_obj);
		}
	}
	void AddObject(Object* _obj, Layer _type)
	{
		m_vecObj[(UINT)_type].push_back(_obj);
	}
	template<typename T>
	T* Spawn(Layer _type, Vec2 _pos, Vec2 _size)
	{
		static_assert(std::is_base_of<Object, T>::value, "Object로부터 상속받아야 함");
		T* obj = new T;
		obj->SetPos(_pos);
		obj->SetSize(_size);
		obj->SetScale({ 1.f, 1.f });
		AddObject(obj, _type);
		return obj;
	}
	void RequestDestroy(Object* obj); // 지연삭제
	void RequestSpawn(Object* obj, Layer _type); // 지연생성
	void FlushEvent();
private:
	void RemoveObject(Object* _obj);
private:
	vector<Object*> m_vecObj[(UINT)Layer::END];
	vector<Object*> m_killObject;
	vector<SpawnObject> m_spawnObject;
};

