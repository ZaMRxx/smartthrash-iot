#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 8
#define SERVO_PIN 5 // Servo tunggal di pin 5

Servo servo;

long duration;
int distance;

void setup()
{
    Serial.begin(9600);
    servo.attach(SERVO_PIN);

    // posisi awal tutup
    servo.write(180); // posisi tutup
    delay(1000);

    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    Serial.println("Smart Trash Bin (Single Servo) Started...");
}

void loop()
{
    // Kirim pulsa ultrasonik
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    // Hitung jarak
    duration = pulseIn(ECHO_PIN, HIGH);
    distance = duration * 0.034 / 2; // konversi ke cm

    Serial.print("Jarak: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Jika tangan dekat, buka tutup
    if (distance > 0 && distance < 15)
    {
        servo.write(90);   // buka
        delay(3000);       // tunggu 3 detik
        servo.write(180);  // tutup
    }

    delay(200); // delay pembacaan
}
