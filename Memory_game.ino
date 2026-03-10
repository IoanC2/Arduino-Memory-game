#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  

int piniLed[] = {6, 9, 10, 11}; 
int piniButon[] = {7, 8, 12, 13}; 
int pinBuzzer = 2;

int lungimeSecventa = 6;    

int secventaJoc[6];
int pasulCurent = 0;              
int vitezaJoc = 500; 
int stareJoc = 0; 

void setup() {
  lcd.init();
  lcd.backlight();
  
  pinMode(pinBuzzer, OUTPUT);

  lcd.setCursor(0,0); 
  lcd.print("Joc memorie");
  lcd.setCursor(0,1); 
  lcd.print("Incepem!");
  delay(2000);

  for (int i = 0; i < 4; i++) {
    pinMode(piniLed[i], OUTPUT);
  }

  for (int i = 0; i < 4; i++) {
    pinMode(piniButon[i], INPUT);
  }

  randomSeed(analogRead(A0)); 
  genereazaSecventa();
  Serial.begin(9600);
}

void loop() {
  if (stareJoc == 0) {
    arataSecventa();
    stareJoc = 1; 
  } 
  else if (stareJoc == 1) {
    ascultaJucator();
  }
}

void genereazaSecventa() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Nivel Nou...");
  delay(1000);
  Serial.println("Nivel nou!");
  
  for (int i = 0; i < lungimeSecventa; i++) {
    secventaJoc[i] = random(0, 4);
  }
}

void arataSecventa() {
  lcd.clear();
  lcd.print("Atentie!");
  
  for (int i = 0; i < 4; i++) {
    digitalWrite(piniLed[i], LOW);
  }
  delay(1000); 

  for (int i = 0; i < lungimeSecventa; i++) {
    int indexLed = secventaJoc[i]; 
    
    digitalWrite(piniLed[indexLed], HIGH);
    
    tone(pinBuzzer, 1000 + (indexLed * 200)); 
    
    Serial.print(indexLed);
    Serial.print(" ");
    delay(vitezaJoc); 
    
    digitalWrite(piniLed[indexLed], LOW);
    noTone(pinBuzzer);
    
    delay(vitezaJoc / 2); 
  }
  Serial.println();
  
  lcd.clear();
  lcd.print("Randul tau!");
  pasulCurent = 0; 
}

void ascultaJucator() {
  for (int i = 0; i < 4; i++) {
    if (digitalRead(piniButon[i]) == HIGH) {
      
      digitalWrite(piniLed[i], HIGH);
      
      tone(pinBuzzer, 1000 + (i * 200), 100); 
      
      if (i == secventaJoc[pasulCurent]) {
        //corect
        lcd.setCursor(0, 1);
        lcd.print("Corect: ");
        lcd.print(pasulCurent + 1);
        pasulCurent++; 
        Serial.println("corect!");
        
      } else {
        // gresit
        lcd.clear();
        lcd.print("GRESIT!");
        lcd.setCursor(0, 1);
        lcd.print("Ai pierdut :(");
        Serial.println("gresit.");
        
        tone(pinBuzzer, 200);
        
        for(int k=0; k<3; k++) {
             for(int j=0; j<4; j++) digitalWrite(piniLed[j], HIGH);
             delay(300);
             for(int j=0; j<4; j++) digitalWrite(piniLed[j], LOW);
             delay(300);
        }
        noTone(pinBuzzer);

        vitezaJoc = 500; 
        stareJoc = 0; 
        delay(2000);
      }

      while (digitalRead(piniButon[i]) == HIGH) {
        delay(10); 
      }
      digitalWrite(piniLed[i], LOW);

      if (pasulCurent == lungimeSecventa) {
        Serial.println("Nivel corect");
        lcd.clear();
        lcd.print("NIVEL COMPLET!");
        lcd.setCursor(0, 1);
        lcd.print("Viteza creste!");
        
        tone(pinBuzzer, 1000, 100); delay(100);
        tone(pinBuzzer, 1500, 100); delay(100);
        tone(pinBuzzer, 2000, 200); delay(200);

        vitezaJoc = vitezaJoc * 0.8; 
        delay(1000);
        
        genereazaSecventa(); 
        stareJoc = 0;
      }
      
      break; 
    }
  }
}