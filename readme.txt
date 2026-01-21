NXPCAR

HOW TO USE :

Software part :

SPEED SENSOR ONLY :

Note that you must write the speed command with an integer value between 1500 and 1700, 
which correspond respectively to 0 and 100 in the car's speed unit
Example below :
MOTOR_Cmd_Update(speed_command) 

In the main.c file, 
If you want to use the potentiometer skip this part, 
if you want to control the motor with a static command follow the instructions
- Comment the PI part of the code (the MOTOR_Cmd_Update line should be enough)
- Uncomment the MOTOR CONTROL ONLY part

If you want to use a potentiometer to change the PWM progressively :
- Comment the PI part
- Uncomment the BSP_ADC_Init() function at the beginning of the main function
- Uncomment the POTENTIOMETER part 

WITH PID :
- Uncomment the PI part
- Eventually comment the MOTOR CONTROL ONLY and POTENTIOMETER parts
- Change the command value in the switch case, in 'input'


Hardware Part :

For testing, you'll need : one Nxp Cup Car, one STM32F072RB, some jumper wires
Open the NXPCup pin mapping and Pinout_F072RB files
- Connect the STM32 PB5 pin to the NXP B18 pin
- Connect the GNDs of both MCU
- Connect the NXP black and white twisted cables (left one if only one motor needed)
connect the white one(s) to PA8(and PA9 if two motors), the black one(s) to GND

If you DON'T want to use to potentiometer, skip this part :
- Connect STM32 PA4 to the potentiometer output

You need to turn on the car to get the speed, and open putty to read it

BE CAREFUL !!! If the PI is on, if you turn the car off but let the battery plugged in, 
the motor(s) will go full speed.

