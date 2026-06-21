#pragma once
#include <stdint.h>

/*
 * diagnostics.h — Runtime diagnostics, crash logging, factory reset
 * REQ-FW-020: Matter General Diagnostics + Software Diagnostics clusters
 * REQ-FW-021: on-device crash/watchdog reset logging with reason code
 * REQ-FW-022: factory reset — clears all network credentials, fabric bindings
 */

/* REQ-FW-020 REQ-FW-021 */
void diagnostics_init(void);

/* Retrieve crash log entry count (for diagnostics cluster). */
uint32_t diagnostics_get_reboot_count(void);

/* REQ-FW-022: factory reset — call from Matter GeneralCommissioning cluster handler */
void diagnostics_factory_reset(void);
