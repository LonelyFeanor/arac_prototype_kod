# Load-Adaptive 4-Motor Control System (12V / 24V)

Bu proje, **Arduino Mega** ve **4 adet BTS7960B (IBT-2)** motor sürücü kullanarak dört ayrı DC motorun anlık yük durumunu izleyen ve yük eşiğine göre dinamik olarak **12V / 24V** eşdeğer güç modları arasında geçiş yapan bir kontrol prototipidir.

## Sistem Mimarisi ve Çalışma Mantığı

* **Adaptif Gerilim/Güç Kontrolü:** Her bir motorun anlık zorlanma (akım) seviyesi ayrı ayrı izlenir. Motor zorlanma düzeyi **%50** eşiğinin altındayken **12V** modunda, bu sınırı aştığında ise **24V** modunda sürülür.
* **Histerezis & Gürültü Filtresi (V2):**
  * Tek bir eşikte oluşabilecek kararsızlığı (titreme/osilosyon) önlemek için **350 (24V'a geçiş) / 250 (12V'a dönüş)** histerezis eşikleri kullanılır.
  * DC motorların ilk kalkışta çektiği anlık yüksek akım (inrush current) veya elektriksel gürültünün hatalı tetikleme yapmasını önlemek için **5 örneklik hareketli ortalama filtresi (`getFilteredCurrent`)** uygulanır.
  * Motor ileri dönerken yalnızca `R_IS`, geri dönerken yalnızca `L_IS` pini okunarak boşta kalan pinin gürültüsünden etkilenme engellenir.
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

![Devre Şeması](schematic.png)

## Dosya Yapısı

* `load_adaptive_4ch_motor.c` — Hareketli ortalama filtreli ve histerezisli 4-motor kontrol kodu.
* `pinout.txt` — Arduino Mega pin eşleştirmeleri.
* `information.txt` — Güç hesabı, sigorta seçimi, BTS7960B akım okuma ve V2 güncelleme notları (TR/EN).
* `schematic.fzz` / `schematic.png` — Fritzing devre şeması.
