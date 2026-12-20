/*
 * PROJE: 4x4 Çekiş Kontrol Sistemi - Akım Bazlı Voltaj Regülasyonu
 * DONANIM: Arduino Mega + 4x BTS7960B (IBT-2)
 * PİN YAPILANDIRMASI:
 *   - Motor 1: 9-8 (PWM), A0-A1 (Akım)
 *   - Motor 2: 7-6 (PWM), A2-A3 (Akım)
 *   - Motor 3: 5-4 (PWM), A4-A5 (Akım)
 *   - Motor 4: 3-2 (PWM), A8-A9 (Akım)
 */

// - SABİTLER & KALİBRASYON -
const int NUM_MOTORS = 4;
const int FILTER_SAMPLES = 5;       // Gürültü/anlık sıçrama filtresi için

const int PWM_12V = 127;            // %50
const int PWM_24V = 255;            // %100

// Histerezis Eşik Değerleri 
const int LOAD_THRESHOLD_ON  = 350; // Bu değeri geçerse 24V moduna geç
const int LOAD_THRESHOLD_OFF = 250; // Bu değerin altına inerse 12V moduna dön

// Yön Kontrolü (1: İleri, -1: Geri, 0: Dur)
int direction = 1;

// - MOTOR YAPILANDIRMASI (STRUCT) -
struct Motor {
  int r_pwm;
  int l_pwm;
  int r_is;
  int l_is;
  bool boosted;
  int samples[FILTER_SAMPLES];      // Hareketli ortalama tamponu
  int sampleIndex;
  long sampleSum;
};

Motor motors[NUM_MOTORS] = {
  {9, 8, A0, A1, false, {0}, 0, 0}, // Motor 1
  {7, 6, A2, A3, false, {0}, 0, 0}, // Motor 2
  {5, 4, A4, A5, false, {0}, 0, 0}, // Motor 3
  {3, 2, A8, A9, false, {0}, 0, 0}  // Motor 4
};

// - YARDIMCI FONKSİYON: HAREKETLİ ORTALAMA -
int getFilteredCurrent(Motor &m, int activePin) {
  int rawValue = analogRead(activePin);
  m.sampleSum -= m.samples[m.sampleIndex];
  m.samples[m.sampleIndex] = rawValue;
  m.sampleSum += rawValue;
  m.sampleIndex = (m.sampleIndex + 1) % FILTER_SAMPLES;
  return (int)(m.sampleSum / FILTER_SAMPLES);
}

void setup() {
  Serial.begin(9600);
  Serial.println("Sistem Baslatiliyor...");

  for (int i = 0; i < NUM_MOTORS; i++) {
    pinMode(motors[i].r_pwm, OUTPUT);
    pinMode(motors[i].l_pwm, OUTPUT);
    analogWrite(motors[i].r_pwm, 0);
    analogWrite(motors[i].l_pwm, 0);
  }

  delay(1000); // Açılış güvenliği
  Serial.println("Sistem Hazir.");
}

void loop() {
  for (int i = 0; i < NUM_MOTORS; i++) {
    controlMotor(i);
  }

  Serial.println();
  delay(50);
}

void controlMotor(int id) {
  Motor &m = motors[id];

  // 1. DURMA DURUMU
  if (direction == 0) {
    analogWrite(m.r_pwm, 0);
    analogWrite(m.l_pwm, 0);
    m.boosted = false;
    return;
  }

  // 2. AKTİF YÖNÜN AKIMINI OKU VE FİLTRELE
  int activeIsPin = (direction == 1) ? m.r_is : m.l_is;
  int currentLoad = getFilteredCurrent(m, activeIsPin);

  // 3. HİSTEREZİS KARAR MEKANİZMASI
  if (currentLoad > LOAD_THRESHOLD_ON) {
    m.boosted = true;
  } else if (currentLoad < LOAD_THRESHOLD_OFF) {
    m.boosted = false;
  }

  int targetSpeed = m.boosted ? PWM_24V : PWM_12V;

  // 4. MOTORU SÜRME
  if (direction == 1) {
    analogWrite(m.r_pwm, targetSpeed);
    analogWrite(m.l_pwm, 0);
  } else {
    analogWrite(m.r_pwm, 0);
    analogWrite(m.l_pwm, targetSpeed);
  }

  // 5. DEBUG ÇIKTISI
  Serial.print("M");
  Serial.print(id + 1);
  Serial.print(": ");
  Serial.print(currentLoad);
  Serial.print(m.boosted ? " [24V] | " : " [12V] | ");
}
