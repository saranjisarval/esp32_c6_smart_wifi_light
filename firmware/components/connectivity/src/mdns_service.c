/*
 * mdns_service.c — mDNS / DNS-SD advertisement
 * REQ-FW-031: devices SHOULD advertise via mDNS for local discovery
 *             per Matter's mandated DNS-SD discovery requirements
 *
 * Phase 5: add 'espressif/mdns' via idf_component.yml and restore implementation.
 * In IDF v6.0 mdns moved to the IDF Component Manager (no longer a built-in).
 */

#include <esp_log.h>

static const char *TAG = "mdns_svc";

/* REQ-FW-031 */
void mdns_service_start(void)
{
    /* TODO Phase 5: run 'idf.py add-dependency espressif/mdns' then implement */
    ESP_LOGW(TAG, "mDNS stub — add espressif/mdns component for Phase 5");
}
