#include "as608_stm.h"
#include "../uart2/uart2.h"
#include "../stm32wrap/stm32wrap.h"

uint8_t FPHeader[6]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF};
     uint8_t FPGetImage[6]={0x01,0x00,0x03,0x01,0x00,0x05};
     uint8_t FPCreateCharFile1[7]={0x01,0x00,0x04,0x02,0x01,0x00,0x08};
     uint8_t FPCreateCharFile2[7]={0x01,0x00,0x04,0x02,0x02,0x00,0x09};
     uint8_t FPCreateTemplate[6]={0x01,0x00,0x03,0x05,0x00,0x09};
     uint8_t FPDeleteAllFinger[6]={0x01,0x00,0x03,0x0D,0x00,0x11};
uint8_t FPSearchFinger[11]={0x01,0x00,0x08,0x04,0x01,0x00,0x00,0x00,0x40,0x00,0x4E};
     uint8_t FPGetNumberOfFinger[6]={0x01,0x00,0x03,0x1D,0x00,0x21};

     uint8_t IDFromFinger;
     uint8_t CurrentNumberFinger;

#define SENDFP_TIMEOUT_          1000


void as608_init(){

    init_uart2();

}

void SendFPHeader()
{
    UART_Transmit(USART2, FPHeader, 6, SENDFP_TIMEOUT_);
}

void SendFPGetImage()
{
     UART_Transmit(USART2, FPGetImage, 6, SENDFP_TIMEOUT_);
}

void SendFPCreateCharFile1()
{
    UART_Transmit(USART2, FPCreateCharFile1, 7, SENDFP_TIMEOUT_);
}

void SendFPCreateCharFile2()
{
    UART_Transmit(USART2, FPCreateCharFile2, 7, SENDFP_TIMEOUT_);
}

void SendFPCreateTemplate()
{
    UART_Transmit(USART2, FPCreateTemplate, 6, SENDFP_TIMEOUT_);
}

void SendFPDeleteAllFinger()
{
    UART_Transmit(USART2, FPDeleteAllFinger, 6, SENDFP_TIMEOUT_);
}

void SendFPDSearchFinger()
{
    UART_Transmit(USART2, FPSearchFinger, 11, SENDFP_TIMEOUT_);
}

void SendFGetNumberOfFinger()
{
    UART_Transmit(USART2, FPGetNumberOfFinger, 6, SENDFP_TIMEOUT_);
}

void SendStoreFinger(uint16_t IDStore)
{
    uint16_t Sum=0;
    uint8_t DataSend[9]={0};

    DataSend[0]=0x01;
    Sum=Sum+DataSend[0];
    DataSend[1]=0x00;
    Sum=Sum+DataSend[1];
    DataSend[2]=0x06;
    Sum=Sum+DataSend[2];
    DataSend[3]=0x06;
    Sum=Sum+DataSend[3];
    DataSend[4]=0x01;
    Sum=Sum+DataSend[4];
    DataSend[5]= (uint8_t)(IDStore>> 8);
    Sum=Sum+DataSend[5];
    DataSend[6]=(uint8_t) (IDStore&0xFF);
    Sum=Sum+DataSend[6];
    DataSend[7]=(uint8_t)(Sum>> 8);
    DataSend[8]=(uint8_t)(Sum&0xFF);
    UART_Transmit(USART2, DataSend,9, SENDFP_TIMEOUT_);
}

void SendDeleteFinger(uint16_t IDDelete)
{
    uint16_t Sum=0;
    uint8_t DataSend[10]={0};

    DataSend[0]=0x01;
    Sum=Sum+DataSend[0];
    DataSend[1]=0x00;
    Sum=Sum+DataSend[1];
    DataSend[2]=0x07;
    Sum=Sum+DataSend[2];
    DataSend[3]=0x0C;
    Sum=Sum+DataSend[3];
    DataSend[4]=(uint8_t)(IDDelete>> 8);
    Sum=Sum+DataSend[4];
    DataSend[5]= (uint8_t) (IDDelete&0xFF);
    Sum=Sum+DataSend[5];
    DataSend[6]=0x00;
    Sum=Sum+DataSend[6];
    DataSend[7]=0x001;
    Sum=Sum+DataSend[7];
    DataSend[8]=(uint8_t)(Sum>> 8);
    DataSend[9]=(uint8_t)(Sum&0xFF);
    UART_Transmit(USART2,DataSend,10, SENDFP_TIMEOUT_);
}




uint8_t CheckFPRespsone(uint8_t MaxRead)
{
    uint8_t ByteCount=0;
    uint8_t FPRXData[20]={0xFF};
    uint8_t UARTData[1]={0};
    uint32_t TimeOut = HAL_GetTick();
    uint8_t Result;
    IDFromFinger=0xFF;
    while((HAL_GetTick() - TimeOut < 500) && ByteCount < MaxRead) // time out is 1000 ms
    {
        if(UART_Receive(USART2, (uint8_t *)UARTData, 1, 500) == HAL_OK)
            {
                FPRXData[ByteCount] = UARTData[0];
                ByteCount++;
            }
    }

    if(ByteCount == 0)
    {
        //FPRXData[0]=0xEE;
        //FPRXData[1]=0xEE;
        //HAL_UART_Transmit(&huart2,FPRXData,2,1000);
        Result = FP_ERROR;
        return Result;
    }
    else
        if ( ByteCount < MaxRead )
    {
        Result = FP_ERROR;
        return Result;
    }
      else // vail data return
    {

         Result = FPRXData[9];
         IDFromFinger = FPRXData[11];
       //HAL_UART_Transmit(&huart2,FPRXData,MaxRead,1000);
         return Result;

    }
}

uint8_t GetNumberOfFinger()
{
    uint8_t Result;
    SendFPHeader();
    SendFGetNumberOfFinger();
    Result = CheckFPRespsone(14);
    if(Result != FP_OK)
        return 0xFF;

    return IDFromFinger;
}





uint8_t RegistryNewFinger(uint16_t LocationID)
{

    uint8_t Result=FP_NOFINGER;
    uint32_t TimeOut = HAL_GetTick();


    //LCD_SetPos(0,1);
    //LCD_String("AS608 STM32");

    while(
              (Result == FP_NOFINGER)
            &&(HAL_GetTick() - TimeOut < 1000)
          ) // time out is 1000 ms
    {

        SendFPHeader();
        SendFPGetImage();
        Result=CheckFPRespsone(12);
    }
    if(Result != FP_OK)
        return FP_ERROR;
    // continue if detect finger;
    SendFPHeader();
    SendFPCreateCharFile1();
    Result=CheckFPRespsone(12);
    if(Result != FP_OK)
        return FP_ERROR;

    //LCD_SetPos(0,1);
    //LCD_String(" Or hands out  ");

    Delay_Ms(200);
    Result = FP_NOFINGER;
    TimeOut = HAL_GetTick();
    //LCD_SetPos(0,1);
    //LCD_String("Delicate hand");

    while(Result == FP_NOFINGER&&(HAL_GetTick() - TimeOut < 1000)) // time out is 1000 ms
    {

        SendFPHeader();
        SendFPGetImage();
        Result=CheckFPRespsone(12);
    }
    if(Result != FP_OK)
        return FP_ERROR;

    // continue if detect finger;
    SendFPHeader();
    SendFPCreateCharFile2();
    Result=CheckFPRespsone(12);
    if(Result != FP_OK)
        return FP_ERROR;

    // Compare finger, create template
    SendFPHeader();
    SendFPCreateTemplate();
    Result=CheckFPRespsone(12);
    if(Result == FP_FINGER_NOTMATCH)
    {

        return FP_FINGER_NOTMATCH;
    }
    else
        if( Result != FP_OK)
            return FP_ERROR;

    // save finger
    SendFPHeader();
    SendStoreFinger(LocationID);
    Result=CheckFPRespsone(12);
    if(Result != FP_OK)
        return FP_ERROR;
    else
    {
        return FP_OK;
    }

}

uint8_t CheckFinger()
{
    uint8_t Result   = FP_NOFINGER;
    uint32_t TimeOut = HAL_GetTick();




    while (
        (Result == FP_NOFINGER)&&(HAL_GetTick() - TimeOut < 500)
      //&&(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0) == 0) // time out is 5000 ms and no button press
            )
    {

        SendFPHeader();
        SendFPGetImage();
        Result = CheckFPRespsone(12);
    }
    if(Result == FP_NOFINGER)
    {

        return FP_NOFINGER;
    }
    if(Result!=FP_OK)
        return FP_ERROR;
    // continue if detect finger;
    SendFPHeader();
    SendFPCreateCharFile1();
    Result = CheckFPRespsone(12);
    if(Result != FP_OK)
        return FP_ERROR;

    // Search Fingger
    SendFPHeader();
    SendFPDSearchFinger();
    Result = CheckFPRespsone(16);
    return Result;


}


uint8_t ProcessRegistryNewFinger()
{
  uint8_t FingerResult;
  //LCD_SetPos(0,1);
    //LCD_String("Save Finger");

    Delay_Ms(100);
    FingerResult    =   RegistryNewFinger(CurrentNumberFinger+1);
    if(FingerResult ==  FP_OK)
    {
        //LCD_SetPos(0,1);
      //LCD_String("Finger saved");
        //HAL_Delay(1000);
        //LCD_SetPos(0,1);
        //LCD_String("                ");
        CurrentNumberFinger++;
        if(CurrentNumberFinger == 127 )
            CurrentNumberFinger=1;
        //HAL_Delay(1500);
    }
    else
        if(FingerResult == FP_FINGER_NOTMATCH)
    {
        //LCD_SetPos(0,1);
        //LCD_String("Finger n save");
        //HAL_Delay(1000);
        //LCD_SetPos(0,1);
        //LCD_String("                ");
    }
    else
    {
        //LCD_SetPos(0,1);
        //LCD_String(" ERROR    ");
        //HAL_Delay(1000);
        //LCD_SetPos(0,1);
        //LCD_String("                ");

    }
    return FingerResult;

}

uint8_t deleteFinger(uint16_t id){

    uint8_t FingerResult;
    SendFPHeader();
    SendDeleteFinger( id );
    FingerResult = CheckFPRespsone(12);
    return FingerResult;
}

uint8_t DeleteAllFinger()
{

    uint8_t FingerResult;
    SendFPHeader();
    SendFPDeleteAllFinger();
    FingerResult = CheckFPRespsone(12);
    if(FingerResult == FP_OK)
    {
        //LCD_SetPos(0,1);
        //LCD_String("All FING DEL");
        //HAL_Delay(1500);
        //LCD_SetPos(0,1);
        //LCD_String("                ");
        //CurrentNumberFinger=0;
    }
    else
    {
        //LCD_SetPos(0,1);
        //LCD_String("FINGER N DEL");
        //HAL_Delay(1500);
        //LCD_SetPos(0,1);
        //LCD_String("                ");
    }

}



void CloseDoor()
{
    /*
      HAL_GPIO_WritePin(GPIOA,GPIO_PIN_12,GPIO_PIN_SET);
      Delay_us(1000);
      HAL_GPIO_WritePin(GPIOA,GPIO_PIN_12,GPIO_PIN_RESET);
      */
}

void OpenDoor()
{
    /*
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_12,GPIO_PIN_SET);
      Delay_us(2100);
      HAL_GPIO_WritePin(GPIOD,GPIO_PIN_12,GPIO_PIN_RESET);
      */
}

void loop_as608(){

    {
      /* USER CODE BEGIN 1 */


          uint8_t  FingerResult;
          uint32_t TimeCount;


      /* USER CODE END 1 */

      /* MCU Configuration--------------------------------------------------------*/

      /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
      //HAL_Init();

      /* USER CODE BEGIN Init */

      /* USER CODE END Init */

      /* Configure the system clock */
      //SystemClock_Config();

      /* USER CODE BEGIN SysInit */

      /* USER CODE END SysInit */

      /* Initialize all configured peripherals */
      //MX_GPIO_Init();
      //MX_UART5_Init();
      /* USER CODE BEGIN 2 */
      //LCD_Init();
      //   LCD_SetPos(0,0);
      //   LCD_String("AS608 STM32");


      //   HAL_Delay(1000);

      //      OpenDoor(); // need to active motor
      //      HAL_Delay(500);
      //      CloseDoor();
      //      HAL_Delay(500);
      //      OpenDoor();
      //      HAL_Delay(500);
      //      CloseDoor();
            CurrentNumberFinger=GetNumberOfFinger();
            if(CurrentNumberFinger>100)
            {
                CurrentNumberFinger=1;
            }

    //   LCD_SetPos(0,1);
    //   LCD_String("   SANG SANG    ");

         ProcessRegistryNewFinger();
    //   SendStoreFinger(1);
      /* USER CODE END 2 */

      /* Infinite loop */
      /* USER CODE BEGIN WHILE */
      while (1)
      {
        /* USER CODE END WHILE */
            FingerResult=CheckFinger();
          if(FingerResult==FP_OK)
            {

                //OpenDoor();
                //LCD_SetPos(0,1);
            //LCD_String("   OpenDoor  ");

                //HAL_Delay(3000);
                //CloseDoor();
                //LCD_SetPos(0,1);
                //LCD_String("               ");
            }
          else if(FingerResult==FP_FINGER_NOTFOUND)
            {
                //LCD_SetPos(0,1);
            //LCD_String("   CloseDoor ");
                //HAL_Delay(1000);
                //LCD_SetPos(0,1);
                //LCD_String("               ");
            }

 /*           if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==1)
            {
                TimeCount = HAL_GetTick();
                while(HAL_GetTick()-TimeCount<3000&&HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==1) // check hold button in 3 second to erase
                {

                }
                if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==1) // still hold button
                {
                    DeleteAllFinger();
                }
                else
              {
                    FingerResult=ProcessRegistryNewFinger();
                }

            }
            HAL_Delay(100);*/
        /* USER CODE BEGIN 3 */
      }
      /* USER CODE END 3 */
    }


}
