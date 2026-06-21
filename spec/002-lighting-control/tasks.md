# Tasks: Lighting Control Engine

## Phase A — Interfaces (headers)
- [x] dimming_curve.h — percent_to_duty / duty_to_percent with REQ tags  [REQ-FW-010 REQ-ELEC-011]
- [x] cct_mixer.h — cct_mixer_compute, mired/kelvin converters  [REQ-PHOT-004 REQ-PHOT-005]
- [x] rgb_mapper.h — rgb_mapper_compute, hsv_to_rgb, xy_to_rgb  [REQ-PHOT-008]
- [x] scene_engine.h — built-in scenes enum, effect_id_t, scene_state_t  [REQ-APP-004 REQ-FW-013]
- [x] lighting_control.h — full public API with REQ tags  [REQ-FW-010..014]

## Phase B — Implementation
- [x] dimming_curve.c — CIE L* 101-entry precomputed LUT  [REQ-FW-010]
- [x] cct_mixer.c — linear WW/CW interpolation across CCT range  [REQ-PHOT-004 REQ-PHOT-005]
- [x] rgb_mapper.c — RGB scaling + HSV→RGB + XY→RGB (sRGB D65 matrix)  [REQ-PHOT-008]
- [x] scene_engine.c — 8 built-in scene presets + effect state  [REQ-APP-004 REQ-FW-013]
- [x] lighting_control.c — LEDC init, transition timer, all colour mode setters  [REQ-FW-010..014 REQ-ELEC-022 REQ-PHOT-014]

## Phase C — Tests
- [x] test_dimming_curve.c — 5 test cases (floor, max, monotonic, clamp, round-trip)  [REQ-FW-010]
- [x] test_cct_mixer.c — 6 test cases (warm, cool, midpoint, scaling, clamp, mired)  [REQ-PHOT-004]

## Phase D — Integration & Compliance
- [x] idf.py build passes with zero warnings
- [x] All lighting REQ IDs tagged in source (verified via check_compliance.py)
- [ ] On-device: flash and visually verify dimming curve feels perceptually linear
- [ ] On-device: verify 2700K and 6500K channel outputs with lux meter (REQ-PHOT-005)
