# This file is maked by run generate_makefile.lua
OBJS += build/objs/ci13lc_init.o
-include build/objs/ci13lc_init.d
build/objs/ci13lc_init.o : $(SDK_PATH)/startup/ci13lc_init.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_vtable.o
-include build/objs/ci13lc_vtable.d
build/objs/ci13lc_vtable.o : $(SDK_PATH)/startup/ci13lc_vtable.S
	$(CC_PREFIX)$(AS) $(S_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_startup.o
-include build/objs/ci13lc_startup.d
build/objs/ci13lc_startup.o : $(SDK_PATH)/startup/ci13lc_startup.S
	$(CC_PREFIX)$(AS) $(S_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_it.o
-include build/objs/ci13lc_it.d
build/objs/ci13lc_it.o : $(SDK_PATH)/system/ci13lc_it.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_system.o
-include build/objs/ci13lc_system.d
build/objs/ci13lc_system.o : $(SDK_PATH)/system/ci13lc_system.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_handlers.o
-include build/objs/ci13lc_handlers.d
build/objs/ci13lc_handlers.o : $(SDK_PATH)/system/ci13lc_handlers.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/baudrate_calibrate.o
-include build/objs/baudrate_calibrate.d
build/objs/baudrate_calibrate.o : $(SDK_PATH)/system/baudrate_calibrate.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/debug_time_consuming.o
-include build/objs/debug_time_consuming.d
build/objs/debug_time_consuming.o : $(SDK_PATH)/components/assist/debug_time_consuming.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/heap_4.o
-include build/objs/heap_4.d
build/objs/heap_4.o : $(SDK_PATH)/components/freertos/portable/MemMang/heap_4.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_log.o
-include build/objs/ci_log.d
build/objs/ci_log.o : $(SDK_PATH)/components/log/ci_log.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/FreeRTOS_CLI.o
-include build/objs/FreeRTOS_CLI.d
build/objs/FreeRTOS_CLI.o : $(SDK_PATH)/components/assist/cli/FreeRTOS_CLI.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/UARTCommandConsole.o
-include build/objs/UARTCommandConsole.d
build/objs/UARTCommandConsole.o : $(SDK_PATH)/components/assist/cli/UARTCommandConsole.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/serial.o
-include build/objs/serial.d
build/objs/serial.o : $(SDK_PATH)/components/assist/cli/port/serial.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/Sample_CLI_commands.o
-include build/objs/Sample_CLI_commands.d
build/objs/Sample_CLI_commands.o : $(SDK_PATH)/components/assist/cli/port/Sample_CLI_commands.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_flash_data_info.o
-include build/objs/ci_flash_data_info.d
build/objs/ci_flash_data_info.o : $(SDK_PATH)/components/flash_control/flash_control_src/ci_flash_data_info.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/flash_rw_process.o
-include build/objs/flash_rw_process.d
build/objs/flash_rw_process.o : $(SDK_PATH)/components/flash_control/flash_control_src/flash_rw_process.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/simple_mp3_player.o
-include build/objs/simple_mp3_player.d
build/objs/simple_mp3_player.o : $(SDK_PATH)/components/player/simple_mp3_player/simple_mp3_player.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/status_share.o
-include build/objs/status_share.d
build/objs/status_share.o : $(SDK_PATH)/components/status_share/status_share.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_nvdata_manage.o
-include build/objs/ci_nvdata_manage.d
build/objs/ci_nvdata_manage.o : $(SDK_PATH)/components/ci_nvdm/ci_nvdata_manage.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_nvdata_port.o
-include build/objs/ci_nvdata_port.d
build/objs/ci_nvdata_port.o : $(SDK_PATH)/components/ci_nvdm/ci_nvdata_port.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/command_file_reader.o
-include build/objs/command_file_reader.d
build/objs/command_file_reader.o : $(SDK_PATH)/components/cmd_info/command_file_reader.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/command_info.o
-include build/objs/command_info.d
build/objs/command_info.o : $(SDK_PATH)/components/cmd_info/command_info.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/prompt_player.o
-include build/objs/prompt_player.d
build/objs/prompt_player.o : $(SDK_PATH)/components/cmd_info/prompt_player.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/asr_malloc_port.o
-include build/objs/asr_malloc_port.d
build/objs/asr_malloc_port.o : $(SDK_PATH)/components/asr/asr_malloc_port.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/asr_process_callback_decoder.o
-include build/objs/asr_process_callback_decoder.d
build/objs/asr_process_callback_decoder.o : $(SDK_PATH)/components/asr/asr_process_callback_decoder.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/asr_process_callback.o
-include build/objs/asr_process_callback.d
build/objs/asr_process_callback.o : $(SDK_PATH)/components/asr/asr_process_callback.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/codec_manager.o
-include build/objs/codec_manager.d
build/objs/codec_manager.o : $(SDK_PATH)/components/codec_manager/codec_manager.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_audio_wrapfft.o
-include build/objs/ci_audio_wrapfft.d
build/objs/ci_audio_wrapfft.o : $(SDK_PATH)/components/fft/ci_audio_wrapfft.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_fft.o
-include build/objs/ci_fft.d
build/objs/ci_fft.o : $(SDK_PATH)/components/fft/ci_fft.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_alg_malloc.o
-include build/objs/ci_alg_malloc.d
build/objs/ci_alg_malloc.o : $(SDK_PATH)/components/alg/ci_alg_malloc.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/voice_module_uart_protocol_g1.o
-include build/objs/voice_module_uart_protocol_g1.d
build/objs/voice_module_uart_protocol_g1.o : $(SDK_PATH)/components/msg_com/voice_module_uart_protocol_g1.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/i2c_protocol_module.o
-include build/objs/i2c_protocol_module.d
build/objs/i2c_protocol_module.o : $(SDK_PATH)/components/msg_com/i2c_protocol_module.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/voice_module_uart_protocol.o
-include build/objs/voice_module_uart_protocol.d
build/objs/voice_module_uart_protocol.o : $(SDK_PATH)/components/msg_com/voice_module_uart_protocol.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/color_light_control.o
-include build/objs/color_light_control.d
build/objs/color_light_control.o : $(SDK_PATH)/components/led/color_light_control.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/led_light_control.o
-include build/objs/led_light_control.d
build/objs/led_light_control.o : $(SDK_PATH)/components/led/led_light_control.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/audio_pre_rslt_out.o
-include build/objs/audio_pre_rslt_out.d
build/objs/audio_pre_rslt_out.o : $(SDK_PATH)/components/audio_pre_rslt_iis_out/audio_pre_rslt_out.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_core_eclic.o
-include build/objs/ci13lc_core_eclic.d
build/objs/ci13lc_core_eclic.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_core_eclic.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_core_timer.o
-include build/objs/ci13lc_core_timer.d
build/objs/ci13lc_core_timer.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_core_timer.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_dma.o
-include build/objs/ci13lc_dma.d
build/objs/ci13lc_dma.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_dma.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_codec.o
-include build/objs/ci13lc_codec.d
build/objs/ci13lc_codec.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_codec.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_iisdma.o
-include build/objs/ci13lc_iisdma.d
build/objs/ci13lc_iisdma.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_iisdma.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_core_misc.o
-include build/objs/ci13lc_core_misc.d
build/objs/ci13lc_core_misc.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_core_misc.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_iis.o
-include build/objs/ci13lc_iis.d
build/objs/ci13lc_iis.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_iis.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_gpio.o
-include build/objs/ci13lc_gpio.d
build/objs/ci13lc_gpio.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_gpio.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_iic.o
-include build/objs/ci13lc_iic.d
build/objs/ci13lc_iic.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_iic.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_pwm.o
-include build/objs/ci13lc_pwm.d
build/objs/ci13lc_pwm.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_pwm.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_timer.o
-include build/objs/ci13lc_timer.d
build/objs/ci13lc_timer.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_timer.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_uart.o
-include build/objs/ci13lc_uart.d
build/objs/ci13lc_uart.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_uart.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_lowpower.o
-include build/objs/ci13lc_lowpower.d
build/objs/ci13lc_lowpower.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_lowpower.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_iwdg.o
-include build/objs/ci13lc_iwdg.d
build/objs/ci13lc_iwdg.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_iwdg.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_spiflash.o
-include build/objs/ci13lc_spiflash.d
build/objs/ci13lc_spiflash.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_spiflash.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_dtrflash.o
-include build/objs/ci13lc_dtrflash.d
build/objs/ci13lc_dtrflash.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_dtrflash.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_scu.o
-include build/objs/ci13lc_scu.d
build/objs/ci13lc_scu.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_scu.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_dpmu.o
-include build/objs/ci13lc_dpmu.d
build/objs/ci13lc_dpmu.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_dpmu.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci13lc_pvdc.o
-include build/objs/ci13lc_pvdc.d
build/objs/ci13lc_pvdc.o : $(SDK_PATH)/driver/ci13lc_chip_driver/src/ci13lc_pvdc.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/board.o
-include build/objs/board.d
build/objs/board.o : $(SDK_PATH)/driver/boards/board.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/dichotomy_find.o
-include build/objs/dichotomy_find.d
build/objs/dichotomy_find.o : $(SDK_PATH)/utils/dichotomy_find.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/crc.o
-include build/objs/crc.d
build/objs/crc.o : $(SDK_PATH)/utils/crc.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/main.o
-include build/objs/main.d
build/objs/main.o : $(PROJECT_PATH)/src/main.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/system_hook.o
-include build/objs/system_hook.d
build/objs/system_hook.o : $(PROJECT_PATH)/src/system_hook.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/system_msg_deal.o
-include build/objs/system_msg_deal.d
build/objs/system_msg_deal.o : $(PROJECT_PATH)/src/system_msg_deal.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/user_msg_deal.o
-include build/objs/user_msg_deal.d
build/objs/user_msg_deal.o : $(PROJECT_PATH)/src/user_msg_deal.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_ssp_config.o
-include build/objs/ci_ssp_config.d
build/objs/ci_ssp_config.o : $(PROJECT_PATH)/src/ci_ssp_config.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_uart_audio_data_handle.o
-include build/objs/ci_uart_audio_data_handle.d
build/objs/ci_uart_audio_data_handle.o : $(PROJECT_PATH)/src/ci_uart_audio_data_handle.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_uart_eq_param.o
-include build/objs/ci_uart_eq_param.d
build/objs/ci_uart_eq_param.o : $(PROJECT_PATH)/src/ci_uart_eq_param.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci_flash_record_play_handle.o
-include build/objs/ci_flash_record_play_handle.d
build/objs/ci_flash_record_play_handle.o : $(PROJECT_PATH)/src/ci_flash_record_play_handle.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/bits.o
-include build/objs/bits.d
build/objs/bits.o : $(SDK_PATH)/components/cias_speex/libspeex/bits.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/cb_search.o
-include build/objs/cb_search.d
build/objs/cb_search.o : $(SDK_PATH)/components/cias_speex/libspeex/cb_search.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/exc_5_64_table.o
-include build/objs/exc_5_64_table.d
build/objs/exc_5_64_table.o : $(SDK_PATH)/components/cias_speex/libspeex/exc_5_64_table.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/filters.o
-include build/objs/filters.d
build/objs/filters.o : $(SDK_PATH)/components/cias_speex/libspeex/filters.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/gain_table.o
-include build/objs/gain_table.d
build/objs/gain_table.o : $(SDK_PATH)/components/cias_speex/libspeex/gain_table.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/gain_table_lbr.o
-include build/objs/gain_table_lbr.d
build/objs/gain_table_lbr.o : $(SDK_PATH)/components/cias_speex/libspeex/gain_table_lbr.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/hexc_10_32_table.o
-include build/objs/hexc_10_32_table.d
build/objs/hexc_10_32_table.o : $(SDK_PATH)/components/cias_speex/libspeex/hexc_10_32_table.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/hexc_table.o
-include build/objs/hexc_table.d
build/objs/hexc_table.o : $(SDK_PATH)/components/cias_speex/libspeex/hexc_table.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/high_lsp_tables.o
-include build/objs/high_lsp_tables.d
build/objs/high_lsp_tables.o : $(SDK_PATH)/components/cias_speex/libspeex/high_lsp_tables.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/kiss_fft.o
-include build/objs/kiss_fft.d
build/objs/kiss_fft.o : $(SDK_PATH)/components/cias_speex/libspeex/kiss_fft.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/kiss_fftr.o
-include build/objs/kiss_fftr.d
build/objs/kiss_fftr.o : $(SDK_PATH)/components/cias_speex/libspeex/kiss_fftr.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/lpc.o
-include build/objs/lpc.d
build/objs/lpc.o : $(SDK_PATH)/components/cias_speex/libspeex/lpc.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/lsp.o
-include build/objs/lsp.d
build/objs/lsp.o : $(SDK_PATH)/components/cias_speex/libspeex/lsp.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/lsp_tables_nb.o
-include build/objs/lsp_tables_nb.d
build/objs/lsp_tables_nb.o : $(SDK_PATH)/components/cias_speex/libspeex/lsp_tables_nb.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ltp.o
-include build/objs/ltp.d
build/objs/ltp.o : $(SDK_PATH)/components/cias_speex/libspeex/ltp.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/modes.o
-include build/objs/modes.d
build/objs/modes.o : $(SDK_PATH)/components/cias_speex/libspeex/modes.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/modes_wb.o
-include build/objs/modes_wb.d
build/objs/modes_wb.o : $(SDK_PATH)/components/cias_speex/libspeex/modes_wb.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/nb_celp.o
-include build/objs/nb_celp.d
build/objs/nb_celp.o : $(SDK_PATH)/components/cias_speex/libspeex/nb_celp.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/quant_lsp.o
-include build/objs/quant_lsp.d
build/objs/quant_lsp.o : $(SDK_PATH)/components/cias_speex/libspeex/quant_lsp.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/sb_celp.o
-include build/objs/sb_celp.d
build/objs/sb_celp.o : $(SDK_PATH)/components/cias_speex/libspeex/sb_celp.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/smallft.o
-include build/objs/smallft.d
build/objs/smallft.o : $(SDK_PATH)/components/cias_speex/libspeex/smallft.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/speex.o
-include build/objs/speex.d
build/objs/speex.o : $(SDK_PATH)/components/cias_speex/libspeex/speex.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/speex_callbacks.o
-include build/objs/speex_callbacks.d
build/objs/speex_callbacks.o : $(SDK_PATH)/components/cias_speex/libspeex/speex_callbacks.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/stereo.o
-include build/objs/stereo.d
build/objs/stereo.o : $(SDK_PATH)/components/cias_speex/libspeex/stereo.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/vbr.o
-include build/objs/vbr.d
build/objs/vbr.o : $(SDK_PATH)/components/cias_speex/libspeex/vbr.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/vorbis_psy.o
-include build/objs/vorbis_psy.d
build/objs/vorbis_psy.o : $(SDK_PATH)/components/cias_speex/libspeex/vorbis_psy.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/vq.o
-include build/objs/vq.d
build/objs/vq.o : $(SDK_PATH)/components/cias_speex/libspeex/vq.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/window.o
-include build/objs/window.d
build/objs/window.o : $(SDK_PATH)/components/cias_speex/libspeex/window.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

OBJS += build/objs/ci110x_speex.o
-include build/objs/ci110x_speex.d
build/objs/ci110x_speex.o : $(SDK_PATH)/components/cias_speex/port/ci110x_speex.c
	$(CC_PREFIX)$(CC) $(C_FLAGS) -c -o "$@" "$<"

C_FLAGS += -I$(SDK_PATH)/components/cias_speex/include/speex
C_FLAGS += -I$(SDK_PATH)/components/cias_speex/include/ogg
C_FLAGS += -I$(SDK_PATH)/components/cias_speex/include
C_FLAGS += -I$(SDK_PATH)/components/cias_speex/libspeex
C_FLAGS += -I$(SDK_PATH)/components/cias_speex/port
LIB_FILES += $(SDK_PATH)/$(LIBS_PATH)/libasr.a
LD_FLAGS += -L$(SDK_PATH)/$(LIBS_PATH)
LIBS += -lasr
LIB_FILES += $(SDK_PATH)/$(LIBS_PATH)/librtc.a
LD_FLAGS += -L$(SDK_PATH)/$(LIBS_PATH)
LIBS += -lrtc
LIB_FILES += $(SDK_PATH)/$(LIBS_PATH)/libnewlib_port.a
LD_FLAGS += -L$(SDK_PATH)/$(LIBS_PATH)
LIBS += -lnewlib_port
LIB_FILES += $(SDK_PATH)/$(LIBS_PATH)/libmp3.a
LD_FLAGS += -L$(SDK_PATH)/$(LIBS_PATH)
LIBS += -lmp3
LIB_FILES += $(SDK_PATH)/$(LIBS_PATH)/libflash_encrypt.a
LD_FLAGS += -L$(SDK_PATH)/$(LIBS_PATH)
LIBS += -lflash_encrypt
LIB_FILES += $(SDK_PATH)/$(LIBS_PATH)/libfreertos_port.a
LD_FLAGS += -L$(SDK_PATH)/$(LIBS_PATH)
LIBS += -lfreertos_port
C_FLAGS += -I$(SDK_PATH)/driver/ci13lc_chip_driver/inc
C_FLAGS += -I$(SDK_PATH)/driver/boards
C_FLAGS += -I$(SDK_PATH)/driver/third_device_driver/outside_codec
C_FLAGS += -I$(SDK_PATH)/system
C_FLAGS += -I$(SDK_PATH)/components/log
C_FLAGS += -I$(SDK_PATH)/components/assist
C_FLAGS += -I$(SDK_PATH)/components/assist/cli
C_FLAGS += -I$(SDK_PATH)/components/assist/cli/port
C_FLAGS += -I$(SDK_PATH)/components/freertos/include
C_FLAGS += -I$(SDK_PATH)/components/freertos/portable/GCC/N307
C_FLAGS += -I$(SDK_PATH)/components/RISCV
C_FLAGS += -I$(SDK_PATH)/components
C_FLAGS += -I$(SDK_PATH)/components/asr
C_FLAGS += -I$(SDK_PATH)/components/asr/asr_top
C_FLAGS += -I$(SDK_PATH)/components/asr/asr_top/asr_top_inc
C_FLAGS += -I$(SDK_PATH)/components/asr/decoder/decoder_inc
C_FLAGS += -I$(SDK_PATH)/components/asr/vad_fe
C_FLAGS += -I$(SDK_PATH)/components/asr/vad_fe/vad_fe_inc
C_FLAGS += -I$(SDK_PATH)/components/asr/dnn
C_FLAGS += -I$(SDK_PATH)/components/asr/dnn/dnn_inc
C_FLAGS += -I$(SDK_PATH)/components/asr/cinn/cinn_inc
C_FLAGS += -I$(SDK_PATH)/components/asr/npu/npu_inc
C_FLAGS += -I$(SDK_PATH)/components/asr/nn_and_flash
C_FLAGS += -I$(SDK_PATH)/components/asr/nn_and_flash/nn_and_flash_inc
C_FLAGS += -I$(SDK_PATH)/components/asr/cinn/cinn_v2
C_FLAGS += -I$(SDK_PATH)/components/asr/cinn/cinn_v2/cinn_inc_v2
C_FLAGS += -I$(SDK_PATH)/components/serial_asr
C_FLAGS += -I$(SDK_PATH)/components/fft
C_FLAGS += -I$(SDK_PATH)/components/msg_com
C_FLAGS += -I$(SDK_PATH)/components/led
C_FLAGS += -I$(SDK_PATH)/components/player/audio_play
C_FLAGS += -I$(SDK_PATH)/components/player/mp3lib/mp3pub
C_FLAGS += -I$(SDK_PATH)/components/player/aaclib/aacpub
C_FLAGS += -I$(SDK_PATH)/components/player/flacdec
C_FLAGS += -I$(SDK_PATH)/components/player/m4a
C_FLAGS += -I$(SDK_PATH)/components/player/adpcm
C_FLAGS += -I$(SDK_PATH)/components/player/simple_mp3_player
C_FLAGS += -I$(SDK_PATH)/components/status_share
C_FLAGS += -I$(SDK_PATH)/components/flash_control/flash_control_inc
C_FLAGS += -I$(SDK_PATH)/components/flash_encrypt
C_FLAGS += -I$(SDK_PATH)/components/codec_manager
C_FLAGS += -I$(SDK_PATH)/components/ci_nvdm
C_FLAGS += -I$(SDK_PATH)/components/cmd_info
C_FLAGS += -I$(SDK_PATH)/components/sys_monitor
C_FLAGS += -I$(SDK_PATH)/components/ota
C_FLAGS += -I$(SDK_PATH)/components/audio_pre_rslt_iis_out
C_FLAGS += -I$(SDK_PATH)/components/audio_in_manage
C_FLAGS += -I$(SDK_PATH)/components/assist/SEGGER
C_FLAGS += -I$(SDK_PATH)/components/assist/SEGGER/config
C_FLAGS += -I$(SDK_PATH)/components/nuclear_com
C_FLAGS += -I$(SDK_PATH)/components/audio_pre_rslt_iis_out
C_FLAGS += -I$(PROJECT_PATH)/src
C_FLAGS += -I$(SDK_PATH)/utils
C_FLAGS += -I$(SDK_PATH)/components/alg
C_FLAGS += -I$(SDK_PATH)/components/alg/ai_denoise_rtc
C_FLAGS += -I$(SDK_PATH)/components/alg/alc_auto_switch
C_FLAGS += -I$(SDK_PATH)/components/alg/basic_alg
C_FLAGS += -I$(SDK_PATH)/components/alg/aec
C_FLAGS += -I$(SDK_PATH)/components/alg/drc
C_FLAGS += -I$(SDK_PATH)/components/alg/eq
C_FLAGS += -I$(SDK_PATH)/components/alg/agc
