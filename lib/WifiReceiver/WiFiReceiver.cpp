#include "WiFiReceiver.h"
#include <WiFi.h>
#include <string>
#include <Arduino.h>
#include <functional>

void WiFiReceiver::handlePacket(AsyncUDPPacket packet) {
    Serial.println("RECEIVED!!!");

    if (packet.length() != 1) {
        Serial.println("Invalid Packet Size");
        return;
    }

    inputHandler(packet.data()[0]);
}

WiFiReceiver::WiFiReceiver(std::string ssid, std::string password, uint16_t port, std::function<void(int)> inputHandler) {
    this->ssid = ssid;
    this->password = password;
    this->port = port;
    this->inputHandler = inputHandler;
}

WiFiError WiFiReceiver::begin() {
    if (ssid.empty() || ssid.length() > 32) {
        return WiFiError::Ssid;
    } 

    if (password.length() < 8) {
        return WiFiError::Password;
    }

    if (port < 1024) {
        return WiFiError::Port;
    }

    IPAddress ip(192, 168, 4, 1);
    IPAddress mask(255, 255, 255, 0);

    if (!WiFi.softAPConfig(ip, ip, mask)) {
        return WiFiError::WifiConfig;
    }

    if (!WiFi.softAP(ssid.c_str(), password.c_str(), 1, 0, MAX_CONNECTIONS)) {
        return WiFiError::WifiStart;
    }

    if (!server.listen(port)) {
        return WiFiError::UdpConfig;
    }

    server.onPacket([this](AsyncUDPPacket packet) {
        handlePacket(packet);
    });

    return WiFiError::None;
}

