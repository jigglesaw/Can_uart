

#ifndef FLOW_CONTROL_H
#define	FLOW_CONTROL_H

#ifdef	__cplusplus
extern "C" {
#endif
#include "stdbool.h"
//  extern uint8_t can_ack[8] = {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
//  extern uint8_t sd_data[8], can_rx_sd_byte;
extern uint8_t  can_tx_conf[30], can_tx[8];
extern uint16_t can_rx_conf[20],config_data[21],  can_rx_sd[64];
extern bool timeout2, timeout0;
extern uint8_t waiting_for_correct_msg;
void bms_data_req_flow();
void sd_data_info_req_flow();
void sd_data_flow();
bool waitForNextCANMsg();
void waitForNextGUIMsg();
void B2G_config_data_flow();

#ifdef	__cplusplus
}
#endif

#endif	/* FLOW_CONTROL_H */

