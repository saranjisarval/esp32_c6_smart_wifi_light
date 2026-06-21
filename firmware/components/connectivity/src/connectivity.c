/*
 * connectivity.c — Network state machine: WiFi + Thread + mDNS
 * REQ-CONN-010: on network loss, retain last commanded state
 * REQ-CONN-009: IPv6/SLAAC enabled via esp_netif
 */

#include "connectivity.h"
#include <esp_log.h>
#include <esp_event.h>
#include <esp_netif.h>

static const char *TAG = "connectivity";

/* Forward declarations from sub-managers */
void wifi_manager_start(void);
void thread_manager_start(void);
void mdns_service_start(void);

/* REQ-CONN-001 REQ-CONN-004 REQ-CONN-005 */
void connectivity_init(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    wifi_manager_start();    /* REQ-CONN-001..003, REQ-CONN-008 */
    thread_manager_start();  /* REQ-CONN-004, REQ-CONN-009 */
    mdns_service_start();    /* REQ-FW-031 */

    ESP_LOGI(TAG, "Connectivity init complete");
}

bool connectivity_wifi_is_connected(void)
{
    /* TODO Phase 5: return actual WiFi IP status */
    return false;
}

bool connectivity_thread_is_connected(void)
{
    /* TODO Phase 5: query OpenThread state */
    return false;
}
