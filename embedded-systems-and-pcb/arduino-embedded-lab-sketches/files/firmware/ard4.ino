void setup() {
  
  pinMode(13,OUTPUT);
  pinMode(9,OUTPUT);
  pinMode(6,OUTPUT);
}


void loop() {

 digitalWrite(13,HIGH);
 digitalWrite(9,LOW);
 digitalWrite(6,LOW);
delay(2000);
digitalWrite(9,HIGH);
 digitalWrite(13,LOW);
 digitalWrite(6,LOW);
delay(1000);
digitalWrite(6,HIGH);
 digitalWrite(13,LOW);
 digitalWrite(9,LOW);
delay(3000);

}