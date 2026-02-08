#include "PI4ESP32.h"

PI4ESP32::PI4ESP32() {
}

void PI4ESP32::init(){
    // mic sel
    // pinMode(MIC_SEL, INPUT);
    // pullUpDnControl(MIC_SEL, PUD_OFF);
    // micSelSwitch = digitalRead(MIC_SEL);

    // send ready to wake up MCU
    // MCU is ignoring stuff over serial port until this message comes through
    // don't empty the message because it gets sent out periodically incase MCU resets
    OSCMessage msg("/ready");
    msg.add(1);
    msg.send(oscBuf);
    // send it a few times just in case
    for (int i = 0; i < 4; i++) {
        slip.sendMessage(oscBuf.buffer, oscBuf.length, serial);
        usleep(20000); // wait 20 ms
    }

    // keys
    keyStatesLast = 0;
    
    clearFlags();
    // GPIO for power status 
    // pwrStatus = 0; 

}

void PI4ESP32::clearFlags() {
    encButFlag = 0;
    encTurnFlag = 0;
    knobFlag = 0;
    keyFlag = 0;
    footswitchFlag = 0;
}

void PI4ESP32::poll(){
    // check mic switch
    // micSelSwitch = digitalRead(MIC_SEL);

    OSCMessage msgIn;
    // receive serial
    if (slip.recvMessage(serial)) {

        // check if we need to do something with this message
        msgIn.empty();
        msgIn.fill(slip.decodedBuf, slip.decodedLength);

        if (msgIn.fullMatch("/key", 0)) keysInput(msgIn);
        if (msgIn.fullMatch("/fs", 0)) footswitchInput(msgIn);
        if (msgIn.fullMatch("/enc", 0)) encoderInput(msgIn);
        if (msgIn.fullMatch("/encbut", 0)) encoderButtonInput(msgIn);
        if (msgIn.fullMatch("/knobs", 0)) knobsInput(msgIn);

    }
}

void PI4ESP32::pollKnobs(){    
    OSCMessage msg("/getknobs");
    msg.add(1);
    msg.send(oscBuf);
    slip.sendMessage(oscBuf.buffer, oscBuf.length, serial);
}

void PI4ESP32::updateOLED(OledScreen &s){
    updateScreenPage(0, s);
    updateScreenPage(1, s);
    updateScreenPage(2, s);
    updateScreenPage(3, s);
    updateScreenPage(4, s);
    updateScreenPage(5, s);
    updateScreenPage(6, s);
    updateScreenPage(7, s);
}

void PI4ESP32::updateScreenPage(uint8_t page, OledScreen &screen) {

    uint8_t oledPage[128];
    uint8_t tmp;
    uint32_t i, j, esc;

    i = page;
    esc = 0;
    // copy 128 byte page from the screen buffer
    for (j = 0; j < 128; j++) {

        // hack to avoid too many SLIP END characters (192) in packet 
        // which causes packet size to increase and causes problems down the line
        tmp = screen.pix_buf[j + (i * 128)];
        if (tmp == 192){
            esc++;
            if (esc > 64) tmp = 128; // replace 192 with 128 'next best' 
        }
        oledPage[j] = tmp;
    }
    OSCMessage oledMsg("/oled");
    oledMsg.add(i);
    oledMsg.add(oledPage, 128);
    oledMsg.send(oscBuf);
    slip.sendMessage(oscBuf.buffer, oscBuf.length, serial);
    oledMsg.empty();
}

void PI4ESP32::ping(){
    OSCMessage msg("/ready");
    msg.send(oscBuf);
    slip.sendMessage(oscBuf.buffer, oscBuf.length, serial);
}

void PI4ESP32::shutdown() {
    printf("sending shutdown...\n");
    OSCMessage msg("/shutdown");
    msg.add(1);
    msg.send(oscBuf);
    slip.sendMessage(oscBuf.buffer, oscBuf.length, serial);
}

void PI4ESP32::setLED(unsigned stat) {
    OSCMessage msg("/led");
    msg.add(stat);
    msg.send(oscBuf);
    slip.sendMessage(oscBuf.buffer, oscBuf.length, serial);
}

void PI4ESP32::encoderInput(OSCMessage &msg){
    if (msg.isInt(0)) {
        //printf("enc %d \n", msg.getInt(0));
        encTurn = msg.getInt(0);
        encTurnFlag = 1;
    }
}

void PI4ESP32::encoderButtonInput(OSCMessage &msg){
    if (msg.isInt(0)) {
        //printf("enc but %d \n", msg.getInt(0));
        encBut = msg.getInt(0);
        encButFlag = 1;
        
    }
}

void PI4ESP32::footswitchInput(OSCMessage &msg){
     if (msg.isInt(0)) {
       // printf("fs %d \n", msg.getInt(0));
        footswitch = msg.getInt(0);
        footswitchFlag = 1;
    }
}

void PI4ESP32::knobsInput(OSCMessage &msg){
    if (msg.isInt(0) && msg.isInt(1) && msg.isInt(2) && msg.isInt(3) && msg.isInt(4) && msg.isInt(5)) {
        //printf("knobs %d %d %d %d %d %d \n", msg.getInt(0), msg.getInt(1), msg.getInt(2), msg.getInt(3), msg.getInt(4), msg.getInt(5));
        for (int i = 0; i < 6; i++) adcs[i] = msg.getInt(i);
        knobFlag = 1;
    }
}

void PI4ESP32::keysInput(OSCMessage &msg){
    if (msg.isInt(0) && msg.isInt(1)) {
        //printf("%d %d \n", msg.getInt(0), msg.getInt(1));   
        if (msg.getInt(1)) keyStates |= (1 << msg.getInt(0));
        else keyStates &= ~(1 << msg.getInt(0));
        keyFlag = 1;
    }
}

// void PI4ESP32::getKeys(void){
//     /*keyStates = 0;
    
//     keyStates |= (pinValues >> (0 + 7) & 1) << 24;
//     keyStates |= (pinValues >> (1 + 7) & 1) << 16;
//     keyStates |= (pinValues >> (2 + 7) & 1) << 17;
//     keyStates |= (pinValues >> (3 + 7) & 1) << 18;
//     keyStates |= (pinValues >> (4 + 7) & 1) << 19;
//     keyStates |= (pinValues >> (5 + 7) & 1) << 20;
//     keyStates |= (pinValues >> (6 + 7) & 1) << 21;
//     keyStates |= (pinValues >> (7 + 7) & 1) << 22;
   
//     keyStates |= (pinValues >> (8 + 7) & 1) << 23;
//     keyStates |= (pinValues >> (9 + 7) & 1) << 8;
//     keyStates |= (pinValues >> (10 + 7) & 1) << 9;
//     keyStates |= (pinValues >> (11 + 7) & 1) << 10;
//     keyStates |= (pinValues >> (12 + 7) & 1) << 11;
//     keyStates |= (pinValues >> (13 + 7) & 1) << 12;
//     keyStates |= (pinValues >> (14 + 7) & 1) << 13;
//     keyStates |= (pinValues >> (15 + 7) & 1) << 14;
    
//     keyStates |= (pinValues >> (16 + 7) & 1) << 15;
//     keyStates |= (pinValues >> (17 + 7) & 1) << 0;
//     keyStates |= (pinValues >> (18 + 7) & 1) << 1;
//     keyStates |= (pinValues >> (19 + 7) & 1) << 2;
//     keyStates |= (pinValues >> (20 + 7) & 1) << 3;
//     keyStates |= (pinValues >> (21 + 7) & 1) << 4;
//     keyStates |= (pinValues >> (22 + 7) & 1) << 5;
//     keyStates |= (pinValues >> (23 + 7) & 1) << 6;
    
//     keyStates |= (pinValues >> (24 + 7) & 1) << 7;
    
//     keyStates |= (0xFE000000);  // zero out the bits not key bits
//     keyStates = ~keyStates;*/
// }

// int PI4ESP32::getEncoder(void){
// 	static uint8_t encoder_last = 0;
// 	uint8_t encoder = 0;

// 	#define PRESS 0
// 	#define RELEASE 1
// 	uint8_t button;
// 	static uint8_t button_last = RELEASE;
// 	static uint8_t press_count = 0;
// 	static uint8_t release_count = 0;
// 	button = digitalRead(ENCS);
// 	if (button == PRESS) {
// 		press_count++;
// 		release_count = 0;
// 	}
// 	if ((press_count > 10) && (button_last == RELEASE)){	// press
// 			button_last = PRESS;
// 			release_count = 0;
//             encBut = 1;
//             encButFlag = 1;
// 	}

// 	if (button == RELEASE) {
// 		release_count++;
// 		press_count = 0;
// 	}
// 	if ((release_count > 10) && (button_last == PRESS)){	// release
// 			button_last = RELEASE;
// 			press_count = 0;
//             encBut = 0;
//             encButFlag = 1;
// 	}
	
// 	// turning
//   	static int8_t TRANS[] = {0,-1,1,14,1,0,14,-1,-1,14,0,1,14,1,-1,0};
//    	int8_t l, r;

// 	l = digitalRead(ENCA);
// 	r = digitalRead(ENCB);

//    	lrmem = ((lrmem & 0x03) << 2) + 2*l + r;
//    	lrsum = lrsum + TRANS[lrmem];
//    	// encoder not in the neutral state 
//     	//if(lrsum % 4 != 0) return 0;
//    	if(lrsum % 2 != 0) return 0;  // using 2 instead of 4 since our encoder is 2 detents per pulse
//    	// encoder in the neutral state 
//    	if (lrsum == 2) {
//       		lrsum=0;
// 		encTurn = 1;
// 		encTurnFlag = 1;
//       		return 1;
//     	}
//    	if (lrsum == -2) {
//       		lrsum=0;
// 		encTurn = 0;
// 		encTurnFlag = 1;
//       		return -1;
//     	}
//    	// lrsum > 0 if the impossible transition 
//    	lrsum=0;
//    	return 0;
// }

// uint32_t PI4ESP32::adcRead(uint8_t adcnum)
// { 
//     unsigned int commandout = 0;

//     // read a channel from the MCP3008 ADC
//     commandout = adcnum & 0x7;  // only 0-7
//     commandout |= 0x18;     // start bit + single-ended bit

//     uint8_t spibuf[3];

//     spibuf[0] = commandout;
//     spibuf[1] = 0;
//     spibuf[2] = 0;

//     wiringPiSPIDataRW(1, spibuf, 3);    

//     return ((spibuf[1] << 8) | (spibuf[2])) >> 4;
    
// 	return 0;
// }

// void PI4ESP32::displayPinValues(void)
// {
// /*    for(int i = 0; i < SR_DATA_WIDTH; i++)
//     {
//         printf(" ");

//         if((pinValues >> ((SR_DATA_WIDTH-1)-i)) & 1)
//             printf("1");
//         else
//             printf("0");

//     }
//     printf("\n");*/
// }

// void PI4ESP32::checkFootSwitch (void) {
//     static uint8_t foot_last = 0;
//     uint8_t tmp;

//     if (adcs[5] < 100) tmp = 0;
//     if (adcs[5] > 900) tmp = 1;

//     if (tmp != foot_last){
//         footswitch = tmp;
//         foot_last = tmp;
//         footswitchFlag = 1;
//     }
// }
