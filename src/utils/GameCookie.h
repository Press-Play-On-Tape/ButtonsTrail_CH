#pragma once

#include "../platform/CHGamePlatform.h"
#include "Enums.h"
#include "TestSwitches.h"


// The original kept this in a cookie. On CHGame it is a save:: record in flash.
// saveCookie() only marks it changed: flush() writes it, between gfx_wait()
// and the flush (ButtonsTrail_CH.ino), so the game can call saveCookie()
// wherever the original did.

class GameCookie {

	public:

		static constexpr uint32_t Magic = save::magic("BTrl");
		static constexpr uint8_t Version = 1;

		uint8_t initialised;
		uint8_t levelCurrent = 0;
		uint8_t levelMax = 0;
		SoundEffects sfx = SoundEffects::Both;
		uint8_t levelRating[200];

	private:

		static bool dirty;

	public:

		void initialise() {

			this->initialised = COOKIE_INITIALISED;
			this->sfx = SoundEffects::Both;

			for (uint8_t i = 0; i < 200; i++) {
				levelRating[i] = 0;
			}

			this->levelCurrent = 0;
			this->levelMax = 0;
			this->saveCookie();

		}

		void load() {

			if (!save::load(Magic, Version, *this) || this->initialised != COOKIE_INITIALISED) {
				this->initialise();
			}
			else {
				dirty = false;
			}

			#ifdef TEST_UNLOCK_ALL
			this->levelMax = 60;                     // the last level (Puzzles::Count - 1)
			#endif

		}

		void saveCookie() {

			dirty = true;

		}

		void flush() {

			if (dirty) {
				save::store(Magic, Version, *this);
				dirty = false;
			}

		}

};
