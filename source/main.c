#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_codec_common.h"
#include "fsl_cs42448.h"
#include "fsl_i2s.h"
#include "app.h"
#include "music.h"

#define BUFF_SIZE 5400 // 1ms

static void TxCallback(I2S_Type *base, i2s_handle_t *handle, status_t completionStatus, void *userData);

static void RxCallback(I2S_Type *base, i2s_handle_t *handle, status_t completionStatus, void *userData);

static codec_handle_t g_codecHandle;
static cs42448_config_t g_cs42448Config = {
    .DACMode      = kCS42448_ModeSlave,
    .ADCMode      = kCS42448_ModeSlave,
    .reset        = NULL,
    .master       = false,
    .i2cConfig    = {.codecI2CInstance = BOARD_CODEC_I2C_INSTANCE},
    .format       = {.sampleRate = 48000, .bitWidth = 24U},
    .bus          = kCS42448_BusTDM,
    .slaveAddress = CS42448_I2C_ADDR,
};
static codec_config_t g_boardCodecConfig = {.codecDevType = kCODEC_CS42448, .codecDevConfig = &g_cs42448Config};

static i2s_config_t s_TxConfig;
static i2s_config_t s_RxConfig;
static i2s_handle_t s_Tx_Handle;
static i2s_handle_t s_RxHandle;

static i2s_transfer_t s_TxTransfer;
static i2s_transfer_t s_RxTransfer;

static uint8_t s_rcv_buff_Buffer[BUFF_SIZE];
static uint8_t s_tx_buff_Buffer[BUFF_SIZE];
static uint8_t s_tx_aux_buff_Buffer[BUFF_SIZE];
//static uint8_t s_out1_buff_Buffer[BUFF_SIZE];
//static uint8_t s_out2_buff_Buffer[BUFF_SIZE];
//static uint8_t s_out3_buff_Buffer[BUFF_SIZE];
static uint8_t g_reception = 0;
static uint8_t g_transmision = 0;
static uint8_t g_tx_buff_sel = 0;


void prepare_buff(uint8_t *dest_buff, uint8_t *buff_in, uint32_t len)
{
	uint32_t index;
	uint32_t index2;


	for(index = 0; index < len; index += 32)
	{
		for(index2 = 0; index2 < 32; index2 += 8)
		{
			dest_buff[index+index2] = buff_in[index];
			dest_buff[index+index2+1] = buff_in[index+1];
			dest_buff[index+index2+2] = buff_in[index+2];
			dest_buff[index+index2+3] = buff_in[index+3];

			dest_buff[index+index2+4] = buff_in[index+4];
			dest_buff[index+index2+5] = buff_in[index+5];
			dest_buff[index+index2+6] = buff_in[index+6];
			dest_buff[index+index2+7] = buff_in[index+7];
		}
	}

}

int main(void)
{
	uint8_t buff_select = 0;
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    BOARD_InitDebugConsole();

    CLOCK_AttachClk(kFFRO_to_FLEXCOMM2);

    /* attach AUDIO PLL clock to FLEXCOMM1 (I2S1) */
    CLOCK_AttachClk(kAUDIO_PLL_to_FLEXCOMM1);
    /* attach AUDIO PLL clock to FLEXCOMM3 (I2S3) */
    CLOCK_AttachClk(kAUDIO_PLL_to_FLEXCOMM3);

    /* attach AUDIO PLL clock to MCLK */
    CLOCK_AttachClk(kAUDIO_PLL_to_MCLK_CLK);
    CLOCK_SetClkDiv(kCLOCK_DivMclkClk, 1);
    SYSCTL1->MCLKPINDIR = SYSCTL1_MCLKPINDIR_MCLKPINDIR_MASK;

    g_cs42448Config.i2cConfig.codecI2CSourceClock = CLOCK_GetFlexCommClkFreq(2);
    g_cs42448Config.format.mclk_HZ                = CLOCK_GetMclkClkFreq();

    PRINTF("Hello World\r\n");

    if (CODEC_Init(&g_codecHandle, &g_boardCodecConfig) != kStatus_Success)
    {
        PRINTF("[CM33 Main] cs42448_Init failed!\r\n");
        return -1;
    }


    I2S_TxGetDefaultConfig(&s_TxConfig);
    s_TxConfig.dataLength  = 32;
    s_TxConfig.frameLength = 256;
    s_TxConfig.divider     = DEMO_I2S_CLOCK_DIVIDER;
    s_TxConfig.masterSlave = DEMO_I2S_TX_MODE;
    s_TxConfig.mode = kI2S_ModeDspWsShort;
    s_TxConfig.wsPol = true;
//    s_TxConfig.pack48 = true;

    I2S_RxGetDefaultConfig(&s_RxConfig);
    s_RxConfig.dataLength  = 32;
    s_RxConfig.frameLength = 256;
    s_RxConfig.divider     = DEMO_I2S_CLOCK_DIVIDER;
    s_RxConfig.masterSlave = DEMO_I2S_RX_MODE;
    s_RxConfig.mode = kI2S_ModeDspWsShort;
    s_RxConfig.wsPol = true;
//    s_RxConfig.pack48 = true;

    I2S_TxInit(DEMO_I2S_OUT, &s_TxConfig);
    I2S_RxInit(DEMO_I2S_INPUT1, &s_RxConfig);


    s_TxTransfer.data     = &s_tx_buff_Buffer[0];
    s_TxTransfer.dataSize = BUFF_SIZE;

    s_RxTransfer.data     = &s_rcv_buff_Buffer[0];
    s_RxTransfer.dataSize = BUFF_SIZE;

    I2S_TxTransferCreateHandle(DEMO_I2S_OUT, &s_Tx_Handle, TxCallback, (void *)&s_TxTransfer);
    I2S_RxTransferCreateHandle(DEMO_I2S_INPUT1, &s_RxHandle, RxCallback, (void *)&s_RxTransfer);

    I2S_RxTransferNonBlocking(DEMO_I2S_INPUT1, &s_RxHandle, s_RxTransfer);
    I2S_TxTransferNonBlocking(DEMO_I2S_OUT, &s_Tx_Handle, s_TxTransfer);


    while(1)
    {
    	if(g_reception)
    	{
//    		prepare_buff(s_tx_buff_Buffer, s_rcv_buff_Buffer, BUFF_SIZE);
    		if(g_tx_buff_sel)
    		{
//        		prepare_buff(s_tx_buff_Buffer, s_rcv_buff_Buffer, BUFF_SIZE);
        	    memcpy(s_tx_buff_Buffer, s_rcv_buff_Buffer, BUFF_SIZE);
    		}
    		else
    		{
//        		prepare_buff(s_tx_aux_buff_Buffer, s_rcv_buff_Buffer, BUFF_SIZE);
        	    memcpy(s_tx_aux_buff_Buffer, s_rcv_buff_Buffer, BUFF_SIZE);
    		}
    		g_reception = 0;
    	}
    }
    return 0 ;
}

static void TxCallback(I2S_Type *base, i2s_handle_t *handle, status_t completionStatus, void *userData)
{
    /* Enqueue the same original s_Buffer all over again */
    i2s_transfer_t *transfer = (i2s_transfer_t *)userData;

    if(g_tx_buff_sel == 0)
    {
    	transfer->data = s_tx_aux_buff_Buffer;
    	g_tx_buff_sel = 1;
    }
    else
    {
    	transfer->data = s_tx_buff_Buffer;
    	g_tx_buff_sel = 0;
    }

    I2S_TxTransferNonBlocking(base, handle, *transfer);
    g_transmision = 1;
}

static void RxCallback(I2S_Type *base, i2s_handle_t *handle, status_t completionStatus, void *userData)
{
    /* Enqueue the same original s_Buffer all over again */
    i2s_transfer_t *transfer = (i2s_transfer_t *)userData;
    I2S_RxTransferNonBlocking(base, handle, *transfer);
	g_reception = 1;
}
