//SETUP BLUETOOTH

//enabling debugging tools incorporated in REMOTEXY and defining the board its used in
#define REMOTEXY__DEBUGLOG
#define REMOTEXY_MODE__ESP32CORE_BLE

//including libraries
#include <BLEDevice.h> // BLE library
#include <RemoteXY.h> // UI

//Bluetooth device name
#define REMOTEXY_BLUETOOTH_NAME "Sumo Bot"

#pragma pack(push, 1) //allows for smaller storage size and therefore less input delay

//REMOTEXY UI setup - 38bytes V19
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =
{ 255,3,0,0,31,0,19,0,0,0,31,1,106,200,1,1,2,0,
    5,5,6,97,97,0,2,26,31,1,14,113,71,71,8,2,31,0 };

//defines the data of the phone’s UI
struct {
    int8_t joystick_01_x; //joystick left - right -100 to +100
    int8_t joystick_01_y; // joystick forward - back -100 to +100
    uint8_t button_01; // =1 if button pressed, else =0, from 0 to 1
} RemoteXY;

#pragma pack(pop) //reverts data structure
// variable setups
int x = 0;
int y = 0;
int turn = 0;
int forward = 0;
int left = 0;
int right = 0;
int right1 = 0;
int right2 = 0;
int left1 = 0;
int left2 = 0;

void setup()
{
    Serial.begin(115200); //default serial rate for board
    RemoteXY_Init(); //bluetooth initialisation

    //sets pins as outputs
    pinMode(27, OUTPUT);
    pinMode(26, OUTPUT);
    pinMode(25, OUTPUT);
    pinMode(33, OUTPUT);
}
//MAIN LOOP
void loop()
{
    //Controller
    RemoteXY_Handler(); //reads incoming data
    delay(10); //for stabilisation
    x = RemoteXY.joystick_01_x; //ease of use
    y = RemoteXY.joystick_01_y;

    // allows for a deadzone for the joystick in a radius of 30 around the centre using function
    ApplyDeadZone(x,y,30);
    forward = y;
    turn = x;

    //calculating direction
    left = forward + turn;
    right = forward - turn;

    //switches pin depending on direction for negative values
    MotorOut(left, left1, left2);
    MotorOut(right, right1, right2);

    // SHUTDOWN button overrides joystick
    if(RemoteXY.button_01 == 1){
        left1 = 0;
        left2 = 0;
        right1 = 0;
        right2 = 0;

    }

    //OUTPUTS:
    analogWrite(27, left1);
    analogWrite(26, left2);
    analogWrite(25, right1);
    analogWrite(33, right2);
}

//DEADZONE FUNCTION:
void ApplyDeadZone(int &x, int &y, int threshold){ //sets up function inputs
    if (x*x + y*y < threshold*threshold) { //if within threshold radius, set outputs as zero
        x = 0;
        y = 0;
    }

}

//MOTOROUT DEF:
void MotorOut(int value, int &O1, int &O2) {
    //as pin values can't be negative, switches pins if value is negative
    if (value > 0) {
        O1 = value;
        O2 = 0;
    }
    else if (value < 0) {
        O1 = 0;
        O2 = -value;
    }
    else{
        O1 = 0;
        O2 = 0;
    }
}
