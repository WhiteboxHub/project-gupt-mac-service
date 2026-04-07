#import <Cocoa/Cocoa.h>
#import "receiver_controller.hpp"
#import "gupt/common/logger.hpp"
#import "gupt/common/config.hpp"

int main(int argc, const char * argv[]) {
    @autoreleasepool {
        // Initialize logger
        gupt::common::Logger::instance().setLevel(gupt::common::LogLevel::INFO);
        gupt::common::Logger::instance().enableConsole(true);

        LOG_INFO("GuPT Receiver starting...");

        // Load configuration
        gupt::common::Config::instance().loadFromFile("gupt.conf");

        // TODO: Implement proper Cocoa UI in receiver_application.mm
        // - Connection dialog to get IP, port, password
        // - Video display window
        // - Input capture from window

        return NSApplicationMain(argc, argv);
    }
}
