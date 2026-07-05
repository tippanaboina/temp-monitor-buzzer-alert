#include "mcp9808.h"

static i2c_master_dev_handle_t master_dev_handle;

void mcp9808_init()
{
    i2c_master_bus_config_t bus_config = 
    {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .scl_io_num = GPIO_NUM_3,
        .sda_io_num = GPIO_NUM_4
    };

    i2c_master_bus_handle_t bus_handle;
    i2c_new_master_bus(&bus_config, &bus_handle);

    i2c_device_config_t device_config = 
    {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x18,
        .scl_speed_hz = 100000, 
    };
    i2c_master_bus_add_device(bus_handle, &device_config, &master_dev_handle);

}

float mcp9808_readtemp()
{
    uint8_t read_temp = 0x05;
    uint8_t data[2];

    i2c_master_transmit_receive(master_dev_handle,&read_temp, 1, data, 2, -1);

   uint8_t upper = data[0] & 0x1F;   /* clear the 3 flag bits (15-13) from 5.1.3.1*/
   uint8_t lower = data[1];

    float temp;

    /*sign bit is set(Bit 12)negative temperature*/
    if (upper & 0x10)
    {                
        upper = upper & 0x0F;         /* clear the sign bit itself*/
        temp = 256.0f - (upper * 16.0f + lower / 16.0f);
    }  
    else
    {                          /*Positive Temperature */
        temp = upper * 16.0f + lower / 16.0f;
    }

    return temp;
}