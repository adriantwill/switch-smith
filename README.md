# Switch Smith

Switch Smith gives the right Option key two jobs on macOS. Tap it to send Escape, or hold it with another key to trigger a four-modifier shortcut.

## Stack

- C++ and Make
- macOS Core Graphics and Core Foundation

## Features

- Tap right Option for Escape
- Hold right Option with another key for Shift + Control + Option + Command
- Use the remapping across apps while Switch Smith is running

## How to run

Install Xcode Command Line Tools. Switch Smith needs Accessibility access to intercept keyboard events. Grant access to your terminal under **System Settings → Privacy & Security → Accessibility**.

From the repo root, rebuild the binary and start it.

```sh
make -B
./io
```

Press `q` at the initial menu to leave the menu and start remapping. Press `Ctrl+C` to stop. The Debounce menu option is unfinished.
