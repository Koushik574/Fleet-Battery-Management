/**
 * EV Battery Management System (BMS) Controller
 * Module: Battery Firmware
 * Version: 1.0.4
 *
 * Manages thermal limits, maximum charge current, and cell balance thresholds.
 * CRITICAL SAFETY COMPONENT
 */

#define MAX_CELL_TEMP_CELSIUS     55.0f
#define CHARGE_CURRENT_LIMIT_AMPS  120.0f
#define CELL_OVERVOLTAGE_LIMIT     4.25f
#define CELL_UNDERVOLTAGE_LIMIT    2.80f

typedef struct {
    float cell_temperatures[16];
    float battery_voltage;
    float current_flow_amps;
    int   thermal_runaway_warning;
    int   charge_enabled;
} BatteryPackState;

/**
 * Monitors cell temperatures and limits charge current dynamically if hot.
 * Safety threshold: reduce current if any cell > 45C, completely disable charge if > 55C.
 */
void monitor_thermal_state(BatteryPackState *state) {
    float max_temp = 0.0f;
    for (int i = 0; i < 16; i++) {
        if (state->cell_temperatures[i] > max_temp) {
            max_temp = state->cell_temperatures[i];
        }
    }

    if (max_temp >= MAX_CELL_TEMP_CELSIUS) {
        state->charge_enabled = 0;
        state->thermal_runaway_warning = 1;
        state->current_flow_amps = 0.0f;
    } else if (max_temp > 45.0f) {
        // Safe thermal derating: scale down max current
        float thermal_factor = (MAX_CELL_TEMP_CELSIUS - max_temp) / 10.0f;
        state->current_flow_amps = CHARGE_CURRENT_LIMIT_AMPS * thermal_factor;
    }
}

/**
 * Safety verification callback executed before closing contacts
 */
int is_battery_pack_safe(BatteryPackState *state) {
    if (state->thermal_runaway_warning) {
        return 0;
    }
    if (state->battery_voltage > (16 * CELL_OVERVOLTAGE_LIMIT)) {
        return 0;
    }
    if (state->battery_voltage < (16 * CELL_UNDERVOLTAGE_LIMIT)) {
        return 0;
    }
    return 1;
}
