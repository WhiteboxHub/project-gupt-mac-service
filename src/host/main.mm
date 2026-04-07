#import <Cocoa/Cocoa.h>
#import "host_controller.hpp"
#import "gupt/common/logger.hpp"
#import "gupt/common/config.hpp"

int main(int argc, const char * argv[]) {
    @autoreleasepool {
        // Initialize logger
        gupt::common::Logger::instance().setLevel(gupt::common::LogLevel::INFO);
        gupt::common::Logger::instance().enableConsole(true);

        LOG_INFO("GuPT Host starting...");

        // Load configuration
        gupt::common::Config::instance().loadFromFile("gupt.conf");

        // Create host controller (actual app logic would use Cocoa UI)
        gupt::host::HostController controller;

        // Set password if configured
        const auto& password = gupt::common::Config::instance().security().password;
        if (!password.empty()) {
            controller.setPassword(password);
        }

        // Start hosting
        if (!controller.start()) {
            LOG_ERROR("Failed to start host controller");
            return 1;
        }

        LOG_INFO("Host running on " << controller.getIPAddress() << ":" << controller.getPort());
        LOG_INFO("Press Ctrl+C to stop");

        // For now, just run NSApplicationMain for a minimal GUI
        // TODO: Implement proper Cocoa UI in host_application.mm
        return NSApplicationMain(argc, argv);
    }
}
