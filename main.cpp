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
  if ((flags & NX_DEVICERALTKEYMASK) == 0 && keyCode == 61 &&
      *dataBool == false) {
    CGEventSourceRef source =
        CGEventSourceCreate(kCGEventSourceStateCombinedSessionState);
    CGEventRef saveCommandDown =
        CGEventCreateKeyboardEvent(source, kVK_Escape, true);
    CGEventPost(kCGAnnotatedSessionEventTap, saveCommandDown);
    cout << "lifed\n";
  }
  if (flags & NX_DEVICERALTKEYMASK && type == kCGEventKeyDown) {
    // CGEventSetFlags(event, 8388864);
    CGEventSetFlags(event, kCGEventFlagMaskShift | kCGEventFlagMaskControl |
                               kCGEventFlagMaskAlternate |
                               kCGEventFlagMaskCommand);
    *dataBool = true;
  } else {
    *dataBool = false;
  }
  cout << "Flag: " << flags << "\n";
  cout << "KeyCode: " << keyCode << "\n";
  return event;
}

int runLoop() {
  bool pressed = false;
  bool *pPressed = &pressed;
  CGEventTapLocation tapLocation = kCGSessionEventTap;
  CGEventTapPlacement tapPlacement = kCGHeadInsertEventTap;
  CGEventTapOptions tapOptions = kCGEventTapOptionDefault;
  CGEventMask mask =
      CGEventMaskBit(kCGEventFlagsChanged) | CGEventMaskBit(kCGEventKeyDown);
  CFMachPortRef handle = CGEventTapCreate(tapLocation, tapPlacement, tapOptions,
                                          mask, eventCallBack, pPressed);
  if (handle == nullptr) {
    cout << "help\n";
    return 1;
  }
  CFAllocatorRef allocator = CFAllocatorGetDefault();
  CFRunLoopSourceRef runloop_source =
      CFMachPortCreateRunLoopSource(allocator, handle, 0);
  CFRunLoopRef ref = CFRunLoopGetMain();
  CFStringRef stringRef = kCFRunLoopDefaultMode;
  CFRunLoopAddSource(ref, runloop_source, stringRef);
  CGEventTapEnable(handle, true);
  CFRunLoopRun();
  return 0;
}
// CHECK FOR ASSESIBLITY BEING ON
int main() { runLoop(); }
