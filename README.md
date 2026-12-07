# TM4C-dev

## PuTTY-to-FPGA verification flow

The TM4C UART0 receives one line from PuTTY. The FSM blinks white while
buffering the line, then blinks blue while forwarding the text and CRLF to
the FPGA over UART1. It checks that the FPGA returns the same text with the
first letter of each space- or tab-separated word capitalized. A verified
reply is indicated in green and sent to PuTTY; a failed check or missing FPGA
response is indicated in red and reported to PuTTY. The FSM accepts up to 256
characters per line and waits up to four seconds for the FPGA response.

## MCU-only UART test

To test the TM4C without the FPGA, add `MCU_UART_TEST` to the Keil target's
C/C++ preprocessor defines, then rebuild and download. This mode initializes
UART0 only. Type a line in PuTTY and press Enter; the MCU returns the captured
line with `MCU UART0 PASS`. The white LED indicates the test is ready, green
indicates a line was received, and red reports a line longer than 256
characters. Remove the define to restore the FPGA verification FSM.

Configure PuTTy
<img width="902" height="842" alt="image" src="https://github.com/user-attachments/assets/fbb24ae4-d125-4bbd-957a-0ebb5fe0329e" />


Test on serial
<img width="1312" height="772" alt="image" src="https://github.com/user-attachments/assets/b360e7a6-c289-47e8-b9f8-3b4259031f79" />
