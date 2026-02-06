// Reverse mouse scroll wheel direction without affecting trackpad.
// Derived from Scroll Reverser by pilotmoon (Apache 2.0).
// https://github.com/pilotmoon/Scroll-Reverser

#include <ApplicationServices/ApplicationServices.h>
#include <signal.h>
#include <stdio.h>

static CFMachPortRef tap_port = NULL;
static CFRunLoopSourceRef tap_source = NULL;

static CGEventRef callback(CGEventTapProxy proxy,
                           CGEventType type,
                           CGEventRef event,
                           void *userInfo)
{
    // If the tap gets disabled by the system (e.g. timeout), re-enable it
    if (type == kCGEventTapDisabledByTimeout || type == kCGEventTapDisabledByUserInput) {
        CGEventTapEnable(tap_port, true);
        return event;
    }

    if (type != kCGEventScrollWheel)
        return event;

    // continuous=1 means trackpad/magic mouse, continuous=0 means mouse wheel
    int continuous = (int)CGEventGetIntegerValueField(event, kCGScrollWheelEventIsContinuous);
    if (continuous)
        return event; // don't touch trackpad events

    // Read all delta representations
    int64_t delta1     = CGEventGetIntegerValueField(event, kCGScrollWheelEventDeltaAxis1);
    int64_t delta2     = CGEventGetIntegerValueField(event, kCGScrollWheelEventDeltaAxis2);
    int64_t pt_delta1  = CGEventGetIntegerValueField(event, kCGScrollWheelEventPointDeltaAxis1);
    int64_t pt_delta2  = CGEventGetIntegerValueField(event, kCGScrollWheelEventPointDeltaAxis2);
    double  fp_delta1  = CGEventGetDoubleValueField(event, kCGScrollWheelEventFixedPtDeltaAxis1);
    double  fp_delta2  = CGEventGetDoubleValueField(event, kCGScrollWheelEventFixedPtDeltaAxis2);

    // Negate all axes — setting DeltaAxis first, then point/fixedpt,
    // because setting DeltaAxis causes macOS to internally recalculate the others.
    CGEventSetIntegerValueField(event, kCGScrollWheelEventDeltaAxis1, -delta1);
    CGEventSetIntegerValueField(event, kCGScrollWheelEventDeltaAxis2, -delta2);
    CGEventSetDoubleValueField(event, kCGScrollWheelEventFixedPtDeltaAxis1, -fp_delta1);
    CGEventSetDoubleValueField(event, kCGScrollWheelEventFixedPtDeltaAxis2, -fp_delta2);
    CGEventSetIntegerValueField(event, kCGScrollWheelEventPointDeltaAxis1, -pt_delta1);
    CGEventSetIntegerValueField(event, kCGScrollWheelEventPointDeltaAxis2, -pt_delta2);

    return event;
}

static void cleanup(int sig)
{
    if (tap_source) {
        CFRunLoopRemoveSource(CFRunLoopGetMain(), tap_source, kCFRunLoopCommonModes);
        CFRelease(tap_source);
    }
    if (tap_port) {
        CGEventTapEnable(tap_port, false);
        CFMachPortInvalidate(tap_port);
        CFRelease(tap_port);
    }
    _exit(0);
}

int main(void)
{
    signal(SIGINT, cleanup);
    signal(SIGTERM, cleanup);

    CGEventMask mask = CGEventMaskBit(kCGEventScrollWheel);
    tap_port = CGEventTapCreate(kCGSessionEventTap,
                                kCGTailAppendEventTap,
                                kCGEventTapOptionDefault,
                                mask,
                                callback,
                                NULL);
    if (!tap_port) {
        fprintf(stderr,
                "Failed to create event tap.\n"
                "Grant Accessibility access in:\n"
                "  System Settings > Privacy & Security > Accessibility\n");
        return 1;
    }

    tap_source = CFMachPortCreateRunLoopSource(kCFAllocatorDefault, tap_port, 0);
    CFRunLoopAddSource(CFRunLoopGetMain(), tap_source, kCFRunLoopCommonModes);
    CGEventTapEnable(tap_port, true);

    printf("Mouse scroll wheel reversed. Trackpad unchanged.\n");
    printf("Press Ctrl-C to stop.\n");

    CFRunLoopRun();
    return 0;
}
