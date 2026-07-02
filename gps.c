#include <rtthread.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define GPS_UART_DEVICE "uart1"

/* =========================
   GPS数据结构
========================= */
typedef struct
{
    float latitude;
    float longitude;
    float altitude;
    int   fix_status;
} gps_data_t;

static gps_data_t gps_data;

/* =========================
   NMEA解析辅助函数
========================= */
static float nmea_to_decimal(char *str)
{
    float val = atof(str);

    int deg = (int)(val / 100);
    float min = val - deg * 100;

    return deg + min / 60.0f;
}

/* =========================
   解析GPGGA
========================= */
static void parse_gga(char *buf)
{
    char *token;
    int index = 0;

    char lat[16] = {0};
    char lon[16] = {0};

    token = strtok(buf, ",");

    while (token != RT_NULL)
    {
        switch (index)
        {
        case 2: strcpy(lat, token); break;   // 纬度
        case 3: break;                      // N/S
        case 4: strcpy(lon, token); break;   // 经度
        case 5: break;
        case 6: gps_data.fix_status = atoi(token); break;
        case 9: gps_data.altitude = atof(token); break;
        default: break;
        }

        token = strtok(RT_NULL, ",");
        index++;
    }

    if (strlen(lat) > 0 && strlen(lon) > 0)
    {
        gps_data.latitude  = nmea_to_decimal(lat);
        gps_data.longitude = nmea_to_decimal(lon);
    }
}

/* =========================
   GPS初始化
========================= */
void gps_init(void)
{
    rt_kprintf("GPS Init Start...\n");

    gps_data.latitude = 0;
    gps_data.longitude = 0;
    gps_data.altitude = 0;
    gps_data.fix_status = 0;

    rt_kprintf("GPS Ready\n");
}