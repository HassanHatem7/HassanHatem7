#include "fis_header.h"
#include <PWM.h>
#include<SD.h>
#include <SPI.h>
File File1;
int Time;
int Day;
int Month;
int Year;
int t;
int h;
int m;
int dutycycle = 10;
//use pin 11 on the Mega instead, otherwise there is a frequency cap at 31 Hz points to fade the LED by
int32_t frequency = 25000; //frequency (in Hz)
// Number of inputs to the fuzzy inference system
const int fis_gcI = 2;
// Number of outputs to the fuzzy inference system
const int fis_gcO = 1;
// Number of rules to the fuzzy inference system
const int fis_gcR = 9;
FIS_TYPE g_fisInput[fis_gcI];
FIS_TYPE g_fisOutput[fis_gcO];
// Setup routine runs once when you press reset:
int analogInput0 = A0;
int analogInput1 = A1;
float vout1 = 0.0;
float vout2 = 0.0;
float vin1 = 0.0;
float vin2 = 0.0;
float R1 = 30000.0; //
float R2 = 7500; // 6688.6 for another sensor and 7500 for original one
int value1 = 0;
int value2 = 0;
// how many
const int analogIn2 = A2;
const int analogIn3 = A3;
int mVperAmp = 100; // use 100 for 20A Module and 66 for 30A Module
int RawValue2= 0;
int RawValue3= 0;
int ACSoffset = 2500;
double Voltage2 = 0;
double Voltage3 = 0;
double Amps2 = 0;
double Amps3 = 0;
void setup()
{
pinMode(analogInput0, INPUT);
pinMode(analogInput1, INPUT);
Serial.begin(9600);
while(!Serial){}
Serial.println("intialized SD card");
if(!SD.begin(4)){
Serial.println("intiliazed faild");
return;
}
Serial.println("intialized complet.\n");
File1 = SD.open("mahmod.txt", FILE_WRITE);
File1.close();
//Serial.println("write text to file....");
Serial.println("Enter curren Day");
delay(7000);
if (Serial.available() ) {
Day = Serial.parseInt();
}
Serial.println("Enter curren Month");
delay(7000);
if (Serial.available() ) {
Month = Serial.parseInt();
}
Serial.println("Enter curren Year");
delay(7000);
if (Serial.available() ) {
Year = Serial.parseInt();
}
Serial.println("Enter curren Time'HOUR 24 system'");
delay(7000);
if (Serial.available() ) {
124
h = Serial.parseInt();
}
Serial.println("Enter curren Time'MIN'");
delay(7000);
if (Serial.available() ) {
m = Serial.parseInt();
}
Serial.println("done time");
Serial.print("PV Voltage");
Serial.print('\t');
Serial.print("Battery Voltage");
Serial.print('\t');
Serial.print('\t');
Serial.print("PV current");
Serial.print('\t');
Serial.print("Battery current");
Serial.print('\t');
Serial.print('\t');
Serial.print("fsi output");
Serial.print('\t');
Serial.print("Duty Cycle");
Serial.print('\t');
Serial.print("Time");
Serial.print('\t');
Serial.print('\t');
Serial.println("Date");
// initialize the Analog pins for input.
// Pin mode for Input: input1
pinMode(analogInput0 , INPUT);
// Pin mode for Input: input2
pinMode(analogIn2 , INPUT);
// initialize the Analog pins for output.
// Pin mode for Output: output1
pinMode(10 , OUTPUT);
//initialize all timers except for 0, to save time keeping functions
InitTimersSafe();
//sets the frequency for the specified pin
bool success = SetPinFrequencySafe(dutycycle, frequency);
}
125
// Loop routine runs over and over again forever:
void loop()
{
while(h!=24){
while(m!=60){
// Read Input: input1
g_fisInput[0] = analogRead(analogInput0);
// Read Input: input2
g_fisInput[1] = analogRead(analogIn2);
g_fisOutput[0] = 0;
fis_evaluate();
dutycycle = g_fisOutput[0]/4;
// read the value at analog input
value1 = analogRead(analogInput0);
value2 = analogRead(analogInput1);
vout1 = (value1 * 5.0) / 1024.0; // see text
vout2 = (value2 * 5.0) / 1024.0; // see text
vin1 = vout1 / (R2/(R1+R2));
vin2 = vout2 / (R2/(R1+R2));
RawValue2 = analogRead(analogIn2);
Voltage2 = (RawValue2 / 1024.0) * 5000; // Gets you mV
Amps2 = ((Voltage2 - ACSoffset) / mVperAmp);
RawValue3 = analogRead(analogIn3);
Voltage3 = (RawValue3 / 1024.0) * 5000; // Gets you mV
Amps3 = ((Voltage3 - ACSoffset) / mVperAmp);
Serial.print(vin1,2);
Serial.print('\t');
Serial.print('\t');
Serial.print('\t');
Serial.print(vin2,2);
Serial.print('\t');
Serial.print('\t');
Serial.print(Amps2,3);
Serial.print("\t");
Serial.print("\t");
Serial.print('\t');
Serial.print(Amps3,3);
Serial.print('\t');
Serial.print('\t');
Serial.print (g_fisOutput[0]);
Serial.print('\t');
Serial.print('\t');
Serial.print(dutycycle);
Serial.print('\t');
Serial.print('\t');
Serial.print(h);
Serial.print(":");
Serial.print(m);
Serial.print("\t");
Serial.print('\t');
Serial.print(Day);
Serial.print("/");
Serial.print(Month);
Serial.print("/");
Serial.println(Year);
// Set output vlaue: output1
analogWrite(10,dutycycle);
File1 = SD.open("mahmod.txt", FILE_WRITE);
File1.print(vin1,2);
File1.print('\t');
File1.print('\t');
File1.print(vin2,2);
File1.print('\t');
File1.print('\t');
File1.print(Amps2,3);
File1.print('\t');
File1.print('\t');
File1.print(Amps3,3);
File1.print('\t');
File1.print('\t');
File1.print(g_fisOutput[0]);
File1.print('\t');
File1.print('\t');
File1.print(dutycycle);
File1.print('\t');
File1.print('\t');
File1.print(h);
File1.print(":");
File1.print(m);
File1.print("\t");
File1.print('\t');
File1.print(Day);
File1.print("/");
File1.print(Month);
File1.print("/");
File1.println(Year);
File1.close();
delay(60000);
m=m+01;
}
m=0;
h=h+01;
if(h==24){
Day=Day+1;
if(Day==30){
Day=1;
Month=Month+1;
if(Month==30){
Month=1;
}
}
}
}
}
h=1;
//***********************************************************************
// Support functions for Fuzzy Inference System
//***********************************************************************
// Triangular Member Function
FIS_TYPE fis_trimf(FIS_TYPE x, FIS_TYPE* p)
{
FIS_TYPE a = p[0], b = p[1], c = p[2];
FIS_TYPE t1 = (x - a) / (b - a);
FIS_TYPE t2 = (c - x) / (c - b);
if ((a == b) && (b == c)) return (FIS_TYPE) (x == a);
if (a == b) return (FIS_TYPE) (t2*(b <= x)*(x <= c));
if (b == c) return (FIS_TYPE) (t1*(a <= x)*(x <= b));
t1 = min(t1, t2);
return (FIS_TYPE) max(t1, 0);
}
// Trapezoidal Member Function
FIS_TYPE fis_trapmf(FIS_TYPE x, FIS_TYPE* p)
{
FIS_TYPE a = p[0], b = p[1], c = p[2], d = p[3];
FIS_TYPE t1 = ((x <= c) ? 1 : ((d < x) ? 0 : ((c != d) ? ((d - x) / (d - c)) : 0)));
FIS_TYPE t2 = ((b <= x) ? 1 : ((x < a) ? 0 : ((a != b) ? ((x - a) / (b - a)) : 0)));
128
return (FIS_TYPE) min(t1, t2);
FIS_TYPE fis_min(FIS_TYPE a, FIS_TYPE b)
return min(a, b);
FIS_TYPE fis_max(FIS_TYPE a, FIS_TYPE b)
return max(a, b);
FIS_TYPE fis_array_operation(FIS_TYPE *array, int size, _FIS_ARR_OP pfnOp)
}
{
}
{
}
{
int i;
FIS_TYPE ret = 0;
if (size == 0) return ret;
if (size == 1) return array[0];
ret = array[0];
for (i = 1; i < size; i++)
{
ret = (*pfnOp)(ret, array[i]);
}
return ret;
}
//***********************************************************************
// Data for Fuzzy Inference System
//***********************************************************************
// Pointers to the implementations of member functions
_FIS_MF fis_gMF[] =
{
fis_trimf, fis_trapmf
};
// Count of member function for each Input
int fis_gIMFCount[] = { 3, 3 };
// Count of member function for each Output
int fis_gOMFCount[] = { 5 };
129
// Coefficients for the Input Member Functions
FIS_TYPE fis_gMFI0Coeff1[] = { -511.5, 0, 511.5 };
FIS_TYPE fis_gMFI0Coeff2[] = { 0, 511.5, 1023 };
FIS_TYPE fis_gMFI0Coeff3[] = { 511.5, 1023, 1279, 1534 };
FIS_TYPE* fis_gMFI0Coeff[] = { fis_gMFI0Coeff1, fis_gMFI0Coeff2, fis_gMFI0Coeff3 };
FIS_TYPE fis_gMFI1Coeff1[] = { -255.8, 0, 510.5 };
FIS_TYPE fis_gMFI1Coeff2[] = { 0, 511.5, 1023 };
FIS_TYPE fis_gMFI1Coeff3[] = { 511.5, 1023, 1279, 1534 };
FIS_TYPE* fis_gMFI1Coeff[] = { fis_gMFI1Coeff1, fis_gMFI1Coeff2, fis_gMFI1Coeff3 };
FIS_TYPE** fis_gMFICoeff[] = { fis_gMFI0Coeff, fis_gMFI1Coeff };
// Coefficients for the Input Member Functions
FIS_TYPE fis_gMFO0Coeff1[] = { -255.8, 0, 255.8 };
FIS_TYPE fis_gMFO0Coeff2[] = { 0, 255.8, 511.5 };
FIS_TYPE fis_gMFO0Coeff3[] = { 255.8, 511.5, 767.2 };
FIS_TYPE fis_gMFO0Coeff4[] = { 511.5, 767.2, 1023 };
FIS_TYPE fis_gMFO0Coeff5[] = { 767.2, 1023, 1279 };
FIS_TYPE* fis_gMFO0Coeff[] = { fis_gMFO0Coeff1, fis_gMFO0Coeff2, fis_gMFO0Coeff3,
fis_gMFO0Coeff4, fis_gMFO0Coeff5 };
FIS_TYPE** fis_gMFOCoeff[] = { fis_gMFO0Coeff };
// Input membership function set
int fis_gMFI0[] = { 0, 0, 1 };
int fis_gMFI1[] = { 0, 0, 1 };
int* fis_gMFI[] = { fis_gMFI0, fis_gMFI1};
// Output membership function set
int fis_gMFO0[] = { 0, 0, 0, 0, 0 };
int* fis_gMFO[] = { fis_gMFO0};
// Rule Weights
FIS_TYPE fis_gRWeight[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1 };
// Rule Type
int fis_gRType[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1 };
// Rule Inputs
int fis_gRI0[] = { 1, 1 };
int fis_gRI1[] = { 1, 2 };
int fis_gRI2[] = { 1, 3 };
int fis_gRI3[] = { 2, 1 };
int fis_gRI4[] = { 2, 2 };
int fis_gRI5[] = { 2, 3 };
int fis_gRI6[] = { 3, 1 };
int fis_gRI7[] = { 3, 2 };
int fis_gRI8[] = { 3, 3 };
int* fis_gRI[] = { fis_gRI0, fis_gRI1, fis_gRI2, fis_gRI3, fis_gRI4, fis_gRI5, fis_gRI6,
fis_gRI7, fis_gRI8 };
// Rule Outputs
int fis_gRO0[] = { 5 };
int fis_gRO1[] = { 4 };
int fis_gRO2[] = { 3 };
int fis_gRO3[] = { 4 };
int fis_gRO4[] = { 3 };
int fis_gRO5[] = { 2 };
int fis_gRO6[] = { 3 };
int fis_gRO7[] = { 2 };
int fis_gRO8[] = { 1 };
int* fis_gRO[] = { fis_gRO0, fis_gRO1, fis_gRO2, fis_gRO3, fis_gRO4, fis_gRO5, fis_gRO6,
fis_gRO7, fis_gRO8 };
// Input range Min
FIS_TYPE fis_gIMin[] = { 0, 0 };
// Input range Max
FIS_TYPE fis_gIMax[] = { 1023, 1023 };
// Output range Min
FIS_TYPE fis_gOMin[] = { 0 };
// Output range Max
FIS_TYPE fis_gOMax[] = { 1023 };
//***********************************************************************
// Data dependent support functions for Fuzzy Inference System
//***********************************************************************
FIS_TYPE fis_MF_out(FIS_TYPE** fuzzyRuleSet, FIS_TYPE x, int o)
{
FIS_TYPE mfOut;
int r;
for (r = 0; r < fis_gcR; ++r)
{
int index = fis_gRO[r][o];
if (index > 0)
{
index = index - 1;
mfOut = (fis_gMF[fis_gMFO[o][index]])(x, fis_gMFOCoeff[o][index]);
}
else if (index < 0)
{
index = -index - 1;
mfOut = 1 - (fis_gMF[fis_gMFO[o][index]])(x, fis_gMFOCoeff[o][index]);
}
else
{
}
mfOut = 0;
fuzzyRuleSet[0][r] = fis_min(mfOut, fuzzyRuleSet[1][r]);
}
return fis_array_operation(fuzzyRuleSet[0], fis_gcR, fis_max);
}
{
FIS_TYPE fis_defuzz_centroid(FIS_TYPE** fuzzyRuleSet, int o)
FIS_TYPE step = (fis_gOMax[o] - fis_gOMin[o]) / (FIS_RESOLUSION - 1);
FIS_TYPE area = 0;
FIS_TYPE momentum = 0;
FIS_TYPE dist, slice;
int i;
// calculate the area under the curve formed by the MF outputs
for (i = 0; i < FIS_RESOLUSION; ++i){
dist = fis_gOMin[o] + (step * i);
slice = step * fis_MF_out(fuzzyRuleSet, dist, o);
area += slice;
momentum += slice*dist;
}
return ((area == 0) ? ((fis_gOMax[o] + fis_gOMin[o]) / 2) : (momentum / area));
}
//***********************************************************************
// Fuzzy Inference System
//***********************************************************************
void fis_evaluate()
{
FIS_TYPE fuzzyInput0[] = { 0, 0, 0 };
FIS_TYPE fuzzyInput1[] = { 0, 0, 0 };
FIS_TYPE* fuzzyInput[fis_gcI] = { fuzzyInput0, fuzzyInput1, };
FIS_TYPE fuzzyOutput0[] = { 0, 0, 0, 0, 0 };
FIS_TYPE* fuzzyOutput[fis_gcO] = { fuzzyOutput0, };
FIS_TYPE fuzzyRules[fis_gcR] = { 0 };
FIS_TYPE fuzzyFires[fis_gcR] = { 0 };
FIS_TYPE* fuzzyRuleSet[] = { fuzzyRules, fuzzyFires };
FIS_TYPE sW = 0;
// Transforming input to fuzzy Input
int i, j, r, o;
for (i = 0; i < fis_gcI; ++i)
{
for (j = 0; j < fis_gIMFCount[i]; ++j)
{
fuzzyInput[i][j] =
(fis_gMF[fis_gMFI[i][j]])(g_fisInput[i], fis_gMFICoeff[i][j]);
}
}
int index = 0;
for (r = 0; r < fis_gcR; ++r)
{
if (fis_gRType[r] == 1)
{
fuzzyFires[r] = FIS_MAX;
for (i = 0; i < fis_gcI; ++i)
{
index = fis_gRI[r][i];
if (index > 0)
fuzzyFires[r] = fis_min(fuzzyFires[r], fuzzyInput[i][index - 1]);
else if (index < 0)
fuzzyFires[r] = fis_min(fuzzyFires[r], 1 - fuzzyInput[i][-index - 1]);
else
fuzzyFires[r] = fis_min(fuzzyFires[r], 1);
}
}
else
{
fuzzyFires[r] = FIS_MIN;
for (i = 0; i < fis_gcI; ++i)
{
index = fis_gRI[r][i];
if (index > 0)
fuzzyFires[r] = fis_max(fuzzyFires[r], fuzzyInput[i][index - 1]);
else if (index < 0)
fuzzyFires[r] = fis_max(fuzzyFires[r], 1 - fuzzyInput[i][-index - 1]);
else
fuzzyFires[r] = fis_max(fuzzyFires[r], 0);
}
}
fuzzyFires[r] = fis_gRWeight[r] * fuzzyFires[r];
sW += fuzzyFires[r];
}
if (sW == 0)
{
for (o = 0; o < fis_gcO; ++o)
{
g_fisOutput[o] = ((fis_gOMax[o] + fis_gOMin[o]) / 2);
}
}
else
{
for (o = 0; o < fis_gcO; ++o)
{
g_fisOutput[o] = fis_defuzz_centroid(fuzzyRuleSet, o);
}
}
}