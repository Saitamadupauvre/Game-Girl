
#ifndef STM32U575_REGS_H
    #define STM32U575_REGS_H

    #include <stdint.h>

#define MMIO32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

// RCC

#define RCC_BASE_NS 0x46020C00UL    // STM32 MANUAL page 145
#define RCC_AHB2ENR1_OFFSET 0x0000008CUL    // STM32 MANUAL page 556 
#define RCC_AHB2ENR1 MMIO32(RCC_BASE_NS + RCC_AHB2ENR1_OFFSET)

#define RCC_APB1ENR1_OFFSET 0x0000009CUL    // STM32 MANUAL PAGE 562
#define RCC_APB1ENR1 MMIO32(RCC_BASE_NS + RCC_APB1ENR1_OFFSET)


#define RCC_CR_OFFSET 0x00000000UL // RCC Control clock register 11.8.1 in manual
#define RCC_CR MMIO32(RCC_BASE_NS + RCC_CR_OFFSET)
#define OTG_FS_BASE_NS 0x42040000UL // STM32 MANUAL page 146

#define RCC_ICSCR1_OFFSET 0x00000008UL   // RCC internal clock sources calibration register 11.8.2
#define RCC_ICSCR1 MMIO32(RCC_BASE_NS + RCC_ICSCR1_OFFSET)

// RCC_AHB2ENR1 bits

#define RCC_AHB2ENR1_GPIOAEN        (1UL << 0)
#define RCC_AHB2ENR1_GPIOBEN        (1UL << 1)
#define RCC_AHB2ENR1_GPIOCEN        (1UL << 2)
#define RCC_AHB2ENR1_GPIODEN        (1UL << 3)
#define RCC_AHB2ENR1_GPIOEEN        (1UL << 4)
#define RCC_AHB2ENR1_GPIOFEN        (1UL << 5)
#define RCC_AHB2ENR1_GPIOGEN        (1UL << 6)
#define RCC_AHB2ENR1_GPIOHEN        (1UL << 7)
#define RCC_AHB2ENR1_GPIOIEN        (1UL << 8)
#define RCC_AHB2ENR1_GPIOJEN        (1UL << 9)

// RCC_APB1ENR1 bits

#define RCC_APB1ENR1_TIM2EN         (1UL << 0)
#define RCC_APB1ENR1_I2C1EN         (1UL << 21)

// TIM2

#define TIM2_BASE_NS                0x40000000UL

#define TIM_CR1_OFFSET              0x00000000UL
#define TIM_SR_OFFSET               0x00000010UL
#define TIM_EGR_OFFSET              0x00000014UL
#define TIM_CNT_OFFSET              0x00000024UL
#define TIM_PSC_OFFSET              0x00000028UL
#define TIM_ARR_OFFSET              0x0000002CUL

#define TIM2_CR1                    MMIO32(TIM2_BASE_NS + TIM_CR1_OFFSET)
#define TIM2_SR                     MMIO32(TIM2_BASE_NS + TIM_SR_OFFSET)
#define TIM2_EGR                    MMIO32(TIM2_BASE_NS + TIM_EGR_OFFSET)
#define TIM2_CNT                    MMIO32(TIM2_BASE_NS + TIM_CNT_OFFSET)
#define TIM2_PSC                    MMIO32(TIM2_BASE_NS + TIM_PSC_OFFSET)
#define TIM2_ARR                    MMIO32(TIM2_BASE_NS + TIM_ARR_OFFSET)

#define TIM_CR1_CEN                 (1UL << 0)
#define TIM_SR_UIF                  (1UL << 0)
#define TIM_EGR_UG                  (1UL << 0)

// GPIOF

#define GPIOF_BASE_NS 0x42021400UL  // STM32 MANUAL page 147

#define GPIO_MODER_OFFSET   0x00000000UL   // STM32 Man page 633
#define GPIO_PUPDR_OFFSET   0x0000000CUL  // STM32 Man page 635
#define GPIO_IDR_OFFSET     0x00000010UL    // STM32 Man page 635

#define GPIOF_MODER     MMIO32(GPIOF_BASE_NS + GPIO_MODER_OFFSET)
#define GPIOF_PUPDR     MMIO32(GPIOF_BASE_NS + GPIO_PUPDR_OFFSET)
#define GPIOF_IDR       MMIO32(GPIOF_BASE_NS + GPIO_IDR_OFFSET)

// GPIOE

#define GPIOE_BASE_NS   0x42021000UL    // STM32 MANUAL page 147

#define GPIOE_MODER MMIO32(GPIOE_BASE_NS + GPIO_MODER_OFFSET)
#define GPIOE_PUPDR MMIO32(GPIOE_BASE_NS + GPIO_PUPDR_OFFSET)
#define GPIOE_IDR MMIO32(GPIOE_BASE_NS + GPIO_IDR_OFFSET)


// USB OTG_FS

#define RCC_AHB2ENR1_OTGEN (1UL << 14) 

#define OTG_GUSBCFG_OFFSET  0x0000000CUL 

#define OTG_GUSBCFG MMIO32(OTG_FS_BASE_NS + OTG_GUSBCFG_OFFSET)

#define OTG_GUSBCFG_FDMOD    (1UL << 30)
#define OTG_GUSBCFG_FHMOD    (1UL << 29)

#define OTG_GRSTCTL_OFFSET 0x0000010UL     // STM32 RM0456 Manual 72.15.5 OTG reset register (OTG_GRSTCTL)
#define OTG_GRSTCTL MMIO32(OTG_FS_BASE_NS + OTG_GRSTCTL_OFFSET)

#define OTG_GRSTCTL_AHBIDL (1UL << 31)
#define OTG_GRSTCTL_TXFFLSH (1UL << 5)
#define OTG_GRSTCTL_RXFFLSH (1UL << 4)
#define OTG_GRSTCTL_CSRST (1UL << 0)

#define OTG_GRSTCTL_TXFNUM_Pos  6U
#define OTG_GRSTCTL_TXFNUM_Msk  (0x1FUL << OTG_GRSTCTL_TXFNUM_Pos)

#define OTG_GRXFSIZ_RXFD_Pos    0u
#define OTG_GRXFSIZ_RXFD_Msk    0x0000FFFFUL

#define OTG_GRXFSIZ_OFFSET  0x00000024UL
#define OTG_GRXFSIZ     MMIO32(OTG_FS_BASE_NS + OTG_GRXFSIZ_OFFSET)

#define OTG_GRSTCTL_TXFNUM_ALL  0x10UL     // TXFNUM value that flushes every TX FIFO

#define OTG_GOTGCTL_OFFSET  0x00000000UL
#define OTG_GAHBCFG_OFFSET  0x00000008UL
#define OTG_GINTSTS_OFFSET  0x00000014UL
#define OTG_GINTMSK_OFFSET  0x00000018UL
#define OTG_GRXSTSP_OFFSET  0x00000020UL
#define OTG_DIEPTXF0_OFFSET 0x00000028UL
#define OTG_GCCFG_OFFSET    0x00000038UL
#define OTG_DIEPTXF1_OFFSET 0x00000104UL
#define OTG_DCFG_OFFSET     0x00000800UL
#define OTG_DCTL_OFFSET     0x00000804UL
#define OTG_DSTS_OFFSET     0x00000808UL
#define OTG_DIEPMSK_OFFSET  0x00000810UL
#define OTG_DOEPMSK_OFFSET  0x00000814UL
#define OTG_DAINT_OFFSET    0x00000818UL
#define OTG_DAINTMSK_OFFSET 0x0000081CUL
#define OTG_PCGCCTL_OFFSET  0x00000E00UL

#define OTG_GOTGCTL     MMIO32(OTG_FS_BASE_NS + OTG_GOTGCTL_OFFSET)
#define OTG_GAHBCFG     MMIO32(OTG_FS_BASE_NS + OTG_GAHBCFG_OFFSET)
#define OTG_GINTSTS     MMIO32(OTG_FS_BASE_NS + OTG_GINTSTS_OFFSET)
#define OTG_GINTMSK     MMIO32(OTG_FS_BASE_NS + OTG_GINTMSK_OFFSET)
#define OTG_GRXSTSP     MMIO32(OTG_FS_BASE_NS + OTG_GRXSTSP_OFFSET)
#define OTG_DIEPTXF0    MMIO32(OTG_FS_BASE_NS + OTG_DIEPTXF0_OFFSET)
#define OTG_GCCFG       MMIO32(OTG_FS_BASE_NS + OTG_GCCFG_OFFSET)
#define OTG_DIEPTXF1    MMIO32(OTG_FS_BASE_NS + OTG_DIEPTXF1_OFFSET)
#define OTG_DCFG        MMIO32(OTG_FS_BASE_NS + OTG_DCFG_OFFSET)
#define OTG_DCTL        MMIO32(OTG_FS_BASE_NS + OTG_DCTL_OFFSET)
#define OTG_DSTS        MMIO32(OTG_FS_BASE_NS + OTG_DSTS_OFFSET)
#define OTG_DIEPMSK     MMIO32(OTG_FS_BASE_NS + OTG_DIEPMSK_OFFSET)
#define OTG_DOEPMSK     MMIO32(OTG_FS_BASE_NS + OTG_DOEPMSK_OFFSET)
#define OTG_DAINT       MMIO32(OTG_FS_BASE_NS + OTG_DAINT_OFFSET)
#define OTG_DAINTMSK    MMIO32(OTG_FS_BASE_NS + OTG_DAINTMSK_OFFSET)
#define OTG_PCGCCTL     MMIO32(OTG_FS_BASE_NS + OTG_PCGCCTL_OFFSET)

// Per-endpoint registers, n = endpoint number
#define OTG_DIEPCTL(n)  MMIO32(OTG_FS_BASE_NS + 0x900UL + ((uint32_t)(n) * 0x20UL))
#define OTG_DIEPINT(n)  MMIO32(OTG_FS_BASE_NS + 0x908UL + ((uint32_t)(n) * 0x20UL))
#define OTG_DIEPTSIZ(n) MMIO32(OTG_FS_BASE_NS + 0x910UL + ((uint32_t)(n) * 0x20UL))
#define OTG_DTXFSTS(n)  MMIO32(OTG_FS_BASE_NS + 0x918UL + ((uint32_t)(n) * 0x20UL))
#define OTG_DOEPCTL(n)  MMIO32(OTG_FS_BASE_NS + 0xB00UL + ((uint32_t)(n) * 0x20UL))
#define OTG_DOEPINT(n)  MMIO32(OTG_FS_BASE_NS + 0xB08UL + ((uint32_t)(n) * 0x20UL))
#define OTG_DOEPTSIZ(n) MMIO32(OTG_FS_BASE_NS + 0xB10UL + ((uint32_t)(n) * 0x20UL))

// 32-bit push (TX) / pop (RX) port for endpoint n, not RAM
#define OTG_FIFO(n)     MMIO32(OTG_FS_BASE_NS + 0x1000UL + ((uint32_t)(n) * 0x1000UL))

// OTG_GOTGCTL. RM0456 72.15.1. The B-valid override bits are device-mode only
#define OTG_GOTGCTL_BVALOEN     (1UL << 6)      // 1 = use BVALOVAL instead of the VBUS pin
#define OTG_GOTGCTL_BVALOVAL    (1UL << 7)      // Override value: 1 = B-session valid
#define OTG_GOTGCTL_BSVLD       (1UL << 19)     // Read-only: the B-session state the core sees

#define OTG_GAHBCFG_GINTMSK     (1UL << 0)

#define OTG_GUSBCFG_PHYSEL      (1UL << 6)
#define OTG_GUSBCFG_TRDT_Pos    10U
#define OTG_GUSBCFG_TRDT_Msk    (0xFUL << OTG_GUSBCFG_TRDT_Pos)

// GINTSTS bits, same positions in GINTMSK
#define OTG_GINTSTS_CMOD        (1UL << 0)
#define OTG_GINTSTS_RXFLVL      (1UL << 4)
#define OTG_GINTSTS_USBSUSP     (1UL << 11)
#define OTG_GINTSTS_USBRST      (1UL << 12)
#define OTG_GINTSTS_ENUMDNE     (1UL << 13)
#define OTG_GINTSTS_IEPINT      (1UL << 18)
#define OTG_GINTSTS_OEPINT      (1UL << 19)
#define OTG_GINTSTS_WKUINT      (1UL << 31)

// GINTMSK bits, same position as the GINTSTS flag of the same event.
// Names follow ST's HAL (a trailing M marks the mask version of a flag).
#define OTG_GINTMSK_RXFLVLM             (1UL << 4)
#define OTG_GINTMSK_USBSUSPM            (1UL << 11)
#define OTG_GINTMSK_USBRST              (1UL << 12)
#define OTG_GINTMSK_ENUMDNEM            (1UL << 13)
#define OTG_GINTMSK_IEPINT              (1UL << 18)
#define OTG_GINTMSK_OEPINT              (1UL << 19)
#define OTG_GINTMSK_IISOIXFRM           (1UL << 20)     // incomplete isochronous IN transfer
#define OTG_GINTMSK_PXFRM_IISOOXFRM     (1UL << 21)     // incomplete periodic / isochronous OUT transfer
#define OTG_GINTMSK_WUIM                (1UL << 31)

#define OTG_GRXSTSP_EPNUM_Msk   0xFUL
#define OTG_GRXSTSP_BCNT_Pos    4U
#define OTG_GRXSTSP_BCNT_Msk    (0x7FFUL << OTG_GRXSTSP_BCNT_Pos)
#define OTG_GRXSTSP_PKTSTS_Pos  17U
#define OTG_GRXSTSP_PKTSTS_Msk  (0xFUL << OTG_GRXSTSP_PKTSTS_Pos)

#define OTG_PKTSTS_OUT_DATA     2UL
#define OTG_PKTSTS_SETUP_DATA   6UL

#define OTG_DIEPTXF_DEPTH_Pos   16U

#define OTG_GCCFG_PWRDWN        (1UL << 16)
#define OTG_GCCFG_VBDEN         (1UL << 21)

#define OTG_DCFG_DSPD_Msk       (0x3UL << 0)
#define OTG_DCFG_DSPD_FULL      (0x3UL << 0)
#define OTG_DCFG_DAD_Pos        4U
#define OTG_DCFG_DAD_Msk        (0x7FUL << OTG_DCFG_DAD_Pos)
#define OTG_DCFG_PFIVL_Msk      (0x3UL << 11)

#define OTG_DCTL_RWUSIG         (1UL << 0)
#define OTG_DCTL_SDIS           (1UL << 1)
#define OTG_DCTL_CGINAK         (1UL << 8)

// DAINT / DAINTMSK: one bit per endpoint, IN in bits 15:0, OUT in bits 31:16. RM0456 72.15.38-39
#define OTG_DAINT_IEP(n)        (1UL << (n))
#define OTG_DAINT_OEP(n)        (1UL << (16U + (n)))

// DIEPCTL bits (IN endpoint n)
#define OTG_DIEPCTL_MPSIZ_Msk       0x7FFUL
#define OTG_DIEPCTL_EP0_MPSIZ_Msk   0x3UL
#define OTG_DIEPCTL_USBAEP          (1UL << 15)
#define OTG_DIEPCTL_EPTYP_Pos       18U
#define OTG_DIEPCTL_EPTYP_INTR      (3UL << OTG_DIEPCTL_EPTYP_Pos)
#define OTG_DIEPCTL_STALL           (1UL << 21)
#define OTG_DIEPCTL_TXFNUM_Pos      22U
#define OTG_DIEPCTL_CNAK            (1UL << 26)
#define OTG_DIEPCTL_SNAK            (1UL << 27)
#define OTG_DIEPCTL_SD0PID          (1UL << 28)
#define OTG_DIEPCTL_EPDIS           (1UL << 30)
#define OTG_DIEPCTL_EPENA           (1UL << 31)

// DOEPCTL bits (OUT endpoint n)
#define OTG_DOEPCTL_STALL           (1UL << 21)
#define OTG_DOEPCTL_CNAK            (1UL << 26)
#define OTG_DOEPCTL_SNAK            (1UL << 27)
#define OTG_DOEPCTL_EPDIS           (1UL << 30)
#define OTG_DOEPCTL_EPENA           (1UL << 31)

// DIEPINT bits, same positions in DIEPMSK
#define OTG_DIEPINT_XFRC            (1UL << 0)
#define OTG_DIEPINT_TOC             (1UL << 3)
#define OTG_DIEPINT_CLEAR_ALL       0x0000FB7FUL

// DOEPINT bits, same positions in DOEPMSK
#define OTG_DOEPINT_XFRC            (1UL << 0)
#define OTG_DOEPINT_STUP            (1UL << 3)
#define OTG_DOEPINT_CLEAR_ALL       0x0000FB7FUL

// DIEPTSIZ fields
#define OTG_DIEPTSIZ_PKTCNT_Pos     19U

// DOEPTSIZ fields
#define OTG_DOEPTSIZ_PKTCNT_Pos     19U
#define OTG_DOEPTSIZ_STUPCNT_Pos    29U
#define OTG_DOEPTSIZ_XFRSIZ_Pos     0UL

#define OTG_DTXFSTS_INEPTFSAV_Msk 0x0000FFFFUL

#define OTG_FS_IRQ_NUM          73U

// RCC_CR

#define RCC_CR_MSISON   (1UL << 0)      // RM0456 11.8.1
#define RCC_CR_MSISRDY  (1UL << 2)
#define RCC_CR_HSI48ON (1UL << 12)
#define RCC_CR_HSI48RDY (1UL << 13)
#define RCC_CR_HSION    (1UL << 8)      // HSI16 Clock used by I2C1
#define RCC_CR_HSIRDY   (1UL << 10)

// RCC_ICSCR1. RM0456 11.8.2

#define RCC_ICSCR1_MSISRANGE_Pos    28U
#define RCC_ICSCR1_MSISRANGE_Msk    (0xFUL << RCC_ICSCR1_MSISRANGE_Pos)
#define RCC_ICSCR1_MSISRANGE_24MHZ  (0x1UL << RCC_ICSCR1_MSISRANGE_Pos)  // range 1
#define RCC_ICSCR1_MSIRGSEL         (1UL << 23)     // 1 = use the ranges in ICSCR1, not RCC_CSR

// RCC AHB3 clock enable and kernel clock selection

#define RCC_AHB3ENR_OFFSET  0x00000094UL
#define RCC_AHB3ENR         MMIO32(RCC_BASE_NS + RCC_AHB3ENR_OFFSET)
#define RCC_AHB3ENR_PWREN   (1UL << 2)

// RCC AHB2 peripheral reset (RM0456 11.8.22). Set then clear by software: 1 holds the block in reset

#define RCC_AHB2RSTR1_OFFSET    0x00000064UL
#define RCC_AHB2RSTR1           MMIO32(RCC_BASE_NS + RCC_AHB2RSTR1_OFFSET)
#define RCC_AHB2RSTR1_OTGRST    (1UL << 14)     // Hard OTG_FS reset

// RCC APB3 clock enable (RM0456 11.8.36)

#define RCC_APB3ENR_OFFSET  0x000000A8UL
#define RCC_APB3ENR     MMIO32(RCC_BASE_NS + RCC_APB3ENR_OFFSET)
#define RCC_APB3ENR_RTCAPBEN    (1UL << 21)     // RTC and TAMP bus clock: needed to read/write TAMP_BKPxR

// RCC_CSR reset flags (RM0456 11.8.50). Only cleared by a power reset or RMVF, so read then clear every boot.
// An internal reset also pulls NRST low: PINRSTF is usually set together with IWDGRSTF/SFTRSTF.

#define RCC_CSR_OFFSET  0x000000F4UL
#define RCC_CSR         MMIO32(RCC_BASE_NS + RCC_CSR_OFFSET)
#define RCC_CSR_RMVF        (1UL << 23)     // Write 1 to clear every reset flag below
#define RCC_CSR_OBLRSTF     (1UL << 25)     // Option-byte loader
#define RCC_CSR_PINRSTF     (1UL << 26)     // NRST pin
#define RCC_CSR_BORRSTF     (1UL << 27)     // Brownout, includes power-on
#define RCC_CSR_SFTRSTF     (1UL << 28)     // Software reset (SYSRESETREQ)
#define RCC_CSR_IWDGRSTF    (1UL << 29)     // Independent watchdog
#define RCC_CSR_WWDGRSTF    (1UL << 30)     // Window watchdog
#define RCC_CSR_LPWRRSTF    (1UL << 31)     // Illegal low-power mode entry

// ICLKSEL to select clock src for USB

#define RCC_CCIPR1_OFFSET   0x000000E0UL
#define RCC_CCIPR1      MMIO32(RCC_BASE_NS + RCC_CCIPR1_OFFSET)
#define RCC_CCIPR1_ICLKSEL_Msk  (0x3UL << 26)    // 00 = HSI48
#define RCC_CCIPR1_ICLKSEL_HSI48 (0UL << 26)

// I2C1 kernel clock. HSI16 stays 16 MHz even when MSIS falls back to 4 MHz, so TIMINGR stays valid
#define RCC_CCIPR1_I2C1SEL_Msk   (0x3UL << 10)   // 00 PCLK1, 01 SYSCLK, 10 HSI16, 11 MSIK
#define RCC_CCIPR1_I2C1SEL_HSI16 (0x2UL << 10)

// PWR

#define PWR_BASE_NS     0x46020800UL
#define PWR_SVMCR_OFFSET    0x00000010UL
#define PWR_SVMCR       MMIO32(PWR_BASE_NS + PWR_SVMCR_OFFSET)
#define PWR_SVMCR_IO2SV (1UL << 29)     // VDDIO2 valid: removes PG[15:2] isolation. Mandatory to use PG2 (red LED)
#define PWR_SVMCR_USV   (1UL << 28)     // VDDUSB valid: removes USB isolation
#define PWR_SVMCR_UVMEN (1UL << 24)     // VDDUSB voltage monitor enable. RM0456 10.10.5

#define PWR_SVMSR_OFFSET    0x0000003CUL    // RM0456 10.10.16
#define PWR_SVMSR       MMIO32(PWR_BASE_NS + PWR_SVMSR_OFFSET)
#define PWR_SVMSR_VDDUSBRDY (1UL << 24)     // VDDUSB above the UVM threshold (~1.2 V), valid while UVMEN = 1

#define PWR_VOSR_OFFSET     0x0000000CUL    // RM0456 10.10.4
#define PWR_VOSR        MMIO32(PWR_BASE_NS + PWR_VOSR_OFFSET)
#define PWR_VOSR_VOS_Pos    16U
#define PWR_VOSR_VOS_Msk    (0x3UL << PWR_VOSR_VOS_Pos)
#define PWR_VOSR_VOS_RANGE3 (0x1UL << PWR_VOSR_VOS_Pos)    // 00 = range 4 (reset), 01 = range 3
#define PWR_VOSR_VOSRDY     (1UL << 15)

#define PWR_DBPR_OFFSET     0x00000028UL    // RM0456 10.10.11
#define PWR_DBPR        MMIO32(PWR_BASE_NS + PWR_DBPR_OFFSET)
#define PWR_DBPR_DBP        (1UL << 0)      // 1 = backup domain (TAMP_BKPxR) writable

// TAMP backup registers (RM0456 64.7.18). Not affected by a system reset (watchdog, pin, software).
// Cleared by a backup-domain reset: RCC_BDCR.BDRST, or power-on after both VDD and VBAT were off.
// Reading needs RCC_APB3ENR.RTCAPBEN; writing also needs PWR_DBPR.DBP.

#define TAMP_BASE_NS    0x46007C00UL
#define TAMP_BKPR(x)    MMIO32(TAMP_BASE_NS + 0x100UL + ((uint32_t)(x) * 0x04UL))  // x = 0..31

// GPIOA

#define GPIOA_BASE_NS   0x42020000UL

#define GPIO_OSPEEDR_OFFSET 0x00000008UL
#define GPIO_AFRH_OFFSET    0x00000024UL

#define GPIOA_MODER     MMIO32(GPIOA_BASE_NS + GPIO_MODER_OFFSET)
#define GPIOA_OSPEEDR   MMIO32(GPIOA_BASE_NS + GPIO_OSPEEDR_OFFSET)
#define GPIOA_AFRH      MMIO32(GPIOA_BASE_NS + GPIO_AFRH_OFFSET)

#define GPIO_AF10_USB   0xAUL
#define GPIO_AF4_I2C1   0x4UL   // PB8 SCL, PB9 SDA (DS13737 alternate function table)

#define GPIO_OTYPER_OFFSET  0x00000004UL    // RM0456 13.4.2. 1 bit per pin: 0 push-pull, 1 open-drain

// GPIOB User LEDs (UM2861 7.5): LD1 green PC7, LD2 blue PB7, LD3 red PG2. Active high, driven through a transistor.

#define GPIO_BSRR_OFFSET    0x00000018UL    // Write-only: bit n sets pin n, bit n+16 resets it, in one write

#define GPIOB_BASE_NS   0x42020400UL
#define GPIOC_BASE_NS   0x42020800UL
#define GPIOG_BASE_NS   0x42021800UL    // PG[15:2] need PWR_SVMCR.IO2SV

#define GPIOB_MODER     MMIO32(GPIOB_BASE_NS + GPIO_MODER_OFFSET)
#define GPIOB_BSRR      MMIO32(GPIOB_BASE_NS + GPIO_BSRR_OFFSET)
#define GPIOB_OTYPER    MMIO32(GPIOB_BASE_NS + GPIO_OTYPER_OFFSET)
#define GPIOB_PUPDR     MMIO32(GPIOB_BASE_NS + GPIO_PUPDR_OFFSET)
#define GPIOB_IDR       MMIO32(GPIOB_BASE_NS + GPIO_IDR_OFFSET)
#define GPIOB_AFRH      MMIO32(GPIOB_BASE_NS + GPIO_AFRH_OFFSET)
#define GPIOC_MODER     MMIO32(GPIOC_BASE_NS + GPIO_MODER_OFFSET)
#define GPIOC_BSRR      MMIO32(GPIOC_BASE_NS + GPIO_BSRR_OFFSET)
#define GPIOG_MODER     MMIO32(GPIOG_BASE_NS + GPIO_MODER_OFFSET)
#define GPIOG_BSRR      MMIO32(GPIOG_BASE_NS + GPIO_BSRR_OFFSET)

#define LED_GREEN_PIN   7u      // PC7, LD1
#define LED_BLUE_PIN    7u      // PB7, LD2
#define LED_RED_PIN     2u      // PG2, LD3

// I2C1 to the fuel gauge: Arduino header D15 / D14 on the Nucleo (UM2861)
#define I2C1_SCL_PIN    8u      // PB8
#define I2C1_SDA_PIN    9u      // PB9

// I2C1. RM0456 65.9. Controller mode, polled: only the registers and bits the driver uses
#define I2C1_BASE_NS    0x40005400UL

#define I2C_CR1_OFFSET      0x00000000UL
#define I2C_CR2_OFFSET      0x00000004UL
#define I2C_TIMINGR_OFFSET  0x00000010UL    // Write only while PE = 0
#define I2C_ISR_OFFSET      0x00000018UL
#define I2C_ICR_OFFSET      0x0000001CUL
#define I2C_RXDR_OFFSET     0x00000024UL
#define I2C_TXDR_OFFSET     0x00000028UL

#define I2C1_CR1        MMIO32(I2C1_BASE_NS + I2C_CR1_OFFSET)
#define I2C1_CR2        MMIO32(I2C1_BASE_NS + I2C_CR2_OFFSET)
#define I2C1_TIMINGR    MMIO32(I2C1_BASE_NS + I2C_TIMINGR_OFFSET)
#define I2C1_ISR        MMIO32(I2C1_BASE_NS + I2C_ISR_OFFSET)
#define I2C1_ICR        MMIO32(I2C1_BASE_NS + I2C_ICR_OFFSET)
#define I2C1_RXDR       MMIO32(I2C1_BASE_NS + I2C_RXDR_OFFSET)
#define I2C1_TXDR       MMIO32(I2C1_BASE_NS + I2C_TXDR_OFFSET)

#define I2C_CR1_PE              (1UL << 0)      // 0 resets the state machine and status flags; keep low >= 3 APB cycles

// CR2: must not change while START is set
#define I2C_CR2_SADD_Pos        1U              // 7-bit address goes in SADD[7:1]
#define I2C_CR2_SADD_Msk        (0x7FUL << I2C_CR2_SADD_Pos)
#define I2C_CR2_RD_WRN          (1UL << 10)     // 1 = read
#define I2C_CR2_START           (1UL << 13)     // Also sends a repeated START when set at TC
#define I2C_CR2_STOP            (1UL << 14)
#define I2C_CR2_NBYTES_Pos      16U
#define I2C_CR2_NBYTES_Msk      (0xFFUL << I2C_CR2_NBYTES_Pos)
#define I2C_CR2_AUTOEND         (1UL << 25)     // 1 = STOP after NBYTES; 0 = TC set, SCL held for a repeated START

// ISR flags
#define I2C_ISR_TXE             (1UL << 0)
#define I2C_ISR_TXIS            (1UL << 1)      // TXDR empty, write the next byte
#define I2C_ISR_RXNE            (1UL << 2)      // RXDR full, read it
#define I2C_ISR_NACKF           (1UL << 4)      // Target refused a byte; hardware sends STOP itself
#define I2C_ISR_STOPF           (1UL << 5)
#define I2C_ISR_TC              (1UL << 6)      // NBYTES done with AUTOEND = 0
#define I2C_ISR_BERR            (1UL << 8)      // Misplaced START/STOP
#define I2C_ISR_ARLO            (1UL << 9)      // Arbitration lost
#define I2C_ISR_BUSY            (1UL << 15)

// ICR: write 1 to clear the ISR flag at the same position
#define I2C_ICR_NACKCF          (1UL << 4)
#define I2C_ICR_STOPCF          (1UL << 5)
#define I2C_ICR_BERRCF          (1UL << 8)
#define I2C_ICR_ARLOCF          (1UL << 9)

// NVIC

#define NVIC_ISER2      MMIO32(0xE000E108UL)    // IRQ 64..95
#define NVIC_ICER2      MMIO32(0xE000E188UL)
#define NVIC_ICPR2      MMIO32(0xE000E288UL)    // Clear-pending, write 1 to clear

// IWDG. RM0456 61.7. Reset values PR = /4 and RLR = 0xFFF give 4 * 4096 / 32 kHz LSI = ~512 ms

#define IWDG_BASE_NS    0x40003000UL
#define IWDG_KR_OFFSET  0x00000000UL
#define IWDG_KR         MMIO32(IWDG_BASE_NS + IWDG_KR_OFFSET)   // Write-only

#define IWDG_PR_OFFSET  0x00000004UL
#define IWDG_RLR_OFFSET 0x00000008UL
#define IWDG_SR_OFFSET  0x0000000CUL
#define IWDG_PR         MMIO32(IWDG_BASE_NS + IWDG_PR_OFFSET)
#define IWDG_RLR        MMIO32(IWDG_BASE_NS + IWDG_RLR_OFFSET)
#define IWDG_SR         MMIO32(IWDG_BASE_NS + IWDG_SR_OFFSET)

#define IWDG_KEY_START      0x0000CCCCUL    // Starts the watchdog, forces LSI on. Only a reset stops it
#define IWDG_KEY_REFRESH    0x0000AAAAUL    // Reloads the counter from RLR, and write-protects PR/RLR
#define IWDG_KEY_UNLOCK     0x00005555UL    // Allows writes to PR, RLR, WINR, EWCR. Any other key locks them again

#define IWDG_PR_Msk         0xFUL           // PR[3:0]: 0 = /4, 1 = /8, 2 = /16, 3 = /32 ... 6 = /256, >= 7 = /512+
#define IWDG_RLR_Msk        0xFFFUL         // RL[11:0], must be >= 2

// IWDG_SR: 1 = update still being synchronised into the LSI domain. Wait for IWDG_SR == 0
#define IWDG_SR_PVU         (1UL << 0)      // Prescaler
#define IWDG_SR_RVU         (1UL << 1)      // Reload
#define IWDG_SR_WVU         (1UL << 2)      // Window
#define IWDG_SR_EWU         (1UL << 3)      // Early wake-up

// DBGMCU. RM0456 75.12.4. Writable by software, reset only by power-on reset

#define DBGMCU_BASE             0xE0044000UL
#define DBGMCU_APB1LFZR_OFFSET  0x00000008UL
#define DBGMCU_APB1LFZR         MMIO32(DBGMCU_BASE + DBGMCU_APB1LFZR_OFFSET)
#define DBGMCU_APB1LFZR_DBG_IWDG_STOP   (1UL << 12)     // 1 = IWDG frozen while the core is halted by the debugger


/*
 * Generic GPIO bit-field helpers
 *
 * MODER and PUPDR use two bits per pin:
 *
 *   pin n -> bits [2n+1 : 2n]
 *
 * MODER:
 *   00 = input
 *   01 = general-purpose output
 *   10 = alternate function
 *   11 = analog
 *
 * PUPDR:
 *   00 = no pull
 *   01 = pull-up
 *   10 = pull-down
 *   11 = reserved
 */

// Helper macros

#define GPIO_2BIT_SHIFT(pin)        ((uint32_t)(pin) * 2UL)
#define GPIO_2BIT_MASK(pin)         (3UL << GPIO_2BIT_SHIFT(pin))

#define GPIO_4BIT_SHIFT(pin)        (((uint32_t)(pin)) * 4UL)
#define GPIO_4BIT_MASK(pin)         (0xFUL << GPIO_4BIT_SHIFT(pin))

#define GPIO_MODE_INPUT(pin)        (0UL << GPIO_2BIT_SHIFT(pin))
#define GPIO_MODE_OUTPUT(pin)       (1UL << GPIO_2BIT_SHIFT(pin))
#define GPIO_MODE_ALT(pin)          (2UL << GPIO_2BIT_SHIFT(pin))
#define GPIO_MODE_ANALOG(pin)       (3UL << GPIO_2BIT_SHIFT(pin))

#define GPIO_PULL_NONE(pin)         (0UL << GPIO_2BIT_SHIFT(pin))
#define GPIO_PULL_UP(pin)           (1UL << GPIO_2BIT_SHIFT(pin))
#define GPIO_PULL_DOWN(pin)         (2UL << GPIO_2BIT_SHIFT(pin))

#define GPIO_SPEED_VERY_HIGH(pin)   (3UL << GPIO_2BIT_SHIFT(pin))

/* AFRH uses four bits per pin, for pins 8..15. */
#define GPIO_AFRH_SHIFT(pin)        (((uint32_t)(pin) - 8UL) * 4UL)
#define GPIO_AFRH_MASK(pin)         (0xFUL << GPIO_AFRH_SHIFT(pin))
#define GPIO_AFRH_AF(pin, af)       ((uint32_t)(af) << GPIO_AFRH_SHIFT(pin))

/* OTYPER uses one bit per pin. */
#define GPIO_OTYPE_OD(pin)          (1UL << (uint32_t)(pin))

/* IDR uses one bit per pin. */
#define GPIO_IDR_PIN_BIT(pin)           (1UL << (uint32_t)(pin))

/* BSRR: set in bits 15:0, reset in bits 31:16. */
#define GPIO_BSRR_SET(pin)              (1UL << (uint32_t)(pin))
#define GPIO_BSRR_RESET(pin)            (1UL << ((uint32_t)(pin) + 16UL))


#endif
