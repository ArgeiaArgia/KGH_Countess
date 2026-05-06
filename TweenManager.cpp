#include "pch.h"
#include "TweenManager.h"
#include "TimeManager.h"
#include "TweenHelper.h"
#include "Object.h"

void TweenManager::Update()
{
	for (int id : m_toBeDestroyedIDs)
	{
		m_availableIDs.push(id);
	}
	m_toBeDestroyedIDs.clear();

	if (!m_waitingTweens.empty())
	{
		// 안전하게 기존 active와 충돌 처리: 기존 active가 있으면 EndTween으로 반환 후 교체
		for (auto it = m_waitingTweens.begin(); it != m_waitingTweens.end(); ++it)
		{
			const TweenKeyData& key = it->first;
			TweenData* ptr = it->second;

			auto activeIt = m_activeTweens.find(key);
			if (activeIt != m_activeTweens.end())
			{
				// 기존 active를 안전하게 종료(풀로 반환)
				EndTween(activeIt->second);
				// 대체
				activeIt->second = ptr;
			}
			else
			{
				// 새로 삽입
				m_activeTweens.emplace(key, ptr);
			}
		}
		m_waitingTweens.clear();
	}
	if (!m_modifiedTweens.empty())
	{
		// modified를 active로 이동. 기존 active가 있으면 종료 후 교체
		for (auto it = m_modifiedTweens.begin(); it != m_modifiedTweens.end(); ++it)
		{
			const TweenKeyData& key = it->first;
			TweenData* ptr = it->second;

			auto activeIt = m_activeTweens.find(key);
			if (activeIt != m_activeTweens.end())
				EndTween(activeIt->second);

			m_activeTweens[key] = ptr;
		}
		m_modifiedTweens.clear();
	}
	if (m_activeTweens.empty()) return;
	RunTween();
}
void TweenManager::RunTween()
{
	for (auto iter = m_activeTweens.begin(); iter != m_activeTweens.end();)
	{
		TweenData* t = (iter->second);
		TweenKeyData key = iter->first;

		if (key.target == nullptr || key.target->GetIsDead())
		{
			iter = EndTween(iter);
			continue;
		}

		if (!t)
		{
			iter = m_activeTweens.erase(iter);
			continue;
		}

		t->elapsed += GET_SINGLE(TimeManager)->GetDT();
		float tRatio = t->elapsed / t->duration;
		if (tRatio > 1.f)
			tRatio = 1.f;
		Vec2 newVal;
		switch (t->easing)
		{
		case EasingType::LINEAR:
			newVal = TweenHelper::Linear(t->start, t->end, tRatio);
			break;
		case EasingType::EASE_IN_QUAD:
			newVal = TweenHelper::EaseInCubic(t->start, t->end, tRatio);
			break;
		case EasingType::EASE_OUT_QUAD:
			newVal = TweenHelper::EaseOutCubic(t->start, t->end, tRatio);
			break;
		case EasingType::EASE_IN_BACK:
			newVal = TweenHelper::EaseInBack(t->start, t->end, tRatio);
			break;
		case EasingType::EASE_OUT_BACK:
			newVal = TweenHelper::EaseOutBack(t->start, t->end, tRatio);
			break;
		case EasingType::EASE_PULSE:
			newVal = TweenHelper::EasePulse(t->start, t->end, tRatio);
			break;
		}
		switch (key.type)
		{
		case TweenType::MOVE:
			key.target->SetPos(newVal);
			break;
		case TweenType::SCALE:
			key.target->SetScale(newVal);
			break;
		}

		if (tRatio >= 1.f)
		{
			iter = FinishTween(iter);
		}
		else ++iter;
	}
}
TweenManager::TweenMap::iterator TweenManager::FinishTween(TweenMap::iterator iter)
{
	TweenKeyData key = iter->first;
	TweenData* t = iter->second;

	switch (key.type)
	{
	case TweenType::MOVE:
		key.target->SetPos(t->end);
		break;
	case TweenType::SCALE:
		if (t->easing == EasingType::EASE_PULSE)
			key.target->SetScale(t->start);
		else
			key.target->SetScale(t->end);
		break;
	}

	return EndTween(iter);
}

TweenManager::TweenMap::iterator TweenManager::EndTween(TweenMap::iterator iter)
{
	TweenKeyData key = iter->first;
	TweenData* t = iter->second;
	if (key.target != nullptr && !key.target->GetIsDead())
		key.target->OnTweenEnded(t->id);
	EndTween(t);

	return m_activeTweens.erase(iter);
}

void TweenManager::EndTween(TweenData* data)
{
	m_inactiveTweens.push(data);
	m_toBeDestroyedIDs.push_back(data->id);
}

int TweenManager::MoveTween(Object* _target, const Vec2 _start, const Vec2 _end, float _duration, EasingType easing)
{
	return CreateTween(_target, easing, _start, _end, _duration, TweenType::MOVE);
}
int TweenManager::ScaleTween(Object* _target, const Vec2 _start, const Vec2 _end, float _duration, EasingType easing)
{
	return CreateTween(_target, easing, _start, _end, _duration, TweenType::SCALE);
}
int TweenManager::CreateTween(Object* _target, EasingType easing, const Vec2& _start, const Vec2& _end, float _duration, TweenType _type)
{
	//여기서 td를 재활용할때 문제가 생김 
	TweenKeyData tkd;
	tkd.target = _target;
	tkd.type = _type;
	bool isModifying = false;
	auto oneInActive = m_activeTweens.find(tkd);
	auto oneInWaiting = m_waitingTweens.find(tkd);
	if (oneInActive != m_activeTweens.end() || oneInWaiting != m_waitingTweens.end())
	{
		TweenData td;
		if (oneInActive != m_activeTweens.end())
		{
			isModifying = true;
			td = *m_activeTweens[tkd];
		}
		else
		{
			td = *m_waitingTweens[tkd];
		}
		if (m_availableIDs.empty())
			m_availableIDs.push((int)(m_activeTweens.size() + m_inactiveTweens.size() + m_waitingTweens.size() + m_modifiedTweens.size()));
		switch (_type)
		{
		case TweenType::MOVE:
			td.start = _target->GetPos();
			break;
		case TweenType::SCALE:
			td.start = _target->GetScale();
			break;
		}

		td.end = _end;
		td.duration = _duration;
		td.easing = easing;
		td.elapsed = 0.f;
		td.id = (m_availableIDs.front() + rand()) % 10007;
		m_availableIDs.pop();

		// 기존 entry가 있으면 해제(메모리 누수 방지)
		auto itMod = m_modifiedTweens.find(tkd);
		if (itMod != m_modifiedTweens.end())
		{
			SAFE_DELETE(itMod->second);
		}
		m_modifiedTweens[tkd] = new TweenData(td);

		return td.id;
	}
	else
	{
		TweenData* td;
		if (m_inactiveTweens.empty())
		{
			td = new TweenData();
		}
		else
		{
			td = m_inactiveTweens.top();
			m_inactiveTweens.pop();
		}
		if (m_availableIDs.empty())
			m_availableIDs.push((int)(m_activeTweens.size() + m_inactiveTweens.size() + m_waitingTweens.size() + m_modifiedTweens.size()));
		td->start = _start;
		td->id = (m_availableIDs.front() + rand()) % 10007;
		m_availableIDs.pop();
		td->easing = easing;
		td->end = _end;
		td->duration = _duration;
		td->elapsed = 0.f;

		// 기존 waiting 항목이 있으면 해제(방어)
		auto itWait = m_waitingTweens.find(tkd);
		if (itWait != m_waitingTweens.end())
		{
			SAFE_DELETE(itWait->second);
		}

		m_waitingTweens[tkd] = td;
		return td->id;
	}
}
void TweenManager::DestroyAllTweens()
{
	for (auto t : m_activeTweens)
	{
		SAFE_DELETE(t.second);
	}
	m_activeTweens.clear();
	for (auto t : m_waitingTweens)
	{
		SAFE_DELETE(t.second);
	}
	m_waitingTweens.clear();
	for (auto t : m_modifiedTweens)
	{
		SAFE_DELETE(t.second);
	}
	m_modifiedTweens.clear();
	while (!m_inactiveTweens.empty())
	{
		TweenData* t = m_inactiveTweens.top();
		m_inactiveTweens.pop();
		SAFE_DELETE(t);
	}
	m_toBeDestroyedIDs.clear();
}