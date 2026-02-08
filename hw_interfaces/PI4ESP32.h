#ifndef PI4ESP32_H
#define PI4ESP32_H

// #include <stdio.h>  
// #include <stdlib.h>  
#include <stdint.h>
// #include <string.h>
// #include <time.h>
#include "../OledScreen.h"
#include "../OSC/OSCMessage.h"
#include "../OSC/SimpleWriter.h"
#include "../SLIPEncodedSerial.h"
#include "../Serial.h"

class PI4ESP32
{
    public:
        PI4ESP32();
        void init();
        void poll();
        void pollKnobs();
        void updateOLED(OledScreen &s);
        void ping();
        void shutdown();
        void setLED(unsigned c);
        void clearFlags();

        uint32_t encBut;
        uint32_t encButFlag;
        uint32_t encTurn;
        uint32_t encTurnFlag;
        uint32_t knobFlag;
        uint32_t adcs[8];
        uint32_t footswitch;
        uint32_t footswitchFlag;
        uint32_t keyStates;
        uint32_t keyStatesLast;
        uint32_t keyFlag;
        
        // organelle m specific stuff
        uint32_t pwrStatus;
        uint32_t micSelSwitch;
	    float batteryVoltage;
	    uint32_t batteryBars;
        bool lowBatteryShutdown;

    private:        
        //int getEncoder();
        void encoderInput(OSCMessage &msg);
        void encoderButtonInput(OSCMessage &msg);
        //void getKeys();
        void keysInput(OSCMessage &msg);
        //uint32_t knobsInput(uint8_t adcnum);
        void knobsInput(OSCMessage &msg);
        //void displayPinValues();
	    //void footswitchInput ();
        void footswitchInput(OSCMessage &msg);
        void updateScreenPage(uint8_t page, OledScreen &screen);
         
        SLIPEncodedSerial slip;
        Serial serial;
        SimpleWriter oscBuf;
};


#endif
