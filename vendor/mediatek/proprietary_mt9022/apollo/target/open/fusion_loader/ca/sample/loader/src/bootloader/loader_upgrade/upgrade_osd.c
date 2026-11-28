#include <MsDebug.h>
#include <MsTypes.h>
//#include <MsUtility.h>
#include <ShareType.h>
#include <wrap.h>

int display_osd = 0;
static U32 progress_cnt = 0;
#define GWIN_WIDTH              720
#define GWIN_HEIGHT             576
#define GRAPHIC_WIDTH           600
#define GRAPHIC_HEIGHT          400
#define GRAPHIC_X               60
#define GRAPHIC_Y               88
#define LINE_HEIGHT             50
#define RECT_LEFT_INTERVAL      50
#define UPGRADE_BUFFER_SIZE 0x4000000


void upgrade_osd_init()
{
	dbtable_only_read_data();
	panel_dinit();
//	do_bootlogo(0,0);
	do_backLigth_on(0,0);
	do_create_osdlayer(720,576);

	return 0;
}

int show_StartUpgrading(int var)
{
    if (-1 == display_osd)
        return -1;
	UBOOT_TRACE("IN\n");

#if 0
    char buffer[CMD_BUF]="\0";
    snprintf(buffer, CMD_BUF, "draw_rect %d %d %d %d 0x800000ff", GRAPHIC_X, GRAPHIC_Y, GRAPHIC_WIDTH, GRAPHIC_HEIGHT);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_string %d %d 0x3fffffff 1 %x", GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 2,en_upgrading_software);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_string %d %d 0x3fffffff 1 %x", GRAPHIC_X,  GRAPHIC_Y + LINE_HEIGHT * 3,en_not_turn_off);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_progress %d %d 0x3fffffff %d", GRAPHIC_X + RECT_LEFT_INTERVAL, GRAPHIC_Y + LINE_HEIGHT * 5, progress_finish_load_value/10);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "osd_flush");
    run_command(buffer, 0);
#endif

	do_draw_rect(GRAPHIC_X, GRAPHIC_Y, GRAPHIC_WIDTH, GRAPHIC_HEIGHT, 0x800000ff);
	do_draw_string(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 2,0x3fffffff, 1, "UPGRADING SOFTWARE");
	do_draw_string(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 3,0x3fffffff, 1, "PLEASE DO NOT TURN OFF");
	do_draw_Progress(GRAPHIC_X + RECT_LEFT_INTERVAL, GRAPHIC_Y + LINE_HEIGHT * 5, 0x3fffffff, 0);
	do_flush2screen_osdlayer(0,0);
    UBOOT_TRACE("OK\n");
    return 0;
}

int show_Check_progress(int cnt)
{
	static int check_progress_cnt = 0;
	int osd_progress;
    if (-1 == display_osd)
        return -1;
	UBOOT_TRACE("IN\n");

	if (check_progress_cnt < 0)
		check_progress_cnt = 0;
	check_progress_cnt ++;

	if(check_progress_cnt >= 199)
		check_progress_cnt = 199;
	osd_progress = check_progress_cnt >> 1;

	do_draw_rect(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 4, GRAPHIC_WIDTH, LINE_HEIGHT, 0x800000ff);
	do_draw_string(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 4,0x3fffffff, 1, "Check file");
	do_draw_rect(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 5, GRAPHIC_WIDTH, LINE_HEIGHT, 0x800000ff);
	do_draw_Progress(GRAPHIC_X + RECT_LEFT_INTERVAL, GRAPHIC_Y + LINE_HEIGHT * 5, 0x3fffffff, osd_progress);
	do_flush2screen_osdlayer(0,0);

    UBOOT_TRACE("OK\n");

    return 0;
}

int show_Upgrading(int current_cnt, int total_cnt)
{
    if (-1 == display_osd)
        return -1;
	UBOOT_TRACE("IN\n");

	progress_cnt = (current_cnt * 100) / total_cnt;
#if 0
    char buffer[CMD_BUF]="\0";
    progress_cnt = (((progress_max_value - progress_finish_load_value)*1000)/total_cnt); //(1000-200)/cmd_cnt
    progress_cnt = (progress_cnt *current_cnt+progress_finish_load_value*1000)/(10*1000);
    printf("--%d %%\n", progress_cnt);
#if (ENABLE_DISPLAY_PICTURE_UPDATE)
    if( progress_cnt_last == progress_cnt)
    {
        return 0;
    }
    progress_cnt_last = progress_cnt;
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_jpg -fs %d %d %d %d updating_%d.jpg", EN_PIC_PROGRESS_X, EN_PIC_PROGRESS_Y, EN_PIC_PROGRESS_WIDTH, EN_PIC_PROGRESS_HEIGHT, progress_cnt);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
#else
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_rect %d %d %d %d 0x800000ff", GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 5, GRAPHIC_WIDTH, LINE_HEIGHT);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_progress %d %d 0x3fffffff %d", GRAPHIC_X + RECT_LEFT_INTERVAL,GRAPHIC_Y + LINE_HEIGHT * 5, progress_cnt);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
#endif
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "osd_flush");
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
#endif

	do_draw_rect(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 4, GRAPHIC_WIDTH, LINE_HEIGHT, 0x800000ff);
	do_draw_string(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 4,0x3fffffff, 1, "Update system");
	do_draw_rect(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 5, GRAPHIC_WIDTH, LINE_HEIGHT, 0x800000ff);
	do_draw_Progress(GRAPHIC_X + RECT_LEFT_INTERVAL, GRAPHIC_Y + LINE_HEIGHT * 5, 0x3fffffff, progress_cnt);
	do_flush2screen_osdlayer(0,0);

    UBOOT_TRACE("OK\n");

    return 0;
}

int show_Error(int var)
{
    if (-1 == display_osd)
        return -1;
    UBOOT_TRACE("IN\n");
#if 0
	char buffer[CMD_BUF]="\0";

#if (ENABLE_DISPLAY_PICTURE_UPDATE)
    stop_Spinner_Timer_ISR();
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_jpg -fs %d %d %d %d %s", EN_PIC_ERROR_X, EN_PIC_ERROR_Y, EN_PIC_ERROR_WIDTH, EN_PIC_ERROR_HEIGHT, EN_PIC_ERROR_PATH);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
#else
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_rect %d %d %d %d 0x800000ff", GRAPHIC_X, GRAPHIC_Y, GRAPHIC_WIDTH, GRAPHIC_HEIGHT);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_string %d %d 0x3fffffff 1 %x", GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 3,en_upgrade_error);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
#endif
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "osd_flush");
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    if (1 == CONFIG_GPIO_LED_ENABLE)
    {
        run_command("led stop",0);
    }

    UBOOT_TRACE("OK\n");

    char *p_str = getenv("usb_upgrade_auto_reset");
    int UsbUpgradeAutoReset = 1;
    if(p_str != NULL)
    {
        UsbUpgradeAutoReset = (int)simple_strtol(p_str, NULL, 10);
        UBOOT_DEBUG("UsbUpgradeAutoReset=%d\n",UsbUpgradeAutoReset);
    }
    if(UsbUpgradeAutoReset==0)
    {
        if((p_str =getenv ("usb_upgradeerror_flicker"))!=NULL)
        {
            UBOOT_DEBUG("usb_upgradeerror_flicker=%s\n", p_str);
            snprintf(buffer, CMD_BUF, "led time %s", p_str);
            UBOOT_DEBUG("cmd=%s\n",buffer);
            run_command(buffer,0); //GPIO led Frequency
        }
        else
        {
            run_command("led time 0xFA",0);
        }
        jump_to_console();
    }
    else
    {
        run_command("reset",0);
    }
#endif

	do_draw_rect(GRAPHIC_X, GRAPHIC_Y, GRAPHIC_WIDTH, GRAPHIC_HEIGHT, 0x800000ff);
	do_draw_string(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 3, 0x3fffffff, 1, "upgrade error");
	do_flush2screen_osdlayer(0,0);

	mdelay(1000);
    UBOOT_TRACE("OK\n");
    return 0;
}

int show_Finish(int var)
{
    if (-1 == display_osd)
        return -1;
    UBOOT_TRACE("IN\n");
#if 0
    char buffer[CMD_BUF]="\0";

#if (ENABLE_DISPLAY_PICTURE_UPDATE)
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_jpg -fs %d %d %d %d updating_%d.jpg", EN_PIC_PROGRESS_X, EN_PIC_PROGRESS_Y, EN_PIC_PROGRESS_WIDTH, EN_PIC_PROGRESS_HEIGHT, progress_cnt);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
#else
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_rect %d %d %d %d 0x800000ff", GRAPHIC_X, GRAPHIC_Y, GRAPHIC_WIDTH, GRAPHIC_HEIGHT);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_string %d %d 0x3fffffff 1 %x", GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 2,en_upgrade_complete);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "draw_progress %d %d 0x3fffffff %d", GRAPHIC_X + RECT_LEFT_INTERVAL, GRAPHIC_Y + LINE_HEIGHT * 5, 100);
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
#endif
    memset(buffer, 0 , CMD_BUF);
    snprintf(buffer, CMD_BUF, "osd_flush");
    UBOOT_DEBUG("cmd=%s\n",buffer);
    run_command(buffer, 0);
    udelay(2000000);

    if (1 == CONFIG_GPIO_LED_ENABLE)
    {
        run_command("led stop",0);

        char *p_str = NULL;
        if((p_str =getenv ("usb_upgradefinish_flicker"))!=NULL)
        {
            UBOOT_DEBUG("usb_upgradefinish_flicker=%s\n", p_str);
            snprintf(buffer, CMD_BUF, "led time %s", p_str);
            UBOOT_DEBUG("cmd=%s\n",buffer);
            run_command(buffer,0); //GPIO led Frequency
        }
        else
        {
            run_command("led time 0xFA",0); //GPIO led Frequency
        }
    }
    else if (1 == CONFIG_PWM_LED_ENABLE)
    {
        run_command("led pwm_stop",0);
    }

    UBOOT_DEBUG("cmd=%s\n",buffer);
#endif
	do_draw_rect(GRAPHIC_X, GRAPHIC_Y, GRAPHIC_WIDTH, GRAPHIC_HEIGHT, 0x800000ff);
	do_draw_string(GRAPHIC_X, GRAPHIC_Y + LINE_HEIGHT * 2, 0x3fffffff, 1, "upgrade complete");
	do_draw_Progress(GRAPHIC_X + RECT_LEFT_INTERVAL, GRAPHIC_Y + LINE_HEIGHT * 5, 0x3fffffff, 100);
	do_flush2screen_osdlayer(0,0);
    UBOOT_TRACE("OK\n");
    return 0;
}


