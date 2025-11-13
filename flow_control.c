#include "tool_events.h"
#include "flow_control.h"
#include "CAN_data_handle.h"


uint8_t can_ack[8] = {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t sd_data[8], can_rx_sd_byte;
uint16_t sd_data_percentage[3];
uint16_t bms_set_datetime[7];
uint16_t bms_set_id[7];
char timeout_msg[] = "XX+XXXX\r\n", gui_ack[10] = "XX+XXXX\r\n", AT_error[] = "XX+XXXX\r\n";
uint8_t  can_tx_conf[30], can_tx[8];
uint8_t can_sft_rst[4] = {0x00, 0xFF, 0x01, 0x00};
uint8_t can_config_req[4] = {0x00, 0x01, 0x00, 0x00};
uint8_t can_timeOut[8] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
bool timeout2 = false, timeout0= false;
uint8_t waiting_for_correct_msg = 0;
 char transmit1[150], transmit2[150], transmit3[150], transmit4[80], transmit5[300], transmit6[150], transmit7[150]; 
void TMR2_DefaultInterruptHandler(void) {

    timeout2 = true;

}
void TMR0_DefaultInterruptHandler(void){
    
    timeout0 = true;
}

void B2G_config_data_flow() {
    bool timeout_happened = false;

    /********pack and send first data********/
    can_tx[0] = 0x01;
    can_tx[1] = can_tx_conf[0];
    can_tx[2] = can_tx_conf[1];
    can_tx[3] = can_tx_conf[2];
    can_tx[4] = can_tx_conf[3];
    can_tx[5] = can_tx_conf[4];
    can_tx[6] = can_tx_conf[5];
    can_tx[7] = can_tx_conf[6];
    canTransmit(0xXXXXXXX, 8U, can_tx);
    /*******wait for ok from BMS*/
    waiting_for_correct_msg = 0;
    for (uint8_t dan=0; dan<10; dan++){
        timeout_happened = waitForNextCANMsg();
        if (timeout_happened == true){
            return;
        }
        else if ((status8 == true) && (can_data8[0] == 0x01)){
            break;
        }
        else{
            if (waiting_for_correct_msg == 9){
                uart_transmit(timeout_msg);
                canTransmit(0xXXXXXXX, 8U, can_timeOut);
                return;
            }
            else{
                waiting_for_correct_msg++;
            }
        }
    }
    /********************************/

    /**********pack and send second data***/
    can_tx[0] = 0x02;
    can_tx[1] = can_tx_conf[7];
    can_tx[2] = can_tx_conf[8];
    can_tx[3] = can_tx_conf[9];
    can_tx[4] = can_tx_conf[10];
    can_tx[5] = can_tx_conf[11];
    can_tx[6] = can_tx_conf[12];
    can_tx[7] = can_tx_conf[13];
    canTransmit(0xXXXXXXX, 8U, can_tx);
    status8 = false;
    can_rx_receive_flag = false;
    /*****wait for OK *******/
    waiting_for_correct_msg = 0;
    for (uint8_t dan=0; dan<10; dan++){
        timeout_happened = waitForNextCANMsg();
        if (timeout_happened == true){
            return;
        }
        else if ((status8 == true) && (can_data8[0] == 0x01)){
            break;
        }
        else{
            if (waiting_for_correct_msg == 9){
                uart_transmit(timeout_msg);
                canTransmit(0xXXXXXXX, 8U, can_timeOut);
                return;
            }
            else{
                waiting_for_correct_msg++;
            }
        }
    }
    /***************************/
   
    /**********pack and send third data***/
    can_tx[0] = 0x03;
    can_tx[1] = can_tx_conf[14];
    can_tx[2] = can_tx_conf[15];
    can_tx[3] = can_tx_conf[16];
    can_tx[4] = can_tx_conf[17];
    can_tx[5] = can_tx_conf[18];
    can_tx[6] = can_tx_conf[19];
    can_tx[7] = can_tx_conf[20];
    canTransmit(0xXXXXXXX, 8U, can_tx);
    status8 = false;
    can_rx_receive_flag = false;
    /******wait for OK ********/
    waiting_for_correct_msg = 0;
    for (uint8_t dan=0; dan<10; dan++){
        timeout_happened = waitForNextCANMsg();
        if (timeout_happened == true){
            return;
        }
        else if ((status8 == true) && (can_data8[0] == 0x01)){
            break;
        }
        else{
            if (waiting_for_correct_msg == 9){
                uart_transmit(timeout_msg);
                canTransmit(0xXXXXXXX, 8U, can_timeOut);
                return;
            }
            else{
                waiting_for_correct_msg++;
            }
        }
    }
    /********************************/
   
    /*****pack and send fourth data***/
    can_tx[0] = 0x04;
    can_tx[1] = can_tx_conf[21];
    can_tx[2] = can_tx_conf[22];
    can_tx[3] = can_tx_conf[23];
    can_tx[4] = can_tx_conf[24];
    can_tx[5] = can_tx_conf[25];
    can_tx[6] = can_tx_conf[26];
    can_tx[7] = can_tx_conf[27];
    canTransmit(0xXXXXXXX, 8U, can_tx);
    status8 = false;
    can_rx_receive_flag = false;
    
    /******wait for ok ********/
   waiting_for_correct_msg = 0;
    for (uint8_t dan=0; dan<10; dan++){
        timeout_happened = waitForNextCANMsg();
        if (timeout_happened == true){
            return;
        }
        else if ((status8 == true) && (can_data8[0] == 0x01)){
            break;
        }
        else{
            if (waiting_for_correct_msg == 9){
                uart_transmit(timeout_msg);
                canTransmit(0xXXXXXXX, 8U, can_timeOut);
                return;
            }
            else{
                waiting_for_correct_msg++;
            }
        }
    }
   /********************************/
   /*****pack and send fourth data***/
    can_tx[0] = 0x05;
    can_tx[1] = can_tx_conf[28];
    can_tx[2] = 0x00;
    can_tx[3] = 0x00;
    can_tx[4] = 0x00;
    can_tx[5] = 0x00;
    can_tx[6] = 0x00;
    can_tx[7] = 0x00;
    canTransmit(0xXXXXXXX, 8U, can_tx);
    status8 = false;
    can_rx_receive_flag = false;
    
    /******wait for ok ********/
   waiting_for_correct_msg = 0;
    for (uint8_t dan=0; dan<10; dan++){
        timeout_happened = waitForNextCANMsg();
        if (timeout_happened == true){
            return;
        }
        else if ((status8 == true) && (can_data8[0] == 0x01)){
            break;
        }
        else{
            if (waiting_for_correct_msg == 9){
                uart_transmit(timeout_msg);
                canTransmit(0xXXXXXXX, 8U, can_timeOut);
                return;
            }
            else{
                waiting_for_correct_msg++;
            }
        }
    }
   /********************************/
    
    /********All params sent, acknwoledge GUI****/
    uart_transmit(gui_ack);
    status8 = false;
    can_rx_receive_flag = false;


}


bool waitForNextCANMsg() {
    can_rx_receive_flag = false;
    timeout2 = false;
    TMR2_Start();
    do {

        if (timeout2 == true) {
            uart_transmit(timeout_msg);
            canTransmit(0xXXXXXXX, 8U, can_timeOut);
            timeout2 = false;
            return true;

        }

    } while (can_rx_receive_flag != true);
    TMR2_Stop();
    return false;

}
void waitForNextGUIMsg(){
    rx_receive_complete = false;
    timeout0 = false;
    TMR0_StartTimer();
    do{
        
        if (timeout0 == true) {
            uart_transmit(timeout_msg);
            canTransmit(0xXXXXXXX, 8U, can_timeOut);
            timeout0 = false;
            break;

        }
        
        
        
    }while(rx_receive_complete != true);
     TMR0_StopTimer();
    
}

void bms_data_req_flow(){
//    bool timeout_happened = false;   
//    waiting_for_correct_msg = 0;
//    for (uint8_t dan=0; dan<10; dan++){
//        timeout_happened = waitForNextCANMsg();
//        if (status11 == true){
//            if (can_data11[0] == 0x00){
//                can_rx_sd[0] = can_data10[1];
//                can_rx_sd[1] = can_data10[2];
//                sprintf(transmit7, "SD_INFO%u,%uSD_INFO\r\n", can_rx_sd[0], can_rx_sd[1]);
//                uart_transmit(transmit7);
//            }
//            break;
//        }
//        else{
//            if (timeout_happened){
//                return;
//            }
//            else if (waiting_for_correct_msg == 9){
//                uart_transmit(timeout_msg);
//                canTransmit(0xXXXXXXX, 8U, can_timeOut);
//                return;
//            }
//            else{
//                waiting_for_correct_msg++;
//            }
//        }
//    }
    return;
}

void sd_data_info_req_flow(){
    bool timeout_happened = false;   
    waiting_for_correct_msg = 0;
    for (uint8_t dan=0; dan<10; dan++){
        timeout_happened = waitForNextCANMsg();
        if (status10 == true){
            if (can_data10[0] == 0x00){
                can_rx_sd[0] = can_data10[1];
                can_rx_sd[1] = can_data10[2];
                sprintf(transmit7, "SD_INFO%u,%uSD_INFO\r\n", can_rx_sd[0], can_rx_sd[1]);
                uart_transmit(transmit7);
            }
            break;
        }
        else{
            if (timeout_happened){
                return;
            }
            else if (waiting_for_correct_msg == 9){
                uart_transmit(timeout_msg);
                canTransmit(0xXXXXXXX, 8U, can_timeOut);
                return;
            }
            else{
                waiting_for_correct_msg++;
            }
        }
    }
    return;
}

void sd_data_flow() {
    uint16_t daniel,i;
    sprintf(transmit5, "XXXXXX%u,%u,%u,%u,%u,%u,%u,%XXXXXXXX\r\n",can_rx_sd[0], can_rx_sd[1], can_rx_sd[2], can_rx_sd[3], can_rx_sd[4], can_rx_sd[5],can_rx_sd[6]);
    for(daniel = 0;daniel<1000;daniel++){
        for (i = 0; i < strlen(transmit5); i++) {
            UART2_Write(transmit5[i]);
        }
    }
}
