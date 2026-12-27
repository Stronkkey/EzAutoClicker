/**
 * This file is part of EzAutoClicker.
 *
 * EzAutoClicker is free software: you can redistribute it and/or modify it under the terms of
 * the GNU General Public License as published by the Free Software Foundation, either
 * version 3 of the License, or (at your option) any later version.
 *
 * EzAutoClicker is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with EzAutoClicker.
 * If not, see <https://www.gnu.org/licenses/>.
 */
#pragma once

#include <filesystem>
#include <optional>

#include <src/input/hotkey.hpp>

namespace EzAutoClicker {

class Config {
private:
	/**
	 * @brief The version of the config file to create
	 * or the version of config file that was read from. Should only be set once.
	 */
	uint64_t version;
public:
	static constexpr const uint64_t CURRENT_VERSION = 1;

	uint64_t key;
	uint64_t modifiers;
	uint64_t keyval;

	constexpr Config() {
		version = CURRENT_VERSION;
		key = 0;
		modifiers = 0;
		keyval = 0;
	}

	constexpr uint64_t get_version() const {
		return version;
	}

	constexpr Input::Hotkey get_hotkey() const {
		Input::Hotkey hotkey;
		using Modifier = Input::Hotkey::Modifier;

		if (version == 1) {
			if (modifiers > UINT16_MAX)
				hotkey.modifiers = Modifier::NONE;
			else
				hotkey.modifiers = static_cast<Modifier>(modifiers);

			if (key > UINT16_MAX)
				hotkey.key = 0;
			else
				hotkey.key = static_cast<uint16_t>(key);
		}

		return hotkey;
	}

	static bool create_config_dir(const std::filesystem::path &path);
	static std::filesystem::path get_default_config_file_path();

	static std::optional<Config> parse_from_file(const std::filesystem::path &path);
	void save_to_file(const std::filesystem::path &path);
};

}
