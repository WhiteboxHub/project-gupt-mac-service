#pragma once

#include "gupt/common/types.hpp"
#include "gupt/network/connection_manager.hpp"
#include "gupt/capture/screen_capture_manager.hpp"
#include "gupt/codec/video_encoder.hpp"
#include "gupt/input/input_injector.hpp"
#include "gupt/security/auth_manager.hpp"
#include <memory>
#include <atomic>

namespace gupt {
namespace host {

class HostController {
public:
    HostController();
    ~HostController();

    // Start hosting
    bool start();

    // Stop hosting
    void stop();

    // Check if running
    bool isRunning() const { return running_; }

    // Set password
    void setPassword(const std::string& password);

    // Get connection info
    std::string getIPAddress() const;
    common::Port getPort() const;

private:
    void onClientMessage(const network::Message& msg);
    void onClientConnection(bool connected);
    void onFrameCaptured(const capture::FrameBuffer& frame);
    void onFrameEncoded(const codec::EncodedFrame& frame);

    std::unique_ptr<network::HostConnectionManager> connection_manager_;
    std::unique_ptr<capture::ScreenCaptureManager> capture_manager_;
    std::unique_ptr<codec::VideoEncoder> encoder_;
    std::unique_ptr<input::InputInjector> input_injector_;
    std::unique_ptr<security::AuthManager> auth_manager_;

    std::atomic<bool> running_;
    std::atomic<bool> client_connected_;
};

} // namespace host
} // namespace gupt
