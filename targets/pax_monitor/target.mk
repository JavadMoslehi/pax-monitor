SDKDIRECTORY    = C:\PaxPayPro2014
path      =$(SDKDIRECTORY)\build\gcc410\bin
NAME      = PaxMonitor
GCCDIR    = $(SDKDIRECTORY)\build\gcc410
GCCBIN    = $(GCCDIR)\bin
GCCLIB    = -L. -L$(GCCDIR)\lib
LOCOBJ    = .\obj_Sxx_$(POS_CONFIGURATION)
POSLIBDIR = $(SDKDIRECTORY)\postype\Sxx
POSLIB    = s80api

# GCC runtime headers are needed by all C targets. PAL adds the vendor SDK separately.
COREINC   = -I.\Inc -isystem $(GCCDIR)\lib\gcc\arm-elf\4.1.0\include -isystem $(GCCDIR)\include -isystem $(GCCDIR)\arm-elf\include

ASM       = $(GCCBIN)\arm-elf-gcc $(BUILD_DEFINE) -Os -msoft-float -mlittle-endian -ffunction-sections -D_S80_POS $(PALINC) -c -Wall
GCC       = $(GCCBIN)\arm-elf-gcc $(BUILD_DEFINE) -std=gnu99 -fno-builtin -Os -msoft-float -mlittle-endian -ffunction-sections $(COREINC) -c -w
PALINC    = $(COREINC) -I.\Src -I.\Src\pal\sdk -I$(SDKDIRECTORY)\include
GCC_PAL   = $(GCCBIN)\arm-elf-gcc $(BUILD_DEFINE) -std=gnu99 -fno-builtin -Os -msoft-float -mlittle-endian -ffunction-sections -D_S80_POS $(PALINC) -c -w
GCC_CORE  = $(GCCBIN)\arm-elf-gcc $(BUILD_DEFINE) -std=c99 -pedantic -Os -msoft-float -mlittle-endian -ffunction-sections $(COREINC) -c -Wall -Wextra
GCC_C89   = $(GCCBIN)\arm-elf-gcc $(BUILD_DEFINE) -std=c89 -pedantic-errors -Os -msoft-float -mlittle-endian -ffunction-sections $(COREINC) -c -Wall -Wextra -ffreestanding -fno-builtin
GCC_HPS   = $(GCC_C89)

LINK      = $(GCCBIN)\arm-elf-ld -T$(POSLIBDIR)\mldscript_s80 -Map $(LOCOBJ)\$(NAME).map --gc-sections --cref -nostartfiles $(GCCLIB) -L$(POSLIBDIR)
DEVICE_OBJ = $(LOCOBJ)\Src\pal\monitor\pal_terminal_capabilities.o \
    $(LOCOBJ)\init.o \
    $(LOCOBJ)\CppInit.o \
    $(LOCOBJ)\Src\__head.o \
    $(LOCOBJ)\Src\pal\ui\pal_bitmap.o \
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
    $(LOCOBJ)\Src\pal\monitor\pal_model.o \
    $(LOCOBJ)\Src\pal\monitor\pal_system.o \
    $(LOCOBJ)\Src\pal\monitor\pal_timer.o \
    $(LOCOBJ)\Src\pal\posix\pal_posix_sync.o \
    $(LOCOBJ)\Src\pal\win32\pal_win32_sync.o \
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
