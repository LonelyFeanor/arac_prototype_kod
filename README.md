# Load-Adaptive 4-Motor Control System (12V / 24V)

Bu proje, **Arduino Mega** ve **4 adet BTS7960B (IBT-2)** motor sürücü kullanarak dört ayrı DC motorun anlık yük durumunu izleyen ve yük eşiğine göre dinamik olarak **12V / 24V** eşdeğer güç modları arasında geçiş yapan bir kontrol prototipidir.

## Sistem Mimarisi ve Çalışma Mantığı

* **Adaptif Gerilim/Güç Kontrolü:** Her bir motorun anlık zorlanma (akım) seviyesi ayrı ayrı izlenir. Motor zorlanma düzeyi **%50** eşiğinin altındayken **12V** modunda, bu sınırı aştığında ise **24V** modunda sürülür.
* **Akım Algılama (Current Sense):** BTS7960B sürücüler üzerindeki `R_IS` ve `L_IS` pinlerinden alınan geri besleme, Arduino Mega'nın analog pinleri üzerinden okunur (modül üzerinde dahili pull-down direnci yoksa 1 kΩ – 10 kΩ harici direnç eklenerek voltaja çevrilir).
* **Güç Dağıtımı & Koruma:**
  * **Besleme:** 24V 50A (4 motor × 10A anma/zorlanma akımı = 40A teorik sınır, %25 güvenlik payı ile ~50A).
  * **Lojik Besleme:** Arduino Mega, 24V → 9V düşürücü regülatör (buck converter) ile beslenir.
  * **Sigorta:** Titreşime dayanıklı ve DC uyumlu **40A ATO/ATC bıçak sigorta (slow-blow)**.

## Pin Bağlantıları (Arduino Mega)

| Motor | RPWM | LPWM | R_IS (İleri Akım) | L_IS (Geri Akım) |
| :--- | :---: | :---: | :---: | :---: |
| **Motor 1** | Pin 9 | Pin 8 | A0 | A1 |
| **Motor 2** | Pin 7 | Pin 6 | A2 | A3 |
| **Motor 3** | Pin 5 | Pin 4 | A4 | A5 |
| **Motor 4** | Pin 3 | Pin 2 | A8 | A9 |

## Donanım Şeması

![Devre Şeması](son%20hali_.png)

## Dosya Yapısı

* `arac_kod01.c` — Motor sürme ve akım eşik kontrol kodu (`LOAD_THRESHOLD_ON` parametresi ile kalibre edilir).
* `bağlantı_arduino.txt` — Arduino Mega pin eşleştirmeleri.
* `bilgi.txt` — Güç hesabı, sigorta seçimi ve BTS7960B akım okuma notları.
* `son hali.fzz` / `son hali_.png` — Fritzing devre şeması.
