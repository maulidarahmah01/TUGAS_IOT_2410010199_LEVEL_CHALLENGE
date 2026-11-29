# TUGAS IOT 2410010199 - LEVEL CHALLENGE

## SISTEM KONTROL JARAK JAUH DENGAN NODE-RED, EMQX, DAN WOKWI

### IDENTITAS MAHASISWA

- **Nama:** Maulida Rahmah
- **NIM:** 2410010199
- **Mata Kuliah:** Internet of Things (IoT)
- **Jenis Tugas:** Level Challenge

---

## DESKRIPSI PROYEK

Proyek ini merupakan implementasi sistem Internet of Things (IoT) yang bertujuan untuk melakukan monitoring suhu dan mengontrol perangkat elektronik dari jarak jauh menggunakan komunikasi MQTT.

Sistem dibuat dengan menggunakan ESP32 sebagai mikrokontroler, sensor DHT22 untuk membaca suhu, EMQX sebagai MQTT Broker, Node-RED sebagai media monitoring dan kontrol, serta Wokwi sebagai simulator rangkaian elektronik.

Melalui proyek ini, pengguna dapat memantau kondisi suhu dan mengendalikan beberapa aktuator melalui dashboard Node-RED.

## TUJUAN PROYEK

1. Memahami penerapan konsep Internet of Things.
2. Mengimplementasikan komunikasi MQTT menggunakan EMQX.
3. Menghubungkan ESP32 dengan sensor dan aktuator.
4. Membuat dashboard monitoring dan kontrol menggunakan Node-RED.
5. Menerapkan sistem kontrol otomatis dan manual.

## TEKNOLOGI DAN PERANGKAT YANG DIGUNAKAN

- ESP32
- Sensor DHT22
- LED
- Buzzer
- Servo Motor
- Node-RED
- EMQX MQTT Broker
- Wokwi Simulator

---

## PEMBAGIAN LEVEL CHALLENGE

### LEVEL 1 — DASAR

Fitur yang dibuat:
- Monitoring suhu menggunakan sensor DHT22.
- Mengirim data suhu melalui MQTT setiap 5 detik.
- Menampilkan suhu pada dashboard Node-RED.
- Mengontrol LED melalui dashboard.
- Menampilkan status LED ON dan OFF.

### LEVEL 2 — MENENGAH

Fitur yang dibuat:
- Monitoring suhu menggunakan DHT22.
- Kontrol LED melalui MQTT.
- Pengaturan PWM menggunakan slider dengan nilai 0–255.
- Alarm otomatis ketika suhu melebihi 35°C.
- Menampilkan informasi suhu dan alarm pada dashboard Node-RED.

### LEVEL 3 — LANJUTAN (BONUS)

Fitur yang dibuat:
- Monitoring suhu secara real-time.
- Kontrol buzzer melalui dashboard.
- Kontrol sudut servo menggunakan slider.
- Pemilihan mode AUTO dan MANUAL.
- Mode AUTO mengaktifkan buzzer dan menggerakkan servo ke 90° ketika suhu melebihi 35°C.
- Ketika suhu tidak melebihi 35°C, buzzer OFF dan servo berada pada posisi 0°.
- Mode MANUAL memungkinkan pengguna mengendalikan buzzer dan servo secara langsung.

---

## STRUKTUR REPOSITORY

```text
TUGAS_IOT_2410010199_LEVEL_CHALLENGE/
│
├── LEVEL_1/
│   ├── Rangkaian Wokwi/
│   ├── Kode ESP32/
│   ├── Screenshot Pengujian/
│   ├── Flow Node-RED/
│   ├── Laporan Level 1.pdf
│   └── Video Demonstrasi/
│
├── LEVEL_2/
│   ├── Rangkaian_Wokwi/
│   ├── Kode_ESP32/
│   ├── Screenshot_Pengujian/
│   ├── Flow Node-RED/
│   ├── Laporan Level 2.pdf
│   └── Video Demonstrasi/
│
└── LEVEL_3/
    ├── Kode_ESP32/
    ├── Screenshot_Pengujian/
    ├── Flow Node-RED/
    ├── Laporan Proyek IoT Level 3.pdf
    ├── Video Demonstrasi/
    └── Screenshot Wokwi/
```

## PENUTUP

Melalui proyek Level Challenge ini, diharapkan dapat memahami bagaimana penerapan Internet of Things dalam melakukan monitoring dan kontrol perangkat secara jarak jauh. Proyek ini juga menjadi sarana pembelajaran dalam mengintegrasikan ESP32, MQTT, EMQX, Node-RED, dan Wokwi dalam satu sistem.

**Disusun oleh: Maulida Rahmah**  
**NIM: 2410010199**
