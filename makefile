!IFNDEF POS_DEVICE
POS_DEVICE = pax_monitor
!ENDIF
!IFNDEF POS_SWITCH
POS_SWITCH = ecd
!ENDIF
DEVICE_DIR = .\targets\$(POS_DEVICE)
SWITCH_DIR = .\switches\$(POS_SWITCH)
VERSION_APN     =   2.4
VERSION_SEPARATOR_1 = .
VERSION_GENERAL	=   P001
VERSION_SEPARATOR_2 = .
VERSION_SUB     =   013
VERSION_SEPARATOR_3 = .
!IF "$(POS_CONFIGURATION)" == ""
POS_CONFIGURATION = Release
!ENDIF
!IF "$(POS_CONFIGURATION)" == "Release"
BUILD_DEFINE = -DRELEASE=1
VERSION_TYPE = R
!ELSEIF "$(POS_CONFIGURATION)" == "Debug"
BUILD_DEFINE = -DPOS_DEBUG_FOLLOWUP=1
VERSION_TYPE = D
!ELSE
!ERROR Expected POS_CONFIGURATION=Release or Debug
!ENDIF
VERSION = $(VERSION_APN)$(VERSION_SEPARATOR_1)$(VERSION_GENERAL)$(VERSION_SEPARATOR_2)$(VERSION_SUB)$(VERSION_SEPARATOR_3)$(VERSION_TYPE)
ISO8583_HEADERS = ".\Inc\hps\iso8583\iso8583_format.h" ".\Inc\hps\iso8583\iso8583_mti.h" ".\Inc\hps\iso8583\iso8583_bitmap.h" \
    ".\Inc\hps\iso8583\iso8583_field.h" ".\Inc\hps\iso8583\iso8583_field_codec.h" ".\Inc\hps\iso8583\iso8583_field_content.h" \
    ".\Inc\hps\iso8583\iso8583_field_def.h" ".\Inc\hps\iso8583\iso8583_len_type.h" ".\Inc\hps\iso8583\iso8583_length.h" \
    ".\Inc\hps\iso8583\iso8583_length_encoding.h" ".\Inc\hps\iso8583\iso8583_pad.h" ".\Inc\hps\iso8583\iso8583_profile.h" \
    ".\Inc\hps\iso8583\iso8583_dto.h" ".\Inc\hps\iso8583\iso8583_wire.h" ".\Inc\hps\iso8583\iso8583_engine.h"


!INCLUDE "$(DEVICE_DIR)\target.mk"
!INCLUDE "$(SWITCH_DIR)\target.mk"
COMMON_OBJ = $(LOCOBJ)\Src\app\config\business_setting.o \
    $(LOCOBJ)\Src\app\config\terminal_configuration_server.o \
    $(LOCOBJ)\Src\app\config\terminal_display_options.o \
    $(LOCOBJ)\Src\app\config\terminal_options.o \
    $(LOCOBJ)\Src\app\config\terminal_receipts_options.o \
    $(LOCOBJ)\Src\app\config\terminal_sales_options.o \
    $(LOCOBJ)\Src\app\config\terminal_tms_server.o \
    $(LOCOBJ)\Src\app\config\turning_ratings_setting.o \
    $(LOCOBJ)\Src\app\merchant\merchant.o \
    $(LOCOBJ)\Src\app\time\date_time.o \
    $(LOCOBJ)\Src\app\time\interval_date_time.o \
    $(LOCOBJ)\Src\hal\device\device.o \
    $(LOCOBJ)\Src\hal\device\lcd_information.o \
    $(LOCOBJ)\Src\hal\net\net_endpoint.o \
    $(LOCOBJ)\Src\hal\net\wl_status.o \
    $(LOCOBJ)\Src\hps\container\hps_bytes_view.o \
    $(LOCOBJ)\Src\hps\container\hps_str_view.o \
    $(LOCOBJ)\Src\hps\geometry\size.o \
    $(LOCOBJ)\Src\hps\i18n\hps_i18n_language.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_field_def.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_length.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_mti.o \
    $(LOCOBJ)\Src\hps\memory\hps_mempool_stats.o \
    $(LOCOBJ)\Src\hps\net\hps_net_endpoint.o \
    $(LOCOBJ)\Src\hps\time\hps_timer_snapshot.o \
    $(LOCOBJ)\Src\hps\ui\hps_input_spec.o \
    $(LOCOBJ)\Src\app\ui\wifi_setup.o \
    $(LOCOBJ)\Src\service\mobile_link.o \
    $(LOCOBJ)\Src\app\menu\menu_render.o \
    $(LOCOBJ)\Src\app\menu\raster_view.o \
    $(LOCOBJ)\Src\service\network_session.o \
    $(LOCOBJ)\Src\service\card_data.o \
    $(LOCOBJ)\Src\app\startup\app_main.o \
    $(LOCOBJ)\Src\app\menu\app_menu.o \
    $(LOCOBJ)\Src\app\ui\app_ui.o \
    $(LOCOBJ)\Src\app\customer\customer_venon.o \
    $(LOCOBJ)\Src\app\customer\customer.o \
    $(LOCOBJ)\Src\app\log\debug.o \
    $(LOCOBJ)\Src\app\startup\event_management.o \
    $(LOCOBJ)\Src\app\i18n\language.o \
    $(LOCOBJ)\Src\app\i18n\text.o \
    $(LOCOBJ)\Src\app\terminal\terminal.o \
    $(LOCOBJ)\Src\app\tx\transaction.o \
    $(LOCOBJ)\Src\app\tx\transaction_debug.o \
    $(LOCOBJ)\Src\app\tx\venon.o \
    $(LOCOBJ)\Src\app\tx\transaction_storage.o \
    $(LOCOBJ)\Src\app\ui\utility.o \
    $(LOCOBJ)\Src\app\config\terminal_config.o \
    $(LOCOBJ)\Src\app\crypto\des_block.o \
    $(LOCOBJ)\Src\app\crypto\des.o \
    $(LOCOBJ)\Src\app\emv\emv.o \
    $(LOCOBJ)\Src\app\emv\kahroba.o \
    $(LOCOBJ)\Src\hal\platform\hal.o \
    $(LOCOBJ)\Src\service\transaction_flow.o \
    $(LOCOBJ)\Src\service\payment_exchange.o \
    $(LOCOBJ)\Src\hal\device\hal_debug.o \
    $(LOCOBJ)\Src\hal\net\hal_network_io.o \
    $(LOCOBJ)\Src\hal\net\hal_net.o \
    $(LOCOBJ)\Src\hal\card\hal_command_apdu.o \
    $(LOCOBJ)\Src\hal\card\hal_iso14443.o \
    $(LOCOBJ)\Src\hal\card\hal_iso7816.o \
    $(LOCOBJ)\Src\hal\card\hal_magcard_reader.o \
    $(LOCOBJ)\Src\hal\card\hal_picc_reader.o \
    $(LOCOBJ)\Src\hal\card\hal_response_apdu.o \
    $(LOCOBJ)\Src\hal\device\hal_battery.o \
    $(LOCOBJ)\Src\hal\device\hal_hw_spec.o \
    $(LOCOBJ)\Src\hal\device\hal_keyboard.o \
    $(LOCOBJ)\Src\hal\device\hal_lcd.o \
    $(LOCOBJ)\Src\hal\ui\hal_raster.o \
    $(LOCOBJ)\Src\hal\device\hal_timer.o \
    $(LOCOBJ)\Src\hps\encoding\hps_hex.o \
    $(LOCOBJ)\Src\hps\encoding\hps_number_text.o \
    $(LOCOBJ)\Src\hps\encoding\hps_bcd.o \
    $(LOCOBJ)\Src\hps\container\hps_bitmap.o \
    $(LOCOBJ)\Src\hps\container\hps_fixed_vec.o \
    $(LOCOBJ)\Src\hps\geometry\coordinate.o \
    $(LOCOBJ)\Src\hps\string\hps_fixed_str.o \
    $(LOCOBJ)\Src\hps\base\hps_policy.o \
    $(LOCOBJ)\Src\hps\time\hps_datetime.o \
    $(LOCOBJ)\Src\hps\log\hps_log.o \
    $(LOCOBJ)\Src\hps\memory\hps_bits.o \
    $(LOCOBJ)\Src\hps\encoding\hps_binary.o \
    $(LOCOBJ)\Src\hps\memory\hps_sequence.o \
    $(LOCOBJ)\Src\hps\string\hps_string.o \
    $(LOCOBJ)\Src\hps\memory\hps_byte_buffer.o \
    $(LOCOBJ)\Src\hps\memory\hps_mem.o \
    $(LOCOBJ)\Src\hps\memory\hps_region.o \
    $(LOCOBJ)\Src\hps\memory\hps_mempool.o \
    $(LOCOBJ)\Src\hps\ui\hps_menu.o \
    $(LOCOBJ)\Src\hps\i18n\hps_i18n.o \
    $(LOCOBJ)\Src\hps\barcode\hps_barcode.o \
    $(LOCOBJ)\Src\hps\time\hps_monotonic.o \
    $(LOCOBJ)\Src\hps\net\hps_net.o \
    $(LOCOBJ)\Src\hps\ui\hps_rgb_color.o \
    $(LOCOBJ)\Src\hps\sync\hps_sync.o \
    $(LOCOBJ)\Src\hps\time\hps_timeout.o \
    $(LOCOBJ)\Src\hps\time\hps_timer.o \
    $(LOCOBJ)\hps_cache.o \
    $(LOCOBJ)\hps_cache_result.o \
    $(LOCOBJ)\hps_memory_store.o \
    $(LOCOBJ)\hps_hash_map.o \
    $(LOCOBJ)\hps_hash_map_result.o \
    $(LOCOBJ)\hps_cstr.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_bitmap.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_field_codec.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_dto.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_wire.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_engine.o \
    $(LOCOBJ)\Src\app\iso8583\iso_transaction_mapper.o \
    $(LOCOBJ)\Src\app\iso8583\iso_dto.o \
    $(LOCOBJ)\Src\app\merchant\business_id.o \
    $(LOCOBJ)\Src\app\protocol\iso8583_message.o \
    $(LOCOBJ)\Src\app\protocol\messaging.o \
    $(LOCOBJ)\Src\app\protocol\tms.o \
    $(LOCOBJ)\Src\app\protocol\tms_comm_params.o \
    $(LOCOBJ)\Src\app\receipt\receipt.o \
    $(LOCOBJ)\Src\app\terminal\terminal_management.o \
    $(LOCOBJ)\Src\app\terminal\followup_queue.o \
    $(LOCOBJ)\Src\app\terminal\terminal_queue.o \
    $(LOCOBJ)\Src\app\terminal\terminal_reports.o \
    $(LOCOBJ)\Src\app\terminal\terminal_shifts.o \
    $(LOCOBJ)\Src\app\tlv\ber_tlv_debug.o \
    $(LOCOBJ)\Src\hps\tlv\ber_tlv.o \
    $(LOCOBJ)\Src\app\tx\transaction_record.o \
    $(LOCOBJ)\Src\app\i18n\app_lang.o \
    $(LOCOBJ)\Src\app\config\terminal_purchase_mode.o \
    $(LOCOBJ)\Src\app\customer\customer_result.o \
    $(LOCOBJ)\Src\app\menu\menu_result.o \
    $(LOCOBJ)\Src\app\customer\picc_test.o \
    $(LOCOBJ)\Src\app\protocol\iso8583_message_traits.o \
    $(LOCOBJ)\Src\app\protocol\tms_traits.o \
    $(LOCOBJ)\Src\app\tx\service_type.o \
    $(LOCOBJ)\Src\app\tx\simcard_operator.o \
    $(LOCOBJ)\Src\app\ui\text_alignment.o \
    $(LOCOBJ)\Src\app\time\time_type.o \
    $(LOCOBJ)\Src\app\tx\topup_type.o \
    $(LOCOBJ)\Src\app\tx\tx_op_type.o \
    $(LOCOBJ)\Src\app\tx\tx_status.o \
    $(LOCOBJ)\Src\app\ui\utility_traits.o \
    $(LOCOBJ)\Src\app\time\week_day.o \
    $(LOCOBJ)\Src\hal\card\response_of_picc.o \
    $(LOCOBJ)\Src\hal\net\connection_type.o \
    $(LOCOBJ)\Src\hal\device\hal_battery_traits.o \
    $(LOCOBJ)\Src\hal\device\hardware_specification.o \
    $(LOCOBJ)\Src\hal\device\terminal_model.o \
    $(LOCOBJ)\Src\hal\net\net_transport_proto.o \
    $(LOCOBJ)\Src\hps\base\hps_status.o \
    $(LOCOBJ)\Src\hps\base\hps_object_text.o \
    $(LOCOBJ)\Src\hps\container\map.o \
    $(LOCOBJ)\Src\hps\encoding\hps_bcd_traits.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_field_content.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_format.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_len_type.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_length_encoding.o \
    $(LOCOBJ)\Src\hps\iso8583\iso8583_pad.o \
    $(LOCOBJ)\Src\hps\iso8583\iso_mti_encoding.o \
    $(LOCOBJ)\Src\hps\memory\hps_allocator.o \
    $(LOCOBJ)\Src\hps\memory\hps_arena.o \
    $(LOCOBJ)\Src\hps\memory\hps_pool.o \
    $(LOCOBJ)\Src\hps\memory\hps_slab_pool.o \
    $(LOCOBJ)\Src\hps\net\hps_net_frame.o \
    $(LOCOBJ)\Src\hps\net\hps_net_media.o \
    $(LOCOBJ)\Src\hps\net\hps_net_proto.o \
    $(LOCOBJ)\Src\hps\net\hps_net_status.o \
    $(LOCOBJ)\Src\hps\sync\hps_lock_mode.o \
    $(LOCOBJ)\Src\hps\time\hps_clock_ops.o \
    $(LOCOBJ)\Src\hps\time\hps_interval_datetime.o \
    $(LOCOBJ)\Src\hps\time\hps_timer_state.o \
    $(LOCOBJ)\Src\hps\time\hps_weekday.o \
    $(LOCOBJ)\Src\hps\ui\hps_input_mode.o \
    $(LOCOBJ)\Src\hps\ui\hps_key.o \
    $(LOCOBJ)\Src\hps\ui\hps_menu_result.o \
    $(LOCOBJ)\Src\hps\ui\hps_rgb_color_traits.o

OBJ = $(DEVICE_OBJ) $(COMMON_OBJ) $(SWITCH_OBJ)
!INCLUDE "$(DEVICE_DIR)\link.mk"

$(OBJ): $(LOCOBJ)\directories.stamp ".\Inc\app\tx\venon.h" ".\Inc\build\venon_config.h"
$(LOCOBJ)\Src\service\mobile_link.o $(LOCOBJ)\Src\service\network_session.o: ".\Inc\hal\net\hal_network_io.h"
$(LOCOBJ)\Src\hal\device\hal_lcd.o $(LOCOBJ)\Src\app\config\terminal_config.o: ".\Inc\hal\platform\hal_settings.h"
$(LOCOBJ)\Src\app\config\terminal_config.o $(LOCOBJ)\Src\app\terminal\terminal_management.o $(LOCOBJ)\Src\app\ui\app_ui.o $(LOCOBJ)\Src\app\receipt\receipt.o: ".\Inc\service\payment_switch.h"
$(SWITCH_OBJ): ".\Inc\service\payment_switch.h"

$(LOCOBJ)\directories.stamp: .\makefile "$(DEVICE_DIR)\target.mk" "$(SWITCH_DIR)\target.mk" "$(DEVICE_DIR)\link.mk" "$(DEVICE_DIR)\rules.mk" "$(SWITCH_DIR)\rules.mk"
	@if not exist "$(LOCOBJ)\Src\app" mkdir "$(LOCOBJ)\Src\app"
	@if not exist "$(LOCOBJ)\Src\service" mkdir "$(LOCOBJ)\Src\service"
	@if not exist "$(LOCOBJ)\Src\app\config" mkdir "$(LOCOBJ)\Src\app\config"
	@if not exist "$(LOCOBJ)\Src\app\crypto" mkdir "$(LOCOBJ)\Src\app\crypto"
	@if not exist "$(LOCOBJ)\Src\app\ecd" mkdir "$(LOCOBJ)\Src\app\ecd"
	@if not exist "$(LOCOBJ)\Src\app\emv" mkdir "$(LOCOBJ)\Src\app\emv"
	@if not exist "$(LOCOBJ)\Src\hal\card" mkdir "$(LOCOBJ)\Src\hal\card"
	@if not exist "$(LOCOBJ)\Src\hal\device" mkdir "$(LOCOBJ)\Src\hal\device"
	@if not exist "$(LOCOBJ)\Src\hal\ui" mkdir "$(LOCOBJ)\Src\hal\ui"
	@if not exist "$(LOCOBJ)\Src\hps" mkdir "$(LOCOBJ)\Src\hps"
	@if not exist "$(LOCOBJ)\Src\hps\container" mkdir "$(LOCOBJ)\Src\hps\container"
	@if not exist "$(LOCOBJ)\Src\hps\geometry" mkdir "$(LOCOBJ)\Src\hps\geometry"
	@if not exist "$(LOCOBJ)\Src\hps\string" mkdir "$(LOCOBJ)\Src\hps\string"
	@if not exist "$(LOCOBJ)\Src\hps\base" mkdir "$(LOCOBJ)\Src\hps\base"
	@if not exist "$(LOCOBJ)\Src\hps\encoding" mkdir "$(LOCOBJ)\Src\hps\encoding"
	@if not exist "$(LOCOBJ)\Src\hps\log" mkdir "$(LOCOBJ)\Src\hps\log"
	@if not exist "$(LOCOBJ)\Src\hps\memory" mkdir "$(LOCOBJ)\Src\hps\memory"
	@if not exist "$(LOCOBJ)\Src\hps\net" mkdir "$(LOCOBJ)\Src\hps\net"
	@if not exist "$(LOCOBJ)\Src\hps\sync" mkdir "$(LOCOBJ)\Src\hps\sync"
	@if not exist "$(LOCOBJ)\Src\hps\time" mkdir "$(LOCOBJ)\Src\hps\time"
	@if not exist "$(LOCOBJ)\Src\hps\ui" mkdir "$(LOCOBJ)\Src\hps\ui"
	@if not exist "$(LOCOBJ)\Src\hps\i18n" mkdir "$(LOCOBJ)\Src\hps\i18n"
	@if not exist "$(LOCOBJ)\Src\hps\barcode" mkdir "$(LOCOBJ)\Src\hps\barcode"
	@if not exist "$(LOCOBJ)\Src\hps\iso8583" mkdir "$(LOCOBJ)\Src\hps\iso8583"
	@if not exist "$(LOCOBJ)\Src\hps\tlv" mkdir "$(LOCOBJ)\Src\hps\tlv"
	@if not exist "$(LOCOBJ)\Src\app\iso8583" mkdir "$(LOCOBJ)\Src\app\iso8583"
	@if not exist "$(LOCOBJ)\Src\app\merchant" mkdir "$(LOCOBJ)\Src\app\merchant"
	@if not exist "$(LOCOBJ)\Src\pal\monitor" mkdir "$(LOCOBJ)\Src\pal\monitor"
	@if not exist "$(LOCOBJ)\Src\pal\posix" mkdir "$(LOCOBJ)\Src\pal\posix"
	@if not exist "$(LOCOBJ)\Src\pal\win32" mkdir "$(LOCOBJ)\Src\pal\win32"
	@if not exist "$(LOCOBJ)\Src\app\protocol" mkdir "$(LOCOBJ)\Src\app\protocol"
	@if not exist "$(LOCOBJ)\Src\app\receipt" mkdir "$(LOCOBJ)\Src\app\receipt"
	@if not exist "$(LOCOBJ)\Src\app\terminal" mkdir "$(LOCOBJ)\Src\app\terminal"
	@if not exist "$(LOCOBJ)\Src\app\tlv" mkdir "$(LOCOBJ)\Src\app\tlv"
	@if not exist "$(LOCOBJ)\Src\app\tx" mkdir "$(LOCOBJ)\Src\app\tx"
	@if not exist "$(LOCOBJ)\Src\hal" mkdir "$(LOCOBJ)\Src\hal"
	@if not exist "$(LOCOBJ)\Src\pal" mkdir "$(LOCOBJ)\Src\pal"
	@if not exist "$(LOCOBJ)\Src\app\customer" mkdir "$(LOCOBJ)\Src\app\customer"
	@if not exist "$(LOCOBJ)\Src\app\i18n" mkdir "$(LOCOBJ)\Src\app\i18n"
	@if not exist "$(LOCOBJ)\Src\app\log" mkdir "$(LOCOBJ)\Src\app\log"
	@if not exist "$(LOCOBJ)\Src\app\menu" mkdir "$(LOCOBJ)\Src\app\menu"
	@if not exist "$(LOCOBJ)\Src\app\startup" mkdir "$(LOCOBJ)\Src\app\startup"
	@if not exist "$(LOCOBJ)\Src\app\time" mkdir "$(LOCOBJ)\Src\app\time"
	@if not exist "$(LOCOBJ)\Src\app\ui" mkdir "$(LOCOBJ)\Src\app\ui"
	@if not exist "$(LOCOBJ)\Src\hal\net" mkdir "$(LOCOBJ)\Src\hal\net"
	@if not exist "$(LOCOBJ)\Src\hal\platform" mkdir "$(LOCOBJ)\Src\hal\platform"
	@if not exist "$(LOCOBJ)\Src\pal\net" mkdir "$(LOCOBJ)\Src\pal\net"
	@if not exist "$(LOCOBJ)\Src\pal\platform" mkdir "$(LOCOBJ)\Src\pal\platform"
	@if not exist "$(LOCOBJ)\Src\pal\printer" mkdir "$(LOCOBJ)\Src\pal\printer"
	@if not exist "$(LOCOBJ)\Src\pal\storage" mkdir "$(LOCOBJ)\Src\pal\storage"
	@if not exist "$(LOCOBJ)\Src\pal\ui" mkdir "$(LOCOBJ)\Src\pal\ui"
	@if not exist "$(LOCOBJ)\Src\pal\card" mkdir "$(LOCOBJ)\Src\pal\card"
	@type nul > "$@"

!INCLUDE "$(DEVICE_DIR)\rules.mk"
!INCLUDE "$(SWITCH_DIR)\rules.mk"

$(LOCOBJ)\Src\app\ui\wifi_setup.o: ".\Src\app\ui\wifi_setup.c" ".\Inc\hal\net\wifi_ui.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\ui\wifi_setup.c" -o "$(LOCOBJ)\Src\app\ui\wifi_setup.o"


$(LOCOBJ)\Src\service\mobile_link.o: ".\Src\service\mobile_link.c" ".\Inc\service\mobile_link.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\service\mobile_link.c" -o "$(LOCOBJ)\Src\service\mobile_link.o"


$(LOCOBJ)\Src\app\menu\menu_render.o: ".\Src\app\menu\menu_render.c" ".\Inc\app\menu\menu.h"
	$(GCC) ".\Src\app\menu\menu_render.c" -o "$(LOCOBJ)\Src\app\menu\menu_render.o"
$(LOCOBJ)\Src\app\menu\raster_view.o: ".\Src\app\menu\raster_view.c" ".\Inc\app\menu\raster_view.h"
	$(GCC) ".\Src\app\menu\raster_view.c" -o "$(LOCOBJ)\Src\app\menu\raster_view.o"


$(LOCOBJ)\Src\service\network_session.o: ".\Src\service\network_session.c" ".\Inc\service\network_session.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\service\network_session.c" -o "$(LOCOBJ)\Src\service\network_session.o"


$(LOCOBJ)\Src\service\card_data.o: ".\Src\service\card_data.c" ".\Inc\service\card_data.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\service\card_data.c" -o "$(LOCOBJ)\Src\service\card_data.o"


$(LOCOBJ)\Src\app\startup\app_main.o: ".\Src\app\startup\app_main.c"
	$(GCC) ".\Src\app\startup\app_main.c" -o "$(LOCOBJ)\Src\app\startup\app_main.o"
$(LOCOBJ)\Src\app\menu\app_menu.o: ".\Src\app\menu\app_menu.c" ".\Inc\app\terminal\terminal.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\menu\app_menu.c" -o "$(LOCOBJ)\Src\app\menu\app_menu.o"
$(LOCOBJ)\Src\app\ui\app_ui.o: ".\Src\app\ui\app_ui.c" ".\Inc\app\ui\ui_dialog_lines.h" ".\Inc\app\terminal\terminal.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\ui\app_ui.c" -o "$(LOCOBJ)\Src\app\ui\app_ui.o"
$(LOCOBJ)\Src\app\customer\customer_venon.o: ".\Src\app\customer\customer_venon.c" ".\Inc\app\customer\customer_flow.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\customer\customer_venon.c" -o "$(LOCOBJ)\Src\app\customer\customer_venon.o"
$(LOCOBJ)\Src\app\customer\customer.o: ".\Src\app\customer\customer.c" ".\Inc\app\customer\customer_flow.h" ".\Inc\hps\encoding\hps_hex.h" ".\Inc\app\tx\transaction_debug.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\customer\customer.c" -o "$(LOCOBJ)\Src\app\customer\customer.o"
$(LOCOBJ)\Src\app\log\debug.o: ".\Src\app\log\debug.c"
	$(GCC_C89) ".\Src\app\log\debug.c" -o "$(LOCOBJ)\Src\app\log\debug.o"
$(LOCOBJ)\Src\app\startup\event_management.o: ".\Src\app\startup\event_management.c" ".\Inc\app\terminal\terminal.h" ".\Inc\pal\device\pal_timer.h" ".\Inc\app\config\terminal_config.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\startup\event_management.c" -o "$(LOCOBJ)\Src\app\startup\event_management.o"
$(LOCOBJ)\Src\app\i18n\text.o: ".\Src\app\i18n\text.c" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\i18n\text.c" -o "$(LOCOBJ)\Src\app\i18n\text.o"

$(LOCOBJ)\Src\app\i18n\language.o: ".\Src\app\i18n\language.c"
	$(GCC) ".\Src\app\i18n\language.c" -o "$(LOCOBJ)\Src\app\i18n\language.o"
$(LOCOBJ)\Src\app\terminal\terminal.o: ".\Src\app\terminal\terminal.c" ".\Inc\app\terminal\terminal.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\terminal\terminal.c" -o "$(LOCOBJ)\Src\app\terminal\terminal.o"
$(LOCOBJ)\Src\app\tx\transaction.o: ".\Src\app\tx\transaction.c" ".\Inc\app\tx\transaction_debug.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\tx\transaction.c" -o "$(LOCOBJ)\Src\app\tx\transaction.o"
$(LOCOBJ)\Src\app\tx\transaction_debug.o: ".\Src\app\tx\transaction_debug.c" ".\Inc\app\tx\transaction_debug.h"
	$(GCC_C89) ".\Src\app\tx\transaction_debug.c" -o "$(LOCOBJ)\Src\app\tx\transaction_debug.o"
$(LOCOBJ)\Src\app\tx\venon.o: ".\Src\app\tx\venon.c" ".\Inc\app\tx\venon.h"
	$(GCC_C89) ".\Src\app\tx\venon.c" -o "$(LOCOBJ)\Src\app\tx\venon.o"

$(LOCOBJ)\Src\app\tx\transaction_storage.o: ".\Src\app\tx\transaction_storage.c" ".\Inc\app\tx\transaction_storage.h"
	$(GCC_C89) ".\Src\app\tx\transaction_storage.c" -o "$(LOCOBJ)\Src\app\tx\transaction_storage.o"
$(LOCOBJ)\Src\app\ui\utility.o: ".\Src\app\ui\utility.c" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\ui\utility.c" -o "$(LOCOBJ)\Src\app\ui\utility.o"
$(LOCOBJ)\Src\app\config\terminal_config.o: ".\Src\app\config\terminal_config.c" ".\Inc\service\payment_switch.h" ".\Inc\app\config\terminal_config.h" ".\Inc\hps\base\hps_policy.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\config\terminal_config.c" -o "$(LOCOBJ)\Src\app\config\terminal_config.o"
$(LOCOBJ)\Src\app\crypto\des_block.o: ".\Src\app\crypto\des_block.c" ".\Inc\app\crypto\des_block.h" ".\Inc\hps\memory\hps_memory.h"
	$(GCC_CORE) -ffreestanding -fno-builtin ".\Src\app\crypto\des_block.c" -o "$(LOCOBJ)\Src\app\crypto\des_block.o"
$(LOCOBJ)\Src\app\crypto\des.o: ".\Src\app\crypto\des.c"
	$(GCC) ".\Src\app\crypto\des.c" -o "$(LOCOBJ)\Src\app\crypto\des.o"
$(LOCOBJ)\Src\app\emv\emv.o: ".\Src\app\emv\emv.c"
	$(GCC) ".\Src\app\emv\emv.c" -o "$(LOCOBJ)\Src\app\emv\emv.o"
$(LOCOBJ)\Src\app\emv\kahroba.o: ".\Src\app\emv\kahroba.c" ".\Inc\hps\encoding\hps_hex.h"
	$(GCC) ".\Src\app\emv\kahroba.c" -o "$(LOCOBJ)\Src\app\emv\kahroba.o"
$(LOCOBJ)\Src\hal\platform\hal.o: ".\Src\hal\platform\hal.c"
	$(GCC) ".\Src\hal\platform\hal.c" -o "$(LOCOBJ)\Src\hal\platform\hal.o"
$(LOCOBJ)\Src\service\transaction_flow.o: ".\Src\service\transaction_flow.c" ".\Inc\service\transaction_flow.h"
	$(GCC) ".\Src\service\transaction_flow.c" -o "$(LOCOBJ)\Src\service\transaction_flow.o"

$(LOCOBJ)\Src\service\payment_exchange.o: ".\Src\service\payment_exchange.c" ".\Inc\hal\net\hal_network_io.h" ".\Inc\service\payment_switch.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\service\payment_exchange.c" -o "$(LOCOBJ)\Src\service\payment_exchange.o"
$(LOCOBJ)\Src\hal\device\hal_debug.o: ".\Src\hal\device\hal_debug.c" ".\Inc\hal\device\hal_debug.h"
	$(GCC) ".\Src\hal\device\hal_debug.c" -o "$(LOCOBJ)\Src\hal\device\hal_debug.o"
$(LOCOBJ)\Src\hal\net\hal_network_io.o: ".\Src\hal\net\hal_network_io.c" ".\Inc\hal\net\hal_network_io.h" ".\Inc\service\payment_switch.h"
	$(GCC) ".\Src\hal\net\hal_network_io.c" -o "$(LOCOBJ)\Src\hal\net\hal_network_io.o"
$(LOCOBJ)\Src\hal\net\hal_net.o: ".\Src\hal\net\hal_net.c" ".\Inc\hal\net\hal_network_io.h" ".\Inc\hal\platform\hal_settings.h"
	$(GCC) ".\Src\hal\net\hal_net.c" -o "$(LOCOBJ)\Src\hal\net\hal_net.o"
$(LOCOBJ)\Src\hal\card\hal_command_apdu.o: ".\Src\hal\card\hal_command_apdu.c"
	$(GCC) ".\Src\hal\card\hal_command_apdu.c" -o "$(LOCOBJ)\Src\hal\card\hal_command_apdu.o"
$(LOCOBJ)\Src\hal\card\hal_iso14443.o: ".\Src\hal\card\hal_iso14443.c"
	$(GCC) ".\Src\hal\card\hal_iso14443.c" -o "$(LOCOBJ)\Src\hal\card\hal_iso14443.o"
$(LOCOBJ)\Src\hal\card\hal_iso7816.o: ".\Src\hal\card\hal_iso7816.c"
	$(GCC) ".\Src\hal\card\hal_iso7816.c" -o "$(LOCOBJ)\Src\hal\card\hal_iso7816.o"
$(LOCOBJ)\Src\hal\card\hal_magcard_reader.o: ".\Src\hal\card\hal_magcard_reader.c"
	$(GCC) ".\Src\hal\card\hal_magcard_reader.c" -o "$(LOCOBJ)\Src\hal\card\hal_magcard_reader.o"
$(LOCOBJ)\Src\hal\card\hal_picc_reader.o: ".\Src\hal\card\hal_picc_reader.c"
	$(GCC) ".\Src\hal\card\hal_picc_reader.c" -o "$(LOCOBJ)\Src\hal\card\hal_picc_reader.o"
$(LOCOBJ)\Src\hal\card\hal_response_apdu.o: ".\Src\hal\card\hal_response_apdu.c"
	$(GCC) ".\Src\hal\card\hal_response_apdu.c" -o "$(LOCOBJ)\Src\hal\card\hal_response_apdu.o"
$(LOCOBJ)\Src\hal\device\hal_battery.o: ".\Src\hal\device\hal_battery.c"
	$(GCC) ".\Src\hal\device\hal_battery.c" -o "$(LOCOBJ)\Src\hal\device\hal_battery.o"
$(LOCOBJ)\Src\hal\device\hal_hw_spec.o: ".\Src\hal\device\hal_hw_spec.c"
	$(GCC) ".\Src\hal\device\hal_hw_spec.c" -o "$(LOCOBJ)\Src\hal\device\hal_hw_spec.o"
$(LOCOBJ)\Src\hal\device\hal_keyboard.o: ".\Src\hal\device\hal_keyboard.c"
	$(GCC) ".\Src\hal\device\hal_keyboard.c" -o "$(LOCOBJ)\Src\hal\device\hal_keyboard.o"
$(LOCOBJ)\Src\hal\device\hal_lcd.o: ".\Src\hal\device\hal_lcd.c"
	$(GCC) ".\Src\hal\device\hal_lcd.c" -o "$(LOCOBJ)\Src\hal\device\hal_lcd.o"
$(LOCOBJ)\Src\hal\ui\hal_raster.o: ".\Src\hal\ui\hal_raster.c" ".\Src\hal\ui\raster_font.h" ".\Inc\hal\ui\hal_raster.h"
	$(GCC) ".\Src\hal\ui\hal_raster.c" -o "$(LOCOBJ)\Src\hal\ui\hal_raster.o"
$(LOCOBJ)\Src\hal\device\hal_timer.o: ".\Src\hal\device\hal_timer.c"
	$(GCC) ".\Src\hal\device\hal_timer.c" -o "$(LOCOBJ)\Src\hal\device\hal_timer.o"
$(LOCOBJ)\Src\hps\encoding\hps_hex.o: ".\Src\hps\encoding\hps_hex.c" ".\Inc\hps\encoding\hps_hex.h"
	$(GCC_HPS) ".\Src\hps\encoding\hps_hex.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_hex.o"
$(LOCOBJ)\Src\hps\encoding\hps_number_text.o: ".\Src\hps\encoding\hps_number_text.c" ".\Inc\hps\encoding\hps_number_text.h"
	$(GCC_HPS) ".\Src\hps\encoding\hps_number_text.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_number_text.o"
$(LOCOBJ)\Src\hps\encoding\hps_bcd.o: ".\Src\hps\encoding\hps_bcd.c"
	$(GCC_HPS) ".\Src\hps\encoding\hps_bcd.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_bcd.o"
$(LOCOBJ)\Src\hps\container\hps_bitmap.o: ".\Src\hps\container\hps_bitmap.c" ".\Inc\hps\container\hps_bitmap.h"
	$(GCC_HPS) ".\Src\hps\container\hps_bitmap.c" -o "$(LOCOBJ)\Src\hps\container\hps_bitmap.o"
$(LOCOBJ)\Src\hps\container\hps_fixed_vec.o: ".\Src\hps\container\hps_fixed_vec.c"
	$(GCC_HPS) ".\Src\hps\container\hps_fixed_vec.c" -o "$(LOCOBJ)\Src\hps\container\hps_fixed_vec.o"
$(LOCOBJ)\Src\hps\geometry\coordinate.o: ".\Src\hps\geometry\coordinate.c"
	$(GCC_HPS) ".\Src\hps\geometry\coordinate.c" -o "$(LOCOBJ)\Src\hps\geometry\coordinate.o"
$(LOCOBJ)\Src\hps\string\hps_fixed_str.o: ".\Src\hps\string\hps_fixed_str.c"
	$(GCC_HPS) ".\Src\hps\string\hps_fixed_str.c" -o "$(LOCOBJ)\Src\hps\string\hps_fixed_str.o"
$(LOCOBJ)\Src\hps\base\hps_policy.o: ".\Src\hps\base\hps_policy.c"
	$(GCC_HPS) ".\Src\hps\base\hps_policy.c" -o "$(LOCOBJ)\Src\hps\base\hps_policy.o"
$(LOCOBJ)\Src\hps\time\hps_datetime.o: ".\Src\hps\time\hps_datetime.c"
	$(GCC_HPS) ".\Src\hps\time\hps_datetime.c" -o "$(LOCOBJ)\Src\hps\time\hps_datetime.o"
$(LOCOBJ)\Src\hps\log\hps_log.o: ".\Src\hps\log\hps_log.c"
	$(GCC_HPS) ".\Src\hps\log\hps_log.c" -o "$(LOCOBJ)\Src\hps\log\hps_log.o"
$(LOCOBJ)\Src\hps\memory\hps_bits.o: ".\Inc\hps\memory\hps_bits.h" ".\Src\hps\memory\hps_bits.c"
	$(GCC_HPS) ".\Src\hps\memory\hps_bits.c" -o "$(LOCOBJ)\Src\hps\memory\hps_bits.o"

$(LOCOBJ)\Src\hps\encoding\hps_binary.o: ".\Inc\hps\encoding\hps_binary.h" ".\Src\hps\encoding\hps_binary.c"
	$(GCC_HPS) ".\Src\hps\encoding\hps_binary.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_binary.o"

$(LOCOBJ)\Src\hps\memory\hps_sequence.o: ".\Inc\hps\memory\hps_sequence.h" ".\Inc\hps\memory\hps_memory_bytes.h" ".\Src\hps\memory\hps_sequence.c"
	$(GCC_HPS) ".\Src\hps\memory\hps_sequence.c" -o "$(LOCOBJ)\Src\hps\memory\hps_sequence.o"

$(LOCOBJ)\Src\hps\string\hps_string.o: ".\Inc\hps\string\hps_string.h" ".\Inc\hps\string\ascii.h" ".\Inc\hps\memory\hps_sequence.h" ".\Inc\hps\memory\hps_memory_bytes.h" ".\Inc\hps\encoding\hps_number_text.h" ".\Inc\hps\encoding\hps_hex.h" ".\Src\hps\string\hps_string.c"
	$(GCC_HPS) ".\Src\hps\string\hps_string.c" -o "$(LOCOBJ)\Src\hps\string\hps_string.o"

$(LOCOBJ)\Src\hps\memory\hps_byte_buffer.o: ".\Src\hps\memory\hps_byte_buffer.c" ".\Inc\hps\memory\hps_byte_buffer.h" ".\Inc\hps\memory\hps_memory.h"
	$(GCC_HPS) ".\Src\hps\memory\hps_byte_buffer.c" -o "$(LOCOBJ)\Src\hps\memory\hps_byte_buffer.o"
$(LOCOBJ)\Src\hps\memory\hps_mem.o: ".\Src\hps\memory\hps_mem.c"
	$(GCC_HPS) ".\Src\hps\memory\hps_mem.c" -o "$(LOCOBJ)\Src\hps\memory\hps_mem.o"
$(LOCOBJ)\Src\hps\memory\hps_region.o: ".\Src\hps\memory\hps_region.c"
	$(GCC_HPS) ".\Src\hps\memory\hps_region.c" -o "$(LOCOBJ)\Src\hps\memory\hps_region.o"
$(LOCOBJ)\Src\hps\memory\hps_mempool.o: ".\Src\hps\memory\hps_mempool.c"
	$(GCC_HPS) ".\Src\hps\memory\hps_mempool.c" -o "$(LOCOBJ)\Src\hps\memory\hps_mempool.o"
$(LOCOBJ)\Src\hps\ui\hps_menu.o: ".\Src\hps\ui\hps_menu.c"
	$(GCC_HPS) ".\Src\hps\ui\hps_menu.c" -o "$(LOCOBJ)\Src\hps\ui\hps_menu.o"
$(LOCOBJ)\Src\hps\i18n\hps_i18n.o: ".\Src\hps\i18n\hps_i18n.c" ".\Inc\hps\i18n\hps_i18n.h"
	$(GCC_HPS) ".\Src\hps\i18n\hps_i18n.c" -o "$(LOCOBJ)\Src\hps\i18n\hps_i18n.o"
$(LOCOBJ)\Src\hps\barcode\hps_barcode.o: ".\Src\hps\barcode\hps_barcode.c" ".\Inc\hps\barcode\hps_barcode.h"
	$(GCC_HPS) ".\Src\hps\barcode\hps_barcode.c" -o "$(LOCOBJ)\Src\hps\barcode\hps_barcode.o"
$(LOCOBJ)\Src\hps\time\hps_monotonic.o: ".\Src\hps\time\hps_monotonic.c"
	$(GCC_HPS) ".\Src\hps\time\hps_monotonic.c" -o "$(LOCOBJ)\Src\hps\time\hps_monotonic.o"
$(LOCOBJ)\Src\hps\net\hps_net.o: ".\Src\hps\net\hps_net.c"
	$(GCC_HPS) ".\Src\hps\net\hps_net.c" -o "$(LOCOBJ)\Src\hps\net\hps_net.o"
$(LOCOBJ)\Src\hps\ui\hps_rgb_color.o: ".\Src\hps\ui\hps_rgb_color.c"
	$(GCC_HPS) ".\Src\hps\ui\hps_rgb_color.c" -o "$(LOCOBJ)\Src\hps\ui\hps_rgb_color.o"
$(LOCOBJ)\Src\hps\sync\hps_sync.o: ".\Src\hps\sync\hps_sync.c"
	$(GCC_HPS) ".\Src\hps\sync\hps_sync.c" -o "$(LOCOBJ)\Src\hps\sync\hps_sync.o"
$(LOCOBJ)\Src\hps\time\hps_timeout.o: ".\Src\hps\time\hps_timeout.c"
	$(GCC_HPS) ".\Src\hps\time\hps_timeout.c" -o "$(LOCOBJ)\Src\hps\time\hps_timeout.o"
$(LOCOBJ)\Src\hps\time\hps_timer.o: ".\Src\hps\time\hps_timer.c"
	$(GCC_HPS) ".\Src\hps\time\hps_timer.c" -o "$(LOCOBJ)\Src\hps\time\hps_timer.o"
$(LOCOBJ)\hps_cache.o: ".\Src\hps\cache\cache.c"
	$(GCC_HPS) ".\Src\hps\cache\cache.c" -o "$(LOCOBJ)\hps_cache.o"
$(LOCOBJ)\hps_cache_result.o: ".\Src\hps\cache\cache_result.c"
	$(GCC_HPS) ".\Src\hps\cache\cache_result.c" -o "$(LOCOBJ)\hps_cache_result.o"
$(LOCOBJ)\hps_memory_store.o: ".\Src\hps\cache\memory_store.c"
	$(GCC_HPS) ".\Src\hps\cache\memory_store.c" -o "$(LOCOBJ)\hps_memory_store.o"
$(LOCOBJ)\hps_hash_map.o: ".\Src\hps\container\hash_map.c"
	$(GCC_HPS) ".\Src\hps\container\hash_map.c" -o "$(LOCOBJ)\hps_hash_map.o"
$(LOCOBJ)\hps_hash_map_result.o: ".\Src\hps\container\hash_map_result.c"
	$(GCC_HPS) ".\Src\hps\container\hash_map_result.c" -o "$(LOCOBJ)\hps_hash_map_result.o"
$(LOCOBJ)\hps_cstr.o: ".\Src\hps\string\cstr.c"
	$(GCC_HPS) ".\Src\hps\string\cstr.c" -o "$(LOCOBJ)\hps_cstr.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_bitmap.o: ".\Src\hps\iso8583\iso8583_bitmap.c" ".\Src\hps\iso8583\iso8583_internal.h" $(ISO8583_HEADERS) ".\Inc\hps\container\hps_bitmap.h" ".\Inc\hps\encoding\hps_hex.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_bitmap.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_bitmap.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_field_codec.o: ".\Src\hps\iso8583\iso8583_field_codec.c" ".\Src\hps\iso8583\iso8583_internal.h" $(ISO8583_HEADERS) ".\Inc\hps\container\hps_bitmap.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_field_codec.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_field_codec.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_dto.o: ".\Src\hps\iso8583\iso8583_dto.c" ".\Src\hps\iso8583\iso8583_internal.h" $(ISO8583_HEADERS)
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_dto.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_dto.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_wire.o: ".\Src\hps\iso8583\iso8583_wire.c" ".\Src\hps\iso8583\iso8583_internal.h" $(ISO8583_HEADERS)
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_wire.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_wire.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_engine.o: ".\Src\hps\iso8583\iso8583_engine.c" ".\Src\hps\iso8583\iso8583_internal.h" $(ISO8583_HEADERS) ".\Inc\hps\encoding\hps_hex.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_engine.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_engine.o"
$(LOCOBJ)\Src\app\iso8583\iso_transaction_mapper.o: ".\Src\app\iso8583\iso_transaction_mapper.c" ".\Inc\app\iso8583\iso_dto.h" ".\Inc\app\iso8583\iso_transaction_mapper.h"
	$(GCC_CORE) ".\Src\app\iso8583\iso_transaction_mapper.c" -o "$(LOCOBJ)\Src\app\iso8583\iso_transaction_mapper.o"
$(LOCOBJ)\Src\app\iso8583\iso_dto.o: ".\Src\app\iso8583\iso_dto.c" ".\Inc\app\iso8583\iso_dto.h" ".\Inc\app\iso8583\iso_transaction_mapper.h"
	$(GCC_CORE) ".\Src\app\iso8583\iso_dto.c" -o "$(LOCOBJ)\Src\app\iso8583\iso_dto.o"
$(LOCOBJ)\Src\app\merchant\business_id.o: ".\Src\app\merchant\business_id.c"
	$(GCC) ".\Src\app\merchant\business_id.c" -o "$(LOCOBJ)\Src\app\merchant\business_id.o"
$(LOCOBJ)\Src\app\protocol\iso8583_message.o: ".\Src\app\protocol\iso8583_message.c" ".\Inc\app\protocol\iso8583_message.h" ".\Inc\service\payment_switch.h"
	$(GCC) ".\Src\app\protocol\iso8583_message.c" -o "$(LOCOBJ)\Src\app\protocol\iso8583_message.o"
$(LOCOBJ)\Src\app\protocol\messaging.o: ".\Src\app\protocol\messaging.c" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\protocol\messaging.c" -o "$(LOCOBJ)\Src\app\protocol\messaging.o"
$(LOCOBJ)\Src\app\protocol\tms.o: ".\Src\app\protocol\tms.c" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\protocol\tms.c" -o "$(LOCOBJ)\Src\app\protocol\tms.o"
$(LOCOBJ)\Src\app\protocol\tms_comm_params.o: ".\Src\app\protocol\tms_comm_params.c"
	$(GCC) ".\Src\app\protocol\tms_comm_params.c" -o "$(LOCOBJ)\Src\app\protocol\tms_comm_params.o"
$(LOCOBJ)\Src\app\receipt\receipt.o: ".\Src\app\receipt\receipt.c" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\receipt\receipt.c" -o "$(LOCOBJ)\Src\app\receipt\receipt.o"
$(LOCOBJ)\Src\app\terminal\terminal_management.o: ".\Src\app\terminal\terminal_management.c" ".\Inc\hps\encoding\hps_hex.h" ".\Inc\app\config\terminal_config.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\terminal\terminal_management.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_management.o"
$(LOCOBJ)\Src\app\terminal\followup_queue.o: ".\Src\app\terminal\followup_queue.c"
	$(GCC) ".\Src\app\terminal\followup_queue.c" -o "$(LOCOBJ)\Src\app\terminal\followup_queue.o"
$(LOCOBJ)\Src\app\terminal\terminal_queue.o: ".\Src\app\terminal\terminal_queue.c" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\terminal\terminal_queue.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_queue.o"
$(LOCOBJ)\Src\app\terminal\terminal_reports.o: ".\Src\app\terminal\terminal_reports.c" ".\Inc\app\tx\transaction_debug.h" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\terminal\terminal_reports.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_reports.o"
$(LOCOBJ)\Src\app\terminal\terminal_shifts.o: ".\Src\app\terminal\terminal_shifts.c" ".\Inc\app\i18n\text.h" ".\Inc\app\i18n\text_catalog.h"
	$(GCC) ".\Src\app\terminal\terminal_shifts.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_shifts.o"
$(LOCOBJ)\Src\app\tlv\ber_tlv_debug.o: ".\Src\app\tlv\ber_tlv_debug.c"
	$(GCC_C89) ".\Src\app\tlv\ber_tlv_debug.c" -o "$(LOCOBJ)\Src\app\tlv\ber_tlv_debug.o"
$(LOCOBJ)\Src\hps\tlv\ber_tlv.o: ".\Src\hps\tlv\ber_tlv.c"
	$(GCC_HPS) ".\Src\hps\tlv\ber_tlv.c" -o "$(LOCOBJ)\Src\hps\tlv\ber_tlv.o"
$(LOCOBJ)\Src\app\tx\transaction_record.o: ".\Src\app\tx\transaction_record.c"
	$(GCC_CORE) ".\Src\app\tx\transaction_record.c" -o "$(LOCOBJ)\Src\app\tx\transaction_record.o"

$(LOCOBJ)\Src\app\i18n\app_lang.o: ".\Src\app\i18n\app_lang.c" ".\Inc\app\i18n\app_lang.h"
	$(GCC) ".\Src\app\i18n\app_lang.c" -o "$(LOCOBJ)\Src\app\i18n\app_lang.o"

$(LOCOBJ)\Src\app\config\terminal_purchase_mode.o: ".\Src\app\config\terminal_purchase_mode.c" ".\Inc\app\config\terminal_purchase_mode.h"
	$(GCC) ".\Src\app\config\terminal_purchase_mode.c" -o "$(LOCOBJ)\Src\app\config\terminal_purchase_mode.o"

$(LOCOBJ)\Src\app\customer\customer_result.o: ".\Src\app\customer\customer_result.c" ".\Inc\app\customer\customer_result.h"
	$(GCC) ".\Src\app\customer\customer_result.c" -o "$(LOCOBJ)\Src\app\customer\customer_result.o"

$(LOCOBJ)\Src\app\menu\menu_result.o: ".\Src\app\menu\menu_result.c" ".\Inc\app\menu\menu_result.h"
	$(GCC) ".\Src\app\menu\menu_result.c" -o "$(LOCOBJ)\Src\app\menu\menu_result.o"


$(LOCOBJ)\Src\app\customer\picc_test.o: ".\Src\app\customer\picc_test.c" ".\Inc\app\customer\picc_test.h"
	$(GCC) ".\Src\app\customer\picc_test.c" -o "$(LOCOBJ)\Src\app\customer\picc_test.o"

$(LOCOBJ)\Src\app\protocol\iso8583_message_traits.o: ".\Src\app\protocol\iso8583_message_traits.c" ".\Inc\app\protocol\iso8583_message.h"
	$(GCC) ".\Src\app\protocol\iso8583_message_traits.c" -o "$(LOCOBJ)\Src\app\protocol\iso8583_message_traits.o"

$(LOCOBJ)\Src\app\protocol\tms_traits.o: ".\Src\app\protocol\tms_traits.c" ".\Inc\app\protocol\tms.h"
	$(GCC) ".\Src\app\protocol\tms_traits.c" -o "$(LOCOBJ)\Src\app\protocol\tms_traits.o"

$(LOCOBJ)\Src\app\tx\service_type.o: ".\Src\app\tx\service_type.c" ".\Inc\app\tx\service_type.h"
	$(GCC) ".\Src\app\tx\service_type.c" -o "$(LOCOBJ)\Src\app\tx\service_type.o"

$(LOCOBJ)\Src\app\tx\simcard_operator.o: ".\Src\app\tx\simcard_operator.c" ".\Inc\app\tx\simcard_operator.h"
	$(GCC) ".\Src\app\tx\simcard_operator.c" -o "$(LOCOBJ)\Src\app\tx\simcard_operator.o"

$(LOCOBJ)\Src\app\ui\text_alignment.o: ".\Src\app\ui\text_alignment.c" ".\Inc\app\ui\text_alignment.h"
	$(GCC) ".\Src\app\ui\text_alignment.c" -o "$(LOCOBJ)\Src\app\ui\text_alignment.o"

$(LOCOBJ)\Src\app\time\time_type.o: ".\Src\app\time\time_type.c" ".\Inc\app\time\time_type.h"
	$(GCC) ".\Src\app\time\time_type.c" -o "$(LOCOBJ)\Src\app\time\time_type.o"

$(LOCOBJ)\Src\app\tx\topup_type.o: ".\Src\app\tx\topup_type.c" ".\Inc\app\tx\topup_type.h"
	$(GCC) ".\Src\app\tx\topup_type.c" -o "$(LOCOBJ)\Src\app\tx\topup_type.o"

$(LOCOBJ)\Src\app\tx\tx_op_type.o: ".\Src\app\tx\tx_op_type.c" ".\Inc\app\tx\tx_op_type.h"
	$(GCC) ".\Src\app\tx\tx_op_type.c" -o "$(LOCOBJ)\Src\app\tx\tx_op_type.o"

$(LOCOBJ)\Src\app\tx\tx_status.o: ".\Src\app\tx\tx_status.c" ".\Inc\app\tx\tx_status.h"
	$(GCC) ".\Src\app\tx\tx_status.c" -o "$(LOCOBJ)\Src\app\tx\tx_status.o"

$(LOCOBJ)\Src\app\ui\utility_traits.o: ".\Src\app\ui\utility_traits.c" ".\Inc\app\ui\utility.h"
	$(GCC) ".\Src\app\ui\utility_traits.c" -o "$(LOCOBJ)\Src\app\ui\utility_traits.o"

$(LOCOBJ)\Src\app\time\week_day.o: ".\Src\app\time\week_day.c" ".\Inc\app\time\week_day.h"
	$(GCC) ".\Src\app\time\week_day.c" -o "$(LOCOBJ)\Src\app\time\week_day.o"

$(LOCOBJ)\Src\hal\card\response_of_picc.o: ".\Src\hal\card\response_of_picc.c" ".\Inc\hal\card\response_of_picc.h"
	$(GCC) ".\Src\hal\card\response_of_picc.c" -o "$(LOCOBJ)\Src\hal\card\response_of_picc.o"

$(LOCOBJ)\Src\hal\net\connection_type.o: ".\Src\hal\net\connection_type.c" ".\Inc\hal\net\connection_type.h"
	$(GCC) ".\Src\hal\net\connection_type.c" -o "$(LOCOBJ)\Src\hal\net\connection_type.o"

$(LOCOBJ)\Src\hal\device\hal_battery_traits.o: ".\Src\hal\device\hal_battery_traits.c" ".\Inc\hal\device\hal_battery.h"
	$(GCC) ".\Src\hal\device\hal_battery_traits.c" -o "$(LOCOBJ)\Src\hal\device\hal_battery_traits.o"

$(LOCOBJ)\Src\hal\device\hardware_specification.o: ".\Src\hal\device\hardware_specification.c" ".\Inc\hal\device\hardware_specification.h"
	$(GCC) ".\Src\hal\device\hardware_specification.c" -o "$(LOCOBJ)\Src\hal\device\hardware_specification.o"

$(LOCOBJ)\Src\hal\device\terminal_model.o: ".\Src\hal\device\terminal_model.c" ".\Inc\hal\device\terminal_model.h"
	$(GCC) ".\Src\hal\device\terminal_model.c" -o "$(LOCOBJ)\Src\hal\device\terminal_model.o"

$(LOCOBJ)\Src\hal\net\net_transport_proto.o: ".\Src\hal\net\net_transport_proto.c" ".\Inc\hal\net\net_transport_proto.h"
	$(GCC) ".\Src\hal\net\net_transport_proto.c" -o "$(LOCOBJ)\Src\hal\net\net_transport_proto.o"

$(LOCOBJ)\Src\hps\base\hps_status.o: ".\Src\hps\base\hps_status.c" ".\Inc\hps\base\hps_status.h"
	$(GCC_HPS) ".\Src\hps\base\hps_status.c" -o "$(LOCOBJ)\Src\hps\base\hps_status.o"

$(LOCOBJ)\Src\hps\base\hps_object_text.o: ".\Src\hps\base\hps_object_text.c" ".\Inc\hps\base\hps_object_text.h"
	$(GCC_HPS) ".\Src\hps\base\hps_object_text.c" -o "$(LOCOBJ)\Src\hps\base\hps_object_text.o"

$(LOCOBJ)\Src\hps\container\map.o: ".\Src\hps\container\map.c" ".\Inc\hps\container\map.h"
	$(GCC_HPS) ".\Src\hps\container\map.c" -o "$(LOCOBJ)\Src\hps\container\map.o"

$(LOCOBJ)\Src\hps\encoding\hps_bcd_traits.o: ".\Src\hps\encoding\hps_bcd_traits.c" ".\Inc\hps\encoding\hps_bcd.h"
	$(GCC_HPS) ".\Src\hps\encoding\hps_bcd_traits.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_bcd_traits.o"

$(LOCOBJ)\Src\hps\iso8583\iso8583_field_content.o: ".\Src\hps\iso8583\iso8583_field_content.c" ".\Inc\hps\iso8583\iso8583_field_content.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_field_content.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_field_content.o"

$(LOCOBJ)\Src\hps\iso8583\iso8583_format.o: ".\Src\hps\iso8583\iso8583_format.c" ".\Inc\hps\iso8583\iso8583_format.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_format.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_format.o"

$(LOCOBJ)\Src\hps\iso8583\iso8583_len_type.o: ".\Src\hps\iso8583\iso8583_len_type.c" ".\Inc\hps\iso8583\iso8583_len_type.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_len_type.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_len_type.o"

$(LOCOBJ)\Src\hps\iso8583\iso8583_length_encoding.o: ".\Src\hps\iso8583\iso8583_length_encoding.c" ".\Inc\hps\iso8583\iso8583_length_encoding.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_length_encoding.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_length_encoding.o"

$(LOCOBJ)\Src\hps\iso8583\iso8583_pad.o: ".\Src\hps\iso8583\iso8583_pad.c" ".\Inc\hps\iso8583\iso8583_pad.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_pad.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_pad.o"

$(LOCOBJ)\Src\hps\iso8583\iso_mti_encoding.o: ".\Src\hps\iso8583\iso_mti_encoding.c" ".\Inc\hps\iso8583\iso_mti_encoding.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso_mti_encoding.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso_mti_encoding.o"

$(LOCOBJ)\Src\hps\memory\hps_allocator.o: ".\Src\hps\memory\hps_allocator.c" ".\Inc\hps\memory\hps_allocator.h"
	$(GCC_HPS) ".\Src\hps\memory\hps_allocator.c" -o "$(LOCOBJ)\Src\hps\memory\hps_allocator.o"

$(LOCOBJ)\Src\hps\memory\hps_arena.o: ".\Src\hps\memory\hps_arena.c" ".\Inc\hps\memory\hps_arena.h"
	$(GCC_HPS) ".\Src\hps\memory\hps_arena.c" -o "$(LOCOBJ)\Src\hps\memory\hps_arena.o"

$(LOCOBJ)\Src\hps\memory\hps_pool.o: ".\Src\hps\memory\hps_pool.c" ".\Inc\hps\memory\hps_pool.h"
	$(GCC_HPS) ".\Src\hps\memory\hps_pool.c" -o "$(LOCOBJ)\Src\hps\memory\hps_pool.o"

$(LOCOBJ)\Src\hps\memory\hps_slab_pool.o: ".\Src\hps\memory\hps_slab_pool.c" ".\Inc\hps\memory\hps_slab_pool.h"
	$(GCC_HPS) ".\Src\hps\memory\hps_slab_pool.c" -o "$(LOCOBJ)\Src\hps\memory\hps_slab_pool.o"

$(LOCOBJ)\Src\hps\net\hps_net_frame.o: ".\Src\hps\net\hps_net_frame.c" ".\Inc\hps\net\hps_net_frame.h"
	$(GCC_HPS) ".\Src\hps\net\hps_net_frame.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_frame.o"

$(LOCOBJ)\Src\hps\net\hps_net_media.o: ".\Src\hps\net\hps_net_media.c" ".\Inc\hps\net\hps_net_media.h"
	$(GCC_HPS) ".\Src\hps\net\hps_net_media.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_media.o"

$(LOCOBJ)\Src\hps\net\hps_net_proto.o: ".\Src\hps\net\hps_net_proto.c" ".\Inc\hps\net\hps_net_proto.h"
	$(GCC_HPS) ".\Src\hps\net\hps_net_proto.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_proto.o"

$(LOCOBJ)\Src\hps\net\hps_net_status.o: ".\Src\hps\net\hps_net_status.c" ".\Inc\hps\net\hps_net_status.h"
	$(GCC_HPS) ".\Src\hps\net\hps_net_status.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_status.o"

$(LOCOBJ)\Src\hps\sync\hps_lock_mode.o: ".\Src\hps\sync\hps_lock_mode.c" ".\Inc\hps\sync\hps_lock_mode.h"
	$(GCC_HPS) ".\Src\hps\sync\hps_lock_mode.c" -o "$(LOCOBJ)\Src\hps\sync\hps_lock_mode.o"

$(LOCOBJ)\Src\hps\time\hps_clock_ops.o: ".\Src\hps\time\hps_clock_ops.c" ".\Inc\hps\time\hps_clock_ops.h"
	$(GCC_HPS) ".\Src\hps\time\hps_clock_ops.c" -o "$(LOCOBJ)\Src\hps\time\hps_clock_ops.o"

$(LOCOBJ)\Src\hps\time\hps_interval_datetime.o: ".\Src\hps\time\hps_interval_datetime.c" ".\Inc\hps\time\hps_interval_datetime.h"
	$(GCC_HPS) ".\Src\hps\time\hps_interval_datetime.c" -o "$(LOCOBJ)\Src\hps\time\hps_interval_datetime.o"

$(LOCOBJ)\Src\hps\time\hps_timer_state.o: ".\Src\hps\time\hps_timer_state.c" ".\Inc\hps\time\hps_timer_state.h"
	$(GCC_HPS) ".\Src\hps\time\hps_timer_state.c" -o "$(LOCOBJ)\Src\hps\time\hps_timer_state.o"

$(LOCOBJ)\Src\hps\time\hps_weekday.o: ".\Src\hps\time\hps_weekday.c" ".\Inc\hps\time\hps_weekday.h"
	$(GCC_HPS) ".\Src\hps\time\hps_weekday.c" -o "$(LOCOBJ)\Src\hps\time\hps_weekday.o"

$(LOCOBJ)\Src\hps\ui\hps_input_mode.o: ".\Src\hps\ui\hps_input_mode.c" ".\Inc\hps\ui\hps_input_mode.h"
	$(GCC_HPS) ".\Src\hps\ui\hps_input_mode.c" -o "$(LOCOBJ)\Src\hps\ui\hps_input_mode.o"

$(LOCOBJ)\Src\hps\ui\hps_key.o: ".\Src\hps\ui\hps_key.c" ".\Inc\hps\ui\hps_key.h"
	$(GCC_HPS) ".\Src\hps\ui\hps_key.c" -o "$(LOCOBJ)\Src\hps\ui\hps_key.o"

$(LOCOBJ)\Src\hps\ui\hps_menu_result.o: ".\Src\hps\ui\hps_menu_result.c" ".\Inc\hps\ui\hps_menu_result.h"
	$(GCC_HPS) ".\Src\hps\ui\hps_menu_result.c" -o "$(LOCOBJ)\Src\hps\ui\hps_menu_result.o"

$(LOCOBJ)\Src\hps\ui\hps_rgb_color_traits.o: ".\Src\hps\ui\hps_rgb_color_traits.c" ".\Inc\hps\ui\hps_rgb_color.h"
	$(GCC_HPS) ".\Src\hps\ui\hps_rgb_color_traits.c" -o "$(LOCOBJ)\Src\hps\ui\hps_rgb_color_traits.o"

clean:
	@if exist "$(LOCOBJ)" del /s /q "$(LOCOBJ)\*.o"
	@if exist "$(LOCOBJ)\directories.stamp" del /q "$(LOCOBJ)\directories.stamp"
	del /q $(LOCOBJ)\$(NAME).elf
	del /q $(LOCOBJ)\$(NAME).dasm
	del /q $(LOCOBJ)\$(NAME).map
	del /q $(LOCOBJ)\$(NAME).sys
	del /q "$(LOCOBJ)\$(NAME)($(VERSION)).bin"

$(LOCOBJ)\Src\app\config\business_setting.o: ".\Src\app\config\business_setting.c" ".\Inc\app\config\business_setting.h"
	$(GCC) ".\Src\app\config\business_setting.c" -o "$(LOCOBJ)\Src\app\config\business_setting.o"
$(LOCOBJ)\Src\app\config\terminal_configuration_server.o: ".\Src\app\config\terminal_configuration_server.c" ".\Inc\app\config\terminal_configuration_server.h"
	$(GCC) ".\Src\app\config\terminal_configuration_server.c" -o "$(LOCOBJ)\Src\app\config\terminal_configuration_server.o"
$(LOCOBJ)\Src\app\config\terminal_display_options.o: ".\Src\app\config\terminal_display_options.c" ".\Inc\app\config\terminal_display_options.h"
	$(GCC) ".\Src\app\config\terminal_display_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_display_options.o"
$(LOCOBJ)\Src\app\config\terminal_options.o: ".\Src\app\config\terminal_options.c" ".\Inc\app\config\terminal_options.h"
	$(GCC) ".\Src\app\config\terminal_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_options.o"
$(LOCOBJ)\Src\app\config\terminal_receipts_options.o: ".\Src\app\config\terminal_receipts_options.c" ".\Inc\app\config\terminal_receipts_options.h"
	$(GCC) ".\Src\app\config\terminal_receipts_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_receipts_options.o"
$(LOCOBJ)\Src\app\config\terminal_sales_options.o: ".\Src\app\config\terminal_sales_options.c" ".\Inc\app\config\terminal_sales_options.h"
	$(GCC) ".\Src\app\config\terminal_sales_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_sales_options.o"
$(LOCOBJ)\Src\app\config\terminal_tms_server.o: ".\Src\app\config\terminal_tms_server.c" ".\Inc\app\config\terminal_tms_server.h"
	$(GCC) ".\Src\app\config\terminal_tms_server.c" -o "$(LOCOBJ)\Src\app\config\terminal_tms_server.o"
$(LOCOBJ)\Src\app\config\turning_ratings_setting.o: ".\Src\app\config\turning_ratings_setting.c" ".\Inc\app\config\turning_ratings_setting.h"
	$(GCC) ".\Src\app\config\turning_ratings_setting.c" -o "$(LOCOBJ)\Src\app\config\turning_ratings_setting.o"
$(LOCOBJ)\Src\app\merchant\merchant.o: ".\Src\app\merchant\merchant.c" ".\Inc\app\merchant\merchant.h"
	$(GCC) ".\Src\app\merchant\merchant.c" -o "$(LOCOBJ)\Src\app\merchant\merchant.o"
$(LOCOBJ)\Src\app\time\date_time.o: ".\Src\app\time\date_time.c" ".\Inc\app\time\date_time.h"
	$(GCC) ".\Src\app\time\date_time.c" -o "$(LOCOBJ)\Src\app\time\date_time.o"
$(LOCOBJ)\Src\app\time\interval_date_time.o: ".\Src\app\time\interval_date_time.c" ".\Inc\app\time\interval_date_time.h"
	$(GCC) ".\Src\app\time\interval_date_time.c" -o "$(LOCOBJ)\Src\app\time\interval_date_time.o"
$(LOCOBJ)\Src\hal\device\device.o: ".\Src\hal\device\device.c" ".\Inc\hal\device\device.h"
	$(GCC) ".\Src\hal\device\device.c" -o "$(LOCOBJ)\Src\hal\device\device.o"
$(LOCOBJ)\Src\hal\device\lcd_information.o: ".\Src\hal\device\lcd_information.c" ".\Inc\hal\device\lcd_information.h"
	$(GCC) ".\Src\hal\device\lcd_information.c" -o "$(LOCOBJ)\Src\hal\device\lcd_information.o"
$(LOCOBJ)\Src\hal\net\net_endpoint.o: ".\Src\hal\net\net_endpoint.c" ".\Inc\hal\net\net_endpoint.h"
	$(GCC) ".\Src\hal\net\net_endpoint.c" -o "$(LOCOBJ)\Src\hal\net\net_endpoint.o"
$(LOCOBJ)\Src\hal\net\wl_status.o: ".\Src\hal\net\wl_status.c" ".\Inc\hal\net\mobile_link.h"
	$(GCC) ".\Src\hal\net\wl_status.c" -o "$(LOCOBJ)\Src\hal\net\wl_status.o"
$(LOCOBJ)\Src\hps\container\hps_bytes_view.o: ".\Src\hps\container\hps_bytes_view.c" ".\Inc\hps\container\hps_bytes_view.h"
	$(GCC_HPS) ".\Src\hps\container\hps_bytes_view.c" -o "$(LOCOBJ)\Src\hps\container\hps_bytes_view.o"
$(LOCOBJ)\Src\hps\container\hps_str_view.o: ".\Src\hps\container\hps_str_view.c" ".\Inc\hps\container\hps_str_view.h"
	$(GCC_HPS) ".\Src\hps\container\hps_str_view.c" -o "$(LOCOBJ)\Src\hps\container\hps_str_view.o"
$(LOCOBJ)\Src\hps\geometry\size.o: ".\Src\hps\geometry\size.c" ".\Inc\hps\geometry\size.h"
	$(GCC_HPS) ".\Src\hps\geometry\size.c" -o "$(LOCOBJ)\Src\hps\geometry\size.o"
$(LOCOBJ)\Src\hps\i18n\hps_i18n_language.o: ".\Src\hps\i18n\hps_i18n_language.c" ".\Inc\hps\i18n\hps_i18n.h"
	$(GCC_HPS) ".\Src\hps\i18n\hps_i18n_language.c" -o "$(LOCOBJ)\Src\hps\i18n\hps_i18n_language.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_field_def.o: ".\Src\hps\iso8583\iso8583_field_def.c" ".\Inc\hps\iso8583\iso8583_field_def.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_field_def.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_field_def.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_length.o: ".\Src\hps\iso8583\iso8583_length.c" ".\Inc\hps\iso8583\iso8583_length.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_length.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_length.o"
$(LOCOBJ)\Src\hps\iso8583\iso8583_mti.o: ".\Src\hps\iso8583\iso8583_mti.c" ".\Inc\hps\iso8583\iso8583_mti.h"
	$(GCC_HPS) ".\Src\hps\iso8583\iso8583_mti.c" -o "$(LOCOBJ)\Src\hps\iso8583\iso8583_mti.o"
$(LOCOBJ)\Src\hps\memory\hps_mempool_stats.o: ".\Src\hps\memory\hps_mempool_stats.c" ".\Inc\hps\memory\hps_mempool_stats.h"
	$(GCC_HPS) ".\Src\hps\memory\hps_mempool_stats.c" -o "$(LOCOBJ)\Src\hps\memory\hps_mempool_stats.o"
$(LOCOBJ)\Src\hps\net\hps_net_endpoint.o: ".\Src\hps\net\hps_net_endpoint.c" ".\Inc\hps\net\hps_net_endpoint.h"
	$(GCC_HPS) ".\Src\hps\net\hps_net_endpoint.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_endpoint.o"
$(LOCOBJ)\Src\hps\time\hps_timer_snapshot.o: ".\Src\hps\time\hps_timer_snapshot.c" ".\Inc\hps\time\hps_timer_snapshot.h"
	$(GCC_HPS) ".\Src\hps\time\hps_timer_snapshot.c" -o "$(LOCOBJ)\Src\hps\time\hps_timer_snapshot.o"
$(LOCOBJ)\Src\hps\ui\hps_input_spec.o: ".\Src\hps\ui\hps_input_spec.c" ".\Inc\hps\ui\hps_input_spec.h"
	$(GCC_HPS) ".\Src\hps\ui\hps_input_spec.c" -o "$(LOCOBJ)\Src\hps\ui\hps_input_spec.o"
