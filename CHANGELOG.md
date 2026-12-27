# Changelog

All notable changes to this project are documented here.

## [1.1]

Release date: 27-12-2026

Saving hotkeys across session and fewer dependencies for building.

### New

* Uses GTK4 directly instead of through gtkmm4. This should make packaging easier.
* Hotkeys are saved across sessions. Set a hotkey, close the app,
  open the app again and the hotkey should be the same
* Flatpak file for users to download

### Changes

* Removed the hamburger menu.

### Removals

* Removed unused "Settings" menu in the hamburger menu.

## [1.0]

Release date: 25-11-2026

Initial stable release.

### New

* Initial release
* Core clicking functionality
* Setting interval in hours, minutes, seconds, and milliseconds
* Click with left, middle, and right mouse button
* Single clicking and double clicking
* Setting click position or using current mouse position
* Setting the number of times to click.
* Setting hotkey
* Wlr, X11, and uinput clicker backends
* X11 and evdev hotkey listener backends
