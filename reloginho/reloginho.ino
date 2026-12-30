#include <DHT11.h>
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#define sensorPin 2
#define timePos 14
#define maxDigits 3
U8G2_SSD1306_128X64_NONAME_1_HW_I2C tela(U8G2_R0, U8X8_PIN_NONE);
const char* meses[] = {
  "Janeiro",
  "Fevereiro",
  "Marco",
  "Abril",
  "Maio",
  "Junho",
  "Julho",
  "Agosto",
  "Setembro",
  "Outubro",
  "Novembro",
  "Dezembro"
};
const uint8_t diasAmount[] = {
  31,
  28,
  31,
  30,
  31,
  30,
  31,
  31,
  30,
  31,
  30,
  31
};
DHT11 sensor(sensorPin);
uint8_t time[maxDigits];
uint8_t dia = 1;
uint8_t mes = 0;
uint16_t ano = 2026;
void updateClock(){
  if(dia<diasAmount[mes]){
    dia += 1;
  }
  else{
    if(mes<11){
      mes += 1;
    }
    else{
      ano += 1;
      mes = 0;
    }
    dia = 1;
  }
}
void setup() {
  sensor.setDelay(0);
  pinMode(8,INPUT_PULLUP);
  for(uint8_t i=0;i<maxDigits;i++){
    time[i] = 0;
  }
  tela.begin();
  tela.setFont(u8g2_font_6x10_tr);
}
uint32_t currentCount = 0;
uint32_t lastCount = 0;
int16_t temperatura = 0;
uint8_t counterX = timePos;
char state = 'd';
char currentConfig = 'd';
uint8_t configurando = 0;
uint8_t dhtCounter = 0;
void loop() {
  tela.firstPage();
  while(tela.nextPage()){
    counterX = timePos;
    for(uint8_t i=0;i<maxDigits;i++){
      tela.setCursor(counterX,16);
      if(time[i]<10){
        tela.print("0");
        tela.print(time[i]);
      }
      else{
        tela.print(time[i]);
      }
      counterX += 10;
      if(i<maxDigits-1)
        tela.print(":");
      counterX += 10;
    }
    tela.setCursor(14,30);
    tela.print(dia);
    tela.print("/");
    tela.print(mes+1);
    tela.print("/");
    tela.print(ano);
    tela.print(" ");
    tela.print(meses[mes]);
    tela.setCursor(14,45);
    tela.print("Temperatura: ");
    tela.print(temperatura);
  }
  if(state=='d'){
    currentCount = millis();
    if(currentCount-lastCount>=1000){
      if(time[maxDigits-1]<59){
        time[maxDigits-1] += 1;
      }
      else{      
        time[maxDigits-2] += 1;
        time[maxDigits-1] = 0;
        for(uint8_t i=maxDigits-1;i>0;i--){
          if(i!=0){
            if(time[i]>=60){
              time[i] = 0;
              time[i-1] += 1;
            }
            if(i-1==0){
              if(time[i-1]>=24){
                for(uint8_t x=0;x<maxDigits;x++)
                  time[x] = 0;
                updateClock();
              }
            }
          }
        }
      }
      lastCount += 1000;
      if(dhtCounter<2){
        dhtCounter += 1;
      }
      else{
        temperatura = sensor.readTemperature();
        dhtCounter = 0;
      }
    }
  }
  else{
    if(digitalRead(8)==LOW){
      if(configurando<maxDigits){
        if(time[configurando]<59 && configurando>0)
          time[configurando] += 1;
        else if(time[configurando]<24 && configurando<=0)
          time[configurando] += 1;
        else
          time[configurando] = 0;
      }
      else{
        if(currentConfig=='d'){
          dia += 1;
        }
        else if(currentConfig=='m'){
          if(mes<11)
            mes += 1;
          else
            mes = 0;
        }
        else if(currentConfig=='a'){
          ano += 1;
        }
      }
    }
  }
}