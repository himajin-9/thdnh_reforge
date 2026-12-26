#pragma once
#include <map>
#include <string>

namespace gstd {
	// Legacy marker intervals and opt-in per-frame timing are thread local.
	// No timer read or table lookup on the normal path.
	class ScriptApiTiming {
	public:
		// VM entry is a parent scope for native calls, including callback re-entry.
		ScriptApiTiming() { if(detail)Begin(detail->vm, -1); }
		explicit ScriptApiTiming(const std::string& name, int line = -1) {
			if(detail)Begin(detail->Find(name), line);
			else if(active)Begin((*active)[name], -1);
		}
		~ScriptApiTiming() { if(entry_)End(); }
		ScriptApiTiming(const ScriptApiTiming&) = delete;
		ScriptApiTiming& operator=(const ScriptApiTiming&) = delete;
		struct Entry {
			long long total = 0, longest = 0, calls = 0, inclusive = 0;
			int peakLine = -1;
		};
		struct Frame {
			struct Slot { char name[96] = {}; Entry data; };
			static constexpr unsigned capacity = 1024;
			Slot slots[capacity];
			unsigned used[capacity], size = 0;
			Entry vm, overflow;
			Entry& Find(const std::string& name);
			void Reset(){
				while(size)slots[used[--size]] = Slot{};
				vm = overflow = Entry{};
			}
		};
		using Table = std::map<std::string, Entry>;
		static thread_local Table* active;
		static thread_local Frame* detail;
	private:
		Entry* entry_ = nullptr;
		ScriptApiTiming* parent_;
		long long start_, children_;
		int line_;
		void Begin(Entry& entry, int line);
		void End();
	};
}
