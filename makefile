#created by gcc template
SDKDIRECTORY    = C:\PaxPayPro2014
#================================================================================================================================
path      =$(SDKDIRECTORY)\build\gcc410\bin
#================================================================================================================================
NAME      = PaxMonitor
#================================================================================================================================
#VERSION := $(shell cat Version.h grep '#define VERSION' cut '"' -f 2)   #this line is for reading version from Version.h file
VERSION_APN     =   2.4
VERSION_SEPARATOR_1 = .
VERSION_GENERAL	=   P001
VERSION_SEPARATOR_2 = .
VERSION_SUB     =   013
VERSION_SEPARATOR_3 = .
VERSION_TYPE = "R"

#DEBUG = true
#ifeq ($(DEBUG) == true)
#    VERSION_TYPE = "D"
#else
#    VERSION_TYPE = "R"
#endif



#================================================================================================================================
VERSION     =$(VERSION_APN)$(VERSION_SEPARATOR_1)$(VERSION_GENERAL)$(VERSION_SEPARATOR_2)$(VERSION_SUB)$(VERSION_SEPARATOR_3)$(VERSION_TYPE)
GCCDIR    = $(SDKDIRECTORY)\build\gcc410
GCCBIN    = $(GCCDIR)\bin
GCCLIB    = -L. -L$(GCCDIR)\lib
LOCSRC    = 
LOCOBJ    = .\obj_Sxx
#LOCINC    = -I. -I$(SDKDIRECTORY)\include
LOCINC    = -I. -I.\Inc -I$(SDKDIRECTORY)\include -isystem $(GCCDIR)\lib\gcc\arm-elf\4.1.0\include
POSLIBDIR = $(SDKDIRECTORY)\postype\Sxx
POSLIB    = s80api

COREINC   = -I.\Inc -isystem $(GCCDIR)\lib\gcc\arm-elf\4.1.0\include -isystem $(GCCDIR)\include -isystem $(GCCDIR)\arm-elf\include

ASM       = $(GCCBIN)\arm-elf-gcc -Os -msoft-float -mlittle-endian -ffunction-sections -D_S80_POS $(LOCINC) -c -Wall
# Legacy PAX Monitor + Bridge (ISO C99 with GNU extensions for PAX SDK headers)
GCC       = $(GCCBIN)\arm-elf-gcc -std=gnu99 -Os -msoft-float -mlittle-endian -ffunction-sections -D_S80_POS $(LOCINC) -c -w
# Portable core layers (hps / iso8583 / ecd): strict ISO C99, isolated from PAX SDK
GCC_CORE  = $(GCCBIN)\arm-elf-gcc -std=c99 -pedantic -Os -msoft-float -mlittle-endian -ffunction-sections $(COREINC) -c -Wall -Wextra


LINK      = $(GCCBIN)\arm-elf-ld -T$(POSLIBDIR)\mldscript_s80 -Map $(LOCOBJ)\$(NAME).map --gc-sections --cref -nostartfiles $(GCCLIB) -L$(POSLIBDIR)
OBJ       = $(LOCOBJ)\init.o \
			$(LOCOBJ)\CppInit.o \
            $(LOCOBJ)\AppMain.o \
            $(LOCOBJ)\EventManagement.o \
            $(LOCOBJ)\Bitmap.o \
            $(LOCOBJ)\pal_pax_font.o \
            $(LOCOBJ)\FontManagement.o \
            $(LOCOBJ)\Comm.o \
            $(LOCOBJ)\Common.o \
            $(LOCOBJ)\Config.o \
            $(LOCOBJ)\Customer.o \
            $(LOCOBJ)\DES.o \
            $(LOCOBJ)\pal_pax_display.o \
            $(LOCOBJ)\ECR.o \
            $(LOCOBJ)\Iso8583Message.o \
            $(LOCOBJ)\Iso8583bin.o \
            $(LOCOBJ)\Keyboard.o \
            $(LOCOBJ)\MagneticCardReader.o \
            $(LOCOBJ)\app_menu.o \
            $(LOCOBJ)\Terminal.o \
            $(LOCOBJ)\TerminalConfig.o \
            $(LOCOBJ)\Messaging.o \
            $(LOCOBJ)\hal_net.o \
            $(LOCOBJ)\pal_pax_printer.o \
            $(LOCOBJ)\Reciept.o \
            $(LOCOBJ)\StringResource.o \
            $(LOCOBJ)\pal_pax_ssl.o \
            $(LOCOBJ)\pal_pax_storage.o \
            $(LOCOBJ)\Timer.o \
            $(LOCOBJ)\tms.o \
            $(LOCOBJ)\Transaction.o \
            $(LOCOBJ)\app_ui.o \
            $(LOCOBJ)\Utility.o \
            $(LOCOBJ)\pal_pax_wifi.o \
            $(LOCOBJ)\pal_pax_wireless.o \
            $(LOCOBJ)\__head.o \
            $(LOCOBJ)\Encoding.o \
            $(LOCOBJ)\PiccReader.o \
            $(LOCOBJ)\CommandApdu.o \
            $(LOCOBJ)\HardwareSpecification.o \
            $(LOCOBJ)\SimorqCard.o \
            $(LOCOBJ)\simorqTejaratPED.o \
            $(LOCOBJ)\DesfireEv1Card.o \
            $(LOCOBJ)\Kahroba.o \
            $(LOCOBJ)\Iso7816.o \
            $(LOCOBJ)\Iso14443.o \
            $(LOCOBJ)\DateTime.o \
            $(LOCOBJ)\Lcd.o \
            $(LOCOBJ)\CommunicationPort.o \
            $(LOCOBJ)\Coordinate.o \
            $(LOCOBJ)\ResponseApdu.o \
            $(LOCOBJ)\DataType.o \
            $(LOCOBJ)\Tlv.o \
            $(LOCOBJ)\Emv.o \
            $(LOCOBJ)\Battery.o \
            $(LOCOBJ)\TagCurrencyTypeAmount.o \
            $(LOCOBJ)\RgbColor.o \
            $(LOCOBJ)\Merchant.o \
            $(LOCOBJ)\BusinessId.o \
            $(LOCOBJ)\IntervalDateTime.o \
            $(LOCOBJ)\Debug.o \
            $(LOCOBJ)\TmsCommunicationParameters.o \
            $(LOCOBJ)\hps_bcd.o \
            $(LOCOBJ)\hps_containers.o \
            $(LOCOBJ)\hps_datetime.o \
            $(LOCOBJ)\hps_log.o \
            $(LOCOBJ)\hps_menu.o \
            $(LOCOBJ)\hps_mempool.o \
            $(LOCOBJ)\hps_net.o \
            $(LOCOBJ)\hps_sync.o \
            $(LOCOBJ)\hps_monotonic.o \
            $(LOCOBJ)\hps_timeout.o \
            $(LOCOBJ)\hps_timer.o \
            $(LOCOBJ)\hps_cache.o \
            $(LOCOBJ)\hps_cache_result.o \
            $(LOCOBJ)\hps_memory_store.o \
            $(LOCOBJ)\hps_hash_map.o \
            $(LOCOBJ)\hps_hash_map_result.o \
            $(LOCOBJ)\hps_cstr.o \
            $(LOCOBJ)\hal.o \
            $(LOCOBJ)\pal_pax.o \
            $(LOCOBJ)\pal_timer.o \
            $(LOCOBJ)\pal_clock.o \
            $(LOCOBJ)\pal_monotonic.o \
            $(LOCOBJ)\pal_system.o \
            $(LOCOBJ)\pal_keyboard.o \
            $(LOCOBJ)\pal_serial.o \
            $(LOCOBJ)\pal_magcard.o \
            $(LOCOBJ)\Language.o \
            $(LOCOBJ)\iso8583_engine.o \
            $(LOCOBJ)\iso_dto.o \
            $(LOCOBJ)\transaction_record.o \
            $(LOCOBJ)\ecd_tlv.o \
            $(LOCOBJ)\ecd_transaction_dto.o \
            $(LOCOBJ)\ecd_switch_codec.o \
            $(LOCOBJ)\MonitorEcdBridge.o
            

#  ADS-ROM version
$(NAME).elf: $(OBJ) .\makefile
    $(LINK) -o $(LOCOBJ)\$(NAME).elf $(OBJ) --start-group "C:\PaxPayPro2014\lib\libpaxarfa.a" "C:\PaxPayPro2014\lib\libssls80_Release.a" "C:\PaxPayPro2014\lib\libBarcodePrint(V03)_20160425.a"  -l$(POSLIB) -lc -lgcc --end-group
	arm-elf-readelf -a $(LOCOBJ)\$(NAME).elf > $(LOCOBJ)\$(NAME).sys
	arm-elf-objdump -D -S $(LOCOBJ)\$(NAME).elf > $(LOCOBJ)\$(NAME).dasm
    elftobin $(LOCOBJ)\$(NAME).elf $(LOCOBJ)\$(NAME)($(VERSION)).bin PAX-S80-MAPP
	
# ASM file
$(LOCOBJ)\init.o: "$(POSLIBDIR)\init_s80.s"
        $(ASM) "$(POSLIBDIR)\init_s80.s" -o "$(LOCOBJ)\init.o"

# init file
$(LOCOBJ)\CppInit.o: "$(GCCDIR)\lib\CppInit.c"
        $(GCC) "$(GCCDIR)\lib\CppInit.c" -o "$(LOCOBJ)\CppInit.o"
		
#  C files
$(LOCOBJ)\AppMain.o: ".\Src\AppMain.c"
        $(GCC) ".\Src\AppMain.c" -o "$(LOCOBJ)\AppMain.o"
$(LOCOBJ)\EventManagement.o: ".\Src\EventManagement.c"
        $(GCC) ".\Src\EventManagement.c" -o "$(LOCOBJ)\EventManagement.o"
$(LOCOBJ)\Bitmap.o: ".\Src\Bitmap.c"
        $(GCC) ".\Src\Bitmap.c" -o "$(LOCOBJ)\Bitmap.o"
$(LOCOBJ)\pal_pax_font.o: ".\Src\pal\pax\pal_pax_font.c"
        $(GCC) ".\Src\pal\pax\pal_pax_font.c" -o "$(LOCOBJ)\pal_pax_font.o"
$(LOCOBJ)\FontManagement.o: ".\Src\FontManagement.c"
        $(GCC) ".\Src\FontManagement.c" -o "$(LOCOBJ)\FontManagement.o"
$(LOCOBJ)\Comm.o: ".\Src\Comm.c"
        $(GCC) ".\Src\Comm.c" -o "$(LOCOBJ)\Comm.o"
$(LOCOBJ)\Common.o: ".\Src\Common.c"
        $(GCC) ".\Src\Common.c" -o "$(LOCOBJ)\Common.o"
$(LOCOBJ)\Config.o: ".\Src\Config.c"
        $(GCC) ".\Src\Config.c" -o "$(LOCOBJ)\Config.o"
$(LOCOBJ)\Customer.o: ".\Src\Customer.c"
        $(GCC) ".\Src\Customer.c" -o "$(LOCOBJ)\Customer.o"
$(LOCOBJ)\DES.o: ".\Src\DES.c"
        $(GCC) ".\Src\DES.c" -o "$(LOCOBJ)\DES.o"
$(LOCOBJ)\pal_pax_display.o: ".\Src\pal\pax\pal_pax_display.c"
        $(GCC) ".\Src\pal\pax\pal_pax_display.c" -o "$(LOCOBJ)\pal_pax_display.o"
$(LOCOBJ)\ECR.o: ".\Src\ECR.c"
        $(GCC) ".\Src\ECR.c" -o "$(LOCOBJ)\ECR.o"
$(LOCOBJ)\Iso8583Message.o: ".\Src\Iso8583Message.c"
        $(GCC) ".\Src\Iso8583Message.c" -o "$(LOCOBJ)\Iso8583Message.o"
$(LOCOBJ)\Iso8583bin.o: ".\Src\Iso8583bin.c"
        $(GCC) ".\Src\Iso8583bin.c" -o "$(LOCOBJ)\Iso8583bin.o"
$(LOCOBJ)\Keyboard.o: ".\Src\Keyboard.c"
        $(GCC) ".\Src\Keyboard.c" -o "$(LOCOBJ)\Keyboard.o"
$(LOCOBJ)\MagneticCardReader.o: ".\Src\MagneticCardReader.c"
        $(GCC) ".\Src\MagneticCardReader.c" -o "$(LOCOBJ)\MagneticCardReader.o"
$(LOCOBJ)\app_menu.o: ".\Src\app\app_menu.c"
        $(GCC) ".\Src\app\app_menu.c" -o "$(LOCOBJ)\app_menu.o"
$(LOCOBJ)\Terminal.o: ".\Src\Terminal.c"
        $(GCC) ".\Src\Terminal.c" -o "$(LOCOBJ)\Terminal.o"
$(LOCOBJ)\TerminalConfig.o: ".\Src\TerminalConfig.c"
        $(GCC) ".\Src\TerminalConfig.c" -o "$(LOCOBJ)\TerminalConfig.o"
$(LOCOBJ)\Messaging.o: ".\Src\Messaging.c"
        $(GCC) ".\Src\Messaging.c" -o "$(LOCOBJ)\Messaging.o"
$(LOCOBJ)\hal_net.o: ".\Src\hal\hal_net.c"
        $(GCC) ".\Src\hal\hal_net.c" -o "$(LOCOBJ)\hal_net.o"
$(LOCOBJ)\pal_pax_printer.o: ".\Src\pal\pax\pal_pax_printer.c"
        $(GCC) ".\Src\pal\pax\pal_pax_printer.c" -o "$(LOCOBJ)\pal_pax_printer.o"
$(LOCOBJ)\Reciept.o: ".\Src\Reciept.c"
        $(GCC) ".\Src\Reciept.c" -o "$(LOCOBJ)\Reciept.o"
$(LOCOBJ)\StringResource.o: ".\Src\StringResource.c"
        $(GCC) ".\Src\StringResource.c" -o "$(LOCOBJ)\StringResource.o"
$(LOCOBJ)\pal_pax_ssl.o: ".\Src\pal\pax\pal_pax_ssl.c"
        $(GCC) ".\Src\pal\pax\pal_pax_ssl.c" -o "$(LOCOBJ)\pal_pax_ssl.o"
$(LOCOBJ)\pal_pax_storage.o: ".\Src\pal\pax\pal_pax_storage.c"
        $(GCC) ".\Src\pal\pax\pal_pax_storage.c" -o "$(LOCOBJ)\pal_pax_storage.o"
$(LOCOBJ)\Timer.o: ".\Src\Timer.c"
        $(GCC) ".\Src\Timer.c" -o "$(LOCOBJ)\Timer.o"
$(LOCOBJ)\tms.o: ".\Src\tms.c"
        $(GCC) ".\Src\tms.c" -o "$(LOCOBJ)\tms.o"
$(LOCOBJ)\Transaction.o: ".\Src\Transaction.c"
        $(GCC) ".\Src\Transaction.c" -o "$(LOCOBJ)\Transaction.o"
$(LOCOBJ)\app_ui.o: ".\Src\app\app_ui.c"
        $(GCC) ".\Src\app\app_ui.c" -o "$(LOCOBJ)\app_ui.o"
$(LOCOBJ)\Utility.o: ".\Src\Utility.c"
        $(GCC) ".\Src\Utility.c" -o "$(LOCOBJ)\Utility.o"
$(LOCOBJ)\pal_pax_wifi.o: ".\Src\pal\pax\pal_pax_wifi.c"
        $(GCC) ".\Src\pal\pax\pal_pax_wifi.c" -o "$(LOCOBJ)\pal_pax_wifi.o"
$(LOCOBJ)\pal_pax_wireless.o: ".\Src\pal\pax\pal_pax_wireless.c"
        $(GCC) ".\Src\pal\pax\pal_pax_wireless.c" -o "$(LOCOBJ)\pal_pax_wireless.o"
$(LOCOBJ)\__head.o: ".\Src\__head.c"
        $(GCC) ".\Src\__head.c" -o "$(LOCOBJ)\__head.o"
$(LOCOBJ)\Encoding.o: ".\Src\Encoding.c"
        $(GCC) ".\Src\Encoding.c" -o "$(LOCOBJ)\Encoding.o"
$(LOCOBJ)\PiccReader.o: ".\Src\PiccReader.c"
        $(GCC) ".\Src\PiccReader.c" -o "$(LOCOBJ)\PiccReader.o"
$(LOCOBJ)\CommandApdu.o: ".\Src\CommandApdu.c"
        $(GCC) ".\Src\CommandApdu.c" -o "$(LOCOBJ)\CommandApdu.o"
$(LOCOBJ)\HardwareSpecification.o: ".\Src\HardwareSpecification.c"
        $(GCC) ".\Src\HardwareSpecification.c" -o "$(LOCOBJ)\HardwareSpecification.o"
$(LOCOBJ)\SimorqCard.o: ".\Src\SimorqCard.c"
        $(GCC) ".\Src\SimorqCard.c" -o "$(LOCOBJ)\SimorqCard.o"
$(LOCOBJ)\simorqTejaratPED.o: ".\Src\simorqTejaratPED.c"
        $(GCC) ".\Src\simorqTejaratPED.c" -o "$(LOCOBJ)\simorqTejaratPED.o"
$(LOCOBJ)\DesfireEv1Card.o: ".\Src\DesfireEv1Card.c"
        $(GCC) ".\Src\DesfireEv1Card.c" -o "$(LOCOBJ)\DesfireEv1Card.o"
$(LOCOBJ)\Kahroba.o: ".\Src\Kahroba.c"
        $(GCC) ".\Src\Kahroba.c" -o "$(LOCOBJ)\Kahroba.o"
$(LOCOBJ)\Iso7816.o: ".\Src\Iso7816.c"
        $(GCC) ".\Src\Iso7816.c" -o "$(LOCOBJ)\Iso7816.o"
$(LOCOBJ)\Iso14443.o: ".\Src\Iso14443.c"
        $(GCC) ".\Src\Iso14443.c" -o "$(LOCOBJ)\Iso14443.o"
$(LOCOBJ)\DateTime.o: ".\Src\DateTime.c"
        $(GCC) ".\Src\DateTime.c" -o "$(LOCOBJ)\DateTime.o"
$(LOCOBJ)\Lcd.o: ".\Src\Lcd.c"
        $(GCC) ".\Src\Lcd.c" -o "$(LOCOBJ)\Lcd.o"
$(LOCOBJ)\CommunicationPort.o: ".\Src\CommunicationPort.c"
        $(GCC) ".\Src\CommunicationPort.c" -o "$(LOCOBJ)\CommunicationPort.o"
$(LOCOBJ)\Coordinate.o: ".\Src\Coordinate.c"
        $(GCC) ".\Src\Coordinate.c" -o "$(LOCOBJ)\Coordinate.o"
$(LOCOBJ)\ResponseApdu.o: ".\Src\ResponseApdu.c"
        $(GCC) ".\Src\ResponseApdu.c" -o "$(LOCOBJ)\ResponseApdu.o"
$(LOCOBJ)\DataType.o: ".\Src\DataType.c"
        $(GCC) ".\Src\DataType.c" -o "$(LOCOBJ)\DataType.o"
$(LOCOBJ)\Tlv.o: ".\Src\Tlv.c"
        $(GCC) ".\Src\Tlv.c" -o "$(LOCOBJ)\Tlv.o"
$(LOCOBJ)\Emv.o: ".\Src\Emv.c"
        $(GCC) ".\Src\Emv.c" -o "$(LOCOBJ)\Emv.o"
$(LOCOBJ)\Battery.o: ".\Src\Battery.c"
        $(GCC) ".\Src\Battery.c" -o "$(LOCOBJ)\Battery.o"
$(LOCOBJ)\TagCurrencyTypeAmount.o: ".\Src\TagCurrencyTypeAmount.c"
        $(GCC) ".\Src\TagCurrencyTypeAmount.c" -o "$(LOCOBJ)\TagCurrencyTypeAmount.o"
$(LOCOBJ)\RgbColor.o: ".\Src\RgbColor.c"
        $(GCC) ".\Src\RgbColor.c" -o "$(LOCOBJ)\RgbColor.o"
$(LOCOBJ)\Merchant.o: ".\Src\Merchant.c"
        $(GCC) ".\Src\Merchant.c" -o "$(LOCOBJ)\Merchant.o"
$(LOCOBJ)\BusinessId.o: ".\Src\BusinessId.c"
        $(GCC) ".\Src\BusinessId.c" -o "$(LOCOBJ)\BusinessId.o"
$(LOCOBJ)\IntervalDateTime.o: ".\Src\IntervalDateTime.c"
        $(GCC) ".\Src\IntervalDateTime.c" -o "$(LOCOBJ)\IntervalDateTime.o"
$(LOCOBJ)\Debug.o: ".\Src\Debug.c"
        $(GCC) ".\Src\Debug.c" -o "$(LOCOBJ)\Debug.o"
$(LOCOBJ)\TmsCommunicationParameters.o: ".\Src\TmsCommunicationParameters.c"
        $(GCC) ".\Src\TmsCommunicationParameters.c" -o "$(LOCOBJ)\TmsCommunicationParameters.o"


$(LOCOBJ)\hps_bcd.o: ".\Src\hps\hps_bcd.c"
	$(GCC_CORE) ".\Src\hps\hps_bcd.c" -o "$(LOCOBJ)\hps_bcd.o"
$(LOCOBJ)\hps_containers.o: ".\Src\hps\hps_containers.c"
	$(GCC_CORE) ".\Src\hps\hps_containers.c" -o "$(LOCOBJ)\hps_containers.o"
$(LOCOBJ)\hps_datetime.o: ".\Src\hps\hps_datetime.c"
	$(GCC_CORE) ".\Src\hps\hps_datetime.c" -o "$(LOCOBJ)\hps_datetime.o"
$(LOCOBJ)\hps_log.o: ".\Src\hps\hps_log.c"
	$(GCC_CORE) ".\Src\hps\hps_log.c" -o "$(LOCOBJ)\hps_log.o"
$(LOCOBJ)\hps_menu.o: ".\Src\hps\hps_menu.c"
	$(GCC_CORE) ".\Src\hps\hps_menu.c" -o "$(LOCOBJ)\hps_menu.o"
$(LOCOBJ)\hps_mempool.o: ".\Src\hps\hps_mempool.c"
	$(GCC_CORE) ".\Src\hps\hps_mempool.c" -o "$(LOCOBJ)\hps_mempool.o"
$(LOCOBJ)\hps_net.o: ".\Src\hps\hps_net.c"
	$(GCC_CORE) ".\Src\hps\hps_net.c" -o "$(LOCOBJ)\hps_net.o"
$(LOCOBJ)\hps_sync.o: ".\Src\hps\hps_sync.c"
	$(GCC_CORE) ".\Src\hps\hps_sync.c" -o "$(LOCOBJ)\hps_sync.o"
$(LOCOBJ)\hps_monotonic.o: ".\Src\hps\hps_monotonic.c"
	$(GCC_CORE) ".\Src\hps\hps_monotonic.c" -o "$(LOCOBJ)\hps_monotonic.o"
$(LOCOBJ)\hps_timeout.o: ".\Src\hps\hps_timeout.c"
	$(GCC_CORE) ".\Src\hps\hps_timeout.c" -o "$(LOCOBJ)\hps_timeout.o"
$(LOCOBJ)\hps_timer.o: ".\Src\hps\hps_timer.c"
	$(GCC_CORE) ".\Src\hps\hps_timer.c" -o "$(LOCOBJ)\hps_timer.o"
$(LOCOBJ)\hps_cache.o: ".\Src\hps\cache\cache.c"
	$(GCC_CORE) ".\Src\hps\cache\cache.c" -o "$(LOCOBJ)\hps_cache.o"
$(LOCOBJ)\hps_cache_result.o: ".\Src\hps\cache\cache_result.c"
	$(GCC_CORE) ".\Src\hps\cache\cache_result.c" -o "$(LOCOBJ)\hps_cache_result.o"
$(LOCOBJ)\hps_memory_store.o: ".\Src\hps\cache\memory_store.c"
	$(GCC_CORE) ".\Src\hps\cache\memory_store.c" -o "$(LOCOBJ)\hps_memory_store.o"
$(LOCOBJ)\hps_hash_map.o: ".\Src\hps\container\hash_map.c"
	$(GCC_CORE) ".\Src\hps\container\hash_map.c" -o "$(LOCOBJ)\hps_hash_map.o"
$(LOCOBJ)\hps_hash_map_result.o: ".\Src\hps\container\hash_map_result.c"
	$(GCC_CORE) ".\Src\hps\container\hash_map_result.c" -o "$(LOCOBJ)\hps_hash_map_result.o"
$(LOCOBJ)\hps_cstr.o: ".\Src\hps\string\cstr.c"
	$(GCC_CORE) ".\Src\hps\string\cstr.c" -o "$(LOCOBJ)\hps_cstr.o"
$(LOCOBJ)\hal.o: ".\Src\hal\hal.c"
	$(GCC) ".\Src\hal\hal.c" -o "$(LOCOBJ)\hal.o"
$(LOCOBJ)\pal_pax.o: ".\Src\pal\pax\pal_pax.c"
	$(GCC) ".\Src\pal\pax\pal_pax.c" -o "$(LOCOBJ)\pal_pax.o"
$(LOCOBJ)\pal_timer.o: ".\Src\pal\pax\monitor\pal_timer.c"
	$(GCC) ".\Src\pal\pax\monitor\pal_timer.c" -o "$(LOCOBJ)\pal_timer.o"
$(LOCOBJ)\pal_clock.o: ".\Src\pal\pax\monitor\pal_clock.c"
	$(GCC) ".\Src\pal\pax\monitor\pal_clock.c" -o "$(LOCOBJ)\pal_clock.o"
$(LOCOBJ)\pal_monotonic.o: ".\Src\pal\pax\monitor\pal_monotonic.c"
	$(GCC) ".\Src\pal\pax\monitor\pal_monotonic.c" -o "$(LOCOBJ)\pal_monotonic.o"
$(LOCOBJ)\pal_system.o: ".\Src\pal\pax\monitor\pal_system.c"
	$(GCC) ".\Src\pal\pax\monitor\pal_system.c" -o "$(LOCOBJ)\pal_system.o"
$(LOCOBJ)\pal_keyboard.o: ".\Src\pal\pax\monitor\pal_keyboard.c"
	$(GCC) ".\Src\pal\pax\monitor\pal_keyboard.c" -o "$(LOCOBJ)\pal_keyboard.o"
$(LOCOBJ)\pal_serial.o: ".\Src\pal\pax\monitor\pal_serial.c"
	$(GCC) ".\Src\pal\pax\monitor\pal_serial.c" -o "$(LOCOBJ)\pal_serial.o"
$(LOCOBJ)\pal_magcard.o: ".\Src\pal\pax\monitor\pal_magcard.c"
	$(GCC) ".\Src\pal\pax\monitor\pal_magcard.c" -o "$(LOCOBJ)\pal_magcard.o"
$(LOCOBJ)\Language.o: ".\Src\Language.c"
	$(GCC_CORE) ".\Src\Language.c" -o "$(LOCOBJ)\Language.o"
$(LOCOBJ)\iso8583_engine.o: ".\Src\iso8583\iso8583_engine.c"
	$(GCC_CORE) ".\Src\iso8583\iso8583_engine.c" -o "$(LOCOBJ)\iso8583_engine.o"
$(LOCOBJ)\iso_dto.o: ".\Src\iso8583\iso_dto.c"
	$(GCC_CORE) ".\Src\iso8583\iso_dto.c" -o "$(LOCOBJ)\iso_dto.o"
$(LOCOBJ)\transaction_record.o: ".\Src\tx\transaction_record.c"
	$(GCC_CORE) ".\Src\tx\transaction_record.c" -o "$(LOCOBJ)\transaction_record.o"
$(LOCOBJ)\ecd_tlv.o: ".\Src\ecd\ecd_tlv.c"
	$(GCC_CORE) ".\Src\ecd\ecd_tlv.c" -o "$(LOCOBJ)\ecd_tlv.o"
$(LOCOBJ)\ecd_transaction_dto.o: ".\Src\ecd\ecd_transaction_dto.c"
	$(GCC_CORE) ".\Src\ecd\ecd_transaction_dto.c" -o "$(LOCOBJ)\ecd_transaction_dto.o"
$(LOCOBJ)\ecd_switch_codec.o: ".\Src\ecd\ecd_switch_codec.c"
	$(GCC_CORE) ".\Src\ecd\ecd_switch_codec.c" -o "$(LOCOBJ)\ecd_switch_codec.o"
$(LOCOBJ)\MonitorEcdBridge.o: ".\Src\MonitorEcdBridge.c"
	$(GCC) ".\Src\MonitorEcdBridge.c" -o "$(LOCOBJ)\MonitorEcdBridge.o"

clean:
	del /q $(LOCOBJ)\*.o
	del /q $(LOCOBJ)\$(NAME).elf
	del /q $(LOCOBJ)\$(NAME).dasm
	del /q $(LOCOBJ)\$(NAME).map
	del /q $(LOCOBJ)\$(NAME).sys
	del /q $(LOCOBJ)\$(NAME)($(VERSION)).bin
