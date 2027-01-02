#pragma once
#include <memory>
#include <cwchar>

// One launch, shared by the scene and its owner. No back pointers to either
// object, to enemies or to the VM. A reused numeric ID cannot inherit it.
struct StgAttack
{
	// NotifyEvent/NotifyEventAll accept int32 only. This exact real is outside
	// that range, so no legacy user event is reserved or mistaken for the end.
	static constexpr long long End = 2147483648LL;

	long long ordinal;
	bool last;
	// Group locks alias active. A scene may disappear in either callback,
	// and CloseScript may still owe its owner a finalizer.
	bool active = true;
	bool notified = false;
	const wchar_t* reason = nullptr;
	const wchar_t* destination = L"unknown";
	int next = -1;
	// No owner or scene references. Only the VM knows which tasks belong.
	enum class EffectUpdate { FrameEnd, Cancel };
	int effectFramesLeft = 0;
	int lastEffectFrame = -1;

	bool CanWait() const
	{
		return active && !closing_ && !retiring_ && reason &&
			(!std::wcscmp(reason, L"defeat") || !std::wcscmp(reason, L"timeout"));
	}

	StgAttack(long long number, bool final) : ordinal(number), last(final) {}

	bool Finish(const wchar_t* why, const wchar_t* where, int following)
	{
		if(!active || reason)return false;
		reason = why;
		destination = where;
		next = following;
		return true;
	}
	void Abort(const wchar_t* where = L"unknown"){Finish(L"abort", where, 0);}

	void BeginClose()
	{
		Abort();
		closing_ = true;
	}
	void ReleaseOwner()
	{
		Abort();
		closing_ = false;
		Retire();
	}
	void Retire()
	{
		retiring_ = true;
		TryRetire();
	}

	// Keep the launch, never the VM or scene, until the outer dispatch returns.
	struct Dispatch
	{
		explicit Dispatch(const std::shared_ptr<StgAttack>& state) : state_(state)
		{
			if(state_)++state_->callbacks_;
		}
		Dispatch(const Dispatch&) = delete;
		~Dispatch()
		{
			if(!state_)return;
			--state_->callbacks_;
			state_->TryRetire();
		}
	private:
		std::shared_ptr<StgAttack> state_;
	};
private:
	unsigned callbacks_ = 0;
	bool closing_ = false;
	bool retiring_ = false;
	void TryRetire()
	{
		if(retiring_ && !callbacks_ && !closing_)active = false;
	}
};
