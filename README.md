<div align="center">

# 🏦 Full Bank System — C++ OOP

**A complete console banking system built with Object-Oriented Programming in C++**
Clients · Transactions · Users & Bit-Mask Permissions · Login Audit Log · Currency Exchange

![C++](https://img.shields.io/badge/C%2B%2B-OOP-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20Console-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Storage](https://img.shields.io/badge/Storage-Text%20Files-4c4c4c?style=for-the-badge)

<img src="screenshots/02-Main%20Screen.png" alt="Main Screen" width="650"/>

</div>

---

## 📑 Table of Contents

1. [About the Project](#-about-the-project)
2. [Key Features](#-key-features)
3. [Permissions System (Bitwise)](#-permissions-system-bitwise)
4. [Architecture & OOP Design](#-architecture--oop-design)
5. [Application Flow](#-application-flow)
6. [Data Storage](#-data-storage)
7. [Currency Exchange](#-currency-exchange)
8. [Screenshots](#-screenshots)
9. [Project Structure](#-project-structure)
10. [How to Run](#-how-to-run)
11. [Future Improvements](#-future-improvements)
12. [Author](#-author)

---

## 📖 About the Project

This is the **full version** of my bank system, and the biggest project I have built so far. It started as a simple clients list and grew into a complete system with:

- a **login system** with a lock after 3 failed attempts,
- **role-based access control** using **bitwise permissions**,
- **deposit / withdraw / transfer** transactions with a **transfer log**,
- a **login register** (audit trail) of every successful login,
- a **currency exchange** module with 200+ currencies and live-editable rates.

Everything is designed with **OOP principles**: every concept in the bank (person, client, user, currency, screen) is its own class, and every screen of the console UI is a class too.

---

## ✨ Key Features

| Module | What it does |
|---|---|
| 🔐 **Login** | Username + password, **3 attempts** then the program locks. Every successful login is recorded. |
| 👤 **Clients** | List, add, delete, update and find clients by account number. |
| 💸 **Transactions** | Deposit, withdraw, total balances, **transfer between clients**, and a full **transfer log**. |
| 🛡️ **Users & Permissions** | Add / delete / update / find / list system users, each with their own **permission mask**. |
| 📜 **Login Register** | Date, time, user, and permissions for every login — visible only to users with access. |
| 💱 **Currency Exchange** | List currencies, find by **code** or **country**, update a rate, and a **currency calculator**. |
| 🔒 **Password Encryption** | User passwords are stored encrypted in the file (never as plain text). |
| ✅ **Input Validation** | A reusable validation class protects every numeric input and menu choice. |

---

## 🔑 Permissions System (Bitwise)

One of the parts I am most proud of. Instead of storing 8 separate true/false values per user, **all permissions are packed into a single integer** where each permission owns **one bit**.

### The permission values

| Permission | Value | Binary |
|---|:---:|:---:|
| `pListClients` | **1** | `0000 0001` |
| `pAddNewClient` | **2** | `0000 0010` |
| `pDeleteClient` | **4** | `0000 0100` |
| `pUpdateClients` | **8** | `0000 1000` |
| `pFindClient` | **16** | `0001 0000` |
| `pTranactions` | **32** | `0010 0000` |
| `pManageUsers` | **64** | `0100 0000` |
| `pShowLogInRegister` | **128** | `1000 0000` |
| `eAll` | **-1** | all bits set → full access |

```cpp
enum enPermissions {
    eAll = -1,
    pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
    pUpdateClients = 8, pFindClient = 16, pTranactions = 32,
    pManageUsers = 64, pShowLogInRegister = 128
};
```

### How a permission is *given*

When creating a user, every `y/n` answer simply **adds** that permission's value to one number:

```
Show Client List? y   →  +  1
Update Client?    y   →  +  8
Transactions?     y   →  + 32
                         ----
        Permissions saved = 41
```

### How a permission is *checked*

The check is one **bitwise AND** (`&`). If the result equals the permission we asked about, the bit is on.

```cpp
bool CheckAccessPermission(enPermissions Permission)
{
    if (this->Permissions == enPermissions::eAll)   // -1 → full access
        return true;

    return (Permission & this->Permissions) == Permission;
}
```

**Example** — a user whose permissions value is **41** (`0010 1001`):

```
Asking for  pTranactions (32)         Asking for  pDeleteClient (4)

  0010 1001   ← user (41)               0010 1001   ← user (41)
& 0010 0000   ← permission (32)       & 0000 0100   ← permission (4)
-----------                           -----------
  0010 0000   = 32  ✅ allowed           0000 0000   = 0   ❌ Access Denied
```

### Where it is enforced

```mermaid
flowchart LR
    A[User opens a screen] --> B{CheckAccessRights}
    B -- "(Permission & UserPermissions) == Permission" --> C[✅ Screen opens]
    B -- otherwise --> D[❌ Access Denied! Contact your Admin.]
```

The check lives **once** in the base class `clsScreen`, and every protected screen (Clients List, Add New, Delete, Update, Find, Transactions, Manage Users, Login Register) just calls it.

---

## 🧱 Architecture & OOP Design

### Class diagram

```mermaid
classDiagram
    direction TB

    class InterfaceCommunication {
        <<interface>>
        +SendEmail(Title, Body)*
        +SendFax(Title, Body)*
        +SendSMS(Title, Body)*
    }

    class clsPerson {
        -string _FirstName
        -string _LastName
        -string _Email
        -string _Phone
        +FullName() string
    }

    class clsBankClient {
        -string _AccountNumber
        -string _PinCode
        -float _AccountBalance
        +Find(AccountNumber)$ clsBankClient
        +Save() enSaveResults
        +Delete() bool
        +Deposit(Amount)
        +Withdraw(Amount) bool
        +Transfer(Amount, Dest, UserName) bool
        +GetTotalBalances()$ double
        +GetTransfersLogList()$
    }

    class clsUser {
        -string _UserName
        -string _Password
        -int _Permissions
        +Find(UserName, Password)$ clsUser
        +Save() enSaveResults
        +CheckAccessPermission(Permission) bool
        +RegisterLogIn()
        +GetLoginRegisterList()$
    }

    class clsCurrency {
        -string _Country
        -string _CurrencyCode
        -string _CurrencyName
        -float _Rate
        +FindByCode(Code)$ clsCurrency
        +FindByCountry(Country)$ clsCurrency
        +UpdateRate(NewRate)
        +ConvertToUSD(Amount) float
        +ConvertToOtherCurrency(Amount, Currency2) float
    }

    class clsScreen {
        #_DrawScreenHeader(Title, SubTitle)$
        #CheckAccessRights(Permission)$ bool
    }

    InterfaceCommunication <|.. clsPerson : implements
    clsPerson <|-- clsBankClient : inherits
    clsPerson <|-- clsUser : inherits
    clsScreen <|-- clsLoginScreen
    clsScreen <|-- clsMainScreen
    clsScreen <|-- clsTransactionsScreen
    clsScreen <|-- clsManageUsersScreen
    clsScreen <|-- clsCurrencyExchangeMainScreen
    clsScreen <|-- AllOtherScreens
    clsScreen ..> clsUser : reads CurrentUser
```

### OOP concepts used

| Concept | Where it appears |
|---|---|
| **Abstraction** | `InterfaceCommunication` is a pure abstract class (`= 0`) that defines the communication contract (Email / Fax / SMS). |
| **Inheritance** | `clsBankClient` and `clsUser` both inherit from `clsPerson` and reuse name, email, phone and `FullName()`. All screens inherit from `clsScreen`. |
| **Encapsulation** | Every data member is `private`. Access goes through getters/setters exposed as **properties** with `__declspec(property)`, so code reads like `Client.PinCode = "1234"`. |
| **Polymorphism** | Interface contract through `InterfaceCommunication`, plus **method overloading** such as `Find(AccountNumber)` vs `Find(AccountNumber, PinCode)`, and the overloaded `Swap` / `IsNumberBetween` helpers. |
| **Static classes & methods** | Screens and helpers (`clsInputValidate`, `clsUtil`, `clsString`, `clsDate`) are used without creating objects. |
| **Static factory methods** | `GetAddNewClientObject()` and `GetAddNewUserObject()` return an object already in *Add-New mode*. |
| **Object modes** | Every entity carries a mode: `EmptyMode`, `UpdateMode`, `AddNewMode`. `Save()` behaves differently according to the mode and returns an `enSaveResults` value. |
| **Soft delete** | `Delete()` marks the record with `_MarkedForDelete`, then rewrites the file **without** the marked record. |
| **Global state** | `CurrentUser` (in `Global.h`) holds the logged-in user so every screen can show the user name and check permissions. |

---

## 🔄 Application Flow

### Login flow

```mermaid
flowchart TD
    S([Program starts]) --> L[Login Screen]
    L --> I[Enter Username and Password]
    I --> F{User found in Users.txt?}
    F -- No --> C{Failed 3 times?}
    C -- No --> T["Show remaining trials"] --> I
    C -- Yes --> X([🔒 Locked → program exits])
    F -- Yes --> R[Write login record to LoginRegister.txt]
    R --> M[Main Menu]
    M -->|"[10] Logout"| L
```

### Menus map

```mermaid
flowchart LR
    M{{Main Menu}}
    M --> C1[1 · Show Clients]
    M --> C2[2 · Add Client]
    M --> C3[3 · Delete Client]
    M --> C4[4 · Update Client]
    M --> C5[5 · Find Client]
    M --> T[6 · Transactions]
    M --> U[7 · Manage Users]
    M --> LR[8 · Login Register]
    M --> CU[9 · Currency Exchange]
    M --> O[10 · Logout]

    T --> T1[Deposit]
    T --> T2[Withdraw]
    T --> T3[Total Balances]
    T --> T4[Transfer]
    T --> T5[Transfer Log]

    U --> U1[List Users]
    U --> U2[Add User]
    U --> U3[Delete User]
    U --> U4[Update User]
    U --> U5[Find User]

    CU --> CU1[List Currencies]
    CU --> CU2[Find Currency]
    CU --> CU3[Update Rate]
    CU --> CU4[Currency Calculator]
```

### Transfer between two clients

```mermaid
sequenceDiagram
    actor U as User
    participant TS as clsTransferScreen
    participant S as Source Client
    participant D as Destination Client
    participant CF as Clients_2.txt
    participant TL as TransferLog.txt

    U->>TS: Source account, destination account, amount
    TS->>S: Find(source)
    TS->>D: Find(destination)
    TS->>TS: Amount > Balance? ask again
    U->>TS: Confirm (y/n)
    TS->>S: Transfer(Amount, Dest, CurrentUser)
    S->>S: Withdraw(Amount) → Save()
    S->>CF: update source balance
    S->>D: Deposit(Amount) → Save()
    D->>CF: update destination balance
    S->>TL: register date, accounts, amount, balances after, user
    TS-->>U: Transfer done successfully
```

---

## 💾 Data Storage

All data is stored in plain text files using the `#//#` separator. Each line is one record, and the classes convert **line ⇄ object** automatically.

| File | Record format |
|---|---|
| `Clients_2.txt` | `FirstName#//#LastName#//#Email#//#Phone#//#AccountNumber#//#PinCode#//#Balance` |
| `Users.txt` | `FirstName#//#LastName#//#Email#//#Phone#//#UserName#//#EncryptedPassword#//#Permissions` |
| `LoginRegister.txt` | `DateTime#//#UserName#//#EncryptedPassword#//#Permissions` |
| `TransferLog.txt` | `DateTime#//#SourceAcc#//#DestAcc#//#Amount#//#SourceBalanceAfter#//#DestBalanceAfter#//#User` |
| `Currencies.txt` | `Country#//#Code#//#Name#//#RateToUSD` |

### Password encryption

Passwords are never written as plain text. `clsUtil::EncryptText` shifts every character by an **encryption key**, and `DecryptText` reverses it when reading.

```
"1234"  --EncryptText(key = 2)-->  "3456"   (stored in Users.txt)
"3456"  --DecryptText(key = 2)-->  "1234"   (used to compare at login)
```

> ⚠️ This is a simple Caesar-style cipher used to practice the idea. A real system should use a salted hash such as bcrypt or Argon2.

---

## 💱 Currency Exchange

Every currency stores its rate against **1 USD**, and conversion always goes through USD:

```
Amount (Currency 1)  ──÷ Rate1──▶  Amount in USD  ──× Rate2──▶  Amount (Currency 2)
```

```cpp
float ConvertToUSD(float Amount) { return Amount / Rate(); }

float ConvertToOtherCurrency(float Amount, clsCurrency Currency2)
{
    float AmountInUSD = ConvertToUSD(Amount);
    if (Currency2.CurrencyCode() == "USD") return AmountInUSD;
    return AmountInUSD * Currency2.Rate();
}
```

The module supports: **list all currencies**, **find by code** or **by country**, **update a rate** (saved to the file), and a **calculator** that keeps asking until you say `n`.

---

## 📸 Screenshots

<details open>
<summary><b>🔐 Login & Main Menu</b></summary>
<br>

| Login | Main Menu |
|:---:|:---:|
| <img src="screenshots/01-Login%20Screen.png" width="420"/> | <img src="screenshots/02-Main%20Screen.png" width="420"/> |

</details>

<details>
<summary><b>👤 Clients</b></summary>
<br>

| Clients List | Add Client |
|:---:|:---:|
| <img src="screenshots/03-List%20Screen.png" width="420"/> | <img src="screenshots/04-Add%20Client.png" width="420"/> |

| Delete Client | Update Client |
|:---:|:---:|
| <img src="screenshots/05-Delete%20Client.png" width="420"/> | <img src="screenshots/06-Update%20CLient.png" width="420"/> |

| Find Client |
|:---:|
| <img src="screenshots/07-List%20Client.png" width="420"/> |

</details>

<details>
<summary><b>💸 Transactions</b></summary>
<br>

| Transactions Menu | Deposit |
|:---:|:---:|
| <img src="screenshots/08-Transaction%20Screen.png" width="420"/> | <img src="screenshots/09-Deposit%20Screen.png" width="420"/> |

| Withdraw | Transfer (1/2) |
|:---:|:---:|
| <img src="screenshots/10-WithDraw%20Screen.png" width="420"/> | <img src="screenshots/11-Transefer%20Screen%20p1.png" width="420"/> |

| Transfer (2/2) | Transfer Log |
|:---:|:---:|
| <img src="screenshots/12-Transefer%20Screen%20p2.png" width="420"/> | <img src="screenshots/13-Transefer%20Log%20Screen.png" width="420"/> |

</details>

<details>
<summary><b>🛡️ Manage Users</b></summary>
<br>

| Manage Users Menu | List Users |
|:---:|:---:|
| <img src="screenshots/14-Mange%20Users%20Screen.png" width="420"/> | <img src="screenshots/15-List%20Users%20Screen.png" width="420"/> |

| Add User (with permissions) | Delete User |
|:---:|:---:|
| <img src="screenshots/16-Add%20User%20Screen.png" width="420"/> | <img src="screenshots/17-Delete%20User%20Screen.png" width="420"/> |

| Update User | Find User |
|:---:|:---:|
| <img src="screenshots/18-Update%20User%20Screen.png" width="420"/> | <img src="screenshots/19-Find%20User%20Screen.png" width="420"/> |

</details>

<details>
<summary><b>📜 Login Register</b></summary>
<br>

<img src="screenshots/20-Login%20Register.png" width="650"/>

</details>

<details>
<summary><b>💱 Currency Exchange</b></summary>
<br>

| Currency Menu | List Currencies |
|:---:|:---:|
| <img src="screenshots/21-Currency%20Exchange%20Screen.png" width="420"/> | <img src="screenshots/22-List%20Currencies.png" width="420"/> |

| Find by Code | Find by Name |
|:---:|:---:|
| <img src="screenshots/23-Find%20Currency%20By%20Code.png" width="420"/> | <img src="screenshots/24-Find%20Currency%20By%20Name.png" width="420"/> |

| Update Rate | Exchange Calculator |
|:---:|:---:|
| <img src="screenshots/25-Update%20Currency%20Screen.png" width="420"/> | <img src="screenshots/26-Exchange%20Currencies.png" width="420"/> |

</details>

---

## 📂 Project Structure

```
Bank-Management-System-Cpp-OOP/
├── README.md
├── .gitignore
├── screenshots/                     # 26 screenshots used in this README
└── Bank-Management-System-CPP-OOP/   # the Visual Studio project
    ├── Project_FullBank.sln         # open this in Visual Studio
    ├── Project_FullBank.vcxproj
    ├── Project_FullBank.cpp         # main(): runs the login loop
    ├── Global.h                     # CurrentUser (the logged-in user)
    │
    ├── 🧬 Core classes
    │   ├── clsInterfaceCommunication.h   # abstract interface (Email / Fax / SMS)
    │   ├── clsPerson.h                   # base class
    │   ├── clsBankClient.h               # client + transactions + transfer log
    │   ├── clsUser.h                     # user + permissions + login register
    │   └── clsCurrency.h                 # currency + conversion
    │
    ├── 🛠️ Helper classes
    │   ├── clsString.h                   # Split, UpperAllString, ...
    │   ├── clsDate.h                     # dates and system date/time
    │   ├── clsUtil.h                     # Encrypt / Decrypt, random, swap, ...
    │   └── clsValidate.h                 # clsInputValidate: safe input reading
    │
    ├── 🖥️ Screens (all inherit from clsScreen)
    │   ├── clsScreen.h                   # header drawing + CheckAccessRights
    │   ├── clsLoginScreen.h / clsMainScreen.h
    │   ├── Clients:       List · AddNew · Delete · Update · Find
    │   ├── Transactions:  Transactions · Deposit · Withdraw · TotalBalances · Transfer · TransferLog
    │   ├── Users:         ManageUsers · ListUser · AddNewUser · DeleteUser · UpdateUser · FindUser
    │   ├── clsLoginRegisterScreen.h
    │   └── Currency:      CurrencyExchange · CurrencyList · FindCurrency · CurrencyUpdate · CurrencyCalculator
    │
    └── 🗃️ Data files
        ├── Clients_2.txt
        ├── Users.txt
        ├── LoginRegister.txt
        ├── TransferLog.txt
        └── Currencies.txt
```

---

## 🚀 How to Run

**Requirements:** Windows + **Visual Studio 2022** with the *Desktop development with C++* workload.
The project uses `system("cls")` and MSVC's `__declspec(property)`, so it is built for **Windows / MSVC**.

```bash
# 1. Clone the repository
git clone https://github.com/Mustafa-ElHadidi/Bank-Management-System-Cpp-OOP.git
```

1. Open `Bank-Management-System-CPP-OOP/Project_FullBank.sln` in Visual Studio.
2. Choose **x64** and **Debug** (or Release).
3. Press **Ctrl + F5** to run.

> 📌 Keep the `.txt` data files in the project folder (the working directory). The program reads and writes them from there.

### Demo accounts

| Username | Password | Permissions |
|---|---|---|
| `User2` | `1234` | Full access (`-1`) |
| `User1` | `1234` | No permissions (`0`) — try it to see **Access Denied** |

Log in as the full-access user, then create your own users from **[7] Manage Users** with any permission mix you want.

---

## 🔮 Future Improvements

- [ ] Replace the text files with a database (**SQL Server**)
- [ ] Hash passwords instead of using a reversible cipher
- [ ] Add a *Withdraw* and *Deposit* history per client (like the transfer log)
- [ ] Port the project to a **GUI version** (C# Windows Forms)
- [ ] Add unit tests for the core classes

---

## 👨‍💻 Author

**Mustafa ElHadidi**
GitHub: [@Mustafa-ElHadidi](https://github.com/Mustafa-ElHadidi)

If you liked the project, a ⭐ on the repo means a lot!
