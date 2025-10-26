#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"

//includes from this project itself
#include "pzem-004t_modbus-rtu.h"

// UART defines - This uart is used for collecting the data from PZEM-004T module.
// uart1 is used, The uart0 is the stdout UART by default in PICO/PICO2/PICO2W Boards.
#define UART_ID uart1
#define BAUD_RATE 115200

// Assign pins 4 and 5 for UART1, Pins can be changed
#define UART_TX_PIN 4
#define UART_RX_PIN 5

//This structure holds the electrical parameters measured by the PZEM-004T
pzem004t_data_t pzem_data;

int main()
{
    stdio_init_all();

    //----- This code only for debuggibg purpose --------------
    //Wait till any character is received over the UART/USB UART
    printf("Send any char to start the PICO over UART/ USB UART...\n");
    int cmd_char;
    while (true) {
        
        printf(".");
        cmd_char = getchar_timeout_us(500000);  // Wait for a character to be available in the USB serial input
        if (cmd_char != PICO_ERROR_TIMEOUT) {   // If a character was received (not PICO_ERROR_TIMEOUT)
            break; // Break the loop to proceed with other code
        }
    }
    printf("\nPico2W Starting...\n");
    //----- Waiting over --------------

    //Step 1 : Initialise the uart as per the PZEM-004T baud rate & data format.
    bool test = false;

    test = pzem004t_init(UART_ID, UART_TX_PIN, UART_RX_PIN, false);
    if(test == true){
        printf("Pzem-004Tv4 initialised.\n");
    } else{
        printf("*** - Pzem-004Tv4 initialization failed!!!\n");
    }
    //sleep_ms(50ms)

    //Step 2 : As Modbus protocol is being used, address must be set for the PZEM-004T
    uint16_t pzem_slave_addr = 0x01;    //This address can changed.
    
    test = pzem004t_set_slave_addr(pzem_slave_addr);
    if(test == true){
        printf("Pzem-004Tv4 modbus slave address set.\n");
    } else{
        printf("*** - Pzem-004Tv4 set address failed!!!\n");
    }
    //sleep_ms(50)

    //Step 3 : Now get the values of electrical parameters,
    //         i.e. Read the corosponding registers in PZEM-004T.
    printf("PICO2W now reading electrical parameters from PZEM-004Tv4...\n");

    while (true) {

        //The values are captured in structure pzem_data
        test = pzem004t_read_data(pzem_slave_addr, &pzem_data);

        //Print the values read.
        if(test == true){
            //printf("Pzem-0004T V4 : data read successfully!!!\n");
            float value;
            value = (float)pzem_data.voltage / 10.0f; 
            printf("V=%.1fV, ", value);
            value = (float)pzem_data.current / 1000.0f;
            printf("I= %.3fA, ", value);
            value = (float)pzem_data.power_factor / 100.0f;
            printf("PF=%.2f, ", value);
            value = (float)pzem_data.power / 10.0f;
            printf("W= %.1fW, ", value);
            value = (float)pzem_data.energy / 1000.0f;
            printf("kWh= %.3fkWh, ", value);
            value = (float)pzem_data.frequency / 10.0f;
            printf("F= %.1fHz, ", value);
            printf("Alarm= %d\n", pzem_data.alarm_status);
            //char temp[10];
            //sprintf(temp, pzem_data->frequency, temp, 10); // Convert to decimal string
            //printf("Freq : %s\n", temp);
        } else{
            printf("*** - Pzem-004Tv4 : data read failed!!!\n");
        }
       
        // Delay before next attempt to read PZEM-004tv4. Only for testing purpose
        sleep_ms(1000);
    }
}
