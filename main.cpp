#include <Carbon/Carbon.h>
#include <CoreGraphics/CoreGraphics.h>
#include <IOKit/IOKitKeys.h>
#include <IOKit/hidsystem/IOLLEvent.h>
#include <cstdlib>
#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>

using std::cout;

CGEventRef eventCallBack(CGEventTapProxy proxy, CGEventType type,
                         CGEventRef event, void *data) {
  bool *dataBool = static_cast<bool *>(data);
  CGEventFlags flags =
      CGEventGetFlags(event); // what modifiers are active on this event
  int64_t keyCode = CGEventGetIntegerValueField(
      event, kCGKeyboardEventKeycode); // which key cauased this event
  bool raltPressed = flags & NX_DEVICERALTKEYMASK;
  if (raltPressed && type == kCGEventKeyDown) { // APPLY IT TO KEYUP TOO
    // CGEventSetFlags(event, 8388864);
    CGEventSetFlags(event, kCGEventFlagMaskShift | kCGEventFlagMaskControl |
                               kCGEventFlagMaskAlternate |
                               kCGEventFlagMaskCommand);
    *dataBool = true;
  }
  if (raltPressed and keyCode == 61) { // DONT USE 61 HERE
    if (*dataBool == true) {
      *dataBool = false;
    } else {
      CGEventRef saveEsc = CGEventCreateKeyboardEvent(
          CGEventSourceCreate(kCGEventSourceStateCombinedSessionState),
          kVK_Escape, true);
      CGEventRef saveEscUp = CGEventCreateKeyboardEvent(
          CGEventSourceCreate(kCGEventSourceStateCombinedSessionState),
          kVK_Escape, false);
      CGEventSetFlags(saveEsc, 0); // DONT REPLACE FN OR CAPS LOG FLAGS
      CGEventSetFlags(saveEscUp, 0);
      CGEventPost(kCGSessionEventTap, saveEsc);
      CGEventPost(kCGSessionEventTap, saveEscUp);
      CFRelease(saveEsc);
      CFRelease(saveEscUp);
    }
  }
  cout << "Flag: " << flags << "\n";
  cout << "KeyCode: " << keyCode << "\n";
  return event;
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
  CGEventTapEnable(handle, true);
  CFRunLoopRun();
  return 0;
}
// CHECK FOR ASSESIBLITY BEING ON
int main() {
  const int optionCount = 4;
  int selected = 0;
  char input;
  while (true) {
    cout << "\x1b[2J";
    cout << "\x1b[H";
    for (int i = 0; i < optionCount; i++) {
      if (selected == i) {
        cout << ">";
      } else {
        cout << " ";
      }
      cout << "Row " << i << "\n";
    }
    std::cin >> input;
    if (input == 'j' && selected < optionCount - 1) {
      selected++;
    } else if (input == 'k' && selected > 0) {
      selected--;
    } else if (input == 'q') {
      break;
    }
  }
  runLoop();
}
