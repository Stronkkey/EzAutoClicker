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

#include <mutex>
#include <vector>

#include <libevdev/libevdev.h>

#include <src/input/hotkey_listener.hpp>

namespace EzAutoClicker {

namespace Input {

class HotkeyListenerEvdev final : public HotkeyListener {
	using Device = std::shared_ptr<libevdev>;

	struct DeviceData {
		HotkeyListenerEvdev *hotkey_listener_evdev;
		Device device;
		std::shared_ptr<bool> reading;
	};

	std::vector<DeviceData> devices = {};
	std::mutex hotkey_mutex;
	Hotkey::Modifier modifier_pressed = Hotkey::Modifier::NONE;

	void for_input_device(const std::string_view &input_device_path);
	bool device_has_key(Device &device) const;

	void handle_event(input_event &event);
	bool listen_for_device(Device &device);

	static gboolean on_io_device_event(gint, GIOCondition, gpointer data);
public:
	~HotkeyListenerEvdev();

	bool is_reading() const override;
	void start_reading() override;
	void stop_reading() override;

	bool register_hotkey(const Hotkey &p_hotkey) override;
	void unregister_hotkey() override;
};

}

}
