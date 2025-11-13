
#ifndef TOOL_EVENTS_H
#define	TOOL_EVENTS_H

#ifdef	__cplusplus
extern "C" {
#endif
#include "stdint.h"
    
extern long int start_point , end_point ;
extern uint16_t can_rx_conf[20], config_data[21],  can_rx_sd[64];
typedef enum {
    default_event,
    sd_data_download_event,
    GUI_baud_rate_change_event, 
    CAN_baud_rate_change_event, 
    CAN_get_config_event,
    CAN_upl_config_event,
    CAN_software_rst_event,
    CAN_charging_control,
    CAN_set_datetime,
    CAN_set_id,
    CAN_get_id,
    CAN_bootloader_event
}event;  
event OBD_event;
void events();

#ifdef	__cplusplus
}
#endif

#endif	/* OBD_TOOL_EVENTS_H */

