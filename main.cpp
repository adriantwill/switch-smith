#include <CoreGraphics/CoreGraphics.h>
#include <iostream>

using std::cout;

CGEventRef eventCallBack(CGEventTapProxy proxy, CGEventType type,
                         CGEventRef event, void *data) {
  CGEventFlags flags = CGEventGetFlags(event);
  cout << flags << "\n";
  return event;
}
int main() {
  CGEventTapLocation tapLocation = kCGSessionEventTap;
  CGEventTapPlacement tapPlacement = kCGHeadInsertEventTap;
  CGEventTapOptions tapOptions = kCGEventTapOptionListenOnly;
  CGEventMask mask = CGEventMaskBit(kCGEventFlagsChanged);
  CFMachPortRef handle = CGEventTapCreate(tapLocation, tapPlacement, tapOptions,
                                          mask, eventCallBack, nullptr);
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
