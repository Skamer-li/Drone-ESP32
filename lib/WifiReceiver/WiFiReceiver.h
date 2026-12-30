#pragma once

#include <WiFi.h>
#include <AsyncUDP.h>
#include <string>
#include <functional>

static constexpr uint8_t MAX_CONNECTIONS = 1;
enum class WiFiError {None, Ssid, Password, Port, WifiConfig, WifiStart, UdpConfig};

class WiFiReceiver {
    private:
        std::string ssid;
        std::string password;
        uint16_t port;
        std::function<void(int)> inputHandler;
        AsyncUDP server;

        void handlePacket(AsyncUDPPacket packet);
    public:
        WiFiReceiver(std::string ssid, std::string password, uint16_t port, std::function<void(int)> inputHandler);
        WiFiError begin();
        
};