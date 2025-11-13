#include "CAN_tool_events.h"
#include "state_machine.h"
#include "flow_control.h"
#include "math.h"

uint8_t CAN_bootloader_packet_num;
uint8_t CAN_bootloader_string_array[200];
uint8_t msb, lsb;
long int start_point = 0, end_point = 0;
uint8_t can_timeOut[8] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t can_ack[8] = {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t can_done[8] = {0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t can_sft_rst[4] = {0x00, 0xFF, 0x01, 0x00};
uint8_t can_data_req[4] = {0x04, 0x0D, 0x0F, 0x63};
uint8_t canc_on[4] = {0x04, 0x0D, 0x0F, 0x68};
uint8_t canc_off[4] = {0x04, 0x0D, 0x0F, 0x69};
uint8_t Tx_baud_500[4] = {0x04, 0x0D, 0x0F, 0x64};
uint8_t Tx_baud_250[4] = {0x04, 0x0D, 0x0F, 0x65};
uint8_t Tx_baud_125[4] = {0x04, 0x0D, 0x0F, 0x66};
uint8_t CAN_ID_req[4] = {0x04, 0x0D, 0x0F, 0x67};
uint8_t can_config_req[4] = {0x00, 0x01, 0x00, 0x00};
uint16_t can_rx_conf[20], config_data[21], can_rx_sd[64];
char transmit1[150], transmit2[150], transmit3[150], transmit4[80], transmit5[300], transmit6[150], transmit7[150];
char timeout_msg[] = "AT+TIME\r\n", uart_ack[10] = "AT+DONE\r\n", AT_error[] = "AT+ERRR\r\n";
uint8_t sd_data[8], can_rx_sd_byte;
uint16_t sd_data_percentage[3];
uint16_t CAN_set_datetime[7];
uint16_t CAN_set_id[7];


void events() {
    uint8_t CAN_bootloader_data[8];
    bool timeout_happened = false;
    int m = 0, k = 0, i = 0, count = 0, j;
    enum OBD_event;
    uint32_t CAN_ID, firmware_loc;
    uint8_t firmware_ver, bootloader_ver;
    char bootloader_string[100];

    switch (OBD_event) {
        case default_event:
            IO_RB0_SetHigh();
            IO_RC5_SetLow();
            canTransmit(0x1806F4F4, 4U, can_data_req);
            __delay_ms(100);
            CAN_main_data();
            sprintf(transmit1, "XXXXXXX%u,%u,%u,%u,%u,%uXXXXXXX\r\n", err1, pv, pc, SOC, err2, err3);
            sprintf(transmit2, "XXXXXXX%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%uXXXXXXX\r\n", cv[0], cv[1], cv[2], cv[3], cv[4], cv[5], cv[6], cv[7], cv[8], cv[9], cv[10], cv[11], cv[12], cv[13], cv[14], cv[15], cv[16], cv[17], cv[18], cv[19]);            
            sprintf(transmit3, "XXXXXXX%u,%u,%u,%u,%u,%uXXXXXXX\r\n", t1, t2, t3, t4, t5, t6);
            uart_transmit(transmit1);
            uart_transmit(transmit2);
            uart_transmit(transmit3);
            break;
        case uart_baud_rate_change_event:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            count = 0;
            for (i = start_point; i < end_point; i++) {
                count++;
            }
            if (count == 9) {
                switch (command[start_point + 8]) {
                    case '1': //9600
                        uart_baud_rate = 1;
                        UART2_Initialize();
                        handshake = false;
                        state = uart_disconnected;
                        break;
                    case '2': //57600
                        uart_baud_rate = 2;
                        UART2_Initialize();
                        handshake = false;
                        state = uart_disconnected;
                        break;
                    case '3': //115200
                        uart_baud_rate = 3;
                        UART2_Initialize();
                        handshake = false;
                        state = uart_disconnected;
                        break;
                    default:
                        uart_transmit(AT_error);
                        break;
                }
            } 
            else {
                uart_transmit(AT_error);
                break;
            }
        case CAN_baud_rate_change_event:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            count = 0;
            for (i = start_point; i < end_point; i++) {
                count++;
            }
            if (count == 9) {
                switch (command[(start_point + 8)]) {
                    case '1': //125kbps
                        canTransmit(0x1806F4F4, 4U, Tx_baud_125);
                        DATAEE_WriteByte(0x00, 0x01);
                        CAN1_Initialize();
                        break;
                    case '2': //250kbps    
                        canTransmit(0x1806F4F4, 4U, Tx_baud_250);
                        DATAEE_WriteByte(0x00, 0x02);
                        CAN1_Initialize();
                        break;
                    case '3': //500kbps
                        canTransmit(0x1806F4F4, 4U, Tx_baud_500);
                        DATAEE_WriteByte(0x00, 0x03);
                        CAN1_Initialize();
                        break;
                    default:
                        uart_transmit(AT_error);
                        break;
                }
            } 
            else {
                uart_transmit(AT_error);
                break;
            }
        case sd_data_download_event:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            count = 0;
            k = 0;
            for (i = start_point; i < end_point; i++) {
                count++;
            }
            if ((count == 27) &&(command[start_point + 8] == '1')) {
                char* token = strtok(command, ",");
                char *ptr;
                while (token != NULL) {
                    sd_data[k] = strtol(token, &ptr, 10);
                    k++;
                    token = strtok(NULL, ",");
                }
                can_tx[0] = 'S';
                can_tx[1] = 'D';
                can_tx[2] = sd_data[1];
                can_tx[3] = sd_data[2];
                can_tx[4] = sd_data[3];
                can_tx[5] = sd_data[4];
                can_tx[6] = sd_data[5];
                can_tx[7] = sd_data[6];
                canTransmit(0x1806F4F4, 8U, can_tx);
                sd_data_flow();
                break;
            }
            else if ((count == 20) &&(command[start_point + 8] == '2')) {
                char* token = strtok(command, ",");
                char *ptr;
                while (token != NULL) {
                    sd_data_percentage[k] = strtol(token, &ptr, 10);
                    k++;
                    token = strtok(NULL, ",");
                }
                can_tx[0] = 'S';
                can_tx[1] = 'D';
                can_tx[2] = 0xEE;
                can_tx[3] = sd_data_percentage[1]/100;
                can_tx[4] = sd_data_percentage[1]%100;
                can_tx[5] = sd_data_percentage[2]/100;
                can_tx[6] = sd_data_percentage[2]%100;
                can_tx[7] = 0x00;
                canTransmit(0x1806F4F4, 8U, can_tx);
                sd_data_flow();
                break;
            }
            else if ((count == 9) &&(command[start_point + 8] == '3')) {
                can_tx[0] = 'S';
                can_tx[1] = 'D';
                can_tx[2] = 0xFF;
                can_tx[3] = 0xFF;
                can_tx[4] = 0x00;
                can_tx[5] = 0x00;
                can_tx[6] = 0x00;
                can_tx[7] = 0x00;
                canTransmit(0x1806F4F4, 8U, can_tx);
                sd_data_flow();
                break;
            } 
            else if ((count == 9) &&(command[start_point + 8] == '4')) {
                can_tx[0] = 0x04;
                can_tx[1] = 0x0D;
                can_tx[2] = 0x0F;
                can_tx[3] = 0x71;
                can_tx[4] = 0x00;
                can_tx[5] = 0x00;
                can_tx[6] = 0x00;
                can_tx[7] = 0x00;
                canTransmit(0x1806F4F4, 8U, can_tx);
                sd_data_info_req_flow();
                break;
            }
            else if ((count == 9) &&(command[start_point + 8] == '5')) {
                can_tx[0] = 'S';
                can_tx[1] = 'D';
                can_tx[2] = 0xFE;
                can_tx[3] = 0xFE;
                can_tx[4] = 0x00;
                can_tx[5] = 0x00;
                can_tx[6] = 0x00;
                can_tx[7] = 0x00;
                canTransmit(0x1806F4F4, 8U, can_tx);
                timeout_happened = false;
                waiting_for_correct_msg = 0;
                for (uint8_t dan=0; dan<10; dan++){
                    timeout_happened = waitForNextCANMsg();
                    if ((status8 == true) &&(can_data8[0] == 0x01)) {
                        uart_transmit(uart_ack);
                        break;
                    }
                    else{
                        if (timeout_happened){
                            break;
                        }
                        else if (waiting_for_correct_msg == 9){
                            uart_transmit(timeout_msg);
                            canTransmit(0x1806F4F6, 8U, can_timeOut);
                            break;
                        }
                        else{
                            waiting_for_correct_msg++;
                        }
                    }
                }
                status8 = false;
                can_rx_receive_flag = false;
                break;
            }
            else {
                uart_transmit(AT_error);
                break;
            }
        case CAN_software_rst_event:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            can_rx_receive_flag = false;
            count = 0;
            for (i = start_point; i < end_point; i++) {
                count++;
            }
            if (count == 9) {
                switch (command[(start_point + 8)]) {
                    case '1':
                        canTransmit(0x1806F4F5, 4U, can_sft_rst);
                        break;
                    default:
                        uart_transmit(AT_error);
                        break;
                }
                timeout_happened = false;
                waiting_for_correct_msg = 0;
                for (uint8_t dan=0; dan<10; dan++){
                    timeout_happened = waitForNextCANMsg();
                    if ((status8 == true) &&(can_data8[0] == 0x01)) {
                        uart_transmit(uart_ack);
                        break;
                    }
                    else{
                        if (timeout_happened){
                            break;
                        }
                        else if (waiting_for_correct_msg == 9){
                            uart_transmit(timeout_msg);
                            canTransmit(0x1806F4F6, 8U, can_timeOut);
                            break;
                        }
                        else{
                            waiting_for_correct_msg++;
                        }
                    }
                }
                status8 = false;
                can_rx_receive_flag = false;
                break;
            } 
            else {
                uart_transmit(AT_error);
                break;
            }
        case CAN_get_config_event:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            if (command[start_point + 8] == '2') {
                canTransmit(0x1806F4F5, 4U, can_config_req);
                TMR2_Start();
                timeout2 = false;
                do {
                    if (timeout2 == true) {
                        uart_transmit(timeout_msg);
                        canTransmit(0x1806F4F6, 8U, can_timeOut);
                        timeout2 = false;
                        TMR2_Stop();
                        break;
                    }
                } while (status9 != true);
                if (status9 == true) {
label:
                    switch (can_data9[0]) {
                        case 0x01:
                            can_rx_conf[0] = (can_data9[2] << 8) | can_data9[1];
                            can_rx_conf[1] = (can_data9[4] << 8) | can_data9[3];
                            can_rx_conf[2] = (can_data9[6] << 8) | can_data9[5];
                            can_rx_conf[3] = can_data9[7];
                            canTransmit(0x1806F4F6, 4U, can_ack);
                            status9 = false;
                            can_rx_receive_flag = false;
                            break;
                        case 0x02:
                            can_rx_conf[4] = (can_data9[2] << 8) | can_data9[1];
                            can_rx_conf[5] = (can_data9[4] << 8) | can_data9[3];
                            can_rx_conf[6] = (can_data9[6] << 8) | can_data9[5];
                            can_rx_conf[7] = can_data9[7];
                            canTransmit(0x1806F4F6, 4U, can_ack);
                            status9 = false;
                            can_rx_receive_flag = false;
                            break;
                        case 0x03:
                            can_rx_conf[8] = can_data9[1];
                            can_rx_conf[9] = can_data9[2];
                            can_rx_conf[10] = (can_data9[4] << 8) | can_data9[3];
                            can_rx_conf[11] = (can_data9[6] << 8) | can_data9[5];
                            can_rx_conf[12] = can_data9[7];
                            canTransmit(0x1806F4F6, 4U, can_ack);
                            status9 = false;
                            can_rx_receive_flag = false;
                            break;
                        case 0x04:
                            can_rx_conf[13] = can_data9[1];
                            can_rx_conf[14] = can_data9[2];
                            can_rx_conf[15] = can_data9[3];
                            can_rx_conf[16] = can_data9[4];
                            can_rx_conf[17] = (can_data9[6] << 8) | can_data9[5];
                            can_rx_conf[18] = can_data9[7];
                            canTransmit(0x1806F4F6, 4U, can_ack);
                            status9 = false;
                            can_rx_receive_flag = false;
                            break;
                        case 0x05:
                            can_rx_conf[19] = can_data9[1];
                            canTransmit(0x1806F4F6, 4U, can_ack);
                            status9 = false;
                            can_rx_receive_flag = false;
                            break;
                        default:
                            status9 = false;
                            can_rx_receive_flag = false;
                            break;
                    }
                    waiting_for_correct_msg = 0;
                    for (uint8_t i=0; i<7; i++){
                        timeout_happened = waitForNextCANMsg();
                        if (timeout_happened){
                            break;
                        }
                        else if (status9 == true){
                            goto label;
                        }
                        else if ((status8 == true) &&(can_data8[0] == 0x02)) {
                            sprintf(transmit4, "XXXXXXX%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%uXXXXXXX\r\n", can_rx_conf[0], can_rx_conf[1], can_rx_conf[2], can_rx_conf[3], can_rx_conf[4], can_rx_conf[5], can_rx_conf[6], can_rx_conf[7], can_rx_conf[8], can_rx_conf[9], can_rx_conf[10], can_rx_conf[11], can_rx_conf[12], can_rx_conf[13], can_rx_conf[14], can_rx_conf[15], can_rx_conf[16], can_rx_conf[17], can_rx_conf[18], can_rx_conf[19]);
                            uart_transmit(transmit4);
                            uart_transmit(uart_ack);                            
                            break;
                        }
                        else{
                            if (waiting_for_correct_msg == 6){
                                uart_transmit(timeout_msg);
                                canTransmit(0x1806F4F6, 8U, can_timeOut);
                                break;
                            }
                            else{
                                waiting_for_correct_msg++;
                            }
                        }
                    }
                } 
                status8 = false;
                can_rx_receive_flag = false;
            }
            else {
                uart_transmit(AT_error);
            }
            break;
        case CAN_upl_config_event:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            j = 0;
            k=0;
            if (command[start_point + 8] == '1') {
                char* token = strtok(command, ",");
                char *ptr;
                while (token != NULL) {
                    config_data[k] = strtol(token, &ptr, 10); //CONVERT STRING TO INTEGER BASE 10
                    k++;
                    token = strtok(NULL, ",");
                }
                for (i = 1; i < 21; i++) {
                    if ((i == 1) | (i == 2) | (i == 3) | (i == 5) | (i == 6) | (i == 7) | (i == 11) | (i == 12) | (i == 18))
                    {
                        msb = config_data[i] >> 8;
                        lsb = config_data[i] & 0x00FF;
                        can_tx_conf[j] = lsb;
                        can_tx_conf[j+1] = msb;
                        j = j + 2;
                    } 
                    else {//remaianing paramas with 1 byte data(2 digits)
                        can_tx_conf[j] = config_data[i];
                        j++;
                    }
                }
                B2G_config_data_flow();
                break;
            } 
            else {
                uart_transmit(AT_error);
                break;
            }
        case CAN_charging_control:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            can_rx_receive_flag = false;
            count = 0;
            for (i = start_point; i < end_point; i++) {
                count++;
            }
            if (count == 9) {
                switch (command[(start_point + 8)]) {
                    case '1':
                        canTransmit(0x1806F4F4, 4U, canc_on);
                        break;
                    case '2':
                        canTransmit(0x1806F4F4, 4U, canc_off);
                        break;
                    default:
                        uart_transmit(AT_error);
                        break;
                }
                break;
            }
            else {
                uart_transmit(AT_error);
                break;
            }
        case CAN_set_datetime:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            can_rx_receive_flag = false;
            k=0;
            char* token_1 = strtok(command, ",");
            char *ptr_1;
            while (token_1 != NULL) {
                CAN_set_datetime[k] = strtol(token_1, &ptr_1, 10);
                k++;
                token_1 = strtok(NULL, ",");
            }
            can_tx[0] = 0x04;
            can_tx[1] = 0x0D;
            can_tx[2] = 0x0F;
            can_tx[3] = 0x62;
            can_tx[4] = CAN_set_datetime[3];
            can_tx[5] = CAN_set_datetime[2];
            can_tx[6] = CAN_set_datetime[1];
            can_tx[7] = 0x00;
            canTransmit(0x1806F4F4, 8U, can_tx);
            can_tx[0] = 0x04;
            can_tx[1] = 0x0D;
            can_tx[2] = 0x0F;
            can_tx[3] = 0x61;
            can_tx[4] = CAN_set_datetime[4];
            can_tx[5] = CAN_set_datetime[5];
            can_tx[6] = CAN_set_datetime[6];
            can_tx[7] = 0x00;
            canTransmit(0x1806F4F4, 8U, can_tx);
            break;
        case CAN_set_id:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            can_rx_receive_flag = false;
            k=0;
            char* token_2 = strtok(command, ",");
            char *ptr_2;
            while (token_2 != NULL) {
                CAN_set_id[k] = strtol(token_2, &ptr_2, 10);
                k++;
                token_2 = strtok(NULL, ",");
            }
            can_tx[0] = 0x04;
            can_tx[1] = 0x0D;
            can_tx[2] = 0xFF;
            can_tx[3] = command[10];
            can_tx[4] = command[12];
            can_tx[5] = CAN_set_id[3];
            can_tx[6] = CAN_set_id[4];
            can_tx[7] = CAN_set_id[5];
            canTransmit(0x1806F4F4, 8U, can_tx);
            break;
        case CAN_get_id:
            IO_RB0_SetLow();
            IO_RC5_SetHigh();
            can_rx_receive_flag = false;
            can_tx[0] = 0x04;
            can_tx[1] = 0x0D;
            can_tx[2] = 0x0F;
            can_tx[3] = 0x67;
            canTransmit(0x1806F4F4, 4U, can_tx);
            CAN_data_req_flow();
            break;
        case CAN_bootloader_event:
             IO_RB0_SetLow();
             IO_RC5_SetHigh();

            can_rx_receive_flag = false;

            count = 0;

            for (i = start_point; i < end_point; i++) {
                count++;
            }
            if ((count == 9) && (command[(start_point + 8)] == '1')) 
            {

                label3:
                switch (command[(start_point + 8)]) {
                    case '1':
                        canTransmit(0x1806F4F5, 4U, can_sft_rst);
                        waitForNextCANMsg();
                        if ((status8 == true) &&(can_data8[0] == 0x01)) {

                            uart_transmit(uart_ack);
                            waitForNextuartMsg();
                            OBD_event = default_event;
                            command_service();
                            if (OBD_event == CAN_bootloader_event) {

                                OBD_event = default_event;
                                status8 = false;
                                can_rx_receive_flag = false;
                                goto label3;

                            } else {
                                uart_transmit(AT_error);
                            }


                        } else {
                            uart_transmit(timeout_msg);
                            canTransmit(0x1806F4F6, 8U, can_timeOut);
                        }
                        status8 = false;
                        can_rx_receive_flag = false;



                        break;
                    case '2':
                        canTransmit(0x1806F4F4, 4U, CAN_ID_req);
label4:
                        waitForNextCANMsg();
                        if (status9 != true) {

                            uart_transmit(timeout_msg);
                            canTransmit(0x1806F4F6, 8U, can_timeOut);
                            break;

                        }

                        switch (can_data9[0]) {
                            case 0xF1:


                                CAN_ID = (uint32_t)can_data9[4] << 24 | (uint24_t)can_data9[3] << 16 | can_data9[2] << 8 | can_data9[1];
                                firmware_ver =  can_data9[5];
                                bootloader_ver = can_data9[6];
                                status9 =  false;
                                canTransmit(0x1806F4F6, 4U, can_ack);
                                //collect can data

                                //send OK to CAN 
                                
                                goto label4;



                                break;
                            case 0xF2:


                                firmware_loc = (uint32_t) can_data9[4] << 24 | (uint32_t) can_data9[3] << 16 | can_data9[2] << 8 | can_data9[1];
                                sprintf(bootloader_string, "CANINFO%lu,%u,%u,%luCANINFO\r\n", CAN_ID, firmware_ver, bootloader_ver, firmware_loc);
                                canTransmit(0x1806F4F6, 4U, can_ack);
                                uart_transmit(bootloader_string);
                                //collect can data
                                //send OK to CAN 
                                // send to uart
                                waitForNextuartMsg();
                                command_service();

                                if (OBD_event == CAN_bootloader_event) {

                                    status9 =  false;
                                    goto label3;
                                } else {
                                    uart_transmit(AT_error);
                                }



                                break;
                            default:
                                uart_transmit(timeout_msg);
                                canTransmit(0x1806F4F6, 8U, can_timeOut);

                                break;
                        }

                        break;

                    case '3':
                        //recieve 64 bytes frm uart and send it to CAN
                        
                        for(i= 0 ;i<200 ;i++){
                            
                            CAN_bootloader_string_array[i] = NULL;
                            
                        }
                     
                               j=0;
                             k =0;
                             count = 0;
                            char* token1 = strtok(command, ",");
                            char *ptr1;
                            while (token1 != NULL) {

                                CAN_bootloader_string_array[k] = strtol(token1, &ptr1, 10); //CONVERT STRING TO INTEGER BASE 10
                                k++;

                                token1 = strtok(NULL, ",");

                            }
                            for(i=2 ; CAN_bootloader_string_array[i] != NULL ; i++)
                            {
                                count++;
                            }
                            if(count == CAN_bootloader_string_array[1]){
                                
                               CAN_bootloader_packet_num = 0x01;
                               CAN_bootloader_data[0] =  CAN_bootloader_packet_num;
                               CAN_bootloader_data[1] = CAN_bootloader_string_array[1];
                               for(i=2 ; i<8 ; i++ ){
                                   
                                    CAN_bootloader_data[j + 2] = CAN_bootloader_string_array[i];
                                    j++;
                               }
                                canTransmit(0x1806F4F5, 8U, CAN_bootloader_data);
                                waitForNextCANMsg();
                                if ((status8 != true) || (can_data8[0] != 0x01)) {
                                        uart_transmit(timeout_msg);
                                        canTransmit(0x1806F4F6, 8U, can_timeOut);
                                        
                                        return;
                                 }
                                status8 =  false;
                                CAN_bootloader_packet_num++;
                                int frame_count;
                                frame_count = ceil(( count - 6.00)/8.00);
                                
                                
                                     for (k = 0; k < frame_count; k++) {

                                    CAN_bootloader_data[0] = CAN_bootloader_packet_num;
                                    for (j = 1; j < 8; j++) {

                                        CAN_bootloader_data[j] = CAN_bootloader_string_array[i];
                                        i++;


                                    }
                                    canTransmit(0x1806F4F5, 8U, CAN_bootloader_data);
                                    waitForNextCANMsg();
                                    if ((status8 != true) || (can_data8[0] != 0x01)) {
                                        uart_transmit(timeout_msg);
                                        canTransmit(0x1806F4F6, 8U, can_timeOut);
                                        
                                        return;
                                    }
                                     status8 =  false;
                                    CAN_bootloader_packet_num++;



                               }
                               
                                uart_transmit(uart_ack);
                               
                                
                                
                            
                            }else{
                                 uart_transmit(AT_error);
                            }
                            
                          
                            waitForNextuartMsg();
                            OBD_event = default_event;
                            command_service();

                            if (OBD_event == CAN_bootloader_event) {


                                goto label3;
                            }


                        

                        break;

                    case '4':
                        
                        canTransmit(0x1806F4F6, 4U, can_done);
                        uart_transmit(uart_ack);

                        break;

                    default:

                        uart_transmit(AT_error);
                        break;

                }
                status9 = false;
                can_rx_receive_flag = false;

            } else {
                uart_transmit(AT_error);
            }








    }
}

