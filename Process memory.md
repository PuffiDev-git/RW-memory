Do odczytu danych z pamięci ram można użyć funkcji `ReadProcessMemory()` ale żeby te dane odczytać trzeba na początek otworzyć proces zadania.

Aby oczytać ten proces trzeba użyć funkcji `OpenProcess()` tą funkcje zapisuje się w wartości `HANDLE` czyli odniesienie do pamięci lub otwartego pliku czyli właśnie tej funkcji.
```
HANDLE OpenProcess(
  [in] DWORD dwDesiredAccess,
  [in] BOOL  bInheritHandle,
  [in] DWORD dwProcessId
);
```
W `OpenProcess()` jest kilka parametrów które trzeba znać:

`DWORD wdDesiredAccess` - ten parametr jest po to aby dostać dostęp do obiektu procesowego jest ich trochę ale do odczytu i zapisu danych w pamięci będą potrzebne tylko trzy `PROCESS_VM_READ`, `PROCESS_VM_WRITE`, `PROCESS_VM_OPERATION`. więcej na temat permisji jest [tutaj](https://learn.microsoft.com/en-us/windows/win32/procthread/process-security-and-access-rights)

`BOOL bInheritHandle` - jeśli wartość będzie `true` to funkcja odziedziczy uchwyt czyli `HANDLE`.

`DWORD dwProcessId` - ID do procesu.

Aby odczytać ID ręcznie można go znaleźć w menedżerze zadań.

Przykład budowy funkcji

```
HANDLE proces = OpenProcess(PROCESS_VM_READ, true, 3060);
```

---

funkcja `ReadProcessMemory()` aby funkcja działała do otwarcia procesu trzeba dodać uprawnienia `PROCESS_VM_READ`

```
BOOL ReadProcessMemory(
  [in]  HANDLE  hProcess,
  [in]  LPCVOID lpBaseAddress,
  [out] LPVOID  lpBuffer,
  [in]  SIZE_T  nSize,
  [out] SIZE_T  *lpNumberOfBytesRead
);
```
Parametry w funkcji `ReadProcessMemory`:

`HANDLE  hProcess` - Trzeba podać uchwyt `HANDLE` do procesu który wcześniej musi być dodany.

`LPCVOID lpBaseAddress` - Potrzebny jest też adres w systemie szesnastkowym zapisany w zmiennej `void*` przykład adresu `0x1B087828C8`.

`LPVOID  lpBuffer` - wskaźnik do zmiennej która będzie przechowywać wartość z pamięci.

`SIZE_T  nSize` - numer bitów do odczytu z podanego procesu.

`SIZE_T  *lpNumberOfBytesRead` -wskaźnik do zmiennej w którym zostanie zapisana liczba bajtów przeniesionych do konkretnego buffera, jeśli ta wartość nie jest potrzebna można wpisać `NULL`.

Przykład budowy funkcji

```
ReadProcessMemory(proces, (void*)0x1B087828C8, &buffer, 4, NULL);
```

---

funkcja `WriteProcessMemory()` aby funkcja działała do otwarcia procesu trzeba dodać uprawnienia `PROCESS_VM_WRITE` i `PROCESS_VM_OPERATION` aby dodać kilka uprawnień to pomiędzy nimi trzeba dać znak `|`.

```
BOOL WriteProcessMemory(
  [in]  HANDLE  hProcess,
  [in]  LPVOID  lpBaseAddress,
  [in]  LPCVOID lpBuffer,
  [in]  SIZE_T  nSize,
  [out] SIZE_T  *lpNumberOfBytesWritten
);
```

Parametry w funkcji `WriteProcessMemory`:

`HANDLE  hProcess` - Trzeba podać uchwyt `HANDLE` do procesu który wcześniej musi być dodany.

`LPCVOID lpBaseAddress` - Potrzebny jest też adres w systemie szesnastkowym zapisany w zmiennej `void*` przykład adresu `0x1B087828C8`.

`LPVOID  lpBuffer` - wskaźnik do zmiennej która będzie przechowywać wartość z pamięci.

`SIZE_T  nSize` - numer bitów do odczytu z podanego procesu.

`SIZE_T  *lpNumberOfBytesRead` -wskaźnik do zmiennej w którym zostanie zapisana liczba bajtów przeniesionych do konkretnego buffera, jeśli ta wartość nie jest potrzebna można wpisać `NULL`.

Przykład budowy funkcji

```
WriteProcessMemory(proces, (void*)0x1B087828C8, &buffer, 4, NULL)
```

---
Jak by program nie działał prawidłowo można użyć funkcji zwrotu błędu `GetLastError()`. kody błędu można znaleźć  [tutaj](https://learn.microsoft.com/en-us/windows/win32/debug/system-error-codes--0-499-).