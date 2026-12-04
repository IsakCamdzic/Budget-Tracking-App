# Budget Tracking App

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![SQLite](https://img.shields.io/badge/Sqlite-003B57?style=for-the-badge&logo=sqlite&logoColor=white)

> **Desktop application for tracking a household budget over a calendar year** - Overview of income, expenses, charts, and monthly reports.

---

## Screenshots

### Dashboard 
<img width="1275" height="749" alt="image" src="https://github.com/user-attachments/assets/519e8a26-fce4-4e0c-8f4e-8f94687dc6f9" />

### Monthly View
<img width="1273" height="744" alt="image" src="https://github.com/user-attachments/assets/30c14aca-2532-42fc-963a-0aa735273ad3" />

### Charts
<img width="1276" height="747" alt="image" src="https://github.com/user-attachments/assets/c931978d-7bd8-4fba-9ee4-dbbaf07adfa7" />

<img width="1268" height="739" alt="image" src="https://github.com/user-attachments/assets/2d149c11-f38a-4334-9031-83b191c5c99d" />

### Add Transaction
<img width="497" height="625" alt="image" src="https://github.com/user-attachments/assets/cea3f3e4-4c66-43a2-b1be-85f55d9bf1f9" />

---

## Features 

| Module | Description |
|--------|-------------|
| **Dashboard** | Overview of monthly income, expenses, and current balance, plus a table of the 10 most recent transactions |
| **Add Transactions** | Entry of income/expenses with categories and descriptions |
| **Monthly View** | Filter by month/year, delete, and edit transactions |
| **Bar Chart** | Visual overview of income/expenses throughout the year |
| **Pie Chart** | Spending breakdown by category in percentages |
| **Dark Theme** | Modern dark mode UI |

---

## Technologies

| Technology | Purpose |
|------------|---------|
| **C++17** | Programming language |
| **Qt6** | GUI framework |
| **SQLite3** | Local database |
| **QSS** | Styling (custom CSS for Qt) |
| **QChart** | Charts and data visualization |

---

### Architecture Overview

The application is organized into **4 main layers**:

| Layer | Components | Responsibility |
|-------|------------|----------------|
| **UI (View)** | `DashboardWidget`, `MjesecniPrikaz`, `ChartWidget` | Data presentation and user interaction |
| **Navigation** | `MainWindow` + `QStackedWidget` + Sidebar | Switching between screens |
| **Logic (Controller)** | `dbManager`, `TransactionModel` | Data management, deletion, and editing |
| **Data (Model)** | SQLite database, `Transakcija` class | Storing and retrieving data |

### Design Patterns Used in the Project:

| Pattern | Where It's Used | Why? |
|---------|-----------------|------|
| **Singleton** | `dbManager::getInstance()` | Ensures a single database connection |
| **Observer** | Qt signals/slots | Communication between widgets |
| **Model-View** | `QTableView` + `TransactionModel` | Separation of data from presentation |

### Data Flow

**Data flow when adding a transaction:**

1. The user fills out the form in `DodajTransakcijuDialog`
2. Clicking "Save" sends the data to `dbManager::addTransaction()`
3. `dbManager` executes an `INSERT` SQL query on the SQLite database
4. After a successful insert, the `transakcijaDodana()` signal is emitted
5. `DashboardWidget` and `MjesecniPrikaz` are connected to this signal
6. Both widgets call `osvjeziPrikaz()` and display the updated data

## Installation and Running

### Windows
```bash
# 1. Clone the repository
git clone [https://github.com/IsakCamdzic/Budget-Tracking-App](https://github.com/IsakCamdzic/Budget-Tracking-App)

# 2. Open in Qt Creator
# 3. Build (Ctrl+B) and Run (Ctrl+R)
