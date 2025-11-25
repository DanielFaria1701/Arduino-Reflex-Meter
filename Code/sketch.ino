#include <Adafruit_ILI9341.h>  // Substitua pelo nome da sua biblioteca
#include <Adafruit_GFX.h>

#define TFT_CS 10
#define TFT_RST 9
#define TFT_DC 8
#define BUZZER_PIN 7  // Pino digital conectado ao buzzer
#define BUTTON_PIN 4 
#define BUTTON_PIN1 5 
#define BUTTON_PIN2 11
#define POT_X A0
#define POT_Y A1
#define trigPin 2 
#define echoPin 3 
#define MAX_REACTIONS 100  

unsigned long reactionTimes[MAX_REACTIONS];  // Array para armazenar os tempos de reação
int reactionCount = 0;  // Contador de reações

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

int prevPotXValue = -1;  // Valor inicial para garantir que o display seja limpo na inicialização
int prevPotYValue = -100;

unsigned long buzzerStartTime = 0;
unsigned long buzzerDuration = 0;

long prevDistance = 0;

bool programaLigado = false;


void setup() {
  Serial.begin(9600);
  tft.begin();
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextColor(ILI9341_WHITE);
  tft.setRotation(3);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PIN1, INPUT_PULLUP);
  pinMode(BUTTON_PIN2, INPUT_PULLUP);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Mostrar mensagem no display
  tft.setTextSize(2);
  tft.setCursor(1, 50);
  tft.print("Programa desligado.\nClique no botao vermelho\npara ligar");
}

void loop() {
  // Verificar se o botão foi pressionado para iniciar o modo1()
  if (digitalRead(BUTTON_PIN1) == LOW) {
    // Limpar a tela
    tft.fillScreen(ILI9341_BLACK);
    // Definir que o programa está ligado
    programaLigado = true;
    // Chamar a função modo1
    modo1();
  }
  if (digitalRead(BUTTON_PIN2) == LOW) {
    // Limpar a tela
    tft.fillScreen(ILI9341_BLACK);
    // Definir que o programa está ligado
    programaLigado = true;
    // Chamar a função modo1
    displayReactions();
  }
}


void modo1(){

  while(programaLigado){
    // Ler os valores dos potenciômetros
    int volante = map(analogRead(POT_X), 0, 1023, -90, 90);  
    int velocidade = map(analogRead(POT_Y), 0, 1023, 0, 140);
    long duration, distance;

    // Emite um pulso ultrassônico
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Mede o tempo que o pulso ultrassônico leva para retornar
    duration = pulseIn(echoPin, HIGH);

    // Calcula a distância em centímetros
    distance = (duration * 0.0343) / 2;

    tft.setTextSize(2);
    tft.setCursor(1, 1);
    tft.print("Speed(km): ");
    tft.setCursor(132, 1);
    tft.print(velocidade);
    tft.setCursor(1, 18);
    tft.print("Angle(");
    tft.print((char)176);  // Exibir o símbolo de grau
    tft.print("): ");
    tft.setCursor(120, 18);
    tft.print(volante);

    // Verificar se os valores dos potenciômetros foram alterados
    if (volante != prevPotXValue || velocidade != prevPotYValue) {
      // Limpar a tela se houver uma alteração nos valores
      tft.fillRect(132, 1, 36, 16, ILI9341_BLACK);
      tft.fillRect(120, 18, 36, 16, ILI9341_BLACK);
      tft.fillRect(1, 36, 320, 240, ILI9341_BLACK);
      // Exibir os valores dos potenciômetros no topo da tela
      tft.setTextSize(2);
      tft.setCursor(132, 1);
      tft.print(String(velocidade));
      tft.setCursor(120, 18);
      tft.print(String(volante));

      // Atualizar os valores anteriores
      prevPotXValue = volante;
      prevPotYValue = velocidade;
    }

    if (distance != prevDistance) {
      // Faça algo quando a distância for alterada
      tft.fillRect(1, 36, 320, 240, ILI9341_BLACK);
      prevDistance = distance;
      // Outras ações que você deseja realizar quando a distância é alterada
      }
    
    if (velocidade >= 30 && velocidade <= 70 && volante >= -10 && volante <= 10 && buzzerStartTime == 0 && distance >= 100){
      tft.setCursor(60, 54);
      tft.print("Condicoes Seguras");
      int randomValue = random(1000);
      //Serial.println(randomValue);
      // Se o número aleatório for menor que 10 (10% de chance), ativar o buzzer
      if (randomValue < 10) {
        // Ligar o buzzer
        digitalWrite(BUZZER_PIN, HIGH);
        delay(1000);
        digitalWrite(BUZZER_PIN, LOW);
        
        buzzerStartTime = millis();
        
      }
    }

    if(digitalRead(BUTTON_PIN1) == LOW){
      // Limpar a tela
      tft.fillScreen(ILI9341_BLACK);
      // Mostrar mensagem no display
      tft.setTextSize(2);
      tft.setCursor(1, 50);
      tft.print("Programa desligado.\nClique no botao vermelho\npara ligar");
      programaLigado = false;
      buzzerStartTime = 0;
    }

    if (buzzerStartTime != 0 && digitalRead(BUTTON_PIN) == LOW) {
      buzzerDuration = millis() - buzzerStartTime;
      if (reactionCount < MAX_REACTIONS) {
      // Armazenar o tempo de reação no array
      reactionTimes[reactionCount] = buzzerDuration;
      reactionCount++;
      }
      if(buzzerDuration <= 3000){
        tft.setTextSize(2);
        tft.setCursor(1, 90);
        tft.print("Duracao: ");
        tft.println(buzzerDuration);
        tft.setCursor(1, 108);
        tft.println("Estas atento! Otimo!");
        delay(1500);
        tft.fillRect(1, 90, 320, 240, ILI9341_BLACK);
      } else if(buzzerDuration > 3000 && buzzerDuration <= 6000){
        tft.setTextSize(2);
        tft.setCursor(1, 90);
        tft.print("Duracao: ");
        tft.println(buzzerDuration);
        tft.setCursor(1, 108);        
        tft.println("Tenta ficar mais atento!");
        delay(1500);
        tft.fillRect(1, 90, 320, 240, ILI9341_BLACK);
      } else{
        tft.setTextSize(2);
        tft.setCursor(1, 90);
        tft.print("Duracao: ");
        tft.println(buzzerDuration);
        tft.setCursor(1, 108);
        tft.println("Acorda, estas a dormir!");
        delay(1500);
        tft.fillRect(1, 90, 320, 240, ILI9341_BLACK);
      }
      buzzerStartTime = 0;  
    }
  }
}
void displayReactions() {
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("Tempos de Reacao:");

  for (int i = 0; i < reactionCount; i++) {
    tft.setCursor(10, 30 + i * 20);
    tft.print("Reacao ");
    tft.print(i + 1);
    tft.print(": ");
    tft.print(reactionTimes[i]);
    tft.print(" ms");
  }
}

