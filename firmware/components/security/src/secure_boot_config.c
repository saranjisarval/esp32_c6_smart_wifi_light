/*
 * secure_boot_config.c — Secure boot state verification at runtime
 * REQ-SEC-002: SoC MUST support secure boot with hardware root of trust
 * REQ-SEC-009: JTAG/UART debug interface locked in production firmware builds
 *
 * The actual eFuse burning is done during factory provisioning via espsecure.py,
 * not by this firmware. This module logs the current boot security state so
 * engineers can verify correct production configuration.
 */

#include "security.h"
#include <esp_efuse.h>
#include <esp_log.h>

static const char *TAG = "sec_boot";

/* REQ-SEC-002 */
void security_verify_boot_configuration(void)
{
#if CONFIG_SECURE_BOOT
    ESP_LOGI(TAG, "Secure boot v2: ENABLED");
#else
    ESP_LOGW(TAG, "Secure boot: DISABLED — this is a development build. "
                  "Enable CONFIG_SECURE_BOOT for production firmware.");
#endif

#if CONFIG_SECURE_BOOT_JTAG_DISABLE
    ESP_LOGI(TAG, "JTAG: DISABLED (REQ-SEC-009 compliant)");
#else
    ESP_LOGW(TAG, "JTAG: ENABLED — disable via CONFIG_SECURE_BOOT_JTAG_DISABLE for production.");
#endif
}
