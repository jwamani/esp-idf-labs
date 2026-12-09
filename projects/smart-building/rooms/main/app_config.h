#pragma once

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

#define MQTT_BROKER_URI "mqtt://broker.emqx.io:1883" // public test broker; swap for your own if preferred

// topics (rooms/<id>/status and rooms/<id>/online go through net_start)
#define TOPIC_ROOMS_BASE "cocis-g1/rooms"          // rooms/<id>/status|alert|online -> hub
#define TOPIC_HUB "cocis-g1/building"              // hub -> rooms (retained)
#define TOPIC_ROOM_ALERT "cocis-g1/rooms/alert"    // shared alert topic (rooms publish here)

#define ROOM_CLIENT_PREFIX "cocis-g1-room-"
#define HUB_CLIENT_ID "cocis-g1-hub"

#define NTP_SERVER "pool.ntp.org"
#define TIMEZONE "EAT-3" // EAT <=> UTC+3
