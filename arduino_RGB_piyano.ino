// Buton pinlerini tanımla
const int buttonPins[] = {5, 6, 7, 8, 9, 10, 11, 12}; // Butonların bağlandığı pinler

// RGB LED pinlerini tanımla
const int redPin = A0;
const int greenPin = A1;
const int bluePin = A2;

// Buzzer pinini tanımla
const int buzzerPin = 3;

// Buzzer için notaları tanımla
const int notes[] = {262, 294, 330, 349, 392, 440, 494, 523}; // C4, D4, E4, F4, G4, A4, B4, C5

// Butonların durumları için debounce kontrolü
unsigned long lastDebounceTime[8] = {0}; // Son debounce zamanları
const unsigned long debounceDelay = 50; // Debounce süresi (ms)

bool buttonState[8] = {0};   // Şu anki buton durumu
bool lastButtonState[8] = {1}; // Önceki buton durumu (1: HIGH, INPUT_PULLUP nedeniyle)

void setup() {
  Serial.begin(9600); // Seri haberleşmeyi başlat
  
  // Buton pinlerini giriş olarak ayarla
  for (int i = 0; i < 8; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  // RGB LED pinlerini çıkış olarak ayarla
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  // Buzzer pinini çıkış olarak ayarla
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // Butonların durumlarını oku ve işle
  for (int i = 0; i < 8; i++) {
    int reading = digitalRead(buttonPins[i]);

    // Debounce kontrolü
    if (reading != lastButtonState[i]) {
      lastDebounceTime[i] = millis(); // Son değişim zamanını güncelle
    }

    if ((millis() - lastDebounceTime[i]) > debounceDelay) {
      // Buton durumu sabit kalmışsa, güncelle
      if (reading != buttonState[i]) {
        buttonState[i] = reading;

        if (buttonState[i] == LOW) { // Butona basıldığında
          Serial.print("Button ");
          Serial.print(i);
          Serial.println(" pressed");

          playTone(i); // Nota çal
          lightRGB(i); // Renk göster
          delay(10);  // Bekle
          setColor(0, 0, 0); // LED'i kapat
          noTone(buzzerPin); // Buzzer'ı kapat
        }
      }
    }

    lastButtonState[i] = reading; // Son buton durumunu güncelle
  }
}

// Buzzer ile nota çal
void playTone(int index) {
  Serial.print("Playing tone: ");
  Serial.println(notes[index]); // Çalınan notayı yazdır
  tone(buzzerPin, notes[index]); // Notaları çal
}

// RGB LED ile renk göster
// RGB LED ile renk göster
void lightRGB(int index) {
  switch (index) {
    case 0: setColor(0,255, 0); break;    // C (Do) - mor
    case 1: setColor(0, 255, 255); break;    // D (Re) - mavi
    case 2: setColor(255, 255, 0); break;    // E (Mi) - kırmızı
    case 3: setColor(0, 255, 0); break;  // F (Fa) - mor
    case 4: setColor(0, 255, 255); break;  // G (Sol) - mavi
    case 5: setColor(255, 255, 0); break;  // A (La) - kırmızı
    case 6: setColor(0, 255, 0); break;  // B (Si) - Mor
    case 7: setColor(0, 255, 255); break; // C (İnce Do) -mavi
  }
}


// RGB LED için renk ayarla
void setColor(int red, int green, int blue) {
  // Ortak katot LED için değerleri doğrudan kullanıyoruz
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}
