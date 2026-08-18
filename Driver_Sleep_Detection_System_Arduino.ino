#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Set the LCD address to 0x27 or 0x3F for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 16, 2); 

const int buzzer_Pin = 8;
char sleep_status = 0;

void setup() {
  // Initialize Serial Communication
  Serial.begin(9600);  
  
  // Initialize Buzzer Pin
  pinMode(buzzer_Pin, OUTPUT);
  
  // Initialize LCD
  lcd.init();          
  lcd.backlight();     
  
  // Initial Startup Message
  lcd.setCursor(0, 0);
  lcd.print("Smart Eye Sys");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  
  // Quick Buzzer Test
  digitalWrite(buzzer_Pin, HIGH); 
  delay(200);
  digitalWrite(buzzer_Pin, LOW);
  
  delay(2000);
  lcd.clear();
}

void loop() {
  // Check if data is coming from Python
  if (Serial.available() > 0) {
    sleep_status = Serial.read();
    
    // Case 'a': Drowsiness/Sleep Detected
    if(sleep_status == 'a') { 
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("!!! WAKE UP !!!");
        lcd.setCursor(0, 1);
        lcd.print("DANGER DETECTED");
        
        digitalWrite(buzzer_Pin, HIGH); 
        delay(1000); // Alert sound duration
        digitalWrite(buzzer_Pin, LOW); 
    }
    
    // Case 'b': Active/Safe Driving
    else if(sleep_status == 'b') {
        lcd.setCursor(0, 0);
        lcd.print("Status: Active  ");
        lcd.setCursor(0, 1);
        lcd.print("Safe Driving :) ");
        digitalWrite(buzzer_Pin, LOW); 
    }
  }
}