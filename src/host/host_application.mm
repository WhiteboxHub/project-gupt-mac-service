#import <Cocoa/Cocoa.h>
#import "host_application.hpp"

// TODO: Implement Cocoa UI
// - NSWindow with start/stop button
// - Display IP address and port
// - Connection status indicator
// - Password configuration
// - Background mode toggle

@interface HostAppDelegate : NSObject <NSApplicationDelegate>
@property (strong) NSWindow *window;
@end

@implementation HostAppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)notification {
    // Create main window
    NSRect frame = NSMakeRect(0, 0, 400, 300);
    self.window = [[NSWindow alloc] initWithContentRect:frame
                                                styleMask:(NSWindowStyleMaskTitled |
                                                          NSWindowStyleMaskClosable |
                                                          NSWindowStyleMaskMiniaturizable)
                                                  backing:NSBackingStoreBuffered
                                                    defer:NO];

    [self.window setTitle:@"GuPT Host"];
    [self.window center];
    [self.window makeKeyAndOrderFront:nil];

    // TODO: Add UI controls
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    return YES;
}

@end
