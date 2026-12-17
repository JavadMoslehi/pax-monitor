#created by gcc template
SDKDIRECTORY    = C:\PaxPayPro2014
path      =$(SDKDIRECTORY)\build\gcc410\bin
NAME      = PaxMonitor
VERSION_APN     =   2.4
VERSION_SEPARATOR_1 = .
VERSION_GENERAL	=   P001
VERSION_SEPARATOR_2 = .
VERSION_SUB     =   013
VERSION_SEPARATOR_3 = .
VERSION_TYPE = "R"

VERSION     =$(VERSION_APN)$(VERSION_SEPARATOR_1)$(VERSION_GENERAL)$(VERSION_SEPARATOR_2)$(VERSION_SUB)$(VERSION_SEPARATOR_3)$(VERSION_TYPE)
GCCDIR    = $(SDKDIRECTORY)\build\gcc410
GCCBIN    = $(GCCDIR)\bin
GCCLIB    = -L. -L$(GCCDIR)\lib
LOCOBJ    = .\obj_Sxx
POSLIBDIR = $(SDKDIRECTORY)\postype\Sxx
POSLIB    = s80api

# GCC runtime headers are needed by all C targets. PAL adds the vendor SDK separately.
COREINC   = -I.\Inc -isystem $(GCCDIR)\lib\gcc\arm-elf\4.1.0\include -isystem $(GCCDIR)\include -isystem $(GCCDIR)\arm-elf\include

ASM       = $(GCCBIN)\arm-elf-gcc -Os -msoft-float -mlittle-endian -ffunction-sections -D_S80_POS $(PALINC) -c -Wall
!IF "$(POS_CONFIGURATION)" == "Debug" || "$(POS_CONFIGURATION)" == ""
FOLLOWUP_DEFINE = -DPOS_DEBUG_FOLLOWUP=1
!MESSAGE Support follow-up tests enabled
!ELSE
FOLLOWUP_DEFINE =
!ENDIF
GCC       = $(GCCBIN)\arm-elf-gcc $(FOLLOWUP_DEFINE) -std=gnu99 -fno-builtin -Os -msoft-float -mlittle-endian -ffunction-sections $(COREINC) -c -w
PALINC    = $(COREINC) -I.\Src -I.\Src\pal\sdk -I$(SDKDIRECTORY)\include
GCC_PAL   = $(GCCBIN)\arm-elf-gcc -std=gnu99 -fno-builtin -Os -msoft-float -mlittle-endian -ffunction-sections -D_S80_POS $(PALINC) -c -w
GCC_CORE  = $(GCCBIN)\arm-elf-gcc -std=c99 -pedantic -Os -msoft-float -mlittle-endian -ffunction-sections $(COREINC) -c -Wall -Wextra
GCC_C89   = $(GCCBIN)\arm-elf-gcc -std=c89 -pedantic-errors -Os -msoft-float -mlittle-endian -ffunction-sections $(COREINC) -c -Wall -Wextra -ffreestanding -fno-builtin
GCC_HPS   = $(GCC_C89)

LINK      = $(GCCBIN)\arm-elf-ld -T$(POSLIBDIR)\mldscript_s80 -Map $(LOCOBJ)\$(NAME).map --gc-sections --cref -nostartfiles $(GCCLIB) -L$(POSLIBDIR)
ISO8583_HEADERS = ".\Inc\hps\iso8583\iso8583_format.h" ".\Inc\hps\iso8583\iso8583_mti.h" ".\Inc\hps\iso8583\iso8583_bitmap.h" \
    ".\Inc\hps\iso8583\iso8583_field.h" ".\Inc\hps\iso8583\iso8583_field_codec.h" ".\Inc\hps\iso8583\iso8583_field_content.h" \
    ".\Inc\hps\iso8583\iso8583_field_def.h" ".\Inc\hps\iso8583\iso8583_len_type.h" ".\Inc\hps\iso8583\iso8583_length.h" \
    ".\Inc\hps\iso8583\iso8583_length_encoding.h" ".\Inc\hps\iso8583\iso8583_pad.h" ".\Inc\hps\iso8583\iso8583_profile.h" \
    ".\Inc\hps\iso8583\iso8583_dto.h" ".\Inc\hps\iso8583\iso8583_wire.h" ".\Inc\hps\iso8583\iso8583_engine.h"

OBJ       = $(LOCOBJ)\init.o \
            $(LOCOBJ)\CppInit.o \
            $(LOCOBJ)\Src\app\startup\app_main.o \
            $(LOCOBJ)\Src\__head.o \
            $(LOCOBJ)\Src\app\menu\app_menu.o \
            $(LOCOBJ)\Src\app\ui\app_ui.o \
            $(LOCOBJ)\Src\app\customer\customer.o \
            $(LOCOBJ)\Src\app\log\debug.o \
            $(LOCOBJ)\Src\app\startup\event_management.o \
            $(LOCOBJ)\Src\app\i18n\language.o \
            $(LOCOBJ)\Src\app\terminal\terminal.o \
            $(LOCOBJ)\Src\app\tx\transaction.o \
            $(LOCOBJ)\Src\app\tx\transaction_debug.o \
            $(LOCOBJ)\Src\app\tx\transaction_storage.o \
            $(LOCOBJ)\Src\app\ui\utility.o \
            $(LOCOBJ)\Src\app\config\terminal_config.o \
            $(LOCOBJ)\Src\app\crypto\des_block.o \
            $(LOCOBJ)\Src\app\crypto\des.o \
            $(LOCOBJ)\Src\app\ecd\ecd_iso8583_profile.o \
            $(LOCOBJ)\Src\app\ecd\ecd_switch_codec.o \
            $(LOCOBJ)\Src\app\ecd\ecd_tlv.o \
            $(LOCOBJ)\Src\app\ecd\ecd_transaction_dto.o \
            $(LOCOBJ)\Src\app\emv\emv.o \
            $(LOCOBJ)\Src\app\emv\kahroba.o \
            $(LOCOBJ)\Src\hal\platform\hal.o \
            $(LOCOBJ)\Src\service\payment_exchange.o \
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
            $(LOCOBJ)\Src\hal\device\hal_timer.o \
            $(LOCOBJ)\Src\hps\encoding\hps_hex.o \
            $(LOCOBJ)\Src\hps\encoding\hps_number_text.o \
            $(LOCOBJ)\Src\hps\encoding\hps_bcd.o \
            $(LOCOBJ)\Src\pal\ui\pal_bitmap.o \
            $(LOCOBJ)\Src\hps\container\hps_bitmap.o \
            $(LOCOBJ)\Src\hps\container\hps_fixed_vec.o \
            $(LOCOBJ)\Src\hps\geometry\coordinate.o \
            $(LOCOBJ)\Src\hps\string\hps_fixed_str.o \
            $(LOCOBJ)\Src\hps\base\hps_policy.o \
            $(LOCOBJ)\Src\hps\time\hps_datetime.o \
            $(LOCOBJ)\Src\hps\log\hps_log.o \
            $(LOCOBJ)\Src\hps\memory\hps_byte_buffer.o \
            $(LOCOBJ)\Src\hps\memory\hps_mem.o \
            $(LOCOBJ)\Src\hps\memory\hps_region.o \
            $(LOCOBJ)\Src\hps\memory\hps_mempool.o \
            $(LOCOBJ)\Src\hps\ui\hps_menu.o \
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
            $(LOCOBJ)\Src\pal\ui\pal_display.o \
            $(LOCOBJ)\Src\pal\ui\pal_font.o \
            $(LOCOBJ)\Src\pal\platform\pal_platform.o \
            $(LOCOBJ)\Src\pal\printer\pal_printer.o \
            $(LOCOBJ)\Src\pal\net\pal_ssl.o \
            $(LOCOBJ)\Src\pal\storage\pal_storage.o \
            $(LOCOBJ)\Src\pal\net\pal_wifi.o \
            $(LOCOBJ)\Src\pal\net\pal_wireless.o \
            $(LOCOBJ)\Src\pal\monitor\pal_clock.o \
            $(LOCOBJ)\Src\pal\monitor\pal_keyboard.o \
            $(LOCOBJ)\Src\pal\monitor\pal_magcard.o \
            $(LOCOBJ)\Src\pal\monitor\pal_monotonic.o \
            $(LOCOBJ)\Src\pal\monitor\pal_serial.o \
            $(LOCOBJ)\Src\pal\monitor\pal_system.o \
            $(LOCOBJ)\Src\pal\monitor\pal_timer.o \
            $(LOCOBJ)\Src\pal\posix\pal_posix_sync.o \
            $(LOCOBJ)\Src\pal\win32\pal_win32_sync.o \
            $(LOCOBJ)\Src\app\protocol\iso8583_message.o \
            $(LOCOBJ)\Src\app\protocol\messaging.o \
            $(LOCOBJ)\Src\app\protocol\monitor_ecd_bridge.o \
            $(LOCOBJ)\Src\app\protocol\tms.o \
            $(LOCOBJ)\Src\app\protocol\tms_comm_params.o \
            $(LOCOBJ)\Src\app\receipt\receipt.o \
            $(LOCOBJ)\Src\app\terminal\terminal_management.o \
            $(LOCOBJ)\Src\app\terminal\terminal_queue.o \
            $(LOCOBJ)\Src\app\terminal\terminal_reports.o \
            $(LOCOBJ)\Src\app\terminal\terminal_shifts.o \
            $(LOCOBJ)\Src\app\tlv\ber_tlv_debug.o \
            $(LOCOBJ)\Src\hps\tlv\ber_tlv.o \
            $(LOCOBJ)\Src\app\tx\transaction_record.o \
            $(LOCOBJ)\Src\app\i18n\app_lang.o \
            $(LOCOBJ)\Src\app\config\terminal_purchase_mode.o \
            $(LOCOBJ)\Src\app\customer\customer_result.o \
            $(LOCOBJ)\Src\app\ecd\txn_op_type.o \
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
            $(LOCOBJ)\Src\hps\ui\hps_rgb_color_traits.o \
            $(LOCOBJ)\Src\pal\storage\direction_of_move_in_file.o \
            $(LOCOBJ)\Src\pal\storage\file_seek.o \
            $(LOCOBJ)\Src\pal\ui\font_size.o \
            $(LOCOBJ)\Src\pal\ui\font_target.o \
            $(LOCOBJ)\Src\pal\printer\print_type.o \
            $(LOCOBJ)\Src\pal\storage\storage_ops.o \
            $(LOCOBJ)\Src\pal\card\pal_picc.o \
            $(LOCOBJ)\Src\pal\monitor\pal_app_entry.o \
            $(LOCOBJ)\Src\pal\net\pal_network_io.o \
            $(LOCOBJ)\Src\pal\net\pal_tms.o \
            $(LOCOBJ)\Src\pal\ui\pal_screen_io.o

$(NAME).elf: $(OBJ) .\makefile
	$(LINK) -o $(LOCOBJ)\$(NAME).elf $(OBJ) --start-group "C:\PaxPayPro2014\lib\libpaxarfa.a" "C:\PaxPayPro2014\lib\libssls80_Release.a" "C:\PaxPayPro2014\lib\libBarcodePrint(V03)_20160425.a"  -l$(POSLIB) -lc -lgcc --end-group
	arm-elf-readelf -a $(LOCOBJ)\$(NAME).elf > $(LOCOBJ)\$(NAME).sys
	arm-elf-objdump -D -S $(LOCOBJ)\$(NAME).elf > $(LOCOBJ)\$(NAME).dasm
	elftobin $(LOCOBJ)\$(NAME).elf $(LOCOBJ)\$(NAME)($(VERSION)).bin PAX-S80-MAPP

$(OBJ): $(LOCOBJ)\directories.stamp

$(LOCOBJ)\directories.stamp: .\makefile
	@if not exist "$(LOCOBJ)\Src\app" mkdir "$(LOCOBJ)\Src\app"
	@if not exist "$(LOCOBJ)\Src\service" mkdir "$(LOCOBJ)\Src\service"
	@if not exist "$(LOCOBJ)\Src\app\config" mkdir "$(LOCOBJ)\Src\app\config"
	@if not exist "$(LOCOBJ)\Src\app\crypto" mkdir "$(LOCOBJ)\Src\app\crypto"
	@if not exist "$(LOCOBJ)\Src\app\ecd" mkdir "$(LOCOBJ)\Src\app\ecd"
	@if not exist "$(LOCOBJ)\Src\app\emv" mkdir "$(LOCOBJ)\Src\app\emv"
	@if not exist "$(LOCOBJ)\Src\hal\card" mkdir "$(LOCOBJ)\Src\hal\card"
	@if not exist "$(LOCOBJ)\Src\hal\device" mkdir "$(LOCOBJ)\Src\hal\device"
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

$(LOCOBJ)\init.o: "$(POSLIBDIR)\init_s80.s"
	$(ASM) "$(POSLIBDIR)\init_s80.s" -o "$(LOCOBJ)\init.o"
$(LOCOBJ)\CppInit.o: "$(GCCDIR)\lib\CppInit.c"
	$(GCC_PAL) "$(GCCDIR)\lib\CppInit.c" -o "$(LOCOBJ)\CppInit.o"
$(LOCOBJ)\Src\app\startup\app_main.o: ".\Src\app\startup\app_main.c"
	$(GCC) ".\Src\app\startup\app_main.c" -o "$(LOCOBJ)\Src\app\startup\app_main.o"
$(LOCOBJ)\Src\__head.o: ".\Src\pal\monitor\__head.c"
	$(GCC_PAL) ".\Src\pal\monitor\__head.c" -o "$(LOCOBJ)\Src\__head.o"
$(LOCOBJ)\Src\app\menu\app_menu.o: ".\Src\app\menu\app_menu.c" ".\Inc\app\terminal\terminal.h"
	$(GCC) ".\Src\app\menu\app_menu.c" -o "$(LOCOBJ)\Src\app\menu\app_menu.o"
$(LOCOBJ)\Src\app\ui\app_ui.o: ".\Src\app\ui\app_ui.c" ".\Inc\app\ui\ui_dialog_lines.h" ".\Inc\app\terminal\terminal.h"
	$(GCC) ".\Src\app\ui\app_ui.c" -o "$(LOCOBJ)\Src\app\ui\app_ui.o"
$(LOCOBJ)\Src\app\customer\customer.o: ".\Src\app\customer\customer.c" ".\Inc\hps\encoding\hps_hex.h" ".\Inc\app\tx\transaction_debug.h"
	$(GCC) ".\Src\app\customer\customer.c" -o "$(LOCOBJ)\Src\app\customer\customer.o"
$(LOCOBJ)\Src\app\log\debug.o: ".\Src\app\log\debug.c"
	$(GCC_C89) ".\Src\app\log\debug.c" -o "$(LOCOBJ)\Src\app\log\debug.o"
$(LOCOBJ)\Src\app\startup\event_management.o: ".\Src\app\startup\event_management.c" ".\Inc\app\terminal\terminal.h" ".\Inc\pal\monitor\pal_timer.h" ".\Inc\app\config\terminal_config.h"
	$(GCC) ".\Src\app\startup\event_management.c" -o "$(LOCOBJ)\Src\app\startup\event_management.o"
$(LOCOBJ)\Src\app\i18n\language.o: ".\Src\app\i18n\language.c"
	$(GCC) ".\Src\app\i18n\language.c" -o "$(LOCOBJ)\Src\app\i18n\language.o"
$(LOCOBJ)\Src\app\terminal\terminal.o: ".\Src\app\terminal\terminal.c" ".\Inc\app\terminal\terminal.h"
	$(GCC) ".\Src\app\terminal\terminal.c" -o "$(LOCOBJ)\Src\app\terminal\terminal.o"
$(LOCOBJ)\Src\app\tx\transaction.o: ".\Src\app\tx\transaction.c" ".\Inc\app\tx\transaction_debug.h"
	$(GCC) ".\Src\app\tx\transaction.c" -o "$(LOCOBJ)\Src\app\tx\transaction.o"
$(LOCOBJ)\Src\app\tx\transaction_debug.o: ".\Src\app\tx\transaction_debug.c" ".\Inc\app\tx\transaction_debug.h"
	$(GCC_C89) ".\Src\app\tx\transaction_debug.c" -o "$(LOCOBJ)\Src\app\tx\transaction_debug.o"
$(LOCOBJ)\Src\app\tx\transaction_storage.o: ".\Src\app\tx\transaction_storage.c" ".\Inc\app\tx\transaction_storage.h"
	$(GCC_C89) ".\Src\app\tx\transaction_storage.c" -o "$(LOCOBJ)\Src\app\tx\transaction_storage.o"
$(LOCOBJ)\Src\app\ui\utility.o: ".\Src\app\ui\utility.c"
	$(GCC) ".\Src\app\ui\utility.c" -o "$(LOCOBJ)\Src\app\ui\utility.o"
$(LOCOBJ)\Src\app\config\terminal_config.o: ".\Src\app\config\terminal_config.c" ".\Inc\app\protocol\monitor_ecd_bridge.h" ".\Inc\app\config\terminal_config.h" ".\Inc\hps\base\hps_policy.h"
	$(GCC) ".\Src\app\config\terminal_config.c" -o "$(LOCOBJ)\Src\app\config\terminal_config.o"
$(LOCOBJ)\Src\app\crypto\des_block.o: ".\Src\app\crypto\des_block.c" ".\Inc\app\crypto\des_block.h" ".\Inc\hps\memory\hps_memory.h"
	$(GCC_CORE) -ffreestanding -fno-builtin ".\Src\app\crypto\des_block.c" -o "$(LOCOBJ)\Src\app\crypto\des_block.o"
$(LOCOBJ)\Src\app\crypto\des.o: ".\Src\app\crypto\des.c"
	$(GCC) ".\Src\app\crypto\des.c" -o "$(LOCOBJ)\Src\app\crypto\des.o"
$(LOCOBJ)\Src\app\ecd\ecd_iso8583_profile.o: ".\Src\app\ecd\ecd_iso8583_profile.c" ".\Inc\app\ecd\ecd_iso8583_profile.h" $(ISO8583_HEADERS)
	$(GCC_CORE) ".\Src\app\ecd\ecd_iso8583_profile.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_iso8583_profile.o"
$(LOCOBJ)\Src\app\ecd\ecd_switch_codec.o: ".\Src\app\ecd\ecd_switch_codec.c" ".\Inc\app\ecd\ecd_switch_codec.h" ".\Inc\app\ecd\ecd_iso8583_profile.h" $(ISO8583_HEADERS) ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) ".\Src\app\ecd\ecd_switch_codec.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_switch_codec.o"
$(LOCOBJ)\Src\app\ecd\ecd_tlv.o: ".\Src\app\ecd\ecd_tlv.c" ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) ".\Src\app\ecd\ecd_tlv.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_tlv.o"
$(LOCOBJ)\Src\app\ecd\ecd_transaction_dto.o: ".\Src\app\ecd\ecd_transaction_dto.c" ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) ".\Src\app\ecd\ecd_transaction_dto.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_transaction_dto.o"
$(LOCOBJ)\Src\app\emv\emv.o: ".\Src\app\emv\emv.c"
	$(GCC) ".\Src\app\emv\emv.c" -o "$(LOCOBJ)\Src\app\emv\emv.o"
$(LOCOBJ)\Src\app\emv\kahroba.o: ".\Src\app\emv\kahroba.c" ".\Inc\hps\encoding\hps_hex.h"
	$(GCC) ".\Src\app\emv\kahroba.c" -o "$(LOCOBJ)\Src\app\emv\kahroba.o"
$(LOCOBJ)\Src\hal\platform\hal.o: ".\Src\hal\platform\hal.c"
	$(GCC) ".\Src\hal\platform\hal.c" -o "$(LOCOBJ)\Src\hal\platform\hal.o"
$(LOCOBJ)\Src\service\payment_exchange.o: ".\Src\service\payment_exchange.c" ".\Inc\hal\net\hal_network_io.h" ".\Inc\service\payment_switch.h"
	$(GCC) ".\Src\service\payment_exchange.c" -o "$(LOCOBJ)\Src\service\payment_exchange.o"
$(LOCOBJ)\Src\hal\net\hal_network_io.o: ".\Src\hal\net\hal_network_io.c" ".\Inc\hal\net\hal_network_io.h" ".\Inc\service\payment_switch.h"
	$(GCC) ".\Src\hal\net\hal_network_io.c" -o "$(LOCOBJ)\Src\hal\net\hal_network_io.o"
$(LOCOBJ)\Src\hal\net\hal_net.o: ".\Src\hal\net\hal_net.c" ".\Inc\hps\memory\hps_byte_buffer.h" ".\Inc\app\tx\transaction_debug.h" ".\Inc\app\protocol\monitor_ecd_bridge.h"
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
$(LOCOBJ)\Src\hal\device\hal_timer.o: ".\Src\hal\device\hal_timer.c"
	$(GCC) ".\Src\hal\device\hal_timer.c" -o "$(LOCOBJ)\Src\hal\device\hal_timer.o"
$(LOCOBJ)\Src\hps\encoding\hps_hex.o: ".\Src\hps\encoding\hps_hex.c" ".\Inc\hps\encoding\hps_hex.h"
	$(GCC_HPS) ".\Src\hps\encoding\hps_hex.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_hex.o"
$(LOCOBJ)\Src\hps\encoding\hps_number_text.o: ".\Src\hps\encoding\hps_number_text.c" ".\Inc\hps\encoding\hps_number_text.h"
	$(GCC_HPS) ".\Src\hps\encoding\hps_number_text.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_number_text.o"
$(LOCOBJ)\Src\hps\encoding\hps_bcd.o: ".\Src\hps\encoding\hps_bcd.c"
	$(GCC_HPS) ".\Src\hps\encoding\hps_bcd.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_bcd.o"
$(LOCOBJ)\Src\pal\ui\pal_bitmap.o: ".\Src\pal\ui\pal_bitmap.c"
	$(GCC_PAL) ".\Src\pal\ui\pal_bitmap.c" -o "$(LOCOBJ)\Src\pal\ui\pal_bitmap.o"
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
$(LOCOBJ)\Src\pal\ui\pal_display.o: ".\Src\pal\ui\pal_display.c"
	$(GCC_PAL) ".\Src\pal\ui\pal_display.c" -o "$(LOCOBJ)\Src\pal\ui\pal_display.o"
$(LOCOBJ)\Src\pal\ui\pal_font.o: ".\Src\pal\ui\pal_font.c"
	$(GCC_PAL) ".\Src\pal\ui\pal_font.c" -o "$(LOCOBJ)\Src\pal\ui\pal_font.o"
$(LOCOBJ)\Src\pal\platform\pal_platform.o: ".\Src\pal\platform\pal_platform.c"
	$(GCC_PAL) ".\Src\pal\platform\pal_platform.c" -o "$(LOCOBJ)\Src\pal\platform\pal_platform.o"
$(LOCOBJ)\Src\pal\printer\pal_printer.o: ".\Src\pal\printer\pal_printer.c"
	$(GCC_PAL) ".\Src\pal\printer\pal_printer.c" -o "$(LOCOBJ)\Src\pal\printer\pal_printer.o"
$(LOCOBJ)\Src\pal\net\pal_ssl.o: ".\Src\pal\net\pal_ssl.c"
	$(GCC_PAL) ".\Src\pal\net\pal_ssl.c" -o "$(LOCOBJ)\Src\pal\net\pal_ssl.o"
$(LOCOBJ)\Src\pal\storage\pal_storage.o: ".\Src\pal\storage\pal_storage.c"
	$(GCC_PAL) ".\Src\pal\storage\pal_storage.c" -o "$(LOCOBJ)\Src\pal\storage\pal_storage.o"
$(LOCOBJ)\Src\pal\net\pal_wifi.o: ".\Src\pal\net\pal_wifi.c"
	$(GCC_PAL) ".\Src\pal\net\pal_wifi.c" -o "$(LOCOBJ)\Src\pal\net\pal_wifi.o"
$(LOCOBJ)\Src\pal\net\pal_wireless.o: ".\Src\pal\net\pal_wireless.c" ".\Inc\pal\net\pal_wireless.h"
	$(GCC_PAL) ".\Src\pal\net\pal_wireless.c" -o "$(LOCOBJ)\Src\pal\net\pal_wireless.o"
$(LOCOBJ)\Src\pal\monitor\pal_clock.o: ".\Src\pal\monitor\pal_clock.c"
	$(GCC_PAL) ".\Src\pal\monitor\pal_clock.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_clock.o"
$(LOCOBJ)\Src\pal\monitor\pal_keyboard.o: ".\Src\pal\monitor\pal_keyboard.c"
	$(GCC_PAL) ".\Src\pal\monitor\pal_keyboard.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_keyboard.o"
$(LOCOBJ)\Src\pal\monitor\pal_magcard.o: ".\Src\pal\monitor\pal_magcard.c"
	$(GCC_PAL) ".\Src\pal\monitor\pal_magcard.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_magcard.o"
$(LOCOBJ)\Src\pal\monitor\pal_monotonic.o: ".\Src\pal\monitor\pal_monotonic.c"
	$(GCC_PAL) ".\Src\pal\monitor\pal_monotonic.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_monotonic.o"
$(LOCOBJ)\Src\pal\monitor\pal_serial.o: ".\Src\pal\monitor\pal_serial.c"
	$(GCC_PAL) ".\Src\pal\monitor\pal_serial.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_serial.o"
$(LOCOBJ)\Src\pal\monitor\pal_system.o: ".\Src\pal\monitor\pal_system.c" ".\Inc\pal\monitor\pal_system.h" ".\Inc\hps\memory\hps_memory.h"
	$(GCC_PAL) ".\Src\pal\monitor\pal_system.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_system.o"
$(LOCOBJ)\Src\pal\monitor\pal_timer.o: ".\Src\pal\monitor\pal_timer.c"
	$(GCC_PAL) ".\Src\pal\monitor\pal_timer.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_timer.o"
$(LOCOBJ)\Src\pal\posix\pal_posix_sync.o: ".\Src\pal\posix\pal_posix_sync.c"
	$(GCC_PAL) ".\Src\pal\posix\pal_posix_sync.c" -o "$(LOCOBJ)\Src\pal\posix\pal_posix_sync.o"
$(LOCOBJ)\Src\pal\win32\pal_win32_sync.o: ".\Src\pal\win32\pal_win32_sync.c"
	$(GCC_PAL) ".\Src\pal\win32\pal_win32_sync.c" -o "$(LOCOBJ)\Src\pal\win32\pal_win32_sync.o"
$(LOCOBJ)\Src\app\protocol\iso8583_message.o: ".\Src\app\protocol\iso8583_message.c" ".\Inc\app\protocol\iso8583_message.h" ".\Inc\app\protocol\monitor_ecd_bridge.h"
	$(GCC) ".\Src\app\protocol\iso8583_message.c" -o "$(LOCOBJ)\Src\app\protocol\iso8583_message.o"
$(LOCOBJ)\Src\app\protocol\messaging.o: ".\Src\app\protocol\messaging.c"
	$(GCC) ".\Src\app\protocol\messaging.c" -o "$(LOCOBJ)\Src\app\protocol\messaging.o"
$(LOCOBJ)\Src\app\protocol\monitor_ecd_bridge.o: ".\Src\app\protocol\monitor_ecd_bridge.c" ".\Inc\hps\memory\hps_byte_buffer.h" ".\Inc\app\crypto\des_block.h" ".\Inc\pal\monitor\pal_system.h" ".\Inc\app\protocol\monitor_ecd_bridge.h" ".\Inc\app\ecd\ecd_iso8583_profile.h" ".\Inc\app\config\terminal_config.h" ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC) ".\Src\app\protocol\monitor_ecd_bridge.c" -o "$(LOCOBJ)\Src\app\protocol\monitor_ecd_bridge.o"
$(LOCOBJ)\Src\app\protocol\tms.o: ".\Src\app\protocol\tms.c"
	$(GCC) ".\Src\app\protocol\tms.c" -o "$(LOCOBJ)\Src\app\protocol\tms.o"
$(LOCOBJ)\Src\app\protocol\tms_comm_params.o: ".\Src\app\protocol\tms_comm_params.c"
	$(GCC) ".\Src\app\protocol\tms_comm_params.c" -o "$(LOCOBJ)\Src\app\protocol\tms_comm_params.o"
$(LOCOBJ)\Src\app\receipt\receipt.o: ".\Src\app\receipt\receipt.c"
	$(GCC) ".\Src\app\receipt\receipt.c" -o "$(LOCOBJ)\Src\app\receipt\receipt.o"
$(LOCOBJ)\Src\app\terminal\terminal_management.o: ".\Src\app\terminal\terminal_management.c" ".\Inc\hps\encoding\hps_hex.h" ".\Inc\app\config\terminal_config.h"
	$(GCC) ".\Src\app\terminal\terminal_management.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_management.o"
$(LOCOBJ)\Src\app\terminal\terminal_queue.o: ".\Src\app\terminal\terminal_queue.c"
	$(GCC) ".\Src\app\terminal\terminal_queue.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_queue.o"
$(LOCOBJ)\Src\app\terminal\terminal_reports.o: ".\Src\app\terminal\terminal_reports.c" ".\Inc\app\tx\transaction_debug.h"
	$(GCC) ".\Src\app\terminal\terminal_reports.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_reports.o"
$(LOCOBJ)\Src\app\terminal\terminal_shifts.o: ".\Src\app\terminal\terminal_shifts.c"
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

$(LOCOBJ)\Src\app\ecd\txn_op_type.o: ".\Src\app\ecd\txn_op_type.c" ".\Inc\app\ecd\txn_op_type.h"
	$(GCC) ".\Src\app\ecd\txn_op_type.c" -o "$(LOCOBJ)\Src\app\ecd\txn_op_type.o"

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

$(LOCOBJ)\Src\pal\storage\direction_of_move_in_file.o: ".\Src\pal\storage\direction_of_move_in_file.c" ".\Inc\pal\storage\direction_of_move_in_file.h"
	$(GCC_PAL) ".\Src\pal\storage\direction_of_move_in_file.c" -o "$(LOCOBJ)\Src\pal\storage\direction_of_move_in_file.o"

$(LOCOBJ)\Src\pal\storage\file_seek.o: ".\Src\pal\storage\file_seek.c" ".\Inc\pal\storage\file_seek.h"
	$(GCC_PAL) ".\Src\pal\storage\file_seek.c" -o "$(LOCOBJ)\Src\pal\storage\file_seek.o"

$(LOCOBJ)\Src\pal\ui\font_size.o: ".\Src\pal\ui\font_size.c" ".\Inc\pal\ui\font_size.h"
	$(GCC_PAL) ".\Src\pal\ui\font_size.c" -o "$(LOCOBJ)\Src\pal\ui\font_size.o"

$(LOCOBJ)\Src\pal\ui\font_target.o: ".\Src\pal\ui\font_target.c" ".\Inc\pal\ui\font_target.h"
	$(GCC_PAL) ".\Src\pal\ui\font_target.c" -o "$(LOCOBJ)\Src\pal\ui\font_target.o"

$(LOCOBJ)\Src\pal\printer\print_type.o: ".\Src\pal\printer\print_type.c" ".\Inc\pal\printer\print_type.h"
	$(GCC_PAL) ".\Src\pal\printer\print_type.c" -o "$(LOCOBJ)\Src\pal\printer\print_type.o"

$(LOCOBJ)\Src\pal\storage\storage_ops.o: ".\Src\pal\storage\storage_ops.c" ".\Inc\pal\storage\storage_ops.h"
	$(GCC_PAL) ".\Src\pal\storage\storage_ops.c" -o "$(LOCOBJ)\Src\pal\storage\storage_ops.o"

$(LOCOBJ)\Src\pal\card\pal_picc.o: ".\Src\pal\card\pal_picc.c" ".\Inc\pal\card\pal_picc.h"
	$(GCC_PAL) ".\Src\pal\card\pal_picc.c" -o "$(LOCOBJ)\Src\pal\card\pal_picc.o"

$(LOCOBJ)\Src\pal\monitor\pal_app_entry.o: ".\Src\pal\monitor\pal_app_entry.c"
	$(GCC_PAL) ".\Src\pal\monitor\pal_app_entry.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_app_entry.o"

$(LOCOBJ)\Src\pal\net\pal_network_io.o: ".\Src\pal\net\pal_network_io.c" ".\Inc\pal\net\pal_network_io.h"
	$(GCC_PAL) ".\Src\pal\net\pal_network_io.c" -o "$(LOCOBJ)\Src\pal\net\pal_network_io.o"

$(LOCOBJ)\Src\pal\net\pal_tms.o: ".\Src\pal\net\pal_tms.c" ".\Inc\pal\net\pal_tms.h"
	$(GCC_PAL) ".\Src\pal\net\pal_tms.c" -o "$(LOCOBJ)\Src\pal\net\pal_tms.o"

$(LOCOBJ)\Src\pal\ui\pal_screen_io.o: ".\Src\pal\ui\pal_screen_io.c" ".\Inc\pal\ui\pal_screen_io.h"
	$(GCC_PAL) ".\Src\pal\ui\pal_screen_io.c" -o "$(LOCOBJ)\Src\pal\ui\pal_screen_io.o"

clean:
	@if exist "$(LOCOBJ)" del /s /q "$(LOCOBJ)\*.o"
	@if exist "$(LOCOBJ)\directories.stamp" del /q "$(LOCOBJ)\directories.stamp"
	del /q $(LOCOBJ)\$(NAME).elf
	del /q $(LOCOBJ)\$(NAME).dasm
	del /q $(LOCOBJ)\$(NAME).map
	del /q $(LOCOBJ)\$(NAME).sys
	del /q $(LOCOBJ)\$(NAME)($(VERSION)).bin
