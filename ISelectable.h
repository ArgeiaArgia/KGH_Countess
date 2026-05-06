#pragma once
class ISelectable
{
	public:
	ISelectable() = default;
	virtual ~ISelectable() = default;
public:
	virtual void OnSelect() = 0;
	virtual void OnDeselect() = 0;
};

