#pragma once
class Object;

struct TweenKeyData {
	Object* target;
	TweenType type;

	bool operator==(const TweenKeyData& other) const {
		return target == other.target && type == other.type;
	}
};

namespace std {
	template<>
	struct hash<TweenKeyData> {
		size_t operator()(const TweenKeyData& k) const noexcept {
			size_t h1 = std::hash<Object*>{}(k.target);
			size_t h2 = std::hash<int>{}(static_cast<int>(k.type));
			return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
		}
	};
}

struct TweenData
{
	EasingType easing;
	Vec2 start;
	Vec2 end;
	float duration;
	float elapsed;
	int id;
};

class TweenManager
{
	DECLARE_SINGLE(TweenManager);
public:
	using TweenMap = std::unordered_map<TweenKeyData, TweenData*>;

	void Update();
	void RunTween();
	TweenMap::iterator FinishTween(TweenMap::iterator iter);
	TweenMap::iterator EndTween(TweenMap::iterator iter);
	void EndTween(TweenData* data);
public:
	int MoveTween(Object* _target, const Vec2 _start, const Vec2 _end, float _duration, EasingType easing = EasingType::LINEAR);
	int ScaleTween(Object* _target, const Vec2 _start, const Vec2 _end, float _duration, EasingType easing = EasingType::LINEAR);
	int CreateTween(Object* _target, EasingType easing, const Vec2& _start, const Vec2& _end, float _duration, TweenType _type);
	void DestroyAllTweens();
protected:
	std::unordered_map<TweenKeyData, TweenData*> m_waitingTweens;
	std::unordered_map<TweenKeyData, TweenData*> m_modifiedTweens;
	std::unordered_map<TweenKeyData, TweenData*> m_activeTweens;
	std::stack<TweenData*> m_inactiveTweens;
	std::queue<int> m_availableIDs;
	std::vector<int> m_toBeDestroyedIDs;
};