/*
 * thread_manager.c — OpenThread stack initialisation and role management
 * REQ-CONN-004: Thread 1.3, 802.15.4 — End Device minimum, Router preferred
 * REQ-CONN-009: IPv6 + 6LoWPAN border router interaction
 * REQ-CONN-010: Thread mesh continues to work when WiFi/cloud is down
 */

#include <esp_log.h>

static const char *TAG = "thread_mgr";

/* REQ-CONN-004 REQ-CONN-009 REQ-CONN-010 */
void thread_manager_start(void)
{
    ESP_LOGI(TAG, "Thread manager start (Phase 5: full implementation pending)");
    /*
     * Phase 5 implementation:
     * 1. esp_openthread_init with 802.15.4 radio config
     * 2. Try Thread Router role (REQ-CONN-004 SHOULD) if energy budget allows
     * 3. Fall back to End Device if router table is full
     * 4. Register Thread state change handler for connectivity_thread_is_connected()
     * 5. IPv6 addresses published via esp_netif (REQ-CONN-009)
     */
}
