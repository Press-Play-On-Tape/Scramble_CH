#pragma once

#include "../platform/CHGamePlatform.h"
#include "Enums.h"


// The original kept this in a Pokitto cookie. On CHGame it is a save:: record
// in flash. saveCookie() only marks it changed: flush() writes it, between
// gfx_wait() and the flush (Scramble_CH.ino), so the game can call
// saveCookie() wherever the original did.

class GameCookie {

	public:

		static constexpr uint32_t Magic = save::magic("Scrm");
		static constexpr uint8_t Version = 2;        // 2: four high scores, not five

		uint8_t initialised;
		SoundEffects sfx = SoundEffects::Both;
		uint32_t score[Constants::HighScore_Count] = { 500, 400, 300, 200 };
		uint8_t initials[Constants::HighScore_Count][3] = { 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4 };
		uint32_t lastScore = 0;
		uint32_t lastScoreIndex = 0;

	private:

		static bool dirty;

	public:

		void initialise() {

			this->initialised = COOKIE_INITIALISED;
			this->sfx = SoundEffects::Both;

			this->score[0] = 1250;
			this->score[1] = 980;
			this->score[2] = 530;
			this->score[3] = 450;

			for (uint8_t x = 0; x < Constants::HighScore_Count; x++) {

				for (uint8_t y = 0; y < 3; y++) {
					this->initials[x][y] = x + 1;
				}

			}

			this->lastScore = 0;
			this->lastScoreIndex = Constants::No_Score;

			this->saveCookie();

		}

		void load() {

			if (!save::load(Magic, Version, *this) || this->initialised != COOKIE_INITIALISED) {
				this->initialise();
			}
			else {
				dirty = false;
			}

			this->lastScoreIndex = Constants::No_Score;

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

		uint32_t getScoreIndex() {

			return lastScoreIndex;

		}

		uint32_t setLastScore(uint32_t score) {

			uint32_t index = Constants::No_Score;

			for (uint32_t x = 0; x < Constants::HighScore_Count; x++) {

				if (score >= this->score[x]) {

					index = x;
					break;

				}

			}

			if (index != Constants::No_Score) {

				// (The Pokitto compared x with the unsigned index, so a new best
				// score ran x below 0: here it stops at the new score's place.)

				for (int32_t x = Constants::HighScore_Count - 2; x >= (int32_t)index; x--) {

					this->score[x + 1] = this->score[x];
					this->initials[x + 1][0] = this->initials[x][0];
					this->initials[x + 1][1] = this->initials[x][1];
					this->initials[x + 1][2] = this->initials[x][2];

				}

				this->score[index] = score;
				this->initials[index][0] = 0;
				this->initials[index][1] = 0;
				this->initials[index][2] = 0;

			}

			this->lastScore = score;
			this->lastScoreIndex = index;

			return index;

		}

};
