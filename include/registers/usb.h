#ifndef _REG_USB_H_
#define _REG_USB_H_

/*
 *  RP2040 USB controller register definitions
 *  Martin Kopka 2026
 *
 *  RP2040 contains a USB 2.0 controller that can operate as either a Full Speed device or as a host (Low / Full Speed).
 *  • 4 kB of dual-port SRAM (DPSRAM) holds the endpoint configuration (0x000 - 0x0ff) and the data buffers (0x100 - 0xfff)
 *  • the controller registers start at offset 0x10000 from the controller base
 *  • the DPSRAM layout below is the device mode layout. In host mode the EPx IN control / buffer control slots become
 *    the interrupt endpoint 1-15 slots and EP0 IN control / buffer control is used for the software driven transfers (EPx)
 *  • clk_usb must be 48 MHz
*/

#include "registers/address_map.h"

//---- REGISTER BLOCK --------------------------------------------------------------------------------------------------------------------------------------------

#define USB_NUM_ENDPOINTS       16          // number of endpoints (EP0 - EP15)
#define USB_DPRAM_SIZE          4096        // size of the dual-port SRAM [B]
#define USB_DPRAM_DATA_Offset   0x180       // first free data buffer offset in the DPSRAM (after the EP0 buffers)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

#ifndef __ASSEMBLER__
// endpoint control registers in the DPSRAM (one pair per endpoint, EP1 - EP15)
typedef struct {

    reg_t IN;                  // IN endpoint control (device mode) / interrupt endpoint control (host mode)
    reg_t OUT;                 // OUT endpoint control (device mode) / spare (host mode)

} USB_EP_CTRL_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// buffer control registers in the DPSRAM (one pair per endpoint, EP0 - EP15)
typedef struct {

    reg_t IN;                  // IN buffer control (device mode) / interrupt endpoint buffer control (host mode)
    reg_t OUT;                 // OUT buffer control (device mode) / spare (host mode)

} USB_EP_BUF_CTRL_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// dual-port SRAM, device mode layout
typedef struct {

    reg_t SETUP_PACKET_LOW;                                 // Bytes 0-3 of the SETUP packet from the host
    reg_t SETUP_PACKET_HIGH;                                // Bytes 4-7 of the SETUP packet from the host
    USB_EP_CTRL_t EP_CTRL[USB_NUM_ENDPOINTS - 1];           // endpoint control, CAUTION: index 0 is EP1 (EP0 has no endpoint control register)
    USB_EP_BUF_CTRL_t EP_BUF_CTRL[USB_NUM_ENDPOINTS];       // buffer control, index 0 is EP0
    volatile uint8_t EP0_BUF_0[64];                         // EP0 buffer 0 (shared between IN and OUT)
    volatile uint8_t EP0_BUF_1[64];                         // optional EP0 buffer 1 (when SIE_CTRL_EP0_DOUBLE_BUF is set)
    volatile uint8_t DATA[USB_DPRAM_SIZE - USB_DPRAM_DATA_Offset];  // data buffers, must be 64 byte aligned

} USB_DPRAM_t;

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// controller registers
typedef struct {

    reg_t ADDR_ENDP;                   // Device address and endpoint control
    reg_t ADDR_ENDP_INT[15];           // Interrupt endpoint 1 - 15 address and endpoint. Only valid for HOST mode. CAUTION: index 0 is interrupt endpoint 1
    reg_t MAIN_CTRL;                   // Main control register
    reg_t SOF_WR;                      // Set the SOF (Start of Frame) frame number in the host controller
    reg_t SOF_RD;                      // Read the last SOF (Start of Frame) frame number seen
    reg_t SIE_CTRL;                    // SIE control register
    reg_t SIE_STATUS;                  // SIE status register
    reg_t INT_EP_CTRL;                 // interrupt endpoint control register
    reg_t BUFF_STATUS;                 // Buffer status register. A bit set here indicates that a buffer has completed on the endpoint (if the buffer interrupt is enabled)
    reg_t BUFF_CPU_SHOULD_HANDLE;      // Which of the double buffers should be handled. Only valid if using an interrupt per buffer
    reg_t EP_ABORT;                    // Device only: Can be set to ignore the buffer control register for this endpoint in case you would like to revoke a buffer
    reg_t EP_ABORT_DONE;               // Device only: Used in conjunction with EP_ABORT. Set once an endpoint is idle so it is safe to modify the buffer control register
    reg_t EP_STALL_ARM;                // Device: must be set in conjunction with the STALL bit in the buffer control register to send a STALL on EP0
    reg_t NAK_POLL;                    // Used by the host controller. Sets the wait time in microseconds before trying again if the device replies with a NAK
    reg_t EP_STATUS_STALL_NAK;         // Device: bits are set when the IRQ_ON_NAK or IRQ_ON_STALL bits are set
    reg_t USB_MUXING;                  // Where to connect the USB controller. Should be to_phy by default
    reg_t USB_PWR;                     // Overrides for the power signals in the event that the VBUS signals are not hooked up to GPIO
    reg_t USBPHY_DIRECT;               // Direct control of the USB phy. Use in conjunction with USBPHY_DIRECT_OVERRIDE to enable each override bit
    reg_t USBPHY_DIRECT_OVERRIDE;      // Override enable for each control in USBPHY_DIRECT
    reg_t USBPHY_TRIM;                 // Used to adjust trim values of USB phy pull down resistors
    uint32_t _RESERVED_0;
    reg_t INTR;                        // Raw Interrupts
    reg_t INTE;                        // Interrupt Enable
    reg_t INTF;                        // Interrupt Force
    reg_t INTS;                        // Interrupt status after masking & forcing

} USB_t;

#define USB_DPRAM ((USB_DPRAM_t*)USBCTRL_DPRAM_Base)        // USB dual-port SRAM
#define USB ((USB_t*)USBCTRL_REGS_Base)                     // USB controller register block
#endif /* __ASSEMBLER__ */

//---- REGISTER OFFSETS ------------------------------------------------------------------------------------------------------------------------------------------

// offsets from USBCTRL_DPRAM_Base
#define USB_DPRAM_SETUP_PACKET_LOW_Offset   0x000                // Bytes 0-3 of the SETUP packet from the host
#define USB_DPRAM_SETUP_PACKET_HIGH_Offset  0x004                // Bytes 4-7 of the SETUP packet from the host
#define USB_DPRAM_EP_CTRL_Offset(n)         (0x008 + 8 * (n))    // endpoint control, CAUTION: index 0 is EP1 (EP0 has no endpoint control register)
#define USB_DPRAM_EP_BUF_CTRL_Offset(n)     (0x080 + 8 * (n))    // buffer control, index 0 is EP0
#define USB_DPRAM_EP0_BUF_0_Offset          0x100                // EP0 buffer 0 (shared between IN and OUT)
#define USB_DPRAM_EP0_BUF_1_Offset          0x140                // optional EP0 buffer 1 (when SIE_CTRL_EP0_DOUBLE_BUF is set)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets from USBCTRL_REGS_Base
#define USB_ADDR_ENDP_Offset               0x00                // Device address and endpoint control
#define USB_ADDR_ENDP_INT_Offset(n)        (0x04 + 4 * (n))    // Interrupt endpoint 1 - 15 address and endpoint. Only valid for HOST mode. CAUTION: index 0 is interrupt endpoint 1
#define USB_MAIN_CTRL_Offset               0x40                // Main control register
#define USB_SOF_WR_Offset                  0x44                // Set the SOF (Start of Frame) frame number in the host controller
#define USB_SOF_RD_Offset                  0x48                // Read the last SOF (Start of Frame) frame number seen
#define USB_SIE_CTRL_Offset                0x4c                // SIE control register
#define USB_SIE_STATUS_Offset              0x50                // SIE status register
#define USB_INT_EP_CTRL_Offset             0x54                // interrupt endpoint control register
#define USB_BUFF_STATUS_Offset             0x58                // Buffer status register. A bit set here indicates that a buffer has completed on the endpoint (if the buffer interrupt is enabled)
#define USB_BUFF_CPU_SHOULD_HANDLE_Offset  0x5c                // Which of the double buffers should be handled. Only valid if using an interrupt per buffer
#define USB_EP_ABORT_Offset                0x60                // Device only: Can be set to ignore the buffer control register for this endpoint in case you would like to revoke a buffer
#define USB_EP_ABORT_DONE_Offset           0x64                // Device only: Used in conjunction with EP_ABORT. Set once an endpoint is idle so it is safe to modify the buffer control register
#define USB_EP_STALL_ARM_Offset            0x68                // Device: must be set in conjunction with the STALL bit in the buffer control register to send a STALL on EP0
#define USB_NAK_POLL_Offset                0x6c                // Used by the host controller. Sets the wait time in microseconds before trying again if the device replies with a NAK
#define USB_EP_STATUS_STALL_NAK_Offset     0x70                // Device: bits are set when the IRQ_ON_NAK or IRQ_ON_STALL bits are set
#define USB_USB_MUXING_Offset              0x74                // Where to connect the USB controller. Should be to_phy by default
#define USB_USB_PWR_Offset                 0x78                // Overrides for the power signals in the event that the VBUS signals are not hooked up to GPIO
#define USB_USBPHY_DIRECT_Offset           0x7c                // Direct control of the USB phy. Use in conjunction with USBPHY_DIRECT_OVERRIDE to enable each override bit
#define USB_USBPHY_DIRECT_OVERRIDE_Offset  0x80                // Override enable for each control in USBPHY_DIRECT
#define USB_USBPHY_TRIM_Offset             0x84                // Used to adjust trim values of USB phy pull down resistors
#define USB_INTR_Offset                    0x8c                // Raw Interrupts
#define USB_INTE_Offset                    0x90                // Interrupt Enable
#define USB_INTF_Offset                    0x94                // Interrupt Force
#define USB_INTS_Offset                    0x98                // Interrupt status after masking & forcing

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the USB_EP_CTRL_t sub-block, add to USB_DPRAM_EP_CTRL_Offset(n)
#define USB_DPRAM_EP_CTRL_IN_Offset   0x00    // IN endpoint control (device mode) / interrupt endpoint control (host mode)
#define USB_DPRAM_EP_CTRL_OUT_Offset  0x04    // OUT endpoint control (device mode) / spare (host mode)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// offsets inside the USB_EP_BUF_CTRL_t sub-block, add to USB_DPRAM_EP_BUF_CTRL_Offset(n)
#define USB_DPRAM_EP_BUF_CTRL_IN_Offset   0x00    // IN buffer control (device mode) / interrupt endpoint buffer control (host mode)
#define USB_DPRAM_EP_BUF_CTRL_OUT_Offset  0x04    // OUT buffer control (device mode) / spare (host mode)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// the offsets for assembly must match the structs
#ifndef __ASSEMBLER__
_Static_assert(offsetof(USB_DPRAM_t, SETUP_PACKET_LOW)                     == USB_DPRAM_SETUP_PACKET_LOW_Offset,                     "USB_DPRAM_SETUP_PACKET_LOW_Offset");
_Static_assert(offsetof(USB_DPRAM_t, SETUP_PACKET_HIGH)                    == USB_DPRAM_SETUP_PACKET_HIGH_Offset,                    "USB_DPRAM_SETUP_PACKET_HIGH_Offset");
_Static_assert(offsetof(USB_DPRAM_t, EP_CTRL[0])                           == USB_DPRAM_EP_CTRL_Offset(0),                           "USB_DPRAM_EP_CTRL_Offset");
_Static_assert(offsetof(USB_DPRAM_t, EP_CTRL[(USB_NUM_ENDPOINTS - 1) - 1]) == USB_DPRAM_EP_CTRL_Offset((USB_NUM_ENDPOINTS - 1) - 1), "USB_DPRAM_EP_CTRL_Offset");
_Static_assert(offsetof(USB_DPRAM_t, EP_BUF_CTRL[0])                       == USB_DPRAM_EP_BUF_CTRL_Offset(0),                       "USB_DPRAM_EP_BUF_CTRL_Offset");
_Static_assert(offsetof(USB_DPRAM_t, EP_BUF_CTRL[USB_NUM_ENDPOINTS - 1])   == USB_DPRAM_EP_BUF_CTRL_Offset(USB_NUM_ENDPOINTS - 1),   "USB_DPRAM_EP_BUF_CTRL_Offset");
_Static_assert(offsetof(USB_DPRAM_t, EP0_BUF_0)                            == USB_DPRAM_EP0_BUF_0_Offset,                            "USB_DPRAM_EP0_BUF_0_Offset");
_Static_assert(offsetof(USB_DPRAM_t, EP0_BUF_1)                            == USB_DPRAM_EP0_BUF_1_Offset,                            "USB_DPRAM_EP0_BUF_1_Offset");
_Static_assert(offsetof(USB_DPRAM_t, DATA)                                 == USB_DPRAM_DATA_Offset,                                 "USB_DPRAM_DATA_Offset");
_Static_assert(offsetof(USB_t, ADDR_ENDP)                                  == USB_ADDR_ENDP_Offset,                                  "USB_ADDR_ENDP_Offset");
_Static_assert(offsetof(USB_t, ADDR_ENDP_INT[0])                           == USB_ADDR_ENDP_INT_Offset(0),                           "USB_ADDR_ENDP_INT_Offset");
_Static_assert(offsetof(USB_t, ADDR_ENDP_INT[14])                          == USB_ADDR_ENDP_INT_Offset(14),                          "USB_ADDR_ENDP_INT_Offset");
_Static_assert(offsetof(USB_t, MAIN_CTRL)                                  == USB_MAIN_CTRL_Offset,                                  "USB_MAIN_CTRL_Offset");
_Static_assert(offsetof(USB_t, SOF_WR)                                     == USB_SOF_WR_Offset,                                     "USB_SOF_WR_Offset");
_Static_assert(offsetof(USB_t, SOF_RD)                                     == USB_SOF_RD_Offset,                                     "USB_SOF_RD_Offset");
_Static_assert(offsetof(USB_t, SIE_CTRL)                                   == USB_SIE_CTRL_Offset,                                   "USB_SIE_CTRL_Offset");
_Static_assert(offsetof(USB_t, SIE_STATUS)                                 == USB_SIE_STATUS_Offset,                                 "USB_SIE_STATUS_Offset");
_Static_assert(offsetof(USB_t, INT_EP_CTRL)                                == USB_INT_EP_CTRL_Offset,                                "USB_INT_EP_CTRL_Offset");
_Static_assert(offsetof(USB_t, BUFF_STATUS)                                == USB_BUFF_STATUS_Offset,                                "USB_BUFF_STATUS_Offset");
_Static_assert(offsetof(USB_t, BUFF_CPU_SHOULD_HANDLE)                     == USB_BUFF_CPU_SHOULD_HANDLE_Offset,                     "USB_BUFF_CPU_SHOULD_HANDLE_Offset");
_Static_assert(offsetof(USB_t, EP_ABORT)                                   == USB_EP_ABORT_Offset,                                   "USB_EP_ABORT_Offset");
_Static_assert(offsetof(USB_t, EP_ABORT_DONE)                              == USB_EP_ABORT_DONE_Offset,                              "USB_EP_ABORT_DONE_Offset");
_Static_assert(offsetof(USB_t, EP_STALL_ARM)                               == USB_EP_STALL_ARM_Offset,                               "USB_EP_STALL_ARM_Offset");
_Static_assert(offsetof(USB_t, NAK_POLL)                                   == USB_NAK_POLL_Offset,                                   "USB_NAK_POLL_Offset");
_Static_assert(offsetof(USB_t, EP_STATUS_STALL_NAK)                        == USB_EP_STATUS_STALL_NAK_Offset,                        "USB_EP_STATUS_STALL_NAK_Offset");
_Static_assert(offsetof(USB_t, USB_MUXING)                                 == USB_USB_MUXING_Offset,                                 "USB_USB_MUXING_Offset");
_Static_assert(offsetof(USB_t, USB_PWR)                                    == USB_USB_PWR_Offset,                                    "USB_USB_PWR_Offset");
_Static_assert(offsetof(USB_t, USBPHY_DIRECT)                              == USB_USBPHY_DIRECT_Offset,                              "USB_USBPHY_DIRECT_Offset");
_Static_assert(offsetof(USB_t, USBPHY_DIRECT_OVERRIDE)                     == USB_USBPHY_DIRECT_OVERRIDE_Offset,                     "USB_USBPHY_DIRECT_OVERRIDE_Offset");
_Static_assert(offsetof(USB_t, USBPHY_TRIM)                                == USB_USBPHY_TRIM_Offset,                                "USB_USBPHY_TRIM_Offset");
_Static_assert(offsetof(USB_t, INTR)                                       == USB_INTR_Offset,                                       "USB_INTR_Offset");
_Static_assert(offsetof(USB_t, INTE)                                       == USB_INTE_Offset,                                       "USB_INTE_Offset");
_Static_assert(offsetof(USB_t, INTF)                                       == USB_INTF_Offset,                                       "USB_INTF_Offset");
_Static_assert(offsetof(USB_t, INTS)                                       == USB_INTS_Offset,                                       "USB_INTS_Offset");
_Static_assert(offsetof(USB_EP_CTRL_t, IN)                                 == USB_DPRAM_EP_CTRL_IN_Offset,                           "USB_DPRAM_EP_CTRL_IN_Offset");
_Static_assert(offsetof(USB_EP_CTRL_t, OUT)                                == USB_DPRAM_EP_CTRL_OUT_Offset,                          "USB_DPRAM_EP_CTRL_OUT_Offset");
_Static_assert(offsetof(USB_EP_BUF_CTRL_t, IN)                             == USB_DPRAM_EP_BUF_CTRL_IN_Offset,                       "USB_DPRAM_EP_BUF_CTRL_IN_Offset");
_Static_assert(offsetof(USB_EP_BUF_CTRL_t, OUT)                            == USB_DPRAM_EP_BUF_CTRL_OUT_Offset,                      "USB_DPRAM_EP_BUF_CTRL_OUT_Offset");
#endif /* __ASSEMBLER__ */

//---- REGISTER FIELD DEFINITIONS --------------------------------------------------------------------------------------------------------------------------------

// USB DPRAM: SETUP_PACKET_LOW register
// Bytes 0-3 of the SETUP packet from the host

// wValue
#define USB_SETUP_PACKET_LOW_WVALUE_Pos     16
#define USB_SETUP_PACKET_LOW_WVALUE_Msk     0xffff0000

// bRequest
#define USB_SETUP_PACKET_LOW_BREQUEST_Pos     8
#define USB_SETUP_PACKET_LOW_BREQUEST_Msk     0x0000ff00

// bmRequestType
#define USB_SETUP_PACKET_LOW_BMREQUESTTYPE_Pos     0
#define USB_SETUP_PACKET_LOW_BMREQUESTTYPE_Msk     0x000000ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB DPRAM: SETUP_PACKET_HIGH register
// Bytes 4-7 of the setup packet from the host

// wLength
#define USB_SETUP_PACKET_HIGH_WLENGTH_Pos     16
#define USB_SETUP_PACKET_HIGH_WLENGTH_Msk     0xffff0000

// wIndex
#define USB_SETUP_PACKET_HIGH_WINDEX_Pos     0
#define USB_SETUP_PACKET_HIGH_WINDEX_Msk     0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB DPRAM: EPx_IN_CONTROL and EPx_OUT_CONTROL registers
// Endpoint control

#define USB_EP_CTRL_ENABLE                       _BIT(31)    // Enable this endpoint. The device will not reply to any packets for this endpoint if this bit is not set
#define USB_EP_CTRL_DOUBLE_BUFFERED              _BIT(30)    // This endpoint is double buffered
#define USB_EP_CTRL_INTERRUPT_PER_BUFF           _BIT(29)    // Trigger an interrupt each time a buffer is done
#define USB_EP_CTRL_INTERRUPT_PER_DOUBLE_BUFF    _BIT(28)    // Trigger an interrupt each time both buffers are done. Only valid in double buffered mode

// Endpoint type
#define USB_EP_CTRL_ENDPOINT_TYPE_Pos                26
#define USB_EP_CTRL_ENDPOINT_TYPE_Msk                0x0c000000
#define USB_EP_CTRL_ENDPOINT_TYPE_Val_CONTROL        (0x0 << USB_EP_CTRL_ENDPOINT_TYPE_Pos)
#define USB_EP_CTRL_ENDPOINT_TYPE_Val_ISOCHRONOUS    (0x1 << USB_EP_CTRL_ENDPOINT_TYPE_Pos)
#define USB_EP_CTRL_ENDPOINT_TYPE_Val_BULK           (0x2 << USB_EP_CTRL_ENDPOINT_TYPE_Pos)
#define USB_EP_CTRL_ENDPOINT_TYPE_Val_INTERRUPT      (0x3 << USB_EP_CTRL_ENDPOINT_TYPE_Pos)

// Host: polling interval of an interrupt endpoint [ms - 1], e.g. 9 polls every 10 ms (host mode only, overlaps INTERRUPT_ON_STALL/NAK)
#define USB_EP_CTRL_HOST_INTERRUPT_INTERVAL_Pos     16
#define USB_EP_CTRL_HOST_INTERRUPT_INTERVAL_Msk     0x03ff0000

#define USB_EP_CTRL_INTERRUPT_ON_STALL    _BIT(17)    // Trigger an interrupt if a STALL is sent. Intended for debug only
#define USB_EP_CTRL_INTERRUPT_ON_NAK      _BIT(16)    // Trigger an interrupt if a NAK is sent. Intended for debug only

// 64 byte aligned buffer address for this EP (bits 0-5 are ignored). Relative to the start of the DPRAM
#define USB_EP_CTRL_BUFFER_ADDRESS_Pos     0
#define USB_EP_CTRL_BUFFER_ADDRESS_Msk     0x0000ffff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB DPRAM: EPx_IN_BUFFER_CONTROL and EPx_OUT_BUFFER_CONTROL registers
// Buffer control for both buffers of an endpoint
// CAUTION: the controller writes the status back with 16 bit writes, in double buffered mode update each half as a 16 bit register
// set AVAILABLE only after the rest of the register has been written and at least one clk_usb cycle has passed

#define USB_BUF_CTRL_FULL_1    _BIT(31)    // Buffer 1 is full. Set by the processor for an IN transfer, set by the controller when an OUT transfer has filled the buffer
#define USB_BUF_CTRL_LAST_1    _BIT(30)    // Buffer 1 is the last buffer of the transfer
#define USB_BUF_CTRL_PID_1     _BIT(29)    // The data pid of buffer 1 (0 = DATA0, 1 = DATA1)

// The number of bytes buffer 1 is offset from buffer 0 in Isochronous mode. Only valid in double buffered mode for an Isochronous endpoint
#define USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Pos         27
#define USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Msk         0x18000000
#define USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Val_128     (0x0 << USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Pos)
#define USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Val_256     (0x1 << USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Pos)
#define USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Val_512     (0x2 << USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Pos)
#define USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Val_1024    (0x3 << USB_BUF_CTRL_DOUBLE_BUFFER_ISO_OFFSET_Pos)

#define USB_BUF_CTRL_AVAILABLE_1    _BIT(26)    // Buffer 1 is available for the controller. Cleared by the controller when the buffer has been used

// The length of the data in buffer 1
#define USB_BUF_CTRL_LENGTH_1_Pos     16
#define USB_BUF_CTRL_LENGTH_1_Msk     0x03ff0000

#define USB_BUF_CTRL_FULL_0         _BIT(15)    // Buffer 0 is full. Set by the processor for an IN transfer, set by the controller when an OUT transfer has filled the buffer
#define USB_BUF_CTRL_LAST_0         _BIT(14)    // Buffer 0 is the last buffer of the transfer
#define USB_BUF_CTRL_PID_0          _BIT(13)    // The data pid of buffer 0 (0 = DATA0, 1 = DATA1)
#define USB_BUF_CTRL_RESET          _BIT(12)    // Reset the buffer selector to buffer 0
#define USB_BUF_CTRL_STALL          _BIT(11)    // Reply with a stall (valid for both buffers)
#define USB_BUF_CTRL_AVAILABLE_0    _BIT(10)    // Buffer 0 is available for the controller. Cleared by the controller when the buffer has been used

// The length of the data in buffer 0
#define USB_BUF_CTRL_LENGTH_0_Pos     0
#define USB_BUF_CTRL_LENGTH_0_Msk     0x000003ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: ADDR_ENDP register
// Device address and endpoint control

// Device endpoint to send data to. Only valid for HOST mode
#define USB_ADDR_ENDP_ENDPOINT_Pos     16
#define USB_ADDR_ENDP_ENDPOINT_Msk     0x000f0000

// In device mode, the address that the device should respond to. Set in response to a SET_ADDR setup packet from the host. In host mode set to the address of the device to communicate with
#define USB_ADDR_ENDP_ADDRESS_Pos     0
#define USB_ADDR_ENDP_ADDRESS_Msk     0x0000007f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: ADDR_ENDP1 - ADDR_ENDP15 registers
// Interrupt endpoint 1 - 15. Only valid for HOST mode

#define USB_ADDR_ENDP_INT_INTEP_PREAMBLE    _BIT(26)    // Interrupt EP requires preamble (is a low speed device on a full speed hub)
#define USB_ADDR_ENDP_INT_INTEP_DIR         _BIT(25)    // Direction of the interrupt endpoint. In=0, Out=1

// Endpoint number of the interrupt endpoint
#define USB_ADDR_ENDP_INT_ENDPOINT_Pos     16
#define USB_ADDR_ENDP_INT_ENDPOINT_Msk     0x000f0000

// Device address
#define USB_ADDR_ENDP_INT_ADDRESS_Pos     0
#define USB_ADDR_ENDP_INT_ADDRESS_Msk     0x0000007f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: MAIN_CTRL register
// Main control register

#define USB_MAIN_CTRL_SIM_TIMING       _BIT(31)    // Reduced timings for simulation
#define USB_MAIN_CTRL_HOST_NDEVICE     _BIT( 1)    // Device mode = 0, Host mode = 1
#define USB_MAIN_CTRL_CONTROLLER_EN    _BIT( 0)    // Enable controller

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: SOF_WR register
// Set the SOF (Start of Frame) frame number in the host controller. The SOF packet is sent every 1ms and the host will increment the frame number by 1 each time

#define USB_SOF_WR_COUNT_Pos     0
#define USB_SOF_WR_COUNT_Msk     0x000007ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: SOF_RD register
// Read the last SOF (Start of Frame) frame number seen. In device mode the last SOF received from the host. In host mode the last SOF sent by the host

#define USB_SOF_RD_COUNT_Pos     0
#define USB_SOF_RD_COUNT_Msk     0x000007ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: SIE_CTRL register
// SIE control register

#define USB_SIE_CTRL_EP0_INT_STALL     _BIT(31)    // Device: Set bit in EP_STATUS_STALL_NAK when EP0 sends a STALL
#define USB_SIE_CTRL_EP0_DOUBLE_BUF    _BIT(30)    // Device: EP0 single buffered = 0, double buffered = 1
#define USB_SIE_CTRL_EP0_INT_1BUF      _BIT(29)    // Device: Set bit in BUFF_STATUS for every buffer completed on EP0
#define USB_SIE_CTRL_EP0_INT_2BUF      _BIT(28)    // Device: Set bit in BUFF_STATUS for every 2 buffers completed on EP0
#define USB_SIE_CTRL_EP0_INT_NAK       _BIT(27)    // Device: Set bit in EP_STATUS_STALL_NAK when EP0 sends a NAK
#define USB_SIE_CTRL_DIRECT_EN         _BIT(26)    // Direct bus drive enable
#define USB_SIE_CTRL_DIRECT_DP         _BIT(25)    // Direct control of DP
#define USB_SIE_CTRL_DIRECT_DM         _BIT(24)    // Direct control of DM
#define USB_SIE_CTRL_TRANSCEIVER_PD    _BIT(18)    // Power down bus transceiver
#define USB_SIE_CTRL_RPU_OPT           _BIT(17)    // Device: Pull-up strength (0=1K2, 1=2k3)
#define USB_SIE_CTRL_PULLUP_EN         _BIT(16)    // Device: Enable pull up resistor
#define USB_SIE_CTRL_PULLDOWN_EN       _BIT(15)    // Host: Enable pull down resistors
#define USB_SIE_CTRL_RESET_BUS         _BIT(13)    // Host: Reset bus
#define USB_SIE_CTRL_RESUME            _BIT(12)    // Device: Remote wakeup. Device can initiate its own resume after suspend
#define USB_SIE_CTRL_VBUS_EN           _BIT(11)    // Host: Enable VBUS
#define USB_SIE_CTRL_KEEP_ALIVE_EN     _BIT(10)    // Host: Enable keep alive packet (for low speed bus)
#define USB_SIE_CTRL_SOF_EN            _BIT( 9)    // Host: Enable SOF generation (for full speed bus)
#define USB_SIE_CTRL_SOF_SYNC          _BIT( 8)    // Host: Delay packet(s) until after SOF
#define USB_SIE_CTRL_PREAMBLE_EN       _BIT( 6)    // Host: Preable enable for LS device on FS hub
#define USB_SIE_CTRL_STOP_TRANS        _BIT( 4)    // Host: Stop transaction
#define USB_SIE_CTRL_RECEIVE_DATA      _BIT( 3)    // Host: Receive transaction (IN to host)
#define USB_SIE_CTRL_SEND_DATA         _BIT( 2)    // Host: Send transaction (OUT from host)
#define USB_SIE_CTRL_SEND_SETUP        _BIT( 1)    // Host: Send Setup packet
#define USB_SIE_CTRL_START_TRANS       _BIT( 0)    // Host: Start transaction

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: SIE_STATUS register
// SIE status register
// the read-write bits are cleared by writing 1

#define USB_SIE_STATUS_DATA_SEQ_ERROR     _BIT(31)    // Data Sequence Error. Raised by the device on a SETUP followed by DATA1, or a DATA0/DATA1 mismatch with the expected PID. Write 1 to clear
#define USB_SIE_STATUS_ACK_REC            _BIT(30)    // ACK received. Raised by both host and device
#define USB_SIE_STATUS_STALL_REC          _BIT(29)    // Host: STALL received
#define USB_SIE_STATUS_NAK_REC            _BIT(28)    // Host: NAK received
#define USB_SIE_STATUS_RX_TIMEOUT         _BIT(27)    // RX timeout is raised by both the host and device if an ACK is not received in the maximum time specified by the USB spec
#define USB_SIE_STATUS_RX_OVERFLOW        _BIT(26)    // RX overflow is raised by the Serial RX engine if the incoming data is too fast
#define USB_SIE_STATUS_BIT_STUFF_ERROR    _BIT(25)    // Bit Stuff Error. Raised by the Serial RX engine
#define USB_SIE_STATUS_CRC_ERROR          _BIT(24)    // CRC Error. Raised by the Serial RX engine
#define USB_SIE_STATUS_BUS_RESET          _BIT(19)    // Device: bus reset received
#define USB_SIE_STATUS_TRANS_COMPLETE     _BIT(18)    // Transaction complete. Device: an IN or OUT packet is sent with LAST_BUFF set. Host: see datasheet SIE_STATUS for the list of conditions
#define USB_SIE_STATUS_SETUP_REC          _BIT(17)    // Device: Setup packet received
#define USB_SIE_STATUS_CONNECTED          _BIT(16)    // Device: connected
#define USB_SIE_STATUS_RESUME             _BIT(11)    // Host: Device has initiated a remote resume. Device: host has initiated a resume
#define USB_SIE_STATUS_VBUS_OVER_CURR     _BIT(10)    // VBUS over current detected
#define USB_SIE_STATUS_SUSPENDED          _BIT( 4)    // Bus in suspended state. Valid for device and host. Host and device will go into suspend if neither Keep Alive / SOF frames are enabled

// USB bus line state
#define USB_SIE_STATUS_LINE_STATE_Pos     2
#define USB_SIE_STATUS_LINE_STATE_Msk     0x0000000c

#define USB_SIE_STATUS_VBUS_DETECTED    _BIT( 0)    // Device: VBUS Detected

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// Host: device speed. Write 1s to clear
#define USB_SIE_STATUS_SPEED_Pos                    8
#define USB_SIE_STATUS_SPEED_Msk                    0x00000300
#define USB_SIE_STATUS_SPEED_Val_DISCONNECTED       (0x0 << USB_SIE_STATUS_SPEED_Pos)
#define USB_SIE_STATUS_SPEED_Val_LS                 (0x1 << USB_SIE_STATUS_SPEED_Pos)
#define USB_SIE_STATUS_SPEED_Val_FS                 (0x2 << USB_SIE_STATUS_SPEED_Pos)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: INT_EP_CTRL register
// interrupt endpoint control register

// Host: Enable interrupt endpoint 1 -> 15
#define USB_INT_EP_CTRL_INT_EP_ACTIVE_Pos     1
#define USB_INT_EP_CTRL_INT_EP_ACTIVE_Msk     0x0000fffe

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: BUFF_STATUS, BUFF_CPU_SHOULD_HANDLE, EP_ABORT, EP_ABORT_DONE, EP_STALL_ARM and EP_STATUS_STALL_NAK registers
// one bit per endpoint and direction: bit 2n → EPn IN, bit 2n+1 → EPn OUT (EP_STALL_ARM only has the EP0 bits)
// BUFF_CPU_SHOULD_HANDLE: 0 → buffer 0, 1 → buffer 1

#define USB_EP_IN(ep)       _BIT(2 * (ep))          // IN bit of endpoint ep (0 - 15)
#define USB_EP_OUT(ep)      _BIT(2 * (ep) + 1)      // OUT bit of endpoint ep (0 - 15)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: NAK_POLL register
// Used by the host controller. Sets the wait time in microseconds before trying again if the device replies with a NAK

// NAK polling interval for a full speed device
#define USB_NAK_POLL_DELAY_FS_Pos     16
#define USB_NAK_POLL_DELAY_FS_Msk     0x03ff0000

// NAK polling interval for a low speed device
#define USB_NAK_POLL_DELAY_LS_Pos     0
#define USB_NAK_POLL_DELAY_LS_Msk     0x000003ff

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: USB_MUXING register
// Where to connect the USB controller. Should be to_phy by default
// the fields are not described in the datasheet, its device mode example sets TO_PHY | SOFTCON

#define USB_USB_MUXING_SOFTCON           _BIT(3)
#define USB_USB_MUXING_TO_DIGITAL_PAD    _BIT(2)    // connect the controller to the GPIO digital pads
#define USB_USB_MUXING_TO_EXTPHY         _BIT(1)    // connect the controller to an external PHY
#define USB_USB_MUXING_TO_PHY            _BIT(0)    // connect the controller to the internal USB PHY

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: USB_PWR register
// Overrides for the power signals in the event that the VBUS signals are not hooked up to GPIO

#define USB_USB_PWR_OVERCURR_DETECT_EN         _BIT(5)    // Enable the OVERCURR_DETECT override
#define USB_USB_PWR_OVERCURR_DETECT            _BIT(4)    // Overcurrent detect override value
#define USB_USB_PWR_VBUS_DETECT_OVERRIDE_EN    _BIT(3)    // Enable the VBUS_DETECT override
#define USB_USB_PWR_VBUS_DETECT                _BIT(2)    // VBUS detect override value. VBUS_DETECT | VBUS_DETECT_OVERRIDE_EN forces the device to see VBUS when it is not wired to a GPIO
#define USB_USB_PWR_VBUS_EN_OVERRIDE_EN        _BIT(1)    // Enable the VBUS_EN override
#define USB_USB_PWR_VBUS_EN                    _BIT(0)    // VBUS enable override value

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: USBPHY_DIRECT register
// This register allows for direct control of the USB phy. Use in conjunction with usbphy_direct_override register to enable each override bit

#define USB_USBPHY_DIRECT_DM_OVV             _BIT(22)    // DM over voltage
#define USB_USBPHY_DIRECT_DP_OVV             _BIT(21)    // DP over voltage
#define USB_USBPHY_DIRECT_DM_OVCN            _BIT(20)    // DM overcurrent
#define USB_USBPHY_DIRECT_DP_OVCN            _BIT(19)    // DP overcurrent
#define USB_USBPHY_DIRECT_RX_DM              _BIT(18)    // DPM pin state
#define USB_USBPHY_DIRECT_RX_DP              _BIT(17)    // DPP pin state
#define USB_USBPHY_DIRECT_RX_DD              _BIT(16)    // Differential RX
#define USB_USBPHY_DIRECT_TX_DIFFMODE        _BIT(15)    // TX_DIFFMODE=0: Single ended mode TX_DIFFMODE=1: Differential drive mode (TX_DM, TX_DM_OE ignored)
#define USB_USBPHY_DIRECT_TX_FSSLEW          _BIT(14)    // TX_FSSLEW=0: Low speed slew rate TX_FSSLEW=1: Full speed slew rate
#define USB_USBPHY_DIRECT_TX_PD              _BIT(13)    // TX power down override (if override enable is set). 1 = powered down
#define USB_USBPHY_DIRECT_RX_PD              _BIT(12)    // RX power down override (if override enable is set). 1 = powered down
#define USB_USBPHY_DIRECT_TX_DM              _BIT(11)    // Output data. TX_DIFFMODE=1, Ignored TX_DIFFMODE=0, Drives DPM only. TX_DM_OE=1 to enable drive. DPM=TX_DM
#define USB_USBPHY_DIRECT_TX_DP              _BIT(10)    // Output data
#define USB_USBPHY_DIRECT_TX_DM_OE           _BIT( 9)    // Output enable. If TX_DIFFMODE=1, Ignored. If TX_DIFFMODE=0, OE for DPM only. 0 - DPM in Hi-Z state; 1 - DPM driving
#define USB_USBPHY_DIRECT_TX_DP_OE           _BIT( 8)    // Output enable
#define USB_USBPHY_DIRECT_DM_PULLDN_EN       _BIT( 6)    // DM pull down enable
#define USB_USBPHY_DIRECT_DM_PULLUP_EN       _BIT( 5)    // DM pull up enable
#define USB_USBPHY_DIRECT_DM_PULLUP_HISEL    _BIT( 4)    // Enable the second DM pull up resistor. 0 - Pull = Rpu2; 1 - Pull = Rpu1 + Rpu2
#define USB_USBPHY_DIRECT_DP_PULLDN_EN       _BIT( 2)    // DP pull down enable
#define USB_USBPHY_DIRECT_DP_PULLUP_EN       _BIT( 1)    // DP pull up enable
#define USB_USBPHY_DIRECT_DP_PULLUP_HISEL    _BIT( 0)    // Enable the second DP pull up resistor. 0 - Pull = Rpu2; 1 - Pull = Rpu1 + Rpu2

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: USBPHY_DIRECT_OVERRIDE register
// Override enable for each control in usbphy_direct

#define USB_USBPHY_DIRECT_OVERRIDE_TX_DIFFMODE_OVERRIDE_EN        _BIT(15)
#define USB_USBPHY_DIRECT_OVERRIDE_DM_PULLUP_OVERRIDE_EN          _BIT(12)
#define USB_USBPHY_DIRECT_OVERRIDE_TX_FSSLEW_OVERRIDE_EN          _BIT(11)
#define USB_USBPHY_DIRECT_OVERRIDE_TX_PD_OVERRIDE_EN              _BIT(10)
#define USB_USBPHY_DIRECT_OVERRIDE_RX_PD_OVERRIDE_EN              _BIT( 9)
#define USB_USBPHY_DIRECT_OVERRIDE_TX_DM_OVERRIDE_EN              _BIT( 8)
#define USB_USBPHY_DIRECT_OVERRIDE_TX_DP_OVERRIDE_EN              _BIT( 7)
#define USB_USBPHY_DIRECT_OVERRIDE_TX_DM_OE_OVERRIDE_EN           _BIT( 6)
#define USB_USBPHY_DIRECT_OVERRIDE_TX_DP_OE_OVERRIDE_EN           _BIT( 5)
#define USB_USBPHY_DIRECT_OVERRIDE_DM_PULLDN_EN_OVERRIDE_EN       _BIT( 4)
#define USB_USBPHY_DIRECT_OVERRIDE_DP_PULLDN_EN_OVERRIDE_EN       _BIT( 3)
#define USB_USBPHY_DIRECT_OVERRIDE_DP_PULLUP_EN_OVERRIDE_EN       _BIT( 2)
#define USB_USBPHY_DIRECT_OVERRIDE_DM_PULLUP_HISEL_OVERRIDE_EN    _BIT( 1)
#define USB_USBPHY_DIRECT_OVERRIDE_DP_PULLUP_HISEL_OVERRIDE_EN    _BIT( 0)

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: USBPHY_TRIM register
// Used to adjust trim values of USB phy pull down resistors

// Value to drive to USB PHY DM pulldown resistor trim control Experimental data suggests that the reset value will work, but this register allows adjustment if required
#define USB_USBPHY_TRIM_DM_PULLDN_TRIM_Pos     8
#define USB_USBPHY_TRIM_DM_PULLDN_TRIM_Msk     0x00001f00

// Value to drive to USB PHY DP pulldown resistor trim control Experimental data suggests that the reset value will work, but this register allows adjustment if required
#define USB_USBPHY_TRIM_DP_PULLDN_TRIM_Pos     0
#define USB_USBPHY_TRIM_DP_PULLDN_TRIM_Msk     0x0000001f

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

// USB: INTR, INTE, INTF and INTS registers

#define USB_INT_EP_STALL_NAK            _BIT(19)    // Raised when any bit in EP_STATUS_STALL_NAK is set. Clear by clearing all bits in EP_STATUS_STALL_NAK
#define USB_INT_ABORT_DONE              _BIT(18)    // Raised when any bit in ABORT_DONE is set. Clear by clearing all bits in ABORT_DONE
#define USB_INT_DEV_SOF                 _BIT(17)    // Set every time the device receives a SOF (Start of Frame) packet. Cleared by reading SOF_RD
#define USB_INT_SETUP_REQ               _BIT(16)    // Device. Source: SIE_STATUS.SETUP_REC
#define USB_INT_DEV_RESUME_FROM_HOST    _BIT(15)    // Set when the device receives a resume from the host. Cleared by writing to SIE_STATUS.RESUME
#define USB_INT_DEV_SUSPEND             _BIT(14)    // Set when the device suspend state changes. Cleared by writing to SIE_STATUS.SUSPENDED
#define USB_INT_DEV_CONN_DIS            _BIT(13)    // Set when the device connection state changes. Cleared by writing to SIE_STATUS.CONNECTED
#define USB_INT_BUS_RESET               _BIT(12)    // Source: SIE_STATUS.BUS_RESET
#define USB_INT_VBUS_DETECT             _BIT(11)    // Source: SIE_STATUS.VBUS_DETECTED
#define USB_INT_STALL                   _BIT(10)    // Source: SIE_STATUS.STALL_REC
#define USB_INT_ERROR_CRC               _BIT( 9)    // Source: SIE_STATUS.CRC_ERROR
#define USB_INT_ERROR_BIT_STUFF         _BIT( 8)    // Source: SIE_STATUS.BIT_STUFF_ERROR
#define USB_INT_ERROR_RX_OVERFLOW       _BIT( 7)    // Source: SIE_STATUS.RX_OVERFLOW
#define USB_INT_ERROR_RX_TIMEOUT        _BIT( 6)    // Source: SIE_STATUS.RX_TIMEOUT
#define USB_INT_ERROR_DATA_SEQ          _BIT( 5)    // Source: SIE_STATUS.DATA_SEQ_ERROR
#define USB_INT_BUFF_STATUS             _BIT( 4)    // Raised when any bit in BUFF_STATUS is set. Clear by clearing all bits in BUFF_STATUS
#define USB_INT_TRANS_COMPLETE          _BIT( 3)    // Raised every time SIE_STATUS.TRANS_COMPLETE is set. Clear by writing to this bit
#define USB_INT_HOST_SOF                _BIT( 2)    // Host: raised every time the host sends a SOF (Start of Frame). Cleared by reading SOF_RD
#define USB_INT_HOST_RESUME             _BIT( 1)    // Host: raised when a device wakes up the host. Cleared by writing to SIE_STATUS.RESUME
#define USB_INT_HOST_CONN_DIS           _BIT( 0)    // Host: raised when a device is connected or disconnected (i.e. when SIE_STATUS.SPEED changes). Cleared by writing to SIE_STATUS.SPEED

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _REG_USB_H_ */
