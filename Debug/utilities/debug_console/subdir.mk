################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../utilities/debug_console/fsl_debug_console.c 

C_DEPS += \
./utilities/debug_console/fsl_debug_console.d 

OBJS += \
./utilities/debug_console/fsl_debug_console.o 


# Each subdirectory must supply rules for building sources it contributes
utilities/debug_console/%.o: ../utilities/debug_console/%.c utilities/debug_console/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__REDLIB__ -DCODEC_CS42448_ENABLE -DCPU_MIMXRT685SFVKB -DCPU_MIMXRT685SFVKB_cm33 -DFSL_SDK_DRIVER_QUICK_ACCESS_ENABLE=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -DSERIAL_PORT_TYPE_UART=1 -DBOOT_HEADER_ENABLE=1 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Workspaces_NXP\Audio\first_audio_project\board" -I"C:\Workspaces_NXP\Audio\first_audio_project\codec" -I"C:\Workspaces_NXP\Audio\first_audio_project\codec\port" -I"C:\Workspaces_NXP\Audio\first_audio_project\codec\port\cs42448" -I"C:\Workspaces_NXP\Audio\first_audio_project\component\i2c" -I"C:\Workspaces_NXP\Audio\first_audio_project\source" -I"C:\Workspaces_NXP\Audio\first_audio_project\drivers" -I"C:\Workspaces_NXP\Audio\first_audio_project\utilities\debug_console\config" -I"C:\Workspaces_NXP\Audio\first_audio_project\component\uart" -I"C:\Workspaces_NXP\Audio\first_audio_project\CMSIS" -I"C:\Workspaces_NXP\Audio\first_audio_project\CMSIS\m-profile" -I"C:\Workspaces_NXP\Audio\first_audio_project\device" -I"C:\Workspaces_NXP\Audio\first_audio_project\device\periph" -I"C:\Workspaces_NXP\Audio\first_audio_project\component\serial_manager" -I"C:\Workspaces_NXP\Audio\first_audio_project\utilities\debug_console" -I"C:\Workspaces_NXP\Audio\first_audio_project\utilities\str" -I"C:\Workspaces_NXP\Audio\first_audio_project\utilities" -I"C:\Workspaces_NXP\Audio\first_audio_project\flash_config" -I"C:\Workspaces_NXP\Audio\first_audio_project\component\lists" -I"C:\Workspaces_NXP\Audio\first_audio_project\codec\port\cs42448" -I"C:\Workspaces_NXP\Audio\first_audio_project\codec\port" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -ffunction-sections -fdata-sections -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-utilities-2f-debug_console

clean-utilities-2f-debug_console:
	-$(RM) ./utilities/debug_console/fsl_debug_console.d ./utilities/debug_console/fsl_debug_console.o

.PHONY: clean-utilities-2f-debug_console

