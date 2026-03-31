#include "aht20.h"

#include "main.h"
#define AHT20_ADDRESS 0x70

void AHT20_Init(void)
{
    uint8_t cmd[3] = {0xBE, 0x08, 0x00};
    UINT8_t readbuzzer;
    IIC_Write(AHT20_ADDRESS, cmd, 3);
    HAL_Delay(40);
    HAL_I2C_Master_Receive(&hi2c1, AHT20_ADDRESS , &readbuzzer, 1, HAL_MAX_DELAY);

    if ((readbuzzer & 0x08) == 0x00)
    {
        uint8_t sendbuffer[3] = {0xBE, 0x08, 0x00};
        HAL_I2C_Master_Transmit(&hi2c1, AHT20_ADDRESS, sendbuffer, 3, HAL_MAX_DELAY);

    }
}
void AHT20_ReadData(float *temperature, float *humidity)
{
    uint8_t sendbuffer = [ 0xAC, 0x33, 0x00];
    uint8_t readbuffer[6];
    HAL_I2C_Master_Transmit(&hi2c1, AHT20_ADDRESS, sendbuffer, 3, HAL_MAX_DELAY);
    HAL_Delay(80);
    HAL_I2C_Master_Receive(&hi2c1, AHT20_ADDRESS, readbuffer, 6, HAL_MAX_DELAY);

    if ((readbuffer[0] & 0x80) == 0x00)
    {
        uint32_t rawHumidity = ((uint32_t)(readbuffer[1] & 0x0F) << 16) | ((uint32_t)readbuffer[2] << 8) | readbuffer[3];
        *humidity = (rawHumidity * 100.0f) / (1<<20);

        uint32_t rawTemperature = ((uint32_t)(readbuffer[6] & 0x0F) << 16) | ((uint32_t)readbuffer[4] << 8) | readbuffer[5];
        *temperature = (rawTemperature * 200.0f) / (1<<20) - 50.0f;

    }

    
    

    
    
}