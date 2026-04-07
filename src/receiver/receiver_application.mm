#import <Cocoa/Cocoa.h>
#import "receiver_application.hpp"

// TODO: Implement Cocoa UI
// - Connection dialog (IP, port, password inputs)
// - Video display window (NSWindow + CALayer or NSView)
// - Input event handling
// - Connection status indicator
// - Disconnect button
// - Full-screen mode

@interface ReceiverAppDelegate : NSObject <NSApplicationDelegate>
@property (strong) NSWindow *window;
@end

@implementation ReceiverAppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)notification {
    // Create connection dialog
    NSRect frame = NSMakeRect(0, 0, 400, 200);
    self.window = [[NSWindow alloc] initWithContentRect:frame
                                                styleMask:(NSWindowStyleMaskTitled |
                                                          NSWindowStyleMaskClosable)
                                                  backing:NSBackingStoreBuffered
                                                    defer:NO];

    [self.window setTitle:@"Connect to GuPT Host"];
    [self.window center];
    [self.window makeKeyAndOrderFront:nil];

    // TODO: Add connection form controls
    // - NSTextField for IP address
    // - NSTextField for port
    // - NSSecureTextField for password
    // - NSButton for connect
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    return YES;
}

@end
