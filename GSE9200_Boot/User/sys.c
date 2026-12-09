#include <stdio.h>
#include <string.h>

#include "sys.h"
//#include "usart.h"


const char project_name[] = "GSE9200 Boot";

const APP_Version g_app_version = {1, 0, 0, 1};    //软件版本--厂家真实版本
const APP_Version g_show_app_ver = {1, 0, 0, 1};    //软件版本--厂家对外版本
char app_firmware_ver_ascll[32] = {0};              //固件版本号以及更新日期
char app_show_ver_ascll[32] = {0};                  //软件版本号已经更新日期
project_date hardware_date;


void check_compile_time(void)
{
    char month_list[12][5] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    char month[5];
    sscanf( __DATE__, "%s %d %d", month, (int *)&hardware_date.hardware_day, (int *)&hardware_date.hardware_year );

    uint8_t i = 0;
    for( i=0; i<12; i++)
    {
        if(0 == strcmp(month, &month_list[i][0]))
        {
            hardware_date.hardware_mon = i+1;
            break;
        }
    }
    if(12 == i)
    {
        printf("match month failed!!\r\n");
    }
    else
    {
        printf("COMPILED DATE: %s at %s\r\n", __DATE__, __TIME__);
    }

}


void printf_project_name(void)
{
    printf("DEVICE NAME:   %s\r\n", project_name);
}

void show_ctu_msg(void)
{
     /* 打印装置名称 */
    printf_project_name();

    /* 打印编译时间 */
    check_compile_time();

    /* 打印固件版本(真实版本) */
    sprintf(app_firmware_ver_ascll, "%d.%d.%d.%d",
                g_app_version.major_version_number,
                g_app_version.minor_version_number,
                g_app_version.revision_number,
                g_app_version.build_number);
    printf("FIRMWARE VER:  %s\r\n", app_firmware_ver_ascll);
    sprintf(app_firmware_ver_ascll, "%s %02d%02d%02d",
                app_firmware_ver_ascll,
                hardware_date.hardware_year-2000,
                hardware_date.hardware_mon,
                hardware_date.hardware_day);

    /* 打印软件版本(对外公布版本) */
    sprintf((char *)app_show_ver_ascll, "%d.%d.%d.%d",
            g_show_app_ver.major_version_number,
            g_show_app_ver.minor_version_number,
            g_show_app_ver.revision_number,
            g_show_app_ver.build_number);
    printf("SOFT VER:      %s\r\n", app_show_ver_ascll);
    sprintf((char *)app_show_ver_ascll, "%s %02d%02d%02d", app_show_ver_ascll, 22, 10, 1);
}
