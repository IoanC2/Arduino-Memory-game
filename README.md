🧠 Memory Game - Arduino (Simon Says)
Un proiect interactiv bazat pe Arduino, inspirat de clasicul joc „Simon Says”. Acest joc testează memoria pe termen scurt a utilizatorului prin reproducerea unei secvențe de lumini și sunete care crește în dificultate.

🚀 Cum funcționează?
Secvența: Arduino generează o secvență aleatorie de 6 pași folosind cele 4 LED-uri.

Atenție: Dispozitivul redă secvența vizual (LED-uri) și sonor (Buzzer).

Interacțiune: Jucătorul trebuie să apese butoanele în ordinea corectă.

Progresie: * Dacă reușești, viteza jocului crește cu 20%, făcând următoarea rundă mai provocatoare.

Dacă greșești, jocul se resetează, viteza revine la normal și vei vedea un mesaj de „GRESIT!” pe ecran.

🛠️ Componente Hardware
Pentru a construi acest proiect, ai nevoie de:

1x Arduino Board (Uno, Nano, Mega)

1x LCD 1602 cu interfață I2C

4x LED-uri (Culori diferite recomandate)

4x Butoane (Push buttons)

1x Buzzer pasiv/activ

4x Rezistoare (220Ω pentru LED-uri)

Fire de conexiune (Jumpers) și Breadboard

📌 Configurare Pini
Componentă,Pin Arduino
LED-uri,"6, 9, 10, 11"
Butoane,"7, 8, 12, 13"
Buzzer,2
LCD (SDA),A4
LCD (SCL),A5

💻 Instalare și Utilizare
Asigură-te că ai instalată biblioteca LiquidCrystal_I2C.

Conectează componentele conform tabelului de mai sus.

Descarcă fișierul .ino și încarcă-l pe placa Arduino folosind Arduino IDE.

Urmărește instrucțiunile de pe ecranul LCD și distrează-te!

📜 Caracteristici Cod
Randomization: Folosește randomSeed(analogRead(A0)) pentru a asigura secvențe diferite la fiecare pornire.

Feedback vizual/sonor: Mesaje în timp real pe LCD și tonuri diferite pentru fiecare LED prin funcția tone().

Dificultate adaptivă: Viteza se modifică folosind formula: $vitezaJoc = vitezaJoc \times 0.8$.
