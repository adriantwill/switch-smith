#include <CoreGraphics/CoreGraphics.h>

CGEventRef eventCallBack(CGEventTapProxy proxy, CGEventType type,
                         CGEventRef event, void *data) {
  return event;
}
int main() {
  CGEventTapLocation tapLocation = kCGSessionEventTap;
  CGEventTapPlacement tapPlacement = kCGHeadInsertEventTap;
  CGEventTapOptions tapOptions = kCGEventTapOptionDefault;
  CGEventMask mask = CGEventMaskBit(kCGEventFlagsChanged);
  CFMachPortRef handle = CGEventTapCreate(tapLocation, tapPlacement, tapOptions,
                                          mask, eventCallBack, nullptr);
  if (handle == nullptr) {
    return 1;
  }
  CFAllocatorRef allocator = CFAllocatorGetDefault();
  CFRunLoopSourceRef runloop_source =
      CFMachPortCreateRunLoopSource(allocator, handle, 0);
  return 0;
}
