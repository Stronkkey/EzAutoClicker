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
#include <src/settings.hpp>

#include <glib.h>
#include <glib/gi18n.h>

#include <config.hpp>

static constexpr const char *V1_MAIN_GROUP_NAME = "EzAutoClicker";
static constexpr const char *V1_VERSION_KEY_NAME = "Version";
static constexpr const char *V1_KEY_KEY_NAME = "Hotkey";
static constexpr const char *V1_KEY_VAL_NAME = "KeyVal";
static constexpr const char *V1_MODIFIERS_KEY_NAME = "Modifiers";

bool EzAutoClicker::Config::create_config_dir(const std::filesystem::path &path) {
	std::error_code _;
	bool exists = std::filesystem::exists(path, _);

	if (exists)
		return true;
	return std::filesystem::create_directory(path, _);
}

std::filesystem::path EzAutoClicker::Config::get_default_config_file_path() {
	// $XDG_CONFIG_DIR/ezautoclicker/config.ini
	// Usually resolves to ~/.config/ezautoclicker/config.ini
	std::filesystem::path path = g_get_user_config_dir();
	return path / "ezautoclicker" / "config.ini";
}

/**
 * @brief Prints the message of the given error and frees it.
 * Does nothing if the given error is a nullptr.
 * @return true if an error occured, false otherwise.
 */
static bool handle_gerror(GError *error) {
	if (error) {
		g_printerr(
			"%s %s\n", EzAutoClicker::Constants::ERROR_MESSAGE_TEMPLATE, error->message);
		g_free(error);
		return true;
	}

	return false;
}

static std::pair<int, GKeyFile*> get_config_file_version(const std::filesystem::path &path) {
	GKeyFile *key_file = g_key_file_new();
	GError *error = nullptr;
	bool loaded = g_key_file_load_from_file(key_file, path.c_str(), G_KEY_FILE_NONE, nullptr);
	handle_gerror(error);

	if (!loaded)
		return {0, nullptr};

	guint64 version = g_key_file_get_uint64(key_file,
		V1_MAIN_GROUP_NAME,
		V1_VERSION_KEY_NAME,
		&error);

	if (handle_gerror(error))
		return {0, nullptr};

	return {version, key_file};
}

bool parse_from_file_v1(EzAutoClicker::Config &config, GKeyFile *key_file) {
	GError *error = nullptr;

	guint64 key = g_key_file_get_uint64(key_file, V1_MAIN_GROUP_NAME, V1_KEY_KEY_NAME, &error);
	if (handle_gerror(error))
		return false;

	guint64 keyval = g_key_file_get_uint64(key_file, V1_MAIN_GROUP_NAME, V1_KEY_VAL_NAME, &error);
	if (handle_gerror(error))
		return false;
	
	guint64 modifiers = g_key_file_get_uint64(key_file, V1_MAIN_GROUP_NAME, V1_MODIFIERS_KEY_NAME, &error);
	if (handle_gerror(error))
		return false;

	config.key = static_cast<uint64_t>(key);
	config.keyval = static_cast<uint64_t>(keyval);
	config.modifiers = static_cast<uint64_t>(modifiers);
	return true;
}

std::optional<EzAutoClicker::Config> EzAutoClicker::Config::parse_from_file(const std::filesystem::path &path) {
	Config config = {};
	std::pair<int, GKeyFile*> version = get_config_file_version(path);

	if (version.first == 0) {
		g_free(version.second);
		return std::nullopt;
	}

	config.version = version.first;
	parse_from_file_v1(config, version.second);

	g_free(version.second);
	return config;
}

static void save_to_file_v1(const EzAutoClicker::Config &config, const std::filesystem::path &path) {
	GError *error = nullptr;
	GKeyFile *key_file = g_key_file_new();

	g_key_file_set_uint64(key_file, V1_MAIN_GROUP_NAME, V1_VERSION_KEY_NAME, 1);
	g_key_file_set_uint64(key_file, V1_MAIN_GROUP_NAME, V1_KEY_KEY_NAME, static_cast<guint64>(config.key));
	g_key_file_set_uint64(key_file, V1_MAIN_GROUP_NAME, V1_KEY_VAL_NAME, static_cast<guint64>(config.keyval));
	g_key_file_set_uint64(key_file, V1_MAIN_GROUP_NAME, V1_MODIFIERS_KEY_NAME, static_cast<guint64>(config.modifiers));
	g_key_file_save_to_file(key_file, path.c_str(), &error);
	handle_gerror(error);

	g_free(key_file);
}

void EzAutoClicker::Config::save_to_file(const std::filesystem::path &path) {
	if (version == 1)
		save_to_file_v1(*this, path);
}
