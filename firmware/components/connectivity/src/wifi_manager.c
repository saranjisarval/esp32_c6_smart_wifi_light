/*
 * wifi_manager.c — WiFi credential management, connection, roaming
 * REQ-CONN-001: 802.11 b/g/n 2.4GHz
 * REQ-CONN-002: WPA2-PSK (AES) + WPA3-Personal
 * REQ-CONN-003: channels 1–13 (UK 2.4GHz allocation)
 * REQ-CONN-007: ≤1% packet loss at -75 dBm RSSI
 * REQ-CONN-008: 802.11 roaming (same SSID, mesh APs)
 * REQ-CONN-010: retain last state on WiFi loss
 */

#include <esp_wifi.h>
#include <esp_log.h>
#include <esp_event.h>

static const char *TAG = "wifi_mgr";

/* REQ-CONN-001 REQ-CONN-002 REQ-CONN-003 REQ-CONN-008 */
void wifi_manager_start(void)
{
    ESP_LOGI(TAG, "WiFi manager start (Phase 5: full implementation pending)");
    /*
     * Phase 5 implementation:
     * 1. esp_netif_create_default_wifi_sta()
     * 2. esp_wifi_init with coexistence config (REQ-CONN-006)
     * 3. Register WIFI_EVENT_STA_DISCONNECTED → reconnect with exponential backoff
     * 4. WPA3 SAE + WPA2 mixed-mode (REQ-CONN-002)
     * 5. Enable 802.11r fast BSS transition for roaming (REQ-CONN-008)
     * 6. On disconnect: fire event to retain last state (REQ-CONN-010)
     */
}
