#ifndef _EVENTMANAGEMENT_H__
#define _EVENTMANAGEMENT_H__
//===============================================================================================================================================
#include "app/base/primitive_types.h"
#include "hal/card/hal_picc_reader.h"
#include "app/emv/kahroba.h"
#include "hal/card/hal_iso14443.h"
#include "app/ui/app_ui.h"
#include "app/log/debug.h"
#include "app/protocol/tms.h"
//===============================================================================================================================================
#include "hal/device/hal_hw_spec.h"
//===============================================================================================================================================
void beh_initialize_device(void);
void beh_uninitialize_device(void);
void beh_initialize_classes(void);
void key_pressed_detect_key(char);
void beh_reset_status_bar(void); 
void beh_reset_idle(void);
void beh_reset_menu(void);
void beh_show_menu(bool Index) ;
void beh_showmenu_card() ;
void beh_feed_paper(void);
int on_sleep_wifi(void);

//===============================================================================================================================================
void event_management_manage_all_events(void);
int event_management_check_configuration(char *output_string, char *input_string);
int event_management_check_application_download(char *output_string, char *input_string);
int event_management_check_timers(char* output_string, char* input_string);
int event_management_check_pending_reversal(char* output_string, char* input_string);
int event_management_detect_contactless_device(char* output_string, char* input_string);
int event_management_poll_magstripe(char* output_string, char* input_string);
int event_management_detect_pc_pos(char* output_string, char* input_string);
int event_management_poll_keyboard(char* output_string, char* input_string);
int event_management_detect_time_to_getting_sharing(char* output_string, char* input_string);
int event_management_detect_time_to_get_updating_config_from_management_center(char* output_string, char* input_string);


int event_management_detect_is_it_time_to_sleep_mode(char* const output_string, const char* const input_string);

//===============================================================================================================================================
#endif


