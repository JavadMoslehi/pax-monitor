$(LOCOBJ)\Src\app\ecd\ecd_iso8583_profile.o: ".\Src\app\ecd\ecd_iso8583_profile.c" ".\Inc\app\ecd\ecd_iso8583_profile.h" $(ISO8583_HEADERS)
	$(GCC_CORE) ".\Src\app\ecd\ecd_iso8583_profile.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_iso8583_profile.o"
$(LOCOBJ)\Src\app\ecd\ecd_switch_codec.o: ".\Src\app\ecd\ecd_switch_codec.c" ".\Inc\app\ecd\ecd_switch_codec.h" ".\Inc\app\ecd\ecd_iso8583_profile.h" $(ISO8583_HEADERS) ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) ".\Src\app\ecd\ecd_switch_codec.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_switch_codec.o"
$(LOCOBJ)\Src\app\ecd\ecd_tlv.o: ".\Src\app\ecd\ecd_tlv.c" ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) ".\Src\app\ecd\ecd_tlv.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_tlv.o"
$(LOCOBJ)\Src\app\ecd\ecd_transaction_dto.o: ".\Src\app\ecd\ecd_transaction_dto.c" ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) ".\Src\app\ecd\ecd_transaction_dto.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_transaction_dto.o"
$(LOCOBJ)\Src\app\protocol\monitor_ecd_bridge.o: ".\Src\app\protocol\monitor_ecd_bridge.c" ".\Inc\hps\memory\hps_byte_buffer.h" ".\Inc\app\crypto\des_block.h" ".\Inc\pal\monitor\pal_system.h" ".\Inc\app\protocol\monitor_ecd_bridge.h" ".\Inc\app\ecd\ecd_iso8583_profile.h" ".\Inc\app\config\terminal_config.h" ".\Inc\app\ecd\ecd_txn_dto_limits_e.h" ".\Inc\app\ecd\ecd_tlv.h"
	$(GCC) ".\Src\app\protocol\monitor_ecd_bridge.c" -o "$(LOCOBJ)\Src\app\protocol\monitor_ecd_bridge.o"
$(LOCOBJ)\Src\app\ecd\txn_op_type.o: ".\Src\app\ecd\txn_op_type.c" ".\Inc\app\ecd\txn_op_type.h"
	$(GCC) ".\Src\app\ecd\txn_op_type.c" -o "$(LOCOBJ)\Src\app\ecd\txn_op_type.o"

