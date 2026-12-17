
#ifndef HID_H
    #define HID_H

    #include "usb.h"
    #include "fault.h"

    #include <stdint.h>

    #define HID_SETUP_SIZE      8u
    #define HID_REPORT_SIZE     3u
    #define HID_STATUS_SIZE     32u     // Report ID included
    #define HID_STATUS_VERSION  2u      // Bump when the status layout changes; the Pi decodes by it

    #define HID_REPORT_ID_GAMEPAD   1u  // Input, EP1
    #define HID_REPORT_ID_STATUS    2u  // Feature, GET_REPORT on EP0


// Gamepad input report, in wire order. byte 0: report ID. byte 1: bit n = n-th button usage in
// report_desc (hid.c). byte 2: low nibble = hat switch, high nibble = 0.
typedef struct {
    uint8_t id;
    uint8_t buttons;
    uint8_t hat;
} hid_report_t;

// Health snapshot for the Pi, gathered by usb_task.c each pass. Arrays are indexed by fault_subsystem_t.
typedef struct {
    fault_t active_fault[FAULT_SUBSYS_COUNT];   // fault_read_active()
    uint8_t fault_count[FAULT_SUBSYS_COUNT];    // fault_read_count()
    fault_t prev_boot_fault;                    // fault_prev_boot()
    uint8_t reset_cause;                        // reset_guard_boot_cause(), RESET_CAUSE_* bits
    uint8_t hang_count[FAULT_SUBSYS_COUNT];     // reset_guard_boot_count()
    uint8_t replugs;                            // Soft replugs this boot, saturating
    uint32_t uptime_ms;
    uint8_t battery_percent;                    // battery_percent(), BATTERY_PERCENT_UNKNOWN = 0xFF
    uint8_t charger_state;                      // 0 none, 1 charging, 2 charged
} hid_status_t;

// Everything the control requests change. usb.c owns one instance, hid.c only reads and writes the copy it is given.
typedef struct {
    uint8_t address;                        // set by SET_ADDRESS
    uint8_t configuration;                  // 0 or 1, set by SET_CONFIGURATION
    uint8_t idle_rate;                      // set by SET_IDLE, 4 ms units, 0 = never resend
    uint8_t last_report[HID_REPORT_SIZE];   // for GET_REPORT, written by the main loop
    uint8_t status[HID_STATUS_SIZE];        // for GET_REPORT, hid_pack_status() output, written by the main loop
} hid_state_t;


// Called on USB reset: address, configuration and idle rate go back to 0.
void hid_reset(hid_state_t *state);

// Packs the debounced buttons (btn_t bits) into the gamepad report: 8 buttons plus the D-pad as a hat switch.
// Opposite D-pad directions cancel on their axis.
hid_report_t hid_pack(uint16_t current);

// Serializes the snapshot into the status report, little-endian, layout in hid.c.
void hid_pack_status(const hid_status_t *status, uint8_t out[HID_STATUS_SIZE]);

/*
 * Decides the answer to an 8-byte SETUP packet and updates *state.
 *
 * DATA replies are already clipped to wLength, and point at static storage or
 * at a field of *state, so they stay valid after this returns.
 */
usb_reply_t hid_handle_setup(const uint8_t setup[HID_SETUP_SIZE], hid_state_t *state);


#endif
