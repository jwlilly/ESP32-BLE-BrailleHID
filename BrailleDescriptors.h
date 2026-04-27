#ifndef BRAILLEDESCRIPTORS_H
#define BRAILLEDESCRIPTORS_H

#include <HIDTypes.h>

#define BRAILLE_REPORT_ID 0x40


// The report map describes the HID device (a braille display in this case) and
// the messages (reports in HID terms) sent and received.
static const uint8_t _brailleHIDReportDescriptor[] = {
  0x05, 0x41,        // Usage Page (Braille Display)
  0x09, 0x01,        // Usage (Braille Display)
  0xA1, 0x01,        // Collection (Application)
  REPORT_ID(1), BRAILLE_REPORT_ID,
  
  // OUTPUT REPORT (Host to Device)
  0x09, 0x02,        // Usage (Braille Row)
  0xA1, 0x02,        // Collection (Logical)

      0x09, 0x03,        // Usage (8 Dot Braille Cell)
      0x15, 0x00,        // Logical Minimum (0)
      0x26, 0xFF, 0x00,  // Logical Maximum (255)
      0x75, 0x08,        // Report Size (8 bits per cell) for 8 Dot
      0x95, 0x28,        // Report Count (40 cells)
      0x91, 0x02,        // Output (Data, Var, Abs)

  0xC0,              // End Collection (Logical)

  // INPUT REPORT (Device to Host)
  0x1A, 0x01, 0x02,  // Usage Minimum (Braille Keyboard Dot 1)
  0x2A, 0x08, 0x02,  // Usage Maximum (Braille Keyboard Dot 8)
  0x15, 0x00,        // Logical Minimum (0)
  0x25, 0x01,        // Logical Maximum (1)
  0x75, 0x01,        // Report Size (1)
  0x95, 0x08,        // Report Count (8)
  0x81, 0x02,        // Input (Data,Var,Abs)

  0x0A, 0x09, 0x02,  // Usage (Braille Keyboard Space)
  0x0A, 0x10, 0x02,  // Usage (Braille Joystick Center)
  0x0A, 0x11, 0x02,  // Usage (Braille Joystick Up)
  0x0A, 0x12, 0x02,  // Usage (Braille Joystick Down)
  0x0A, 0x13, 0x02,  // Usage (Braille Joystick Left)
  0x0A, 0x14, 0x02,  // Usage (Braille Joystick Right)
  0x75, 0x01,        // Report Size (1)
  0x95, 0x06,        // Report Count (6)
  0x81, 0x02,        // Input (Data,Var,Abs)

  0x75, 0x02,        // Report Size (2) - padding
  0x95, 0x01,        // Report Count (1)
  0x81, 0x03,        // Input (Const,Var,Abs)

0xC0               // End Collection (Application)
};


#endif // BRAILLEDESCRIPTORS_H
