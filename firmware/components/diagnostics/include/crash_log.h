#pragma once
#include <stdint.h>

/* REQ-FW-021 */
void     crash_log_record_reboot(void);
uint32_t crash_log_get_count(void);
