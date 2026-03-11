#include "mbed.h"
#include "arm_book_lib.h"
#include <string.h>

//Declarations 
DigitalIn enterButton(BUTTON1);

AnalogIn tempSensor(A1);
AnalogIn potentiometer(A0);
AnalogIn gasDetector(A2);


DigitalOut WarningLed(LED1);

PwmOut buzzer(D13);

UnbufferedSerial uartUsb(USBTX, USBRX, 115200);

//globals

int pot = 0; 
int gasreading = 0;
float currenttemp = 0; 
bool gasdetected = false; 
bool alarmactive = false;
bool tempalarm = false; 
 

//Functions

void updatesensorvalues(){ 
    currenttemp = ((tempSensor.read() * 330.0) - 60); 
    pot = (int)(potentiometer.read() * 100); 
    gasreading = (int)(gasDetector.read() * 100); 
} 

void alarmchecker(){ 
    //logic to establish which sensors are active
    if (currenttemp > pot){  
        tempalarm = true;
    } else {
        tempalarm = false; 
    }
    if (gasreading > pot){
        gasdetected = true; 
    }
    else {
        gasdetected = false; 
    }
    //logic that dictates buzzer behaviour according to sensor states
    if(gasdetected == true || tempalarm == true){  
    alarmactive = true;
    WarningLed = alarmactive;  
    buzzer.write(0.5f); 
    }
    else { 
    alarmactive = false;
    WarningLed = alarmactive;  
    buzzer.write(0.0f);
    }
}

void uartswitch(){ 
    char receivedchar = '\0';
    if (uartUsb.readable()){  ///checks for user input, if a new key is pressed
        uartUsb.read(&receivedchar, 1); //overwrites receivedchar with keystroke
        switch (receivedchar){ //chooses the case of the new receivedchar variable
            case 'p':
            case 'P':
            while(!(receivedchar == 'q' || receivedchar == 'Q')){
                updatesensorvalues();
                alarmchecker();
                
                char str[50];
                sprintf(str, "Potentiometer: %d%%\r\n", pot);
                uartUsb.write(str, strlen(str));
                delay(200);
                if (uartUsb.readable()){ 
                    uartUsb.read(&receivedchar, 1);
                }
            }
            break;

            case 't':
            case 'T': 
            while(!(receivedchar == 'q' || receivedchar == 'Q')){
                updatesensorvalues();
                alarmchecker();
                
                char str[50];
                sprintf(str, "Temperature: %d C\r\n", (int)currenttemp);
                uartUsb.write(str, strlen(str));
                delay(200);
                if (uartUsb.readable()){ 
                    uartUsb.read(&receivedchar,1);
                }
            } 
            break;

            case 'g': 
            case 'G': 
            while(!(receivedchar == 'q' || receivedchar == 'Q')){
                updatesensorvalues();
                alarmchecker();
                
                char str[50];
                if (gasreading > pot){
                sprintf(str, "Gas Status: Gas Detected!\r\n");
                } 
                else {
                sprintf(str, "Gas Status: No gas detected\r\n");
                }
                uartUsb.write(str, strlen(str));
                delay(200);
                if (uartUsb.readable()){ 
                    uartUsb.read(&receivedchar,1);
                }
            } 
            break;

            case 'm':
            case 'M': 
            while(!(receivedchar == 'q' || receivedchar == 'Q')){
                updatesensorvalues();
                alarmchecker(); 

                char str[100]; //50 was too small, make this 100

                if (tempalarm == true && gasdetected == true){
                    sprintf(str, "Buzzer ON - Excessive Temperature: %d C and Gas %d%%\r\n", (int)currenttemp, gasreading);
                }else if(tempalarm == true){
                    sprintf(str, "Buzzer ON - Excessive Temperature! Reading: %d C\r\n", (int)currenttemp);
                }
                else if (gasdetected == true) {
                    sprintf(str, "Buzzer ON - Gas Detected! Reading: %d%%\r\n", (int)gasreading);
                }
                else {
                    sprintf(str,"System Normal. Temp reading: %d C. Gas reading %d%%\r\n", (int)currenttemp, gasreading);
                }
                uartUsb.write(str, strlen(str)); 
                delay(1000);
                if (uartUsb.readable()){ 
                    uartUsb.read(&receivedchar,1);
                }
                }
                break;
            }
    }

        } 

//main loop
int main (){
    WarningLed = OFF; 
    buzzer.period(0.001f);

    while (true) {
        updatesensorvalues();
        alarmchecker();

        uartswitch();

        delay(10); 
    }

}