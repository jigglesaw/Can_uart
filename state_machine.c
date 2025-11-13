#include "state_machine.h"
#include "UART_data_handle.h"

void comns_test();
const char test[] = "XX+XXXX\r\n";
uint8_t state;
bool handshake = false;

int current_state(){
    switch(state) {
        case GUI_disconnected:
            handshake = false;
            comns_test();
            break;
        case GUI_connected:
            OBD_event = default_event;
            command_service();
            events();
            break;
        default:
           state =  GUI_disconnected;
           break;
    }
    return 0;
}

void comns_test()
{
    if(handshake == false) {
        IO_RB0_SetLow();
        IO_RC5_SetLow();
        uart_transmit(test);
        command_service();
    }
}
