#pragma once

/*
 * security.h — Secure boot verification and NVS encryption init
 * REQ-SEC-002: secure boot with hardware root of trust
 * REQ-SEC-003: WiFi credentials + Matter certs in encrypted NVS
 * REQ-SEC-009: debug interface (JTAG/UART) locked in production builds
 */

/* REQ-SEC-003 */
void security_nvs_encryption_init(void);

/* REQ-SEC-002 — verifies secure boot is enabled in production; logs warning in dev */
void security_verify_boot_configuration(void);
