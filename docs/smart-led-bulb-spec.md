---
title: "Technical Specification: WiFi/Matter Smart LED Bulb (A60/E27, RGBCCT) — UK Market"
document_id: "SPEC-SLB-A60E27-RGBCCT-001"
version: "1.0.0"
status: "DRAFT — FOR VENDOR QUOTATION"
classification: "Confidential — Vendor RFQ Distribution Only"
owner: "Technical Product Manager, IoT Lighting"
last_updated: "2026-06-21"
applicable_market: "United Kingdom (GB)"
intended_audience: "ODM/OEM vendors, contract manufacturers, firmware suppliers, spec-driven AI development agents"
---

# Technical Specification: WiFi/Matter Smart LED Bulb (A60/E27, RGBCCT)

## 0. Document Control

| Field | Value |
|---|---|
| Document ID | SPEC-SLB-A60E27-RGBCCT-001 |
| Version | 1.0.0 |
| Status | DRAFT — Issued for Request for Quotation (RFQ) |
| Target market | United Kingdom (Great Britain + Northern Ireland) |
| Product category | WiFi + Matter-over-Thread enabled smart LED lamp, A60 form factor, E27 base, RGBCCT (Tunable White + RGB) |
| Document purpose | This document is the authoritative source of truth for vendor quotation, design, manufacturing, certification, and firmware/software implementation. It is written to be directly consumable by spec-driven development tooling (including AI coding/design agents) as well as human engineering and procurement teams. |
| Precedence | Where this document conflicts with a vendor's standard datasheet or template, this document takes precedence unless a deviation is explicitly agreed in writing and logged in the Deviation Log (Section 18). |

### 0.1 Revision History

| Version | Date | Author | Change Description |
|---|---|---|---|
| 1.0.0 | 2026-06-21 | Technical Product Manager | Initial release for RFQ |

### 0.2 How to Use This Document (Including for AI Coding Agents)

- Every requirement is tagged with a stable **Requirement ID** in the format `REQ-<CATEGORY>-<NUMBER>` (e.g. `REQ-ELEC-014`). Vendors and implementers MUST reference these IDs in quotations, design documents, test reports, and code comments/commit messages where applicable.
- Requirement priority is tagged using MoSCoW: **[MUST]**, **[SHOULD]**, **[COULD]**, **[WON'T — this phase]**.
- Normative keywords **MUST**, **MUST NOT**, **SHOULD**, **SHOULD NOT**, **MAY** are used per [RFC 2119](https://www.rfc-editor.org/rfc/rfc2119) / [RFC 8174](https://www.rfc-editor.org/rfc/rfc8174) conventions.
- All electrical, RF, and photometric values are stated with explicit tolerances. Absence of a tolerance does not imply zero tolerance — treat unstated tolerances as a request for the vendor's standard process capability, to be declared in the quotation response.
- This document is intended to be machine-parseable: section numbering is stable, requirement tables use consistent column schemas, and JSON/YAML schema fragments are provided in-line for data model elements (DALI-style state model, MQTT/Matter cluster mapping, OTA manifest, etc.). AI agents implementing firmware, cloud services, or test harnesses against this spec SHOULD parse the requirement tables directly rather than re-deriving requirements from prose.
- Where this spec says "Matter," it refers to the Connectivity Standards Alliance (CSA) **Matter 1.4** (or later patch release current at time of vendor design freeze) specification for the **Extended Color Light** device type, unless otherwise stated.

---

## 1. Product Overview

### 1.1 Product Summary

A retrofit, mains-voltage, WiFi-and-Thread-capable smart LED lamp in A60 form factor with E27 (ES, Edison Screw) base, intended for the UK domestic and light-commercial market. The product provides tunable white (CCT) and full RGB colour output, local and cloud app control, voice assistant integration, and native Matter-over-Thread support for local, cloud-independent control and multi-ecosystem interoperability (Apple Home, Google Home, Amazon Alexa, Samsung SmartThings).

### 1.2 Target Use Cases

| Use case | Description |
|---|---|
| General ambient lighting | Replacement for standard household A60 lamps in lamps, pendants, ceiling fittings |
| Scene/mood lighting | Colour and CCT scenes via app, voice, or automation |
| Circadian/wellness lighting | Scheduled CCT shifts (warm evening → cool daytime) |
| Smart home automation | Integration into Matter/Thread, Alexa Routines, Google Home Automations, Apple Home Automations |
| Energy-conscious lighting | Energy monitoring (if implemented per Section 9.6) and scheduling to reduce standby/active consumption |

### 1.3 Out of Scope (this revision)

- Outdoor/weatherproof (IP-rated) variants
- Emergency lighting / battery backup variants
- DALI or 0–10V wired dimming interfaces
- Multi-SKU variants (GU10, B22, BC, candle, globe) — **may be issued as separate spec addenda; vendors MAY propose shared platform architecture across SKUs in their response (see Section 17)**

### 1.4 Reference Architecture Diagram

The functional block diagram below is illustrative; vendors MUST propose actual component-level architecture in their RFQ response (see Section 17).

```
┌─────────────────────────────────────────────────────────────────┐
│                         A60 LAMP ASSEMBLY                        │
│                                                                   │
│  ┌──────────────┐    ┌─────────────────────────────────────┐    │
│  │  AC/DC Power  │    │      Connectivity SoC               │    │
│  │  Supply Stage │───▶│  (WiFi 2.4GHz + Thread/802.15.4 +   │    │
│  │  (Mains→LV DC)│    │   BLE for commissioning)            │    │
│  └──────┬───────┘    └───────────────┬─────────────────────┘    │
│         │                            │                          │
│         │                    ┌───────▼────────┐                 │
│         │                    │  MCU / Matter   │                 │
│         │                    │  Stack + App    │                 │
│         │                    │  Firmware       │                 │
│         │                    └───────┬────────┘                 │
│         │                            │                          │
│  ┌──────▼───────┐            ┌───────▼────────┐                 │
│  │  LED Driver   │◀───PWM────│  Lighting       │                 │
│  │  (Constant    │  control  │  Control Logic  │                 │
│  │  Current,     │           │  (CCT mix, RGB  │                 │
│  │  multi-channel)│           │  mix, dimming   │                 │
│  └──────┬───────┘            │  curve, scenes) │                 │
│         │                    └────────────────┘                 │
│  ┌──────▼───────────────────────────────────────┐                │
│  │  LED Engine: RGB + CCT (WW/CW) emitter array  │                │
│  └────────────────────────────────────────────────┘              │
│                                                                   │
│  E27 Base / Lamp Holder Interface                                │
└─────────────────────────────────────────────────────────────────┘
```

---

## 2. Mechanical & Form Factor Specification

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-MECH-001 | Bulb shape | MUST | A60 (A19 in US nomenclature) per IEC 60064 envelope dimensions |
| REQ-MECH-002 | Cap/base type | MUST | E27 (Edison Screw 27mm) per IEC 60061-1 / BS EN 60061-1 |
| REQ-MECH-003 | Maximum overall length | MUST | ≤ 120 mm |
| REQ-MECH-004 | Maximum diameter | MUST | ≤ 61 mm at widest point |
| REQ-MECH-005 | Net weight | SHOULD | ≤ 110 g (excludes packaging) |
| REQ-MECH-006 | Housing material | MUST | Flame-retardant polycarbonate (UL94 V-0 or equivalent) body; diffuser material MUST achieve ≥80% light transmission and uniform diffusion (no visible hotspots/banding at rated output) |
| REQ-MECH-007 | Orientation | SHOULD | Suitable for base-up, base-down, and horizontal operation without derating beyond stated thermal limits |
| REQ-MECH-008 | Ingress protection | MUST | IP20 minimum (indoor, dry location only; this revision excludes IP44/IP65 variants) |
| REQ-MECH-009 | Mechanical shock/vibration | SHOULD | Withstand transport per ISTA 1A or equivalent; no LED engine detachment or driver board dislodgement |
| REQ-MECH-010 | Colour of housing | MUST | Matte white (RAL 9003 or close equivalent), non-yellowing over rated lifetime |
| REQ-MECH-011 | Markings | MUST | Permanent, non-removable marking with: manufacturer/brand, model number, rated voltage/frequency/wattage, UKCA mark, WEEE symbol, date/lot code. Marking method (laser etch, pad print) to be specified by vendor and must survive rated lifetime without fading below legibility. |

---

## 3. Electrical Specification

### 3.1 Input / Mains Interface

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-ELEC-001 | Input voltage range | MUST | 220–240 VAC, 50 Hz (UK mains nominal 230V ±10%) |
| REQ-ELEC-002 | Input voltage operating range | MUST | Full rated performance across 198–264 VAC |
| REQ-ELEC-003 | Inrush current | MUST | ≤ 30A peak (cold start, per IEC 61000-3-3 compliance) measured at 25°C ambient |
| REQ-ELEC-004 | Power factor | MUST | ≥ 0.9 at full rated output, 230VAC, 25°C |
| REQ-ELEC-005 | Total Harmonic Distortion (THD) | MUST | ≤ 20% at full rated output |
| REQ-ELEC-006 | Standby power consumption (network connected, light off) | MUST | ≤ 0.5 W average, target ≤ 0.3 W |
| REQ-ELEC-007 | Standby power consumption (light off, WiFi/Thread idle, no active commands) | SHOULD | ≤ 0.4 W |
| REQ-ELEC-008 | Rated input power (full white output) | MUST | 9.0–10.0 W |
| REQ-ELEC-009 | Rated input power (full RGB saturated colour) | SHOULD | Vendor to declare; expected lower than full white due to fewer simultaneous channels driven at max |
| REQ-ELEC-010 | Flicker | MUST | Flicker percentage ≤ 3% and SVM (Stroboscopic Visibility Measure) ≤ 1.0 at all dimming levels ≥1%, per IEEE 1789-2015 recommended practice for low-risk operation |
| REQ-ELEC-011 | Dimming range | MUST | 1%–100% perceptible smooth dimming, no visible step artefacts, no flicker or colour-shift artefacts at low end |
| REQ-ELEC-012 | Surge protection | MUST | Withstand 1kV differential / 2kV common mode surge per IEC 61000-4-5 without damage or unsafe failure |
| REQ-ELEC-013 | Electrical isolation | MUST | SELV-compliant secondary circuit (control/LED side) isolated from mains per BS EN 61347-1 and BS EN 62493 |
| REQ-ELEC-014 | Fusing / overcurrent protection | MUST | Internal fail-safe overcurrent protection; no user-replaceable fuse required but must fail safely (open circuit, no fire/shock hazard) under fault condition |
| REQ-ELEC-015 | Mains frequency tolerance | MUST | Stable operation 47–53 Hz |

### 3.2 LED Engine & Driver

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-ELEC-020 | Channel architecture | MUST | Minimum 5-channel: Red, Green, Blue, Warm White (≈2700K), Cool White (≈6500K) — "RGBCCT" / "RGBWW+CW" |
| REQ-ELEC-021 | Driver topology | MUST | Constant-current, multi-channel PWM or hybrid PWM/analog dimming driver; vendor to specify topology (e.g. isolated flyback + linear constant-current channels, or integrated SoC-driven driver IC) |
| REQ-ELEC-022 | PWM dimming frequency | MUST | ≥ 1000 Hz per channel to avoid visible/camera-perceptible flicker, with anti-flicker mitigation documented if frequency <2000Hz |
| REQ-ELEC-023 | Colour mixing control | MUST | Independent 8-bit minimum (16-bit preferred) resolution per channel for smooth gradients |
| REQ-ELEC-024 | LED engine binning | SHOULD | LEDs binned for colour/lumen consistency batch-to-batch (vendor to state binning tolerance, e.g. SDCM ≤3 step MacAdam ellipse for white channels) |
| REQ-ELEC-025 | Driver efficiency | MUST | ≥ 85% driver efficiency at full white rated output |
| REQ-ELEC-026 | Power line communication | WON'T — this phase | No power-line/DALI signalling required |

### 3.3 EMC / Electrical Safety Compliance Targets

See Section 13 (Regulatory & Certification) for the authoritative compliance list. Electrical design MUST be architected from the outset to meet:
- BS EN 61000-3-2 (harmonic current emissions)
- BS EN 61000-3-3 (voltage fluctuation/flicker from supply interaction — distinct from visual light flicker in REQ-ELEC-010)
- BS EN 55015 / CISPR 15 (radio disturbance from lighting equipment)
- BS EN 61547 (EMC immunity for lighting equipment)
- BS EN IEC 62493 (human exposure to EMF from lighting equipment)
- BS EN IEC 62471 (photobiological safety)

---

## 4. Photometric & Colour Specification

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-PHOT-001 | Luminous flux (white, full output) | MUST | 800–900 lm @ 2700K, measured per LM-79 / IEC 13032 methodology, 25°C ambient, 100 hours burn-in stabilised |
| REQ-PHOT-002 | Luminous flux (white, full output, cool white 6500K) | SHOULD | Vendor to declare; should not deviate >10% from warm white lumen output at equivalent drive current |
| REQ-PHOT-003 | Luminous efficacy | MUST | ≥ 90 lm/W at full white rated output (note: this anticipates UK Energy Label / ErP minimum efficacy thresholds — see Section 14) |
| REQ-PHOT-004 | Correlated Colour Temperature (CCT) range | MUST | Tunable 2700K–6500K continuous, minimum 5 discrete addressable presets but continuous tuning required via app/API |
| REQ-PHOT-005 | CCT accuracy | MUST | ±200K of target CCT across range, measured per ANSI C78.377 |
| REQ-PHOT-006 | Colour Rendering Index (CRI/Ra) | MUST | Ra ≥ 90 in white modes (CCT 2700K–6500K) |
| REQ-PHOT-007 | R9 (saturated red rendering) | SHOULD | R9 ≥ 50 |
| REQ-PHOT-008 | RGB colour gamut | MUST | Capable of producing minimum 16 million addressable colour combinations (8-bit per channel R/G/B); SHOULD support wide gamut covering ≥80% of standard sRGB triangle at the bulb's physical colour mixing limits |
| REQ-PHOT-009 | Colour consistency (white) | MUST | Within 3-step MacAdam ellipse (SDCM ≤3) of target CCT point, unit-to-unit |
| REQ-PHOT-010 | Beam angle | MUST | ≥ 270° omnidirectional (A60 standard omnidirectional distribution per IEC 62612 Annex) |
| REQ-PHOT-011 | Lumen maintenance (L70) | MUST | ≥ 25,000 hours to L70 (per IEC 62717 projection methodology, vendor to provide LM-80 data + TM-21 projection) |
| REQ-PHOT-012 | Rated lifetime | MUST | ≥ 15,000 hours (full operational lamp lifetime, not LED-only L70) under 3 hours/day, 25°C ambient cycling test, per IEC 62612 |
| REQ-PHOT-013 | Switching cycle endurance | MUST | ≥ 15,000 ON/OFF switching cycles without failure or significant lumen/colour shift, per IEC 62612 §9 |
| REQ-PHOT-014 | Warm-up / response time | MUST | ≥ 95% of rated lumen output within 0.5 seconds of ON command (no perceptible warm-up lag) |
| REQ-PHOT-015 | Stroboscopic/flicker at colour transitions | MUST | No visible flicker, judder, or colour "tearing" artefact during CCT or RGB transition animations |
| REQ-PHOT-016 | Photobiological safety | MUST | Risk Group RG0 (Exempt) or RG1 per BS EN IEC 62471 — RG2 or above is NOT acceptable for unrestricted domestic use |

---

## 5. Thermal Specification

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-THERM-001 | Maximum LED junction temperature | MUST | Per LED manufacturer datasheet derating curve; vendor MUST provide thermal design report showing Tj margin ≥10°C below max-rated Tj at 25°C ambient, full output, enclosed luminaire (worst-case totally-enclosed fitting per IEC 62612 Annex) |
| REQ-THERM-002 | Maximum case/housing surface temperature | MUST | ≤ 90°C at hottest external point, per IEC 60598-1 touch temperature limits for lamps not intended for direct prolonged contact |
| REQ-THERM-003 | Ambient operating temperature range | MUST | 0°C to 40°C ambient (domestic indoor use); ideally widen to -10°C to 45°C if cost-neutral |
| REQ-THERM-004 | Thermal management method | MUST | Vendor to specify (e.g. aluminium MCPCB + plastic housing with convective venting, thermal-conductive plastic housing, heat-spreader design). Active cooling (fans) is NOT acceptable. |
| REQ-THERM-005 | Driver component derating | MUST | All electrolytic capacitors and semiconductors operated within manufacturer-rated temperature/voltage/current derating guidelines with documented safety margin (vendor to supply derating table in DFMEA, Section 16) |
| REQ-THERM-006 | Thermal cycling endurance | SHOULD | No mechanical or electrical failure after 100 thermal cycles, 0°C↔45°C, per IEC 60068-2-14 |

---

## 6. Mechanical/Electrical Interface — E27 Lampholder Compatibility

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-IFACE-001 | E27 thread compliance | MUST | Compliant with BS EN 60238 lampholder mating dimensions, ensuring compatibility with standard UK domestic E27 lampholders (table lamps, pendants, batten holders) |
| REQ-IFACE-002 | Compatibility with dimmer switches | MUST NOT REQUIRE | Product MUST function correctly on a standard non-dimming switched live circuit. Product is NOT required to be compatible with legacy leading-edge/trailing-edge wall dimmers (smart dimming is via app/voice/Matter, not wall dimmer); however, the product MUST NOT be damaged or enter an unsafe state if connected to a wall dimmer set to full output — vendor to document behaviour if connected to a dimmer circuit. |
| REQ-IFACE-003 | Multi-gang/multi-lamp circuits | SHOULD | No adverse interaction (flicker, network dropout) when multiple units of this product share a single switched-live circuit with shared neutral, up to 10 units per circuit |
| REQ-IFACE-004 | Enclosed fitting compatibility | MUST | Rated for use in fully enclosed luminaires/shades per IEC 62612 enclosed fitting test, subject to thermal limits in Section 5 |

---

## 7. Connectivity Specification

### 7.1 Radio Overview

This product requires **dual-radio (or SoC with integrated dual-mode radio) connectivity**: WiFi for initial commissioning/cloud connectivity and Thread (802.15.4) for low-power local mesh and Matter operation, with BLE for out-of-box setup. Vendors proposing a single-radio architecture (e.g. WiFi-only with Matter-over-WiFi rather than Thread) MUST flag this as a deviation (Section 18) and explain the interoperability trade-off, since Matter-over-Thread is the preferred mesh topology for this product line's long-term multi-room scaling strategy.

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-CONN-001 | WiFi standard | MUST | IEEE 802.11 b/g/n, 2.4 GHz only (5GHz not required) |
| REQ-CONN-002 | WiFi security | MUST | WPA2-PSK (AES-CCMP) minimum; WPA3-Personal SHOULD be supported; MUST support WPA2/WPA3 mixed-mode networks |
| REQ-CONN-003 | WiFi channel support | MUST | Channels 1–13 (UK/EU 2.4GHz allocation); MUST correctly handle networks broadcasting on channels 12–13 without regulatory violation (see Section 13.3) |
| REQ-CONN-004 | Thread radio | MUST | IEEE 802.15.4-2006 compatible radio, Thread 1.3 or later protocol stack, capable of operating as a Thread End Device or Sleepy End Device at minimum; Thread Router capability is preferred (SHOULD) if power/thermal budget allows, to strengthen mesh density |
| REQ-CONN-005 | Bluetooth Low Energy | MUST | BLE 4.2 minimum, BLE 5.0+ preferred, used exclusively for out-of-box commissioning handoff (WiFi credential provisioning, Thread credential provisioning) — not for steady-state control |
| REQ-CONN-006 | RF coexistence | MUST | Documented coexistence scheme for simultaneous 2.4GHz WiFi + 802.15.4 + BLE operation without self-desensitisation or packet loss exceeding 1% under typical home RF density (vendor to provide coexistence test report) |
| REQ-CONN-007 | WiFi range/sensitivity | SHOULD | Reliable connection (≤1% packet loss) at -75 dBm RSSI or better |
| REQ-CONN-008 | Roaming | SHOULD | Support 802.11 roaming between APs of the same SSID (mesh WiFi systems e.g. typical UK ISP mesh routers) without requiring re-provisioning |
| REQ-CONN-009 | IPv6 | MUST | Full IPv6 support including SLAAC and Thread's required 6LoWPAN border router interaction, per Matter/Thread mandatory requirements |
| REQ-CONN-010 | Network loss behaviour | MUST | On WiFi/Thread network loss, bulb MUST retain last commanded state (on/off, brightness, colour) and continue to respond to local Matter-over-Thread commands if the Thread mesh remains intact even when WiFi/cloud is down |

### 7.2 Matter / Thread Compliance

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-MATTER-001 | Matter certification | MUST | Certified by Connectivity Standards Alliance (CSA) as a Matter device, device type **0x010D Extended Color Light** (supports On/Off, Level Control, Color Control clusters with full HS + CT + XY colour control) |
| REQ-MATTER-002 | Matter specification version | MUST | Matter 1.4 minimum at time of certification submission, or the latest CSA-published version at design freeze — vendor to confirm version targeted in RFQ response |
| REQ-MATTER-003 | Thread Border Router dependency | MUST NOT | Product MUST function as a Matter Thread end device and MUST NOT require this specific product to act as the Thread Border Router (a separate hub/router device, e.g. Apple TV, Google Nest Hub, Amazon Echo (4th gen+), or dedicated border router, provides border routing — an ecosystem-level dependency to document, not a bulb-level requirement) |
| REQ-MATTER-004 | Multi-fabric support | MUST | Support Matter multi-admin / multi-fabric commissioning — i.e. the bulb must be simultaneously joinable to multiple Matter ecosystems (e.g. both Apple Home and Google Home) per Matter multi-fabric spec, up to minimum 5 fabrics |
| REQ-MATTER-005 | Commissioning method | MUST | QR code + manual pairing code printed on product/packaging per Matter onboarding payload spec; NFC tag commissioning is OPTIONAL (COULD) |
| REQ-MATTER-006 | Matter clusters required | MUST | On/Off (0x0006), Level Control (0x0008), Color Control (0x0300) with HSV, CT, and XY colour space support, Identify (0x0003), Basic Information (0x0028), Network Commissioning, General Diagnostics, OTA Software Update Requestor |
| REQ-MATTER-007 | Non-Matter (proprietary) fallback mode | SHOULD | Vendor's own cloud/app control layer (Section 8) SHOULD operate in parallel with Matter local control without conflict — proprietary app control and Matter control must not desynchronise device state |
| REQ-MATTER-008 | Matter PASE/CASE security | MUST | Implement Matter-mandated PASE (Passcode Authenticated Session Establishment) for commissioning and CASE (Certificate Authenticated Session Establishment) for operational sessions, per Matter core spec cryptographic requirements (Section 11 expands on key management) |
| REQ-MATTER-009 | Device Attestation Certificate (DAC) | MUST | Vendor MUST obtain a valid Device Attestation Certificate chain from a CSA-recognised PAA (Product Attestation Authority) and provision a unique DAC + Certificate Declaration per unit during manufacturing |

### 7.3 Voice Assistant & Ecosystem Integration

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-ECO-001 | Amazon Alexa | MUST | Certified via Matter (native); vendor SHOULD additionally pursue Alexa Smart Home Skill cloud-to-cloud certification for non-Matter feature parity (e.g. proprietary scenes/effects not yet modelled in Matter clusters) |
| REQ-ECO-002 | Google Home | MUST | Certified via Matter (native); vendor SHOULD additionally pursue Google Home cloud-to-cloud ("Works with Google") for feature parity |
| REQ-ECO-003 | Apple Home | MUST | Certified via Matter (native) — this is the primary integration path for Apple ecosystem; legacy "Works with Apple HomeKit" (MFi) certification is NOT required given Matter support |
| REQ-ECO-004 | Samsung SmartThings | SHOULD | Via Matter (native) |
| REQ-ECO-005 | IFTTT or equivalent automation platform | COULD | Optional, vendor to propose if their cloud platform already supports it at no material cost increase |

---

## 8. Mobile App & Cloud Platform Specification

### 8.1 Mobile Application

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-APP-001 | Platform support | MUST | iOS 16+ and Android 10+ (native or cross-platform), available on Apple App Store and Google Play Store (UK storefronts at minimum) |
| REQ-APP-002 | Commissioning flow | MUST | Guided in-app commissioning: BLE discovery → WiFi credential entry → Thread credential provisioning → Matter QR/manual code pairing fallback; total commissioning time target ≤90 seconds typical case |
| REQ-APP-003 | Core controls | MUST | On/off, brightness (0–100%), CCT slider (2700K–6500K), full RGB colour picker, scene presets, schedule/timer, group control |
| REQ-APP-004 | Scenes | MUST | Minimum 8 built-in scene presets (e.g. Relax, Focus, Reading, Movie, Energise, Sunrise simulation, Sunset simulation, Night light) plus user-defined custom scenes (minimum 20 user-savable custom scenes per account/home) |
| REQ-APP-005 | Scheduling | MUST | Time-based on/off and scene schedules, sunrise/sunset astronomical scheduling (phone GPS or manually entered UK postcode), recurring weekly schedules |
| REQ-APP-006 | Group/room management | MUST | Logical grouping into "Rooms" and ad-hoc "Groups" with synchronised state changes (≤200ms group command propagation target on local network) |
| REQ-APP-007 | Firmware update UX | MUST | In-app OTA update notification, user-initiated or auto-update toggle, progress indication, rollback notification on failure (see Section 10) |
| REQ-APP-008 | Offline/local control | MUST | App MUST control bulbs over local network (LAN/Thread) without internet/cloud connectivity for core functions (on/off, brightness, colour); cloud dependency is acceptable only for remote (away-from-home) access, voice assistant cloud routing, and firmware distribution |
| REQ-APP-009 | Accessibility | SHOULD | WCAG 2.1 AA compliance for app UI (colour contrast, screen reader labels, dynamic text sizing) |
| REQ-APP-010 | Energy/usage insights | COULD | Historical on-time and estimated energy consumption display, if Section 9.6 metering capability is implemented |
| REQ-APP-011 | Language | MUST | UK English at minimum; vendor to declare additional language support |

### 8.2 Cloud Platform & Backend

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-CLOUD-001 | Data residency | MUST | User account data and device telemetry for UK customers MUST be stored within UK or EEA data centres, to support UK GDPR / Data Protection Act 2018 compliance |
| REQ-CLOUD-002 | API availability | MUST | Cloud control API SHOULD target ≥99.5% uptime SLA; vendor to declare actual historical/contracted SLA |
| REQ-CLOUD-003 | API documentation | MUST | Vendor MUST provide REST and/or MQTT API documentation (OpenAPI 3.x spec preferred) sufficient for the buyer's own integration/automation work without requiring vendor's app |
| REQ-CLOUD-004 | Local-first architecture | SHOULD | Cloud SHOULD be used for remote access and OTA distribution; local network control (local MQTT/HTTP API, or Matter-native local control) SHOULD remain fully functional during cloud outages |
| REQ-CLOUD-005 | Telemetry minimisation | MUST | Cloud telemetry collection MUST be limited to data necessary for service operation (state sync, diagnostics, OTA) and MUST be disclosed in full in the vendor's privacy documentation (see Section 12) |
| REQ-CLOUD-006 | Account deletion / data export | MUST | Support user-initiated account and data deletion, and data export, within UK GDPR-mandated timeframes (without undue delay, normally within one month) |

### 8.3 Example Device State Model (for AI agent implementers)

The following JSON schema fragment illustrates the minimum device state model. Vendors/implementers MAY extend it but MUST NOT omit these fields; field names SHOULD be used as-is (or mapped 1:1 in an integration adapter) to ease cross-vendor tooling and automated testing.

```json
{
  "$schema": "https://json-schema.org/draft/2020-12/schema",
  "title": "SmartBulbState",
  "type": "object",
  "required": ["deviceId", "onOff", "brightness", "colorMode"],
  "properties": {
    "deviceId": { "type": "string", "description": "Unique device identifier (vendor serial or Matter Node ID mapping)" },
    "onOff": { "type": "boolean" },
    "brightness": { "type": "integer", "minimum": 0, "maximum": 100, "description": "Percent; 0 means dimmed floor, not mains-off" },
    "colorMode": { "type": "string", "enum": ["CCT", "RGB", "EFFECT"] },
    "colorTemperatureMireds": { "type": "integer", "minimum": 153, "maximum": 370, "description": "Mirek value; 153≈6500K, 370≈2700K, per Matter Color Control cluster convention" },
    "colorRGB": {
      "type": "object",
      "properties": {
        "r": { "type": "integer", "minimum": 0, "maximum": 255 },
        "g": { "type": "integer", "minimum": 0, "maximum": 255 },
        "b": { "type": "integer", "minimum": 0, "maximum": 255 }
      }
    },
    "effect": { "type": ["string", "null"], "description": "Active dynamic effect identifier, null if none" },
    "transitionTimeMs": { "type": "integer", "minimum": 0, "description": "Requested transition duration for the state change" },
    "reachable": { "type": "boolean", "description": "Last-known network reachability" },
    "firmwareVersion": { "type": "string" },
    "matterEnabled": { "type": "boolean" }
  }
}
```

---

## 9. Firmware & Embedded Software Specification

### 9.1 General Firmware Architecture

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-FW-001 | Real-time operating system | MUST | Vendor to specify RTOS (e.g. FreeRTOS, Zephyr RTOS, or SoC-vendor SDK equivalent). Zephyr RTOS is PREFERRED given native Matter SDK (connectedhomeip) support and long-term maintainability. |
| REQ-FW-002 | Matter SDK | MUST | Implementation based on the open-source Connectivity Standards Alliance `connectedhomeip` SDK (or a CSA-certified derivative); custom from-scratch Matter stacks are NOT acceptable due to certification risk |
| REQ-FW-003 | Modular architecture | MUST | Firmware MUST separate concerns into distinct, independently testable modules: (a) radio/connectivity stack, (b) Matter data model layer, (c) lighting control engine (colour mixing, dimming curves, scene engine), (d) OTA/bootloader, (e) vendor proprietary app protocol bridge (if applicable). This modularity is required to support spec-driven/AI-assisted development and independent unit testing. |
| REQ-FW-004 | Source code delivery | MUST | Vendor MUST deliver full firmware source code (not binary-only) to the buyer under the terms of the manufacturing/IP agreement, including build scripts, board support package (BSP), and a reproducible build environment (e.g. Docker container or documented toolchain + pinned dependency versions) |
| REQ-FW-005 | Coding standard | SHOULD | C/C++ firmware code SHOULD follow MISRA C:2012 guidelines or equivalent static-analysis-enforced coding standard; vendor to declare static analysis tooling used (e.g. Coverity, PC-lint, cppcheck) |
| REQ-FW-006 | Version control & traceability | MUST | Firmware MUST carry a semantic version string (MAJOR.MINOR.PATCH) readable via Matter Basic Information cluster `SoftwareVersionString` attribute and exposed in the vendor app |

### 9.2 Lighting Control Engine

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-FW-010 | Dimming curve | MUST | Logarithmic (perceptually linear, per CIE 1931 lightness curve) dimming response, not linear PWM duty-cycle mapping, across the full 1–100% range |
| REQ-FW-011 | Colour transition smoothing | MUST | Linear interpolation (or better) between colour/CCT/brightness states over the requested `transitionTimeMs`, minimum 10 interpolation steps/second |
| REQ-FW-012 | Power-on state behaviour | MUST | Configurable power-on behaviour after a mains interruption: (a) restore last state, (b) always on at default scene, (c) always off-then-wait-for-command. Default MUST be "restore last state" per typical UK consumer expectation and per Matter `StartUpOnOff` / `StartUpColorTemperature` attribute semantics. |
| REQ-FW-013 | Local effects library | SHOULD | On-device dynamic effects (e.g. candle flicker, colour loop, breathing/pulse, music sync stub) computed locally without requiring continuous cloud/app streaming, to reduce latency and network dependency |
| REQ-FW-014 | Identify behaviour | MUST | Support Matter `Identify` cluster command (visible blink/flash sequence) for commissioning and troubleshooting use |

### 9.3 OTA (Over-the-Air) Firmware Update

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-OTA-001 | Update mechanism | MUST | Dual-bank (A/B) firmware image storage with automatic rollback to the last-known-good image if the new image fails to boot or fails a post-update health check within a defined timeout (recommend ≤5 minutes) |
| REQ-OTA-002 | Update transport | MUST | Support Matter OTA Software Update Requestor/Provider cluster flow as primary mechanism for Matter-commissioned devices; vendor's proprietary cloud OTA MAY be used as a secondary/fallback channel for non-Matter-only deployments |
| REQ-OTA-003 | Image signing | MUST | All firmware images MUST be cryptographically signed (minimum ECDSA P-256 or RSA-2048) by the vendor; device MUST verify signature before flashing and MUST reject unsigned or invalid-signature images |
| REQ-OTA-004 | Update atomicity | MUST | Power loss or network loss at any point during an OTA update MUST NOT result in a bricked/unresponsive device |
| REQ-OTA-005 | Update during active use | SHOULD | Updates SHOULD be scheduled for low-usage hours (e.g. 2am-5am local time) by default, configurable by user, and MUST NOT cause visible light disruption beyond a brief (<5 second) flicker/restart during the update application |
| REQ-OTA-006 | Update manifest format | MUST | Machine-readable manifest (JSON or CBOR) describing target hardware revision, firmware version, minimum required bootloader version, and SHA-256 checksum, structured so automated CI/CD and fleet-management tooling can validate compatibility before push -- see example schema below |
| REQ-OTA-007 | Staged rollout support | SHOULD | Cloud OTA distribution SHOULD support staged/percentage-based rollout and the ability to halt a rollout in case of field-detected defects |
| REQ-OTA-008 | Minimum support window | MUST | Vendor MUST commit to a minimum 5-year firmware/security update support window from product launch date, per the UK Product Security and Telecommunications Infrastructure (PSTI) Act 2022 requirements (see Section 13.5) |

Example OTA manifest schema:

```json
{
  "$schema": "https://json-schema.org/draft/2020-12/schema",
  "title": "OTAManifest",
  "type": "object",
  "required": ["manifestVersion", "hardwareRevision", "firmwareVersion", "minBootloaderVersion", "imageSha256", "imageSizeBytes", "signature"],
  "properties": {
    "manifestVersion": { "type": "string", "const": "1.0" },
    "hardwareRevision": { "type": "string", "description": "e.g. PCB-REVB" },
    "firmwareVersion": { "type": "string", "pattern": "^\\d+\\.\\d+\\.\\d+$" },
    "minBootloaderVersion": { "type": "string" },
    "imageSha256": { "type": "string", "pattern": "^[a-f0-9]{64}$" },
    "imageSizeBytes": { "type": "integer", "minimum": 1 },
    "signature": { "type": "string", "description": "Base64-encoded signature over the image hash" },
    "releaseNotesUrl": { "type": "string", "format": "uri" },
    "mandatory": { "type": "boolean", "description": "If true, app/cloud must force update (e.g. critical security patch)" }
  }
}
```

### 9.4 Diagnostics & Logging

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-FW-020 | Diagnostic data | MUST | Support Matter General Diagnostics and Software Diagnostics clusters (uptime, reboot count, reboot reason, network fault counters) |
| REQ-FW-021 | Crash reporting | SHOULD | On-device crash/watchdog reset logging with reason code, retrievable via diagnostic API for field troubleshooting |
| REQ-FW-022 | Factory reset | MUST | Physical or app/Matter-commanded factory reset that clears all network credentials, fabric bindings, and user data, returning device to out-of-box commissioning state |

### 9.5 Local Network Protocol (non-Matter / legacy app bridge)

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-FW-030 | Local API | SHOULD | If a proprietary local control protocol is implemented alongside Matter (for legacy app feature parity), it MUST use authenticated, encrypted transport (TLS 1.2+ for HTTP/MQTT) -- unencrypted local protocols are NOT acceptable even on a "trusted" LAN |
| REQ-FW-031 | mDNS/Bonjour discovery | SHOULD | Devices SHOULD advertise via mDNS for local discovery by the vendor app and by Matter controllers, per Matter's mandated DNS-SD discovery requirements |

### 9.6 Energy Metering (Optional Feature)

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-FW-040 | Power metering | COULD | If implemented, report instantaneous power (W) and cumulative energy (Wh/kWh) via Matter Electrical Power Measurement / Electrical Energy Measurement clusters; accuracy +/-10% of actual consumption is acceptable for this product class |


---

## 10. Security Specification

Security is a first-class requirement, not an afterthought, in light of the UK PSTI Act 2022 and general IoT consumer protection expectations (ETSI EN 303 645 baseline). The following requirements apply in addition to Matter's own mandated security model (Section 7.2).

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-SEC-001 | No universal default passwords | MUST | Product MUST NOT ship with a universal default password; any local admin/debug interface MUST require a unique-per-device credential or use a secure pairing mechanism. This is a direct, non-negotiable PSTI Act 2022 requirement. |
| REQ-SEC-002 | Secure boot | MUST | SoC/MCU MUST support secure boot with hardware root of trust, verifying bootloader and application image authenticity at every boot |
| REQ-SEC-003 | Secure credential storage | MUST | WiFi credentials, Matter operational certificates, and any other secrets MUST be stored in a hardware-backed secure element or encrypted flash region, not in plaintext |
| REQ-SEC-004 | Unique device identity | MUST | Each unit MUST have a unique, immutable device identity (e.g. unique Matter DAC, unique MAC addresses) — no shared/cloned keys across production batches |
| REQ-SEC-005 | Transport encryption | MUST | All cloud communications MUST use TLS 1.2 minimum (TLS 1.3 preferred); all Matter/Thread communications MUST use the mandatory Matter/Thread link-layer and application-layer encryption (AES-CCM per 802.15.4 security, Matter's own session encryption) |
| REQ-SEC-006 | Vulnerability disclosure | MUST | Vendor MUST publish and maintain a vulnerability disclosure policy with a named contact point or web form, per PSTI Act 2022 / ETSI EN 303 645 provision 5.2 |
| REQ-SEC-007 | Security update commitment | MUST | Vendor MUST state, in writing, the defined support period for security updates (minimum per REQ-OTA-008) at point of sale, per PSTI Act 2022 labelling requirements |
| REQ-SEC-008 | Penetration testing | SHOULD | Vendor SHOULD provide a third-party penetration test report (or commit to one before mass production) covering the radio stack, app, and cloud API attack surface |
| REQ-SEC-009 | Debug interface lockdown | MUST | Any UART/JTAG/SWD debug interface MUST be disabled, fused-off, or password-protected in production firmware builds |
| REQ-SEC-010 | Rate limiting / brute-force protection | MUST | Cloud authentication endpoints (login, commissioning token exchange) MUST implement rate limiting and lockout/backoff on repeated failures |
| REQ-SEC-011 | Personal data minimisation in telemetry | MUST | Telemetry MUST NOT include unnecessary personal data (e.g. exact GPS location beyond what's needed for sunrise/sunset scheduling, voice recordings, or unrelated household device lists) |

---

## 11. Regulatory & Certification Requirements (UK Market)

### 11.1 Mandatory UK/GB Certifications

| Req ID | Standard / Scheme | Priority | Notes |
|---|---|---|---|
| REQ-CERT-001 | UKCA marking | MUST | UK Conformity Assessed marking is mandatory for GB market placement, demonstrating conformity with applicable UK statutory instruments (replaces CE marking for GB-only placement; CE marking MAY additionally be applied if the product is also placed on the EU market, subject to separate EU compliance) |
| REQ-CERT-002 | Electrical Equipment (Safety) Regulations 2016 | MUST | UK implementation of the Low Voltage Directive equivalent; product MUST be assessed against BS EN IEC 60598-1 (luminaire general safety) and BS EN IEC 62560 / BS EN IEC 62612 (self-ballasted LED lamp safety) |
| REQ-CERT-003 | Radio Equipment Regulations 2017 | MUST | UK implementation of the Radio Equipment Directive equivalent; covers RF, EMC, and health/safety aspects of the WiFi/Thread/BLE radios. Testing per relevant harmonised/designated standards (e.g. BS EN 300 328 for 2.4GHz wideband transmission, BS EN 301 489 series for EMC) |
| REQ-CERT-004 | Electromagnetic Compatibility Regulations 2016 | MUST | Covers emissions/immunity not already addressed under Radio Equipment Regulations, per BS EN 55015 / CISPR 15 and BS EN 61547 |
| REQ-CERT-005 | RoHS (Restriction of Hazardous Substances) — UK SI 2012/3032 (as amended) | MUST | Compliance declaration required; vendor to supply RoHS Declaration of Conformity and, on request, material composition declaration |
| REQ-CERT-006 | WEEE (Waste Electrical and Electronic Equipment) Regulations 2013 | MUST | Product MUST carry the crossed-out wheelie bin WEEE symbol; vendor/importer MUST register with a UK WEEE compliance scheme (producer responsibility) |
| REQ-CERT-007 | Packaging (Essential Requirements) Regulations | MUST | Packaging materials and weight MUST comply with UK packaging waste regulations |
| REQ-CERT-008 | PSTI Act 2022 (Product Security and Telecommunications Infrastructure Act) | MUST | As detailed in Section 10; this is a connectable-product-specific UK regulation distinct from general electrical/radio safety law, mandatory from the relevant commencement date |
| REQ-CERT-009 | UK Energy-Related Products (ErP) / lighting ecodesign regulations | MUST | UK retained EU ecodesign regulation for light sources (successor to EU 2019/2020) — product MUST meet minimum efficacy and functional requirements and carry appropriate energy labelling information at point of sale where applicable |
| REQ-CERT-010 | BS EN IEC 62471 photobiological safety | MUST | As referenced in REQ-PHOT-016 |
| REQ-CERT-011 | Plug/connector — N/A | N/A | Product is a lamp (E27 base), not a plug-connected appliance; no BS 1363 plug certification applies to the lamp itself |

### 11.2 Voluntary / Ecosystem Certifications

| Req ID | Certification | Priority | Notes |
|---|---|---|---|
| REQ-CERT-020 | Matter certification (CSA) | MUST | Per Section 7.2 |
| REQ-CERT-021 | Thread Group certification | MUST | Underlying Thread radio/stack certification, a prerequisite for Matter-over-Thread certification |
| REQ-CERT-022 | Wi-Fi Alliance certification | SHOULD | Wi-Fi CERTIFIED logo program, demonstrating interoperability with the broad WiFi AP ecosystem |
| REQ-CERT-023 | Apple "Works with Apple Home" / Google "Works with Google Home" / Amazon "Works with Alexa" badge programs | SHOULD | Marketing-level badge certifications layered on top of base Matter certification |

### 11.3 Vendor Certification Deliverables (to be supplied with quotation/at contract signing)

Vendor MUST identify, for each item above: (a) current certification status (held/in-progress/not-started), (b) responsible test lab, (c) estimated cost, (d) estimated lead time, (e) whether the cost is included in unit price or billed as a one-time NRE (non-recurring engineering) charge.


---

## 12. Packaging, Labelling & Environmental

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-PKG-001 | Retail packaging | MUST | Recyclable/FSC-certified cardboard packaging, minimal plastic (no plastic blister/clamshell unless functionally necessary for retail security tagging) |
| REQ-PKG-002 | On-pack information | MUST | Electrical ratings, UKCA mark, WEEE symbol, Matter logo (if certified at print time), QR commissioning code, brief setup instructions, PSTI security update commitment statement (REQ-SEC-007), manufacturer/importer name and UK contact address |
| REQ-PKG-003 | In-box contents | MUST | Bulb unit, quick-start guide (UK English minimum), no mains plug/cable required (lamp-only product) |
| REQ-PKG-004 | Carton/master packing | MUST | Vendor to propose standard inner/outer carton configuration optimised for UK 3PL/Amazon FBA-style logistics (vendor to state units per inner box, units per master carton, carton dimensions/weight) |
| REQ-PKG-005 | Privacy/data notice | MUST | QR code or URL on packaging linking to vendor's privacy policy and data processing disclosure, satisfying UK GDPR transparency obligations |
| REQ-PKG-006 | Environmental — packaging materials | SHOULD | Avoid single-use plastics where technically feasible; vendor to declare % recycled content of packaging |

---

## 13. Quality, Testing & Reliability Requirements

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-QA-001 | Incoming/in-process/final QC | MUST | Vendor to provide their standard IQC/IPQC/FQC plan; final QC MUST include 100% functional test (power-on, network join smoke test, colour/CCT spot-check, no visible defects) before packing |
| REQ-QA-002 | AQL sampling | MUST | Outgoing quality MUST meet AQL 1.0 (major defects) / AQL 2.5 (minor defects) per ANSI/ASQ Z1.4 or ISO 2859-1, unless buyer specifies tighter levels at PO stage |
| REQ-QA-003 | Burn-in / run-in test | SHOULD | Vendor to state standard burn-in duration and pass criteria applied before shipment (e.g. 4-hour run-in at full output, monitored for dropout/flicker/instability) |
| REQ-QA-004 | Reliability test reports | MUST | Vendor MUST supply, on request: LM-80 LED lifetime data, TM-21 lumen maintenance projection, IEC 62612 full test report, RF test reports (WiFi/Thread/BLE), EMC test report, safety test report (BS EN 60598-1 / 62560 / 62612) |
| REQ-QA-005 | Return/failure rate target | SHOULD | Vendor to declare expected field failure rate (DOA % and annualised failure rate) based on historical data for comparable products |
| REQ-QA-006 | Firmware test coverage | SHOULD | Vendor to declare unit/integration test coverage approach for firmware modules (Section 9.1.3 modularity requirement exists specifically to enable this); Matter certification test suite (Chip Tool / Test Harness) results MUST be supplied |
| REQ-QA-007 | Interoperability testing | MUST | Vendor MUST test against at minimum: one Apple Home hub (HomePod mini/Apple TV), one Google Home hub (Nest Hub), one Amazon Echo (4th gen or later) as Thread Border Routers, confirming successful commissioning and control through each |

---

## 14. Warranty, Support & Documentation

| Req ID | Requirement | Priority | Detail |
|---|---|---|---|
| REQ-SUP-001 | Product warranty | MUST | Minimum 2-year consumer warranty per UK Consumer Rights Act 2015 expectations; vendor to state actual offered warranty term |
| REQ-SUP-002 | Firmware/security support window | MUST | Minimum 5 years from launch, per REQ-OTA-008 / REQ-SEC-007 |
| REQ-SUP-003 | Technical documentation deliverables | MUST | Full hardware schematic, PCB layout (Gerber/ODB++), BOM, mechanical drawings (STEP/IGES), firmware source (REQ-FW-004), API documentation (REQ-CLOUD-003), test reports (Section 13) |
| REQ-SUP-004 | End-of-life / discontinuation policy | SHOULD | Vendor to state policy for cloud service continuity if the product line is discontinued (e.g. local control/Matter functionality persisting independent of vendor cloud, per good IoT-citizenship practice) |

---

## 15. Vendor Quotation Requirements

Vendors responding to this RFQ MUST structure their quotation response to address each item below. Quotations that do not address these items in a structured, comparable format may be deprioritised in evaluation.

### 15.1 Required Quotation Contents

1. **Unit pricing** at the following minimum order quantity (MOQ) tiers: 1,000 / 5,000 / 20,000 / 50,000 units, FOB origin port, in GBP and USD.
2. **NRE (Non-Recurring Engineering) costs**, broken out separately for: tooling/moulds, PCB/firmware development (if customisation beyond vendor's existing reference design is required), certification (per Section 11.3), and any custom packaging.
3. **Lead time**: sample/prototype lead time, and mass production lead time at each MOQ tier above.
4. **Component/platform disclosure**: Wireless SoC part number (and whether it is Matter-certified as a module already, e.g. Silicon Labs EFR32MG24/MGM240, Espressif ESP32-C6/H2, NXP, etc.), LED chip/package manufacturer and bin, driver IC, and any other key BOM components materially affecting cost or performance.
5. **Reference design / existing product basis**: whether the proposed product is based on an existing certified reference design (faster, lower NRE, lower risk) or requires ground-up development.
6. **Compliance with each requirement** in this document: vendor SHOULD provide a requirements traceability response, e.g. a compliance matrix mirroring the Req ID structure of this document, marking each as Compliant / Partially Compliant (with explanation) / Non-Compliant / Not Applicable.
7. **Sample availability**: cost and lead time for functional samples for buyer evaluation prior to PO commitment.
8. **Factory information**: factory location, relevant ISO certifications (ISO 9001 minimum; ISO 14001, IATF 16949 if held), and whether production is owned-factory or subcontracted.

### 15.2 Suggested Compliance Matrix Format

Vendors are encouraged to return their compliance response in the following structure (CSV, Excel, or Markdown table) to enable direct comparison across vendor responses:

```
req_id,requirement_summary,priority,vendor_status,vendor_comment,deviation_ref
REQ-ELEC-001,"Input voltage 220-240VAC 50Hz",MUST,Compliant,,
REQ-MATTER-001,"Matter Extended Color Light certification",MUST,Compliant,"Using certified EFR32MG24 module, full cert expected Q3",
...
```

---

## 16. Deviation Log

Any vendor proposal that deviates from a [MUST] or [MUST NOT] requirement in this document MUST be logged here (or in an equivalent vendor-supplied annex) with justification, cost/schedule impact, and buyer sign-off status before being treated as accepted.

| Deviation ID | Req ID(s) affected | Description of deviation | Vendor justification | Impact | Buyer approval status |
|---|---|---|---|---|---|
| _(none logged yet — to be completed during vendor negotiation)_ | | | | | Pending |

---

## 17. Open Questions for Vendor Response (Non-binding, for proposal shaping)

These are not formal requirements but areas where vendor input is explicitly requested to refine the final specification before PO:

1. Given the WiFi+Thread dual-radio requirement, which specific SoC/module does the vendor propose, and is it already Matter-1.4-certified as a module (reducing buyer's own certification burden)?
2. Can the vendor's proposed hardware platform be shared across a future GU10 and B22 SKU variant (per Section 1.3) with only driver/mechanical changes, to reduce future NRE?
3. What is the vendor's experience/track record with PSTI Act 2022 compliance for prior UK shipments?
4. Does the vendor have an existing Apple/Google/Amazon Matter-certified reference design that could shortcut certification timeline?
5. What is the vendor's standard firmware OTA fleet management tooling — proprietary, or based on an open framework (e.g. AWS IoT, mender.io, or similar) — and can the buyer get direct access/visibility into rollout status?

---

## 18. Appendix A — Glossary

| Term | Definition |
|---|---|
| CCT | Correlated Colour Temperature, measured in Kelvin |
| CRI/Ra | Colour Rendering Index |
| DAC | Device Attestation Certificate (Matter) |
| ErP | Energy-related Products (EU/UK ecodesign regulation framework) |
| Matter | CSA-developed application layer smart home interoperability standard |
| Mirek/Mired | Reciprocal colour temperature unit used in Matter Color Control cluster (1,000,000 / Kelvin) |
| OTA | Over-The-Air (firmware update) |
| PASE/CASE | Passcode/Certificate Authenticated Session Establishment (Matter security handshakes) |
| PSTI Act | Product Security and Telecommunications Infrastructure Act 2022 (UK) |
| RGBCCT | Lighting channel architecture combining RGB colour LEDs with tunable white (CCT) LEDs |
| SDCM | Standard Deviation of Colour Matching (MacAdam ellipse steps) |
| Thread | IPv6-based, 802.15.4 low-power mesh networking protocol used as Matter's preferred transport for battery/low-power devices and lighting |
| UKCA | UK Conformity Assessed (mark) |

## 19. Appendix B — Referenced Standards (Consolidated List)

- IEC/BS EN 60061-1 — Lamp caps and holders (E27 dimensions)
- IEC/BS EN 60064 — Tungsten filament lamp envelope dimensions (A60 reference geometry)
- IEC/BS EN 60238 — Lampholders
- IEC/BS EN 60598-1 — Luminaires general safety requirements
- IEC/BS EN 62560 — Self-ballasted LED lamp safety
- IEC/BS EN 62612 — Self-ballasted LED lamp performance requirements
- IEC/BS EN 62717 — LED modules performance requirements
- IEC/BS EN 62471 — Photobiological safety of lamps and lamp systems
- IEC/BS EN 62493 — Assessment of lighting equipment related to human exposure to EMF
- IEC/BS EN 61547 — EMC immunity requirements for lighting equipment
- BS EN 55015 / CISPR 15 — Limits/methods of radio disturbance from lighting equipment
- BS EN 61000-3-2 / -3-3 / -4-5 — Harmonics, flicker, surge immunity
- BS EN 300 328 — Wideband transmission systems operating in the 2.4 GHz ISM band
- BS EN 301 489 (series) — EMC for radio equipment
- ANSI/IEEE C78.377 — CCT specification for LED products
- IEEE 1789-2015 — Recommended practices for flicker in LED lighting
- LM-79-19 (IES) — Electrical and photometric measurements of solid-state lighting products
- LM-80-20 (IES) — Measuring lumen maintenance of LED light sources
- TM-21-19 (IES) — Projecting long-term lumen maintenance
- Matter 1.4 Specification (Connectivity Standards Alliance)
- Thread 1.3/1.4 Specification (Thread Group)
- ETSI EN 303 645 — Cyber security for consumer IoT (baseline security provisions)
- UK Product Security and Telecommunications Infrastructure (PSTI) Act 2022 and associated Regulations
- UK Electrical Equipment (Safety) Regulations 2016
- UK Radio Equipment Regulations 2017
- UK Electromagnetic Compatibility Regulations 2016
- UK WEEE Regulations 2013 / RoHS Regulations (SI 2012/3032 as amended)
- UK GDPR / Data Protection Act 2018
- UK Consumer Rights Act 2015

---

*End of document. Vendors with questions on any requirement should raise clarification requests referencing the specific Req ID before submitting a final quotation.*
