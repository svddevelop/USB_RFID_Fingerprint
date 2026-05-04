#include "cdc_cmd.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <strings.h>
#include "USB/usb_cdc.h"
#include "uart/uart.h"
//#include "i2c/i2c_soft.h"
//#include "spi/spi.h"
//#include "flash/flash_userdata.h"
#include "buildvers.h"
#include "system.h"

__code char c_tag_fp[] =              "<fp ";
__code char c_atr_enroll[] =          "enroll";
__code char c_tag_fpmsg[] =           "<fp_msg>";
__code char c_tag_fpmsgclose[] =      "</fp_msg>";
__code char c_msg_success[] =         "success";
__code char c_msg_error[] =           "error";
__code char c_cmd_sh_r[] =            "\r";
__code char c_attr_delete[] =         "delete";
__code char c_attr_deleteall[] =      "deleteall";
__code char c_val_dec[] =             "=%d";
// __code char c_cmd_print[] =             "[print]";
__code char c_cmd_help[] =              "<help>";
__code char c_atr_showinfo[] =          "showinfo";
// __code char c_cmd_helpspi[] =           "[helpspi]";
// __code char c_cmd_helpi2c[] =           "[helpi2c]";
// __code char c_cmd_helppin[] =           "[helppin]";
// __code char c_cmd_set[] =               "[SET:";
// __code char c_cmd_get[] =               "[GET:";
// __code char c_cmd_cfgchange[] =         "CFG=";
// __code char c_cmd_boot[] =              "[BOOT]";
// __code char c_dev_uart[] =              "UART";
// __code char c_dev_spi[] =               "SPI";
// __code char c_dev_i2c[] =               "I2C";
// __code char c_dev_pin[] =               "PIN";
// __code char c_dev_cdc[] =               "CDC";
// __code char c_par_baud[] =              ".BAUD";
// __code char c_par_presc[] =             ".PRESC";
// __code char c_par_cpol[] =              ".CPOL";
// __code char c_par_cpha[] =              ".CPHA";
// __code char c_par_en[] =                ".EN";
// __code char c_par_dis[] =               ".DIS";
// __code char c_par_master[] =            ".MASTER";
// __code char c_pin_pa[] =                "PA";
// __code char c_pin_pc[] =                "PC";
// __code char c_rnt_active[] =            ":\r\n\tactive:";
// __code char c_rnt[]    =                "\r\n\t";
__code char c_rn[]    =                 "\r\n";
//__code char c_eq[]    =                 " = ";
// __code char c_msg_readflash[] =         "Read flash\r\n";
__code char c_msg_ver[] =               "ver: ";
//__code char c_msg_fromto[] =            " > ";
__code char c_msg_hlpfptplcntb[] =     "\r\nFingerprint have ";
__code char c_msg_hlpfptplcnte[] =     " templates.\r\n";


// __code char c_msg_help1[] =             "help message;\r\nver 1.1\r\n"
//                                         "\t-helpuart\t- shows information about setup of uart;\r\n"
//                                         "\t-helpspi\t- shows information about spi;\r\n"
//                                         "\t-helpi2c\t\t- how to setup i2c;\r\n"
//                                         "\t-helppin\t- how to control pins;\r\n"
//                                         "\t[TRN:<dev src>-<dev dst>.EN/DIS]\t- transwer between interfaces where <dev src> and <dev dst> is:\r\n"
//                                         "\t\tCDC, UART, SPI or I2C;\r\n"
//                                         "\t[SAVE]\t- save current confuguration to a flash memory;\r\n"
//                                         "\t[LOAD]\t- load confuguration from a flash memory.\r\n"
//                                         ;
__code char c_msg_helpuse[] =
                                        "\t<fp enroll={id:int}> - enroll new finger print to slot {id:int}.\r\n"
                                        "\t\t{id:int} - the integer value in range from 1 .. 127.\r\n"
                                        "\t<fp delete={id:int}> - free slot {id:int} with fingerprint.\r\n"
                                        "\t<fp deleteall> - free all slots with fingerprint.\r\n"
                                        "\t<fp showinfo> - shows how many fingerprints templates in the sensor.\r\n"

                                        ;
                 

#define _SIOZEOFMSG(x)      (sizeof(x)-1)
#define _MEMCMP(x)          memcmp(a_buf,x,_SIOZEOFMSG(x))

/*inline __attribute__((always_inline))*/ bool ifcmdexec(char* a_buf, int buf_len ){


    //char *dev, *par;

    char *bk = strstr(a_buf, "<")
        , *ek = strstr(a_buf, ">")
        //, *cmd 
        ;
    
    char* eoc = NULL;
    if (( bk != NULL) && ( ek != NULL ))
        if ( bk < ek)
            eoc = strstr(a_buf, c_cmd_sh_r); //end of command


    

    if ((eoc != NULL ) && ( ek < eoc )){ // if real command is in the buffer

        char *fp = strstr(a_buf, c_tag_fp); //check of tag  for fingerprint
        if ( fp != NULL ){  // process for fingerprint commands

            char *enroll = strstr(a_buf, c_atr_enroll);
            if (enroll != NULL){ 

                int slot_id = 0;
                if (sscanf(&enroll[6], c_val_dec, &slot_id) >= 0){

                    if ((slot_id > 0) & (slot_id < 128)){

                        fp_slot_id = (char) slot_id;
                        uint8_t newslot = getFingerprintEnroll();
                        CDC_flush();

                        CDC_writeString(c_tag_fpmsg);
                        //CDC_writeDec(slot_id);
                        if (newslot == slot_id ){

                            CDC_writeString(c_msg_success);

                        } else {
                            CDC_writeString(c_msg_error);
                        }
                        CDC_writeLine(c_tag_fpmsgclose);
                        CDC_flush();
                    }
                }

                return true;
            }// if (enroll != NULL) 

            char *fpdelete = strstr(a_buf, c_attr_delete);
            if (fpdelete != NULL){ 

                int slot_id = 0;
                if (sscanf(&fpdelete[6], c_val_dec, &slot_id) >= 0){

                    if ((slot_id > 0) & (slot_id < 128)){

                        fp_slot_id = (char) slot_id;
                        uint8_t newslot = deleteFingerprint(slot_id);
                        CDC_flush();

                        CDC_writeString(c_tag_fpmsg);
                        //CDC_writeDec(slot_id);
                        if (newslot == slot_id ){

                            CDC_writeString(c_msg_success);

                        } else {
                            CDC_writeString(c_msg_error);
                        }
                        CDC_writeLine(c_tag_fpmsgclose);
                        CDC_flush();
                    }
                }

                return true;
            }// if (delete != NULL) 

            char *deleteall = strstr(a_buf, c_attr_deleteall);
            if (deleteall != NULL){ 

                finger.getParameters();
                finger.getTemplateCount();
                uint8_t tplcnt = finger.templateCount;
                finger.emptyDatabase();
                CDC_writeString(c_tag_fpmsg);
                CDC_writeDec(tplcnt);
                CDC_writeString(c_msg_success);
                CDC_writeLine(c_tag_fpmsgclose);
                CDC_flush();

            }//if (deleteall != NULL)

            char *showinfo = strstr(a_buf, c_atr_showinfo);
            if (showinfo != NULL){ 

                finger.getParameters();
                finger.getTemplateCount();
                uint8_t tplcnt = finger.templateCount;
                CDC_writeString(c_tag_fp);
                CDC_writeString(c_atr_showinfo);
                CDC_write('=');CDC_write('\"');
                CDC_writeDec(tplcnt);
                CDC_write('\"');
                CDC_write('>');
                CDC_flush();

            }//if (deleteall != NULL)


            return true;
        }//if ( fp != NULL ) // process for fingerprint commands


        char *cmdhelp = strstr(a_buf, c_cmd_help);
        if (cmdhelp != NULL){

            uint32_t ver = 
                (TOBYTE(BUILD_YEAR_CH2,BUILD_YEAR_CH3)<< 24) |
                (TOBYTE(BUILD_MONTH_CH0,BUILD_MONTH_CH1) << 16) |
                (TOBYTE(BUILD_DAY_CH0,BUILD_DAY_CH1) << 8) |
                (TOBYTE(BUILD_HOUR_CH0,BUILD_HOUR_CH1));
            
            CDC_writeString(c_msg_ver);
            CDC_writeHex(ver, 8);
            CDC_writeString(c_rn);

            CDC_writeLine(c_msg_helpuse);

            finger.getParameters();
            finger.getTemplateCount();
            uint8_t tplcount = finger.templateCount;
            CDC_writeString(c_msg_hlpfptplcntb);
            CDC_writeDec(tplcount);
            CDC_writeLine(c_msg_hlpfptplcnte);


        }// if (cmdhelp != NULL)




    }//if ((eoc != NULL ) && ( ek < eoc )) 

    return false;
}
