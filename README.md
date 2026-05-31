# Budget Tracking App

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![SQLite](https://img.shields.io/badge/Sqlite-003B57?style=for-the-badge&logo=sqlite&logoColor=white)

> **Desktop aplikacija za pracenje kucnog budzeta u toku jedne kalendarske godine** - Pregled prihoda, rashoda, grafikoni i mjesecni izvjestaji.

---

## Screenshots

### Dashboard 
<img width="1275" height="749" alt="image" src="https://github.com/user-attachments/assets/519e8a26-fce4-4e0c-8f4e-8f94687dc6f9" />

### Mjesecni prikaz
<img width="1273" height="744" alt="image" src="https://github.com/user-attachments/assets/30c14aca-2532-42fc-963a-0aa735273ad3" />

### Grafikoni
<img width="1276" height="747" alt="image" src="https://github.com/user-attachments/assets/c931978d-7bd8-4fba-9ee4-dbbaf07adfa7" />

<img width="1268" height="739" alt="image" src="https://github.com/user-attachments/assets/2d149c11-f38a-4334-9031-83b191c5c99d" />

### Dodavanje transakcije
<img width="497" height="625" alt="image" src="https://github.com/user-attachments/assets/cea3f3e4-4c66-43a2-b1be-85f55d9bf1f9" />

---

## Funkcionalnosti 

| Modul | Opis |
|-------|------|
| **Dashboard** | Pregled mjesecnih prihoda, rashoda i trenutnog stanja, tabela 10 zadnjih transakcija |
| **Dodavanje transakcija** | Unos prihoda/rashoda sa kategorijama i opisom |
| **Mjesecni prikaz** | Filter po mjesecu/godini, brisanje i izmjena |
| **Bar Chart** | Vizuelni prikaz prihoda/rashoda kroz godinu |
| **Pie Chart** | Potrosnja po kategorijama u procentima |
| **Tamna tema** | Moderni dark mode UI |

---

## Tehnologije

| Tehnologija | Namjena |
|-------------|---------|
| **C++17** | Programski jezik |
| **Qt6** | GUI framework |
| **SQLite3** | Lokalna baza podataka |
| **QSS** | Stilizovanje (custom CSS za Qt) |
| **QChart** | Grafikoni |

---

### Opis arhitekture

Aplikacija je organizovana u **4 glavna sloja**:

| Sloj | Komponente | Odgovornost |
|------|------------|-------------|
| **UI (View)** | `DashboardWidget`, `MjesecniPrikaz`, `ChartWidget` | Prikaz podataka i interakcija sa korisnikom |
| **Navigacija** | `MainWindow` + `QStackedWidget` + Sidebar | Prebacivanje između ekrana |
| **Logika (Controller)** | `dbManager`, `TransactionModel` | Upravljanje podacima, brisanje, izmjena |
| **Podaci (Model)** | SQLite baza, `Transakcija` klasa | Čuvanje i dohvat podataka |

### Design patterni korišteni u projektu:

| Pattern | Gdje se koristi | Zašto? |
|---------|-----------------|--------|
| **Singleton** | `dbManager::getInstance()` | Samo jedna konekcija na bazu |
| **Observer** | Qt signali/slotovi | Komunikacija između widgeta |
| **Model-View** | `QTableView` + `TransactionModel` | Odvajanje podataka od prikaza |

### Tok podataka (data flow)

**Tok podataka prilikom dodavanja transakcije:**

1. Korisnik popunjava formu u `DodajTransakcijuDialog`
2. Klikom na "Sačuvaj", podaci se šalju `dbManager::addTransaction()`
3. `dbManager` izvršava `INSERT` SQL upit nad SQLite bazom
4. Nakon uspješnog upisa, emituje se signal `transakcijaDodana()`
5. Na ovaj signal su povezani `DashboardWidget` i `MjesecniPrikaz`
6. Oba widgeta pozivaju `osvjeziPrikaz()` i prikazuju nove podatke

## Instalacija i pokretanje

### Windows
```bash
# 1. Kloniraj repozitorijum
git clone https://github.com/IsakCamdzic/Budget-Tracking-App

# 2. Otvori u Qt Creator-u
# 3. Build (Ctrl+B) i Run (Ctrl+R)
