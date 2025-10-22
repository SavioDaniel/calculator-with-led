const int N = 3;
const int J = 6;

const int ledRed[N] = {32, 33, 25};    
const int ledGreen[N] = {26, 14, 13};  
const int ledYellow[J] = {21, 19, 18, 17, 16, 2};

void setup() {
  Serial.begin(115200);
  
  for(int i = 0; i < N; i++) {
    pinMode(ledRed[i], OUTPUT);
    digitalWrite(ledRed[i], LOW);
    pinMode(ledGreen[i], OUTPUT);
    digitalWrite(ledGreen[i], LOW);
  }
  
  for(int i = 0; i < J; i++) {
    pinMode(ledYellow[i], OUTPUT);
    digitalWrite(ledYellow[i], LOW);
  }
  
  Serial.println("=== CALCULADORA DE LEDs (MODO SERIAL) ===");
  Serial.println("Aguardando dados...");
  Serial.println("Formato: numero,numero (ex: 2,1)");
}

void apagarTodosLEDs() {
  for(int i = 0; i < N; i++) {
    digitalWrite(ledRed[i], LOW);
    digitalWrite(ledGreen[i], LOW);
  }
  for(int i = 0; i < J; i++) {
    digitalWrite(ledYellow[i], LOW);
  }
}

void processarDados(String dados) {
  dados.trim();
  Serial.print("Dados recebidos: ");
  Serial.println(dados);
  
  if(dados.endsWith("#")) {
    dados = dados.substring(0, dados.length() - 1);
  }
  
  int commaIndex = dados.indexOf(',');
  
  if(commaIndex > 0) {
    int num_vermelhos = dados.substring(0, commaIndex).toInt();
    int num_verdes = dados.substring(commaIndex + 1).toInt();
    
    num_vermelhos = constrain(num_vermelhos, 0, N);
    num_verdes = constrain(num_verdes, 0, N);
    
    int resultado = num_vermelhos + num_verdes;
    
    Serial.print("Vermelhos: ");
    Serial.println(num_vermelhos);
    Serial.print("Verdes: ");
    Serial.println(num_verdes);
    Serial.print("Resultado: ");
    Serial.println(resultado);
    
    executarSequenciaLEDs(num_vermelhos, num_verdes);
  } else {
    Serial.println("Formato inválido! Use: numero,numero");
  }
}

void executarSequenciaLEDs(int num_vermelhos, int num_verdes) {
  Serial.println(">>> Iniciando sequência de LEDs");
  apagarTodosLEDs();
  delay(500);

  if(num_vermelhos > 0) {
    Serial.println(">>> Acendendo LEDs VERMELHOS");
    for(int i = 0; i < num_vermelhos; i++) {
      digitalWrite(ledRed[i], HIGH);
      Serial.print("LED Vermelho ");
      Serial.println(i);
      delay(300);
    }
  }
  delay(1000);
  
  if(num_verdes > 0) {
    Serial.println(">>> Acendendo LEDs VERDES");
    for(int i = 0; i < num_verdes; i++) {
      digitalWrite(ledGreen[i], HIGH);
      Serial.print("LED Verde ");
      Serial.println(i);
      delay(300);
    }
  }
  delay(1000);
  
  int resultado = num_vermelhos + num_verdes;
  if(resultado > 0) {
    Serial.println(">>> Mostrando RESULTADO em LEDs AMARELOS");
    for(int i = 0; i < resultado && i < J; i++) {
      digitalWrite(ledYellow[i], HIGH);
      Serial.print("LED Amarelo ");
      Serial.println(i);
      delay(300);
    }
  }
  
  Serial.println(">>> Sequência completa");
  delay(3000);
  apagarTodosLEDs();
  Serial.println(">>> LEDs apagados - Pronto para nova operação");
}

void loop() {
  if(Serial.available()) {
    String input = Serial.readStringUntil('\n');
    processarDados(input);
  }
  
  delay(100);
}
