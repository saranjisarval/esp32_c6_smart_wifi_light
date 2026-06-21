#pragma once
#include <stdint.h>
#include <stdbool.h>

/*
 * ota_manager.h — Dual-bank A/B OTA update manager
 * REQ-OTA-001: A/B banks + automatic rollback on boot failure
 * REQ-OTA-002: Matter OTA Software Update Requestor as primary mechanism
 * REQ-OTA-003: ECDSA P-256 image signature verification
 * REQ-OTA-004: power-loss safe (atomic bank swap)
 * REQ-OTA-005: update window scheduling (2am–5am local time, configurable)
 * REQ-OTA-006: machine-readable manifest (schemas/ota_manifest.json schema)
 * REQ-OTA-008: 5-year security update support window commitment
 */

/* Manifest structure — mirrors schemas/ota_manifest.json */
typedef struct {
    char     manifest_version[8];       /* "1.0" */
    char     hardware_revision[32];
    char     firmware_version[16];
    char     min_bootloader_version[16];
    char     image_sha256[65];          /* 64 hex chars + null */
    uint32_t image_size_bytes;
    char     signature[512];            /* base64 ECDSA P-256 signature */
    char     release_notes_url[256];
    bool     mandatory;
} ota_manifest_t;

/* REQ-OTA-001 REQ-OTA-002 REQ-OTA-003 REQ-OTA-005 */
void ota_manager_init(void);

/* Mark current firmware as valid (clears rollback flag). Call after health check passes. */
/* REQ-OTA-001 */
void ota_manager_mark_valid(void);

/* Trigger an immediate OTA check (bypasses scheduler window). */
void ota_manager_check_now(void);
