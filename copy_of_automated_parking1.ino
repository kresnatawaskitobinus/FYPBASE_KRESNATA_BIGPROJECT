#include <Servo.h>
#include <Adafruit_LiquidCrystal.h>

// --- Inisialisasi LCD I2C resmi Tinkercad (Address 0) ---
Adafruit_LiquidCrystal lcd(0);

// --- Pin Sensor 1 (Mendeteksi Mobil Datang) ---
const int TRIG1_PIN = 11;
const int ECHO1_PIN = 10;

// --- Pin Sensor 2 (Mendeteksi Mobil Selesai Lewat) ---
const int TRIG2_PIN = 6;
const int ECHO2_PIN = 5;

// --- Pin Motor Servo ---
const int SERVO_PIN = 7;

Servo palangServo;

// --- Pengaturan Jarak & Sudut ---
const int JARAK_DETEKSI = 15; // Jarak deteksi dalam cm (bisa disesuaikan)
const int POSISI_TUTUP  = 0;  // Sudut servo saat palang menutup (0°)
const int POSISI_BUKA   = 90; // Sudut servo saat palang membuka (90°)

// Fungsi bantuan untuk menampilkan layar siaga/standby
void tampilkanStandby() {
  lcd.setCursor(0, 0);
  lcd.print(" PARKIR OTOMATIS");
  lcd.setCursor(0, 1);
  lcd.print(" Silakan Masuk.. ");
}

// Fungsi untuk membaca jarak dari sensor ultrasonik (dalam cm)
float bacaJarak(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // Timeout 30ms jika tidak ada pantulan
  if (duration == 0) return 999; // Jika out of range, kembalikan jarak jauh

  float distance = (duration * 0.0343) / 2;
  return distance;
}

void setup() {
  Serial.begin(9600);

  // --- Mengaktifkan LCD ukuran 16x2 versi Tinkercad ---
  lcd.begin(16, 2);
  tampilkanStandby(); // Tampilkan layar awal

  // --- Inisialisasi Pin Sensor & Servo ---
  pinMode(TRIG1_PIN, OUTPUT);
  pinMode(ECHO1_PIN, INPUT);
  pinMode(TRIG2_PIN, OUTPUT);
  pinMode(ECHO2_PIN, INPUT);

  palangServo.attach(SERVO_PIN);
  palangServo.write(POSISI_TUTUP); // Posisi awal: Palang Tertutup

  Serial.println("=== Sistem Palang Parkir Otomatis Siap ===");
}

void loop() {
  float jarak1 = bacaJarak(TRIG1_PIN, ECHO1_PIN);

  // KONDISI 1: Mobil terdeteksi di Sensor 1 (Depan)
  if (jarak1 > 0 && jarak1 <= JARAK_DETEKSI) {
    Serial.println("Mobil terdeteksi di Sensor 1 -> Membuka Palang...");
    
    // Tampilan LCD: Mobil Terdeteksi
    lcd.setCursor(0, 0);
    lcd.print("MOBIL TERDETEKSI");
    lcd.setCursor(0, 1);
    lcd.print("Palang Terbuka..");

    palangServo.write(POSISI_BUKA);
    delay(1000); // Buka palang dan beri tunda singkat

    // KONDISI 2: Menunggu mobil bergerak menuju Sensor 2
    Serial.println("Menunggu mobil melewati Sensor 2...");
    
    // Tampilan LCD: Instruksi Jalan
    lcd.setCursor(0, 0);
    lcd.print(" SILAKAN JALAN  ");
    lcd.setCursor(0, 1);
    lcd.print("  Hati-Hati...  ");

    while (true) {
      float jarak2 = bacaJarak(TRIG2_PIN, ECHO2_PIN);

      // Mobil sudah sampai di area Sensor 2
      if (jarak2 > 0 && jarak2 <= JARAK_DETEKSI) {
        Serial.println("Mobil sedang berada di bawah/depan Sensor 2...");
        
        // Tampilan LCD: Mobil Sedang Melintas
        lcd.setCursor(0, 0);
        lcd.print(" MOBIL MELINTAS ");
        lcd.setCursor(0, 1);
        lcd.print("  Harap Pelan.. ");

        // KONDISI 3: Menunggu sampai mobil BENAR-BENAR LEWAT (Sensor 2 kembali bebas/jauh)
        while (bacaJarak(TRIG2_PIN, ECHO2_PIN) <= JARAK_DETEKSI) {
          delay(100); // Cek secara berkala hingga mobil menjauh
        }

        // Mobil sudah lewat sepenuhnya
        Serial.println("Mobil sudah menjauh -> Menutup Palang...");
        
        // Tampilan LCD: Ucapan Selamat Jalan
        lcd.setCursor(0, 0);
        lcd.print(" SELAMAT JALAN! ");
        lcd.setCursor(0, 1);
        lcd.print("  Terima Kasih  ");

        delay(1500); // Delay pengaman agar ekor mobil tidak tertimpa palang
        palangServo.write(POSISI_TUTUP);
        delay(1000); // Tahan pesan selamat jalan sebentar

        tampilkanStandby(); // Kembalikan LCD ke mode siaga
        break; // Keluar dari siklus dan kembali ke mode siaga
      }

      delay(100);
    }
  }

  delay(100); // Interval pembacaan rutin
}
