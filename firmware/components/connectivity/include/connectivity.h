#pragma once
#include <stdbool.h>

/*
 * connectivity.h — Unified WiFi + Thread + mDNS network manager
 * REQ-CONN-001: WiFi 802.11 b/g/n 2.4GHz
 * REQ-CONN-002: WPA2/WPA3 security
 * REQ-CONN-004: Thread 1.3 End Device / Router
 * REQ-CONN-005: BLE commissioning handoff
 * REQ-CONN-006: RF coexistence (handled by ESP32-C6 hardware coex engine)
 * REQ-CONN-008: 802.11 roaming support
 * REQ-CONN-009: IPv6 / 6LoWPAN
 * REQ-CONN-010: retain last state on network loss; Thread-local Matter still works
 * REQ-FW-031: mDNS/DNS-SD advertisement per Matter spec
 */

/* REQ-CONN-001 REQ-CONN-004 REQ-CONN-005 */
void connectivity_init(void);

bool connectivity_wifi_is_connected(void);
bool connectivity_thread_is_connected(void);
