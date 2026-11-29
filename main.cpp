#include <Carbon/Carbon.h>
#include <CoreGraphics/CoreGraphics.h>
#include <IOKit/IOKitKeys.h>
#include <IOKit/hidsystem/IOLLEvent.h>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>

using std::cin;
using std::cout;
using namespace std::chrono;

CGEventRef eventCallBackDebounce(CGEventTapProxy proxy, CGEventType type,
                                 CGEventRef event, void *data) {
  int64_t *dataChar = static_cast<int64_t *>(data);
  long wait_time = 5;
  int64_t ms =
      duration_cast<milliseconds>(system_clock::now().time_since_epoch())
          .count();
  int64_t keyCode = CGEventGetIntegerValueField(
      event, kCGKeyboardEventKeycode); // which key cauased this event
  if (keyCode == dataChar[0] && ms - dataChar[1] < wait_time) { // dont use 61
    return nullptr;
  }
  dataChar[0] = keyCode;
  dataChar[1] = ms;
  cout << "KeyCode: " << keyCode << "\n";
  return event;
}
CGEventRef eventCallBack(CGEventTapProxy proxy, CGEventType type,
                         CGEventRef event, void *data) {
  bool *dataBool = static_cast<bool *>(data);
  CGEventFlags flags =
      CGEventGetFlags(event); // what modifiers are active on this event
  int64_t keyCode = CGEventGetIntegerValueField(
      event, kCGKeyboardEventKeycode); // which key cauased this event
  bool raltPressed = flags & NX_DEVICERALTKEYMASK;
  if (raltPressed && type == kCGEventKeyDown) { // check for key up too
    // CGEventSetFlags(event, 8388864);
    CGEventSetFlags(event, kCGEventFlagMaskShift | kCGEventFlagMaskControl |
                               kCGEventFlagMaskAlternate |
                               kCGEventFlagMaskCommand);
    *dataBool = true;
  }
  if (!raltPressed && keyCode == 61) { // dont use 61
    if (*dataBool == true) {
      *dataBool = false;
    } else {
      CGEventRef saveEsc = CGEventCreateKeyboardEvent(
          CGEventSourceCreate(kCGEventSourceStateCombinedSessionState),
          kVK_Escape, true);
      CGEventRef saveEscUp = CGEventCreateKeyboardEvent(
          CGEventSourceCreate(kCGEventSourceStateCombinedSessionState),
          kVK_Escape, false);
      CGEventSetFlags(saveEsc, 0);
      CGEventSetFlags(saveEscUp, 0);
      CGEventPost(kCGSessionEventTap, saveEsc);
      CGEventPost(kCGSessionEventTap, saveEscUp);
      CFRelease(saveEsc);
      CFRelease(saveEscUp);
    }
  }
  // cout << "Flag: " << flags << "\n";
  // cout << "KeyCode: " << keyCode << "\n";
  return event;
}

int runDebounceLoop() {
  int64_t prev_inputs[2] = {0, 0};
  CGEventMask mask = CGEventMaskBit(kCGEventKeyDown);
  CFMachPortRef handle = CGEventTapCreate(
      kCGSessionEventTap, kCGHeadInsertEventTap, kCGEventTapOptionDefault, mask,
      eventCallBackDebounce, &prev_inputs);
  if (handle == nullptr) {
    cout << "Event not created, check terminal accessiblity premissions\n";
    return 1;
  }
  CFRunLoopSourceRef runloop_source =
      CFMachPortCreateRunLoopSource(CFAllocatorGetDefault(), handle, 0);
  CFRunLoopAddSource(CFRunLoopGetMain(), runloop_source, kCFRunLoopDefaultMode);
  CFRunLoopRun();
  return 0;
}

int runLoop() {
  bool pressed = false;
  CGEventMask mask =
      CGEventMaskBit(kCGEventFlagsChanged) | CGEventMaskBit(kCGEventKeyDown);
  CFMachPortRef handle =
      CGEventTapCreate(kCGSessionEventTap, kCGHeadInsertEventTap,
                       kCGEventTapOptionDefault, mask, eventCallBack, &pressed);
  if (handle == nullptr) {
    cout << "Event not created, check terminal accessiblity premissions\n";
    return 1;
  }
  CFRunLoopSourceRef runloop_source =
      CFMachPortCreateRunLoopSource(CFAllocatorGetDefault(), handle, 0);
  CFRunLoopAddSource(CFRunLoopGetMain(), runloop_source, kCFRunLoopDefaultMode);
  CFRunLoopRun();
  return 0;
}
void firstMenu(int optionCount, int selected,
               std::string option_names[optionCount]) {

  for (int i = 0; i < optionCount; i++) {
    if (selected == i) {
      cout << ">";
    } else {
      cout << " ";
    }
    cout << option_names[i] << "\n";
  }
}
void selectSuper() {}
void selectSuper1(int) {}
void get_input(int *selected, int *menu, int optionCount, bool *running) {
  std::array<void (*)(), 2> super_functions = {selectSuper};
  char input;
  cin.get(input);
  if (input == 'j' && *selected < optionCount - 1) {
    *selected = *selected + 1;
  } else if (input == 'k' && *selected > 0) {
    *selected = *selected - 1;
  } else if (input == 'q') {
    *running = false;
  } else if (input == '\n') {
    switch (*menu) {
    case 0:
      *menu = *selected;
      break;
    case 1:
      break;
    }
  } else if (input == 'b') {
    *menu = 0;
  }
}
// CHECK FOR ASSESIBLITY BEING ON
int main() {
  struct termios original;
  int c = tcgetattr(STDIN_FILENO, &original);
  if (c == -1) {
    cout << "first";
    return 1;
  }
  struct termios modified = original;
  modified.c_lflag &= ~ECHO;
  modified.c_lflag &= ~ICANON;
  modified.c_cc[VMIN] = 1;
  modified.c_cc[VTIME] = 0;
  c = tcsetattr(STDIN_FILENO, TCSANOW, &modified);
  if (c == -1) {

    cout << "second";
    return 1;
  }
  const int optionCount = 2;
  int selected = 0;
  int menu = 0;
  std::string option_names[optionCount] = {"Super Key", "Debounce"};
  bool running = true;
  while (running) {
    cout << "\x1b[2J";
    cout << "\x1b[H";
    if (!menu) {
      firstMenu(optionCount, selected, option_names);
      get_input(&selected, &menu, optionCount, &running);
    } else {
      switch (selected) {
      case 0:
        const int superCount = 2;
        std::string super_options[superCount] = {"Edit Modifier",
                                                 "Edit Secondary"};
        int super_selected = 0;
        cout << option_names[0] << ":\n";
        firstMenu(superCount, super_selected, super_options);
        get_input(&super_selected, &menu, superCount, &running);
        break;
      }
    }
  }
  c = tcsetattr(STDIN_FILENO, TCSANOW, &original);
  // runDebounceLoop();
  runLoop();
}
