// Programs and some switches clear filters and delay lines. Hosts load them from any thread, so the audio thread does the clearing,
// at the start of the next run().

#ifndef ZAM_RESTART_HPP_INCLUDED
#define ZAM_RESTART_HPP_INCLUDED

#include <atomic>

class ZamRestart
{
public:
	void ask() noexcept { wanted.store(true, std::memory_order_release); }
	bool isDue() noexcept { return wanted.load(std::memory_order_relaxed) && wanted.exchange(false, std::memory_order_acquire); }

private:
	std::atomic<bool> wanted { false };
};

#endif
