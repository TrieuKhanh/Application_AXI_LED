/******************************************************************************
 *
 * This application configures UART 16550 to baud rate 9600.
 * PS7 UART (Zynq) is not initialized by this application, since
 * bootrom/bsp configures it to baud rate 115200
 *
 * ------------------------------------------------
 * | UART TYPE   BAUD RATE                        |
 * ------------------------------------------------
 *   uartns550   9600
 *   uartlite    Configurable only in HW design
 *   ps7_uart    115200 (configured by bootrom/bsp)
 */
#include <stdio.h>
#include "platform.h"
#include "xil_printf.h"
#include "xil_io.h"
#include "sleep.h"

// Match this to the Offset Address in Vivado's Address Editor
#define LED_AXI_BASEADDR 0x43C00000


int main() {
    init_platform();
    print("--- Arty Z7-10 AXI4-Lite LED Demo ---\n\r");

    u32 counter = 0;
    u32 readback = 0;

    while (1) {
        // AXI4-Lite Write Transaction to slv_reg0 (Offset 0x00)
        Xil_Out32(LED_AXI_BASEADDR + 0x00, counter & 0x0F);

        // AXI4-Lite Read Transaction from slv_reg0 to verify bus integrity
        readback = Xil_In32(LED_AXI_BASEADDR + 0x00);

        xil_printf("AXI Write: 0x%X | AXI Readback: 0x%X\n\r", counter & 0x0F, readback & 0x0F);

        counter++;
        usleep(500000); // 500 ms delay
    }

    cleanup_platform();
    return 0;
}