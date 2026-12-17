#ifndef RESET_GUARD_H
    #define RESET_GUARD_H

    #include "fault.h"
    #include <stdbool.h>
    #include <stdint.h>

// Why the chip last reset, one bit per RCC_CSR flag. Sent to the Pi, so the values are fixed.
// Every internal reset also sets PIN: PIN alone means the NRST pin.
#define RESET_CAUSE_POWER       (1u << 0)   // BORRSTF: power-on or brownout
#define RESET_CAUSE_PIN         (1u << 1)   // PINRSTF
#define RESET_CAUSE_SOFTWARE    (1u << 2)   // SFTRSTF
#define RESET_CAUSE_IWDG        (1u << 3)   // IWDGRSTF
#define RESET_CAUSE_WWDG        (1u << 4)   // WWDGRSTF
#define RESET_CAUSE_LOW_POWER   (1u << 5)   // LPWRRSTF
#define RESET_CAUSE_OPTION_BYTE (1u << 6)   // OBLRSTF

uint32_t reset_guard_decide(uint32_t csr_flags, fault_subsystem_t breadcrumb, uint32_t counts);
bool reset_guard_is_disabled(uint32_t counts, fault_subsystem_t subsys);
uint32_t reset_guard_clear_enabled(uint32_t counts);
uint8_t reset_guard_cause(uint32_t csr_flags);

void init_reset_guard(void);
bool reset_guard_enabled(fault_subsystem_t subsys);
void reset_guard_task(void);

// As init_reset_guard() found them, unchanged by the clean-run clear
uint8_t reset_guard_boot_cause(void);
uint8_t reset_guard_boot_count(fault_subsystem_t subsys);


#endif
