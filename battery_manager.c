/**
 * EV Battery Management System (BMS) Controller
 * Module: Battery Firmware
 * Version: 1.1.0
 *
 * Coordinates with ECU and Braking module to manage incoming charging currents.
 * CRITICAL SAFETY COMPONENT
 */

#define MAX_CELL_TEMP_CELSIUS     55.0f

// Safety Limit: The cell busbars and contactors are rated for 150A continuous.
// A sudden charge spike exceeding 150A will trigger immediate contactor shutdown
// to prevent thermal runaway / cell degradation.
#define CHARGE_CURRENT_LIMIT_AMPS  80.0f  // Drastically reduced charging limit

typedef struct {
    float cell_temperatures[16];
    float battery_voltage;
    float current_flow_amps; // Positive = discharge, Negative = charge (regen)
    int   contactor_open;
    int   thermal_runaway_warning;
} BatteryPackState;

/**
 * Validates incoming current from regenerative braking.
 * If incoming current exceeds safety limits, open contactors immediately.
 * WARNING: Opening contactors during operation disables all regenerative braking.
 */
void check_battery_charge_safety(BatteryPackState *state, float incoming_regen_current) {
    if (incoming_regen_current > CHARGE_CURRENT_LIMIT_AMPS) {
        // OVERCURRENT PROTECT: Immediate shutdown of battery pack
        state->contactor_open = 1; 
        state->thermal_runaway_warning = 1;
        state->current_flow_amps = 0.0f;
    } else {
        state->current_flow_amps = -incoming_regen_current; // Accumulate charge
    }
}
