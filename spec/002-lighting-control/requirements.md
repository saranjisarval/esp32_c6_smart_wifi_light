# Requirements: Lighting Control Engine

## Spec Reference
- Product spec: docs/smart-led-bulb-spec.md
- Document ID: SPEC-SLB-A60E27-RGBCCT-001

## Requirements Covered by This Phase

| REQ ID | Priority | Requirement Summary | Component |
|---|---|---|---|
| REQ-FW-010 | MUST | Logarithmic (CIE L*) dimming response, not linear PWM | dimming_curve.c |
| REQ-FW-011 | MUST | Linear interpolation between states, ≥10 steps/sec | lighting_control.c |
| REQ-FW-012 | MUST | Configurable power-on behaviour — default restore last state | lighting_control.c |
| REQ-FW-013 | SHOULD | On-device dynamic effects library (candle, loop, breathing) | scene_engine.c |
| REQ-FW-014 | MUST | Matter Identify cluster — visible blink sequence | lighting_control.c |
| REQ-ELEC-010 | MUST | Flicker ≤3%, SVM ≤1.0 at all dimming levels ≥1% | dimming_curve.c |
| REQ-ELEC-011 | MUST | 1%–100% smooth dimming, no visible step artefacts | dimming_curve.c |
| REQ-ELEC-022 | MUST | PWM frequency ≥1000 Hz (2000 Hz configured) | lighting_control.c |
| REQ-ELEC-023 | MUST | Independent 8-bit min (14-bit used) per-channel resolution | lighting_control.c |
| REQ-PHOT-004 | MUST | Tunable CCT 2700K–6500K continuous | cct_mixer.c |
| REQ-PHOT-005 | MUST | CCT accuracy ±200K of target | cct_mixer.c |
| REQ-PHOT-008 | MUST | 16M addressable colour combinations (8-bit R/G/B) | rgb_mapper.c |
| REQ-PHOT-014 | MUST | ≥95% lumen output within 0.5s of ON command | lighting_control.c |
| REQ-PHOT-015 | MUST | No visible flicker/judder during CCT or RGB transition animations | lighting_control.c |
| REQ-APP-004 | MUST | Minimum 8 built-in scene presets | scene_engine.c |

## Success Criteria
- `pytest tests/host/` passes `test_dimming_curve.c` and `test_cct_mixer.c`
- Duty at 100% == 16383 (APP_LEDC_MAX_DUTY)
- Duty at 0% > 0 (dim floor, not fully off while "on")
- CCT at 2700K: WW channel dominant, CW=0
- CCT at 6500K: CW channel dominant, WW=0
- `python tools/compliance_tracker/check_compliance.py` shows all phase REQs Implemented
