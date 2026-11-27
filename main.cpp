#include <Carbon/Carbon.h>
#include <CoreGraphics/CoreGraphics.h>
#include <IOKit/IOKitKeys.h>
#include <IOKit/hidsystem/IOLLEvent.h>
#include <iostream>

using std::cout;

CGEventRef eventCallBack(CGEventTapProxy proxy, CGEventType type,
                         CGEventRef event, void *data) {
  bool *dataBool = static_cast<bool *>(data);
  CGEventFlags flags =
      CGEventGetFlags(event); // what modifiers are active on this event
  int64_t keyCode = CGEventGetIntegerValueField(
      event, kCGKeyboardEventKeycode); // which key cauased this event
  bool raltPressed = flags & NX_DEVICERALTKEYMASK;
  if (raltPressed && type == kCGEventKeyDown) {
    // CGEventSetFlags(event, 8388864);
    CGEventSetFlags(event, kCGEventFlagMaskShift | kCGEventFlagMaskControl |
                               kCGEventFlagMaskAlternate |
                               kCGEventFlagMaskCommand);
    *dataBool = true;
  }
  if (!raltPressed && keyCode == 61) {
    if (*dataBool == true) {
      *dataBool = false;
    } else {
      CGEventRef saveEsc = CGEventCreateKeyboardEvent(
          CGEventSourceCreate(kCGEventSourceStateCombinedSessionState),
          kVK_Escape, true);
      CGEventSetFlags(saveEsc, 0);
      CGEventRef saveEscUp = CGEventCreateKeyboardEvent(
          CGEventSourceCreate(kCGEventSourceStateCombinedSessionState),
          kVK_Escape, false);
      CGEventSetFlags(saveEscUp, 0);
      CGEventPost(kCGSessionEventTap, saveEsc);
      CGEventPost(kCGSessionEventTap, saveEscUp);
    }
  }
  // cout << "Flag: " << flags << "\n";
  // cout << "KeyCode: " << keyCode << "\n";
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
int main() { runLoop(); }
